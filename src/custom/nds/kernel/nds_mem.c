/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026-2026. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/kernel.h> 
#include <linux/blkdev.h> 
#include <linux/blk_types.h> 
#include <linux/random.h> 
#include <linux/file.h> 
#include <linux/hash.h> 
#include <linux/memory.h> 
#include <linux/hashtable.h>
#include <linux/printk.h>
#include <linux/version.h>
#include <linux/mm.h>

#include "ascend_kernel_hal.h"
#include "ka_task_pub.h"
#include "nds_mem.h" 
#include "nds_log.h"
#include "nds.h" 


static DEFINE_HASHTABLE(nds_io_mbuffer_hash, NDS_MAX_SHADOW_ALLOCS_ORDER); 
static spinlock_t lock ____cacheline_aligned; // mbuffer global lock

static void nds_release_locked(struct nds_mmap_buffer *mbuffer) {
    struct p2p_page_table* save_pt = NULL;
    struct page **save_pages = NULL;
    unsigned long flags;

    if (!mbuffer) return;

    // avoid double free to dead lock
    ka_task_spin_lock_irqsave(&mbuffer->lock, flags);
    if (mbuffer->callbask_task == NULL && mbuffer->remap) { // no other free this
        mbuffer->callbask_task = current;
        save_pt = mbuffer->p2p_table;
        save_pages = mbuffer->ppages;
        mbuffer->p2p_table = NULL;
        mbuffer->ppages = NULL;
    }
    ka_task_spin_unlock_irqrestore(&mbuffer->lock, flags);

    if (save_pt != NULL) {
        hal_kernel_p2p_put_pages(save_pt);
    }

    if (save_pages != NULL) {
        kfree(save_pages);
    }

    mbuffer->callbask_task = NULL;
    mbuffer->remap = 0;
}

static void nds_p2p_free_callback(void *data) {
    (void) data;
    // if call put page, it will dead lock
    // struct nds_mmap_buffer *mbuffer = (struct nds_mmap_buffer *)data;
    // nds_release_locked(mbuffer);
}


struct nds_mmap_buffer* nds_check_and_bind_mmap_buffer(u64 cpuvaddr, u64 length) { 
    struct nds_mmap_buffer* mbuffer = NULL; 
    struct vm_area_struct *vma; 
    struct mm_struct *mm = current->mm; 

    if (!cpuvaddr) { 
        nds_err("nds_check_and_bind_mmap_buffer: get cpuvaddr error\n"); 
        return NULL;
    } 

    if (cpuvaddr % PAGE_SIZE) { 
        nds_err("nds_check_and_bind_mmap_buffer: cpuvaddr not aligned\n"); 
        return NULL;
    } 

    vma = find_vma(mm, cpuvaddr); 
    if (vma == NULL) {
        nds_err("nds_check_and_bind_phony_buffer: vma not found\n");
        return NULL;
    }
        
    mbuffer = (struct nds_mmap_buffer*)vma->vm_private_data; 
    if (mbuffer == NULL) {
        nds_err("nds_check_and_bind_phony_buffer: mbuffer is none!\n");
        return NULL;
    }

    if (mbuffer->c_vaddr != cpuvaddr || mbuffer->map_len != length) {
        nds_err("nds_check_and_bind_phony_buffer: reg region is not same as mmap region\n");
        return NULL;
    }

    return mbuffer;
} 

