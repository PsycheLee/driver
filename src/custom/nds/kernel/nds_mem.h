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

#ifndef __NDS_MEM_H__
#define __NDS_MEM_H__

#include <linux/types.h>
#include <linux/mm.h>
#include <linux/file.h>
#include "ascend_kernel_hal.h"
#include "nds.h"

#define NPU_PAGE_SHIFT 21
#define NPU_PAGE_SIZE ((unsigned long)1L << NPU_PAGE_SHIFT)
#define NPU_PAGE_MASK (~0x1FFFFFU)

#define NDS_MIN_BASE_INDEX ((unsigned long)1L<<32)
#define NDS_MAX_SHADOW_ALLOCS_ORDER 12

#ifndef PAGE_SHIFT
#define PAGE_SHIFT 12
#endif

// nds mmap buffer for npu direct storage access
struct nds_mmap_buffer {
    atomic_t ref;
    struct hlist_node hash_link;
    u64 c_vaddr; // mmap cpu vaddr
    u64 map_len; // mmap len
    u64 n_vaddr; // allocated by cann api
    u64 dev_len; // reg dev len
    unsigned long base_index;
    unsigned long dev_id; // npu id
    unsigned long dev_page_num; // indicate num of dev_page_addrs
    unsigned long subpage_num; // (dev_page_size / PAGE_SIZE)
    struct task_struct *callbask_task;
    struct page **ppages; // host page which are mapped to dev page
    unsigned long host_page_num; // the corresponding host page num to dev page num, equal to dev_page_num
    struct vm_area_struct *vma;
    struct nds_npu *npu;
    bool remap; // if vma remap_pfn_range set true, otherwise false
    spinlock_t lock; // for page table
    struct p2p_page_table *p2p_table;
};

int nds_map_dev_addr(u64 devaddr, u64 dev_len, u64 cpuvaddr, u64 length);
void nds_map_dev_release(u64 cpuvaddr, u64 length);
int nds_mmap(struct file *filp, struct vm_area_struct *vma);
void nds_mbuffer_init(void);

#endif