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
#ifndef _LINUX_SEMAPHORE_H
#define _LINUX_SEMAPHORE_H
struct semaphore {
	// raw_spinlock_t		lock;
	// unsigned int		count;
	// struct list_head	wait_list;
};

static inline void sema_init(struct semaphore *sem, int val)
{
	return;
}

static inline int down_interruptible(struct semaphore *sem)
{
	return 0;
}

static inline void up(struct semaphore *sem)
{
	return;
}
#endif