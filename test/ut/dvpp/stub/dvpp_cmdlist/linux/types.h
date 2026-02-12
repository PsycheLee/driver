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
#ifndef _LINUX_TYPES_H
#define _LINUX_TYPES_H

#include <stdint.h>
#include <stddef.h>

#define __user
#define rmb()

#define false 0
#define true 1 

typedef unsigned long long dma_addr_t;
typedef long  loff_t;
typedef unsigned long  uintptr_t;
typedef enum {
	GFP_KERNEL,
	GFP_ATOMIC,
	__GFP_HIGHMEM,
	__GFP_HIGH
} gfp_t;
typedef int pid_t;

typedef __signed__ char __s8;
typedef unsigned char __u8;

typedef __signed__ short __s16;
typedef unsigned short __u16;
typedef unsigned short u16;

typedef __signed__ int __s32;
typedef unsigned int __u32;

typedef __signed__ long long __s64;
typedef unsigned long long __u64;

typedef signed int     s32;
typedef unsigned int   u32;
typedef unsigned char  u8;

typedef signed char    s8;
typedef signed short   s16;
typedef unsigned short u16;
typedef unsigned long long int u64;

typedef int64_t __kernel_long_t;
typedef uint64_t __kernel_ulong_t;

//#define bool uint8_t

#define pgoff_t unsigned long

typedef long unsigned size_t;

#ifndef __ssize_t_defined
typedef __ssize_t ssize_t;
# define __ssize_t_defined
#endif

typedef struct {
	int counter;
} atomic_t;

struct hlist_node {
	struct hlist_node *next, **pprev;
};

struct hlist_head {
	struct hlist_node *first;
};

struct list_head {
	struct list_head *next, *prev;
};

#endif /* _LINUX_TYPES_H */