static int nds_map_dev_addr_inner(struct nds_mmap_buffer* mbuffer, u64 devaddr, u64 dev_len) {
    struct vm_area_struct *vma;
    struct nds_npu *npu;
    struct p2p_page_table *pt;
    
    int ret;
    u32 i, j;
    u64 pci_bar_off, cpu_vaddr;
    unsigned long total_pages;

    if (!mbuffer || !mbuffer->vma) {
        nds_err("nds_map_dev_addr_inner: invalid mbuffer or vma\n");
        return -EINVAL;
    }

    if (!devaddr || !dev_len) {
        nds_err("nds_map_dev_addr_inner: invalid devaddr or dev_len\n");
        return -EINVAL;
    }

    if (!IS_ALIGNED(devaddr, PAGE_SIZE) ||
        !IS_ALIGNED(dev_len, PAGE_SIZE)) {
        nds_err("nds_map_dev_addr_inner: devaddr or dev_len not page aligned\n");
        return -EINVAL;
    }

    vma = mbuffer->vma;
    if (!range_in_vma(vma, mbuffer->c_vaddr, mbuffer->c_vaddr + dev_len)) {
        nds_err("nds_map_dev_addr_inner: invaild vma\n");
        return -EINVAL;
    }

    ret = hal_kernel_p2p_get_pages(devaddr, dev_len, nds_p2p_free_callback, 
                                mbuffer, &mbuffer->p2p_table);
    if (ret != 0) {
        nds_err("nds_map_dev_addr_inner: hal_kernel_p2p_get_pages failed with error %d\n", ret);
        return ret;
    }

    pt = mbuffer->p2p_table;
    if (pt->page_size != NPU_PAGE_SIZE) {
        nds_warn("nds_map_dev_addr_inner: recommends using large page memory\n");
    }
    
    mbuffer->subpage_num = pt->page_size / PAGE_SIZE;
    mbuffer->dev_page_num = pt->page_num;  
    mbuffer->host_page_num = mbuffer->dev_page_num * (mbuffer->subpage_num);
    mbuffer->ppages = (struct page **) kzalloc(mbuffer->host_page_num * sizeof(struct page *), GFP_KERNEL);
    if (IS_ERR_OR_NULL(mbuffer->ppages)) {
        ret = -ENOMEM;
        goto put_pages;
    }

    npu = mbuffer->npu;
    if (npu == NULL || npu->pci_mem_va == NULL) {
        nds_err("nds_map_dev_addr_inner: get npu info error\n");
        ret = -ENOMEM;
        goto free_pages;
    } 

    for (i = 0; i < mbuffer->dev_page_num; i++) {
        if (pt->pages_info[i].pa < npu->paddr) {
            nds_err("nds_map_dev_addr_inner: dev page pa 0x%llx less than npu paddr 0x%llx\n",
                    pt->pages_info[i].pa, npu->paddr);
            ret = -EINVAL;
            goto free_pages;
        }
        // get pci bar offset and calculate cpu vaddr
        pci_bar_off = pt->pages_info[i].pa - npu->paddr;
        cpu_vaddr = (uint64_t)(npu->pci_mem_va + pci_bar_off);
        for (j = 0; j < mbuffer->subpage_num; j++) {
            mbuffer->ppages[i * mbuffer->subpage_num + j] = virt_to_page(cpu_vaddr + j * PAGE_SIZE);
        }
    }

    total_pages = mbuffer->host_page_num;
    ret = vm_insert_pages(vma, mbuffer->c_vaddr, mbuffer->ppages, &total_pages);
    
    if (ret || total_pages) {
        nds_err("vm_insert_pages failed\n");
        goto free_pages;
    }

    mbuffer->remap = 1;
    return ret;
    
free_pages:
    if (mbuffer->ppages != NULL) {
        kfree(mbuffer->ppages);
        mbuffer->ppages = NULL;
    }
put_pages:
    if (mbuffer->p2p_table != NULL) {
        hal_kernel_p2p_put_pages(mbuffer->p2p_table);
        mbuffer->p2p_table = NULL;
    }
    return ret;
}

int nds_map_dev_addr(u64 devaddr, u64 dev_len, u64 cpuvaddr, u64 length) {
    struct nds_mmap_buffer* mbuffer;

    mbuffer = nds_check_and_bind_mmap_buffer(cpuvaddr, length);
    if (mbuffer == NULL || mbuffer->vma == NULL || devaddr <= length) {
        nds_err("nds_map_dev_addr: invalid mbuffer or devaddr\n");
        return -EINVAL;
    }

    mbuffer->n_vaddr = devaddr;
    mbuffer->dev_len = dev_len;
    nds_debug("nds_map_dev_addr: devaddr is %llx, dev_len is %llx\n", devaddr, dev_len);
    return nds_map_dev_addr_inner(mbuffer, devaddr, dev_len);
}

static void nds_mbuffer_put(struct nds_mmap_buffer *mbuffer);

void nds_map_dev_release(u64 cpuvaddr, u64 length) {
    struct nds_mmap_buffer * mbuffer;
    mbuffer = nds_check_and_bind_mmap_buffer(cpuvaddr, length);
    if (mbuffer == NULL) {
        nds_err("nds_map_dev_release: invalid mbuffer\n");
        return;
    }

    nds_mbuffer_put(mbuffer);
}

static void nds_mbuffer_free(struct nds_mmap_buffer* mbuffer) {
    spin_lock(&lock);
    hash_del_rcu(&mbuffer->hash_link);
    spin_unlock(&lock);
    
    nds_release_locked(mbuffer);
    mbuffer->npu = NULL;
    mbuffer->vma = NULL;
    mbuffer->base_index = 0;
}

void nds_mbuffer_init(void) {
    spin_lock_init(&lock);
    hash_init(nds_io_mbuffer_hash);
}

void nds_mbuffer_get_ref(struct nds_mmap_buffer* mbuffer) {
    atomic_inc(&mbuffer->ref);
}

bool nds_mbuffer_put_ref(struct nds_mmap_buffer* mbuffer) {
    return atomic_dec_and_test(&mbuffer->ref);
}

static void nds_mbuffer_put_internal(struct nds_mmap_buffer* mbuffer) {
    if (mbuffer == NULL) return;
    
    if (nds_mbuffer_put_ref(mbuffer)) {
        nds_mbuffer_free(mbuffer);
        kfree(mbuffer);
    }
}

