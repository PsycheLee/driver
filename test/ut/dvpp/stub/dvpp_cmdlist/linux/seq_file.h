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
#ifndef _LINUX_SEQ_FILE_H
#define _LINUX_SEQ_FILE_H

#include "types.h"
#include "fs.h"
static inline ssize_t seq_read(struct file *file, char __user *buf, size_t size, loff_t *ppos)
{
return 0;
}

static inline loff_t seq_lseek(struct file *file, loff_t offset, int whence)
{
return 0;
}

static inline int single_release(struct inode *inode, struct file *file)
{
return 0;
}
static inline void seq_printf(struct seq_file *m, const char *f, ...)
{
}

static inline unsigned long long simple_strtoull(const char *cp, char **endp, unsigned int base)
{
return 0;
}

static inline unsigned long simple_strtoul(const char *cp, char **endp, unsigned int base)
{
return 0;
}
static inline int single_open(struct file *file, int (*show)(struct seq_file *, void *), void *data)
{
return 0;
}
#endif
