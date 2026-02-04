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

#include <linux/init.h>  
#include <linux/module.h>  
#include <linux/kernel.h>  
#include <linux/nvme_ioctl.h>  
#include <linux/fcntl.h>  
#include <linux/fdtable.h>
#include <linux/fs.h>  
#include <linux/pci.h>  
#include <linux/pci_ids.h>  
#include <linux/ioport.h>  
#include <linux/thread_info.h>  
#include <linux/kthread.h>  
#include <linux/sched.h>  
#include <linux/seq_buf.h>  
#include <linux/ctype.h>
#include <linux/uaccess.h>  
#include <linux/cdev.h>  
#include <linux/ioctl.h>  
#include <linux/device.h>  
#include <linux/memory.h>  
#include "linux/printk.h"
#include "linux/types.h" 
#include <linux/xarray.h>  

#include "comm/comm_pcie.h"
#include "pbl/pbl_uda.h"
#include "ka_kernel_def_pub.h"
#include "nds_common.h"
#include "nds_mem.h"
#include "nds_log.h"
#include "nds.h"


#define NDS_MINORS 1 
#define NPU_HBM_PCI_BAR_INDEX 4

static struct class *nds_chr_class; 
static dev_t nds_chr_devt;  
static struct nds_ctrl ctrl;  

static inline int extract_device_id(const char *dev_path) {
    int device_id;
    int ret;
    ret = sscanf(dev_path, NDS_CHAR_DEV_NAME "%d", &device_id);

    if (ret != 1) {
        nds_err("failed to get device id\n");
        return -1;
    }

    return device_id;
}

static int npu_devm_memremap(struct nds_npu *npu) {
    struct dev_pagemap *pgmap;
    
    npu->p2p_pgmap = devm_kzalloc(&npu->dev->dev, sizeof(struct pci_p2pdma_pagemap), GFP_KERNEL);
    if (npu->p2p_pgmap == NULL)
        return -ENOMEM;
    
    pgmap = &npu->p2p_pgmap->pgmap;

    pgmap->range.start = npu->paddr;
    pgmap->range.end = npu->paddr + npu->size - 1;
    pgmap->nr_range = 1;
    pgmap->type = MEMORY_DEVICE_PCI_P2PDMA;

    nds_info("npu_devm_memremap: pgmap->res.start is %llx, end is %llx\n", pgmap->range.start, pgmap->range.end);
    npu->pci_mem_va = devm_memremap_pages(&npu->dev->dev, pgmap);
    
    if (IS_ERR_OR_NULL(npu->pci_mem_va)) {
        nds_err("pci_alloc_p2pmem fail! \n");
        devm_kfree(&npu->dev->dev, npu->p2p_pgmap);
        return -ENOMEM;
    }

    nds_info("npu_devm_memremap: npu devm_memremap_pages success, addr is %lx\n", (uintptr_t)npu->pci_mem_va);
    npu->remap = 1;
    return 0;
}

static int npu_ctrl_init(struct nds_ctrl *npu_ctrl) {
    int ret, i;

    for (i = 0; i < npu_ctrl->npu_num; i++) {
        npu_ctrl->npu[i].dev = hal_kernel_devdrv_get_pci_pdev_by_devid(i);
        if (npu_ctrl->npu[i].dev == NULL){
            nds_err("npu_ctrl_init: get pdev failed. devid=%u\n", i);
            return -EINVAL;
        }
        npu_ctrl->npu[i].paddr = pci_resource_start(npu_ctrl->npu[i].dev, NPU_HBM_PCI_BAR_INDEX);
        npu_ctrl->npu[i].size = pci_resource_len(npu_ctrl->npu[i].dev, NPU_HBM_PCI_BAR_INDEX);
        npu_ctrl->npu[i].idx = i;
        npu_ctrl->npu[i].remap = 0;
        nds_info("npu_ctrl_init: npu%u: bus is %x, size is %llu, paddr is %llx\n", i, 
                    npu_ctrl->npu[i].dev->bus->number, 
                    npu_ctrl->npu[i].size,
                    npu_ctrl->npu[i].paddr);
        ret = npu_devm_memremap(&npu_ctrl->npu[i]);
        if (ret) return ret;
    }
    return 0;
}

static int nds_open(struct inode *inode, struct file *filp) {
    char *file_name;
    int npu_idx;

    (void)inode;

    file_name = (char *)filp->f_path.dentry->d_iname;
    if (file_name!= NULL) {
        npu_idx = extract_device_id(file_name);
        nds_debug("nds_open %s, npu_idx is %d\n", file_name, npu_idx);
        if (npu_idx < 0 || npu_idx >= ctrl.npu_num) {
            return -ENODEV;
        }
        filp->private_data = &ctrl.npu[npu_idx];
    }
    return 0;
}

static int nds_release(struct inode *inode, struct file *filp) {
    (void)inode;
    (void)filp;
    nds_debug("nds_release called\n");
    return 0;
}

