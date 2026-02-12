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

#ifndef __CDEV_H__
#define __CDEV_H__
//#include "linux/fs.h"
#include <linux/atomic.h>
#include <linux/ioctl.h>
#include <linux/fs.h>
#include <sys/types.h>
#include <wchar.h>

#define __user

#define __exit

#define __init

#define THIS_MODULE 1

#define MINORBITS 20
#define MINORMASK ((1U << MINORBITS) - 1)

#define MAJOR(dev) ((size_t)((dev) >> MINORBITS))
#define MINOR(dev) ((unsigned int)((dev)&MINORMASK))
#define MKDEV(ma, mi) (((ma) << MINORBITS) | (mi))
struct module {
    int cb;
    atomic_t refcnt;
};

struct cdev {
    struct module *owner;
    void *ops;
};

struct device {
    void *platform_data;
    struct device_node *of_node; /* associated device tree node */
    void *msi_list;
};

typedef unsigned short umode_t;

struct __class {
    char *(*devnode)(struct device *dev, umode_t *mode);
};

static inline void cdev_init(struct cdev * cdev, const struct file_operations *fops) {};

static inline void cdev_del(struct cdev *p) {};

static inline int cdev_add(struct cdev *p, dev_t dev, unsigned count) {return 0;};

static inline struct __class *class_create(int i, char *s) {};

static inline struct device *device_create(struct __class *_class, struct device *parent,dev_t devt, void *drvdata, const char *fmt, ...) {};

static inline void device_destroy(struct __class *_class, dev_t devt) {};

static inline void class_destroy(struct __class *cls) {};


static inline int alloc_chrdev_region(dev_t *dev, unsigned baseminor, unsigned count,
                        const char *name) {return 0;};

static inline void unregister_chrdev_region(dev_t from, unsigned count) {};


static inline struct cdev *cdev_alloc(void) {};


static inline long IS_ERR(const void *ptr) {return 0;};





#endif