static void nds_mbuffer_put(struct nds_mmap_buffer* mbuffer) {
    return nds_mbuffer_put_internal(mbuffer);
}

static inline struct nds_mmap_buffer* nds_mbuffer_get_unlocked(unsigned long base_index) {
    struct nds_mmap_buffer* nds_mbuffer;
    hash_for_each_possible_rcu(nds_io_mbuffer_hash, nds_mbuffer, hash_link, base_index) {
        if (nds_mbuffer->base_index == base_index) {
            nds_mbuffer_get_ref(nds_mbuffer);
            return nds_mbuffer;
        }
    }
    return NULL;
}

struct nds_mmap_buffer* nds_mbuffer_get(unsigned long base_index) {
    struct nds_mmap_buffer* nds_mbuffer;
    rcu_read_lock();
    nds_mbuffer = nds_mbuffer_get_unlocked(base_index);
    rcu_read_unlock();
    return nds_mbuffer;
}

int nds_add_phony_buffer(struct file *filp, struct vm_area_struct *vma) {
    struct nds_mmap_buffer *nds_mbuffer, *nds_new_mbuffer;
    struct nds_npu *npu;
    unsigned long base_index;
    u64 buffer_len;
    int tries = 10;

    buffer_len = vma->vm_end - vma->vm_start;
    if (buffer_len == 0) {
        nds_err("nds_add_phony_buffer: vma length is zero\n");
        return -ENOMEM;
    }

    // if the length is smaller than 2M, check for 2M alignment
    if (buffer_len < NPU_PAGE_SIZE && (buffer_len % NPU_PAGE_SIZE)) {
        nds_err("mmap size not a multiple of 2M: 0x%llx for size >2M \n", buffer_len);
        return -EINVAL;
    }

    npu = (struct nds_npu *)filp->private_data;
    if (npu == NULL) {
        nds_err("nds_add_phony_buffer: npu is null\n");
        return -EINVAL;
    }

    nds_new_mbuffer = (struct nds_mmap_buffer *)kzalloc(sizeof(struct nds_mmap_buffer), GFP_KERNEL);
    if (!nds_new_mbuffer) {
        nds_err("nds_add_phony_buffer: kzalloc failed\n");
        return -ENOMEM;
    }
    ka_task_spin_lock_init(&nds_new_mbuffer->lock);

    spin_lock(&lock);
    tries = 10;
    do {
        base_index = NDS_MIN_BASE_INDEX + (unsigned long)prandom_u32();
        nds_mbuffer = nds_mbuffer_get_unlocked(base_index);
        if (unlikely(nds_mbuffer && tries--)) {
            nds_mbuffer_put(nds_mbuffer);
            continue;
        } else {
            nds_new_mbuffer->base_index = base_index;
            atomic_set(&nds_new_mbuffer->ref, 1);
            hash_add_rcu(nds_io_mbuffer_hash, &nds_new_mbuffer->hash_link, base_index);
            nds_mbuffer = nds_new_mbuffer;
            nds_new_mbuffer = NULL;
            break;
        }
    } while (tries);
    spin_unlock(&lock);

    if (nds_new_mbuffer != NULL) {
        kfree(nds_new_mbuffer);
        nds_err("nds_add_phony_buffer: get mbuffer idx failed\n");
        return -ENOMEM;
    }

    if (vma->vm_private_data != NULL) {
        nds_err("nds_add_phony_buffer: vma->vm_private_data!=NULL\n");
        return -EINVAL;
    }
    vma->vm_private_data = (void *)nds_mbuffer;

    nds_mbuffer->vma = vma;
    nds_mbuffer->npu = npu;
    nds_mbuffer->dev_id = npu->idx;
    nds_mbuffer->c_vaddr = vma->vm_start;
    nds_mbuffer->map_len = buffer_len;
    nds_mbuffer->remap = 0;

    return 0;
}

int nds_mmap(struct file *filp, struct vm_area_struct *vma) {
    struct mm_struct *mm = current->mm;
    unsigned long vm_flags;

#if (LINUX_VERSION_CODE > KERNEL_VERSION(6, 2, 0))
    vm_flags = ACCESS_PRIVATE(vma, __vm_flags);
    vm_flags &= ~(VM_PFNMAP | VM_IO);
    vm_flags |= VM_MIXEDMAP | mm->def_flags;    
    vm_flags_set(vma, vm_flags);
#else
    vm_flags = vma->vm_flags;
    vm_flags &= ~(VM_PFNMAP | VM_IO);
    vm_flags |= VM_MIXEDMAP | mm->def_flags; 
    vma->vm_flags |= vm_flags;
#endif
    vma->vm_pgoff = 0;
    vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
    
    return nds_add_phony_buffer(filp, vma);
}