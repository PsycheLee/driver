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

#ifndef KA_TYPE_H
#define KA_TYPE_H

#include <stdbool.h>
#include <stdarg.h>

typedef unsigned long size_t;
typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef u64 phys_addr_t;

typedef unsigned short umode_t;

typedef u32 __wsum;
typedef u32 __be32;
typedef long clock_t;
typedef long long time64_t;
typedef phys_addr_t resource_size_t;

#ifndef loff_t
typedef long loff_t;
#endif

#endif