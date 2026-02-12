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
#ifndef _LINUX_VMALLOC_H
#define _LINUX_VMALLOC_H
#include "types.h"

static inline void *vmalloc(unsigned long size)
{
return NULL;
}

static inline void vfree(const void *addr)
{
return;
}

static inline void barrier(void) {}
static inline void mb(void) {}

#endif
