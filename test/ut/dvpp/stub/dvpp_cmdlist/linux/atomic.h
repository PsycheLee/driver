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
#ifndef _LINUX_ATOMIC_H_
#define _LINUX_ATOMIC_H_

#include "linux/types.h"
//typedef struct {
//    int counter;
//} atomic_t;
typedef struct {
    long long counter;
} atomic64_t;

typedef atomic64_t atomic_long_t;

static inline void atomic_set(atomic_t *v, int value)
{
    v->counter = value;
}

static inline void atomic_inc(atomic_t *v)
{
    v->counter++;
}

static inline int atomic_read(atomic_t *v)
{
    return v->counter;
}

static inline void atomic_dec(atomic_t *v)
{
    v->counter--;
}

static inline void atomic64_inc(atomic64_t *v)
{
    v->counter++;
}

#endif
