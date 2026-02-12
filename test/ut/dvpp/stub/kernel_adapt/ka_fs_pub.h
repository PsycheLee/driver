/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026. All rights reserved.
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

#ifndef KA_FS_PUB_H
#define KA_FS_PUB_H

#include "ka_common_pub.h"
#include "ka_base_pub.h"
#include <linux/seq_file.h>
#include <linux/cdev.h>
#include <linux/proc_fs.h>

typedef struct device ka_device_t;
typedef struct module ka_module_t;
typedef struct proc_dir_entry ka_proc_dir_entry_t;

#define ka_fs_seq_read seq_read
#define ka_fs_seq_lseek seq_lseek
#define ka_fs_seq_printf seq_printf
#define ka_fs_single_release single_release

#define ka_fs_single_open(file, show, data) single_open(file, show, data)
#define ka_fs_proc_create(name, mode, parent, fops) proc_create(name, mode, parent, fops)

#define ka_fs_remove_proc_entry(name, parent) remove_proc_entry(name, parent)
#define ka_fs_unregister_chrdev_region(from, count) unregister_chrdev_region(from, count)
#define ka_fs_alloc_chrdev_region(dev, baseminor, count, name) alloc_chrdev_region(dev, baseminor, count, name)
#define ka_fs_cdev_init(cdev, fops) cdev_init(cdev, fops)
#define ka_fs_cdev_alloc() cdev_alloc()
#define ka_fs_cdev_del(p) cdev_del(p)
#define ka_fs_cdev_add(p, dev, count) cdev_add(p, dev, count)

typedef struct file_operations ka_file_operations_t;

#endif