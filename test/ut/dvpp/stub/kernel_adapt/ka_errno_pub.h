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

#ifndef _KA_PUB_ERR_H
#define _KA_PUB_ERR_H

#include "ka_define.h"

#define    ERANGE        34    /* Math result not representable */

#define MAX_ERRNO 4095
#define KA_IS_ERR_VALUE(x) unlikely((unsigned long)(void *)(x) >= (unsigned long)-MAX_ERRNO)

static inline void * __must_check KA_ERR_PTR(long error)
{
    return (void *) error;
}

static inline long __must_check KA_PTR_ERR(const void *ptr)
{
    return (long) ptr;
}

static inline bool __must_check KA_IS_ERR(const void *ptr)
{
    return KA_IS_ERR_VALUE((unsigned long)ptr);
}

static inline bool __must_check KA_IS_ERR_OR_NULL(const void *ptr)
{
    return unlikely(!ptr) || KA_IS_ERR_VALUE((unsigned long)ptr);
}

static inline int __must_check KA_PTR_ERR_OR_ZERO(const void *ptr)
{
    if (KA_IS_ERR(ptr))
        return KA_PTR_ERR(ptr);
    else
        return 0;
}

#endif