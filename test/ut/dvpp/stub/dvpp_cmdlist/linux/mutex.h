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
#ifndef __LINUX_MUTEX_H
#define __LINUX_MUTEX_H
#include <linux/spinlock.h>

struct mutex {
        spinlock_t              wait_lock;
        struct list_head        wait_list;
};

static inline void mutex_lock(struct mutex *lock) {}

static inline void mutex_init(struct mutex *lock)
{
	return;
}

static inline void mutex_unlock(struct mutex *lock)
{
	return;
}

#define DEFINE_MUTEX(mutexname)   struct mutex mutexname

#endif /* __LINUX_MUTEX_H */