static long nds_ioctl(struct file *filp, unsigned int cmd, unsigned long arg) {
    struct nds_ioctl_map map_param;
    void __user *argp = (void *)arg;
    (void)filp;

    switch (cmd) {
        case NDS_IOCTL_MAP:
            if (copy_from_user(&map_param, argp, sizeof(struct nds_ioctl_map)))
                return -EFAULT;
            return nds_map_dev_addr(map_param.n_vaddr, map_param.n_size, map_param.c_vaddr, map_param.c_size);
        case NDS_IOCTL_UNMAP:
            if (copy_from_user(&map_param, argp, sizeof(struct nds_ioctl_map)))
                return -EFAULT;
            nds_map_dev_release(map_param.c_vaddr, map_param.c_size);
            return 0;
        default:
            return -ENOTTY;
    }
}

static const struct file_operations nds_chr_fops = {
    .owner = THIS_MODULE,
    .open = nds_open,
    .release = nds_release,
    .unlocked_ioctl = nds_ioctl,
    .mmap = nds_mmap,
};

void nds_cdev_del(struct cdev *cdev, struct device *cdev_device, struct nds_npu *npu) {
    cdev_device_del(cdev, cdev_device); 
    if (npu->remap) { 
        devm_memunmap_pages(&npu->dev->dev, &npu->p2p_pgmap->pgmap); 
        npu->pci_mem_va = NULL; 
    }
    if (npu->p2p_pgmap != NULL) {
        devm_kfree(&npu->dev->dev, npu->p2p_pgmap); 
    }
    npu->dev = NULL; 
}

int nds_cdev_add(struct cdev *cdev, struct device *cdev_device, const struct file_operations *fops, struct module *owner, struct nds_npu *npu) {
    int ret; 
    
    ret = dev_set_name(cdev_device, NDS_CHAR_DEV_NAME "%d", npu->idx); 
    if (ret) { 
        return ret; 
    }

    cdev_device->devt = MKDEV(MAJOR(nds_chr_devt), npu->idx); 
    cdev_device->class = nds_chr_class; 
    device_initialize(cdev_device); 
    cdev_init(cdev, fops); 
    cdev->owner = owner; 
    ret = cdev_device_add(cdev, cdev_device); 

    return ret; 
}

int nds_cdev_init(struct nds_ctrl *npu_ctrl) {
    int ret, i;
    
    ret = alloc_chrdev_region(&nds_chr_devt, 0, npu_ctrl->npu_num, "nds-generic"); 
    if (ret < 0) 
        goto destroy_subsys_class; 

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
    nds_chr_class = class_create("nds-generic");
#else
    nds_chr_class = class_create(THIS_MODULE, "nds-generic"); 
#endif

    if (IS_ERR(nds_chr_class)) { 
        ret = PTR_ERR(nds_chr_class); 
        goto unregister_generic_nds; 
    } 

    for (i = 0; i < npu_ctrl->npu_num; i++) { 
        ret = nds_cdev_add(&npu_ctrl->npu[i].cdev, &npu_ctrl->npu[i].device, &nds_chr_fops, THIS_MODULE, &npu_ctrl->npu[i]); 
        if (ret) { 
            kfree_const(npu_ctrl->npu[i].device.kobj.name); 
            goto unregister_generic_nds; 
        } 
    }
    nds_info("nds_cdev_init: nds_cdev_init success!\n"); 
    return 0;

unregister_generic_nds:
    unregister_chrdev_region(nds_chr_devt, npu_ctrl->npu_num);

destroy_subsys_class:
    class_destroy(nds_chr_class);
    return ret;
}

static int __init nds_init(void) {
    u32 npu_dev_num = 0;
    int ret;

    npu_dev_num = uda_get_detected_phy_dev_num();
    if (npu_dev_num == 0) {
        nds_err("nds_init: dev num is zero\n");
        return -ENODEV;
    }

    nds_info("nds_init: start to init %d npus\n", npu_dev_num); 
    ctrl.npu_num = npu_dev_num;
    ctrl.npu = (struct nds_npu *)kzalloc(npu_dev_num * sizeof(struct nds_npu), GFP_KERNEL);
    if (ctrl.npu == NULL) {
        nds_err("nds_init: fail to kzalloc npu array\n");
        return -ENOMEM;
    }
    
    ret = npu_ctrl_init(&ctrl); 
    if (ret != 0){ 
        nds_err("nds_init: npu_ctrl_init error %d\n", ret); 
        return ret; 
    }

    ret = nds_cdev_init(&ctrl); 
    if (ret != 0) { 
        nds_err("nds_init: nds_cdev_init error %d\n", ret); 
        return ret; 
    }
    nds_mbuffer_init(); 
    return 0;
}

static void __exit nds_exit(void) {
    int i;
    for (i = 0; i < ctrl.npu_num; i++) {
        nds_cdev_del(&ctrl.npu[i].cdev,&ctrl.npu[i].device,&ctrl.npu[i]);
    }
    
    class_destroy(nds_chr_class);
    unregister_chrdev_region(nds_chr_devt, NDS_MINORS);

    if (ctrl.npu != NULL)
        kfree(ctrl.npu);
    nds_info("ndsfs exit. Good bye!");
}

ka_module_init(nds_init);
ka_module_exit(nds_exit);

KA_MODULE_LICENSE("GPL");
KA_MODULE_AUTHOR("qiushi <qiushijsxs@outlook.com>");
KA_MODULE_AUTHOR("Jiang <sjiang1025@163.com>");
KA_MODULE_DESCRIPTION("NPU direct storgae");
KA_MODULE_SOFTDEP("pre: devdrv_device_driver");