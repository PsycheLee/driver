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
#ifndef _LINUX_FS_H
#define _LINUX_FS_H
#include "types.h"

struct file {

};

struct inode {

};

struct seq_file {

};

struct vm_area_struct {

};

struct poll_table_struct {

};

struct file_operations {
        struct module *owner;
        loff_t (*llseek) (struct file *, loff_t, int);
        ssize_t (*read) (struct file *, char *, size_t, loff_t *);
        ssize_t (*write) (struct file *, const char *, size_t, loff_t *);
        int (*release) (struct inode *, struct file *);
        unsigned int (*poll) (struct file *, struct poll_table_struct *);
        long (*unlocked_ioctl) (struct file *, unsigned int, unsigned long);
        int (*mmap) (struct file *, struct vm_area_struct *);
        int (*open) (struct inode *, struct file *);
};

struct proc_ops {
        unsigned int proc_flags;
        int     (*proc_open)(struct inode *nd, struct file *f);
        ssize_t (*proc_read)(struct file *nd, char *us, size_t s, loff_t *o);
        ssize_t (*proc_write)(struct file *f, const char *u, size_t size, loff_t *off);
        loff_t  (*proc_lseek)(struct file *f, loff_t off, int size);
        int     (*proc_release)(struct inode *nd, struct file *f);
};

typedef struct proc_ops ka_procfs_ops_t;

#define ka_fs_init_pf_owner(pf_owner)
#define ka_fs_init_pf_open(pf_open) \
    .proc_open = pf_open,
#define ka_fs_init_pf_read(pf_read) \
    .proc_read = pf_read,
#define ka_fs_init_pf_write(pf_write) \
    .proc_write = pf_write,
#define ka_fs_init_pf_lseek(pf_lseek) \
    .proc_lseek = pf_lseek,
#define ka_fs_init_pf_release(pf_release) \
    .proc_release = pf_release,

#endif
