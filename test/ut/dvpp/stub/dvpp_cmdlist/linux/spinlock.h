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
#ifndef __LINUX_SPINLOCK_H
#define __LINUX_SPINLOCK_H

#include "list.h"

typedef struct raw_spinlock {

} raw_spinlock_t;

typedef struct spinlock {
        union {
                struct raw_spinlock rlock;

        };
} spinlock_t;


static inline void spin_lock(spinlock_t *lock)
{
}

static inline void spin_unlock(spinlock_t *lock)
{
}


static inline raw_spinlock_t * spinlock_check(spinlock_t *lock)
{
        return NULL;
}



#define spin_lock_init(_lock)                           \
do {                                                    \
        spinlock_check(_lock);                          \
} while (0)


#endif /* __LINUX_SPINLOCK_H */
