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

#ifndef KA_COMMON_PUB_H
#define KA_COMMON_PUB_H

#include <linux/rwsem.h>
#include <linux/fs.h>

typedef struct ka_class_struct  ka_class_t;
typedef struct inode ka_inode_t;
typedef struct rw_semaphore ka_rw_semaphore_t;
typedef struct file ka_file_t;
typedef struct cdev ka_cdev_t;
typedef struct seq_file ka_seq_file_t;

#endif
