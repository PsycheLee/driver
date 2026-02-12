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

#ifndef KA_TASK_PUB_H
#define KA_TASK_PUB_H

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/spinlock.h>
#include <linux/semaphore.h>
#include <linux/mutex.h>
#include <linux/list.h>

#include "ka_common_pub.h"

#define ka_pid_t pid_t
typedef struct mutex ka_mutex_t;
typedef struct spinlock ka_spinlock_t;
typedef struct semaphore ka_semaphore_t;
typedef struct hlist_head  ka_hlist_head_t;

#define KA_TASK_DEFINE_MUTEX(mutexname) DEFINE_MUTEX(mutexname)
#define ka_task_mutex_init(mutex)    mutex_init(mutex)
#define ka_task_mutex_destroy(mutex)    mutex_destroy(mutex)
#define ka_task_mutex_lock(mutex)    mutex_lock(mutex)
#define ka_task_mutex_unlock(mutex)    mutex_unlock(mutex)
#define ka_task_mutex_lock_interruptible(mutex)    mutex_lock_interruptible(mutex)
#define ka_task_mutex_trylock(mutex)    mutex_trylock(mutex)
#define ka_task_mutex_lock_killable(mutex)    mutex_lock_killable(mutex)
#define KA_TASK_DEFINE_SPINLOCK(x) DEFINE_SPINLOCK(x)
#define ka_task_spin_lock(lock)    spin_lock(lock)
#define ka_task_spin_lock_bh(lock)    spin_lock_bh(lock)
#define ka_task_spin_lock_nested(lock, subclass)     spin_lock_nested(lock, subclass)
#define ka_task_spin_lock_nest_lock(lock, subclass)    spin_lock_nest_lock(lock, subclass)
#define ka_task_spin_lock_irq(lock)    spin_lock_irq(lock)
#define ka_task_spin_lock_irqsave(lock, flags)    spin_lock_irqsave(lock, flags)
#define ka_task_spin_lock_irqsave_nested(lock, flags, subclass)    spin_lock_irqsave_nested(lock, flags, subclass)
#define ka_task_spin_unlock(lock)    spin_unlock(lock)
#define ka_task_spin_unlock_bh(lock)    spin_unlock_bh(lock)
#define ka_task_spin_unlock_irq(lock)    spin_unlock_irq(lock)
#define ka_task_spin_unlock_irqrestore(lock, flags)    spin_unlock_irqrestore(lock, flags)
#define ka_task_spin_trylock(lock)         spin_trylock(lock)
#define ka_task_spin_trylock_bh(lock)      spin_trylock_bh(lock)
#define ka_task_spin_trylock_irq(lock)     spin_trylock_irq(lock)
#define ka_task_spin_trylock_irqsave(lock, flags)    spin_trylock_irqsave(lock, flags)
#define ka_task_sema_init(sem, val)    sema_init(sem, val)
#define ka_task_down(sem)    down(sem)
#define ka_task_down_interruptible(sem)    down_interruptible(sem)
#define ka_task_down_killable(sem)    down_killable(sem)
#define ka_task_down_trylock(sem)    down_trylock(sem)
#define ka_task_down_timeout(sem, jiffies)    down_timeout(sem, jiffies)
#define ka_task_up(sem)    up(sem)

#define ka_task_init_completion(x)                init_completion(x)
#define ka_task_init_rwsem(sem)                   init_rwsem(sem)
#define ka_task_spin_lock_init(lock) spin_lock_init(lock)
static inline int ka_task_get_current_tgid(void) {return 0;};
#endif
