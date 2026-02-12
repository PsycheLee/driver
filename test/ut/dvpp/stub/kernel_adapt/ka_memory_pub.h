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

#ifndef KA_MEMORY_PUB_H
#define KA_MEMORY_PUB_H

#include <linux/types.h>
#include <linux/printk.h>
#include <linux/vmalloc.h>
#include <linux/version.h>
#include <linux/gfp.h>
#include <linux/string.h>
#include <asm/io.h>

#include "ka_common_pub.h"

/* Useful GFP flag combinations */
#define KA_GFP_ATOMIC                  GFP_ATOMIC
#define KA_GFP_KERNEL                  GFP_KERNEL
#define KA_GFP_NOWAIT                  GFP_NOWAIT
#define KA_GFP_NOIO                    GFP_NOIO
#define KA_GFP_NOFS                    GFP_NOFS
#define KA_GFP_USER                    GFP_USER
#define KA_GFP_DMA                     GFP_DMA
#define KA_GFP_DMA32                   GFP_DMA32
#define KA_GFP_HIGHUSER                GFP_HIGHUSER
#define KA_GFP_HIGHUSER_MOVABLE        GFP_HIGHUSER_MOVABLE
#define KA_GFP_TRANSHUGE_LIGHT         GFP_TRANSHUGE_LIGHT
#define KA_GFP_TRANSHUGE               GFP_TRANSHUGE

#define ka_mm_kmalloc(size, flags) kmalloc(size, flags)
#define ka_mm_kzalloc(size, flags) kzalloc(size, flags)
#define ka_mm_kcalloc(n, size, flags) kcalloc(n, size, flags)
#define ka_mm_kzalloc_node(size, flags, node) kzalloc_node(size, flags, node)
#define ka_mm_kfree(addr) kfree(addr)

#define ka_mm_vzalloc(size)   vzalloc(size)

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 8, 0)
#define __ka_mm_vmalloc(size, gfp_mask, prot) __vmalloc(size, gfp_mask)
#else
#define __ka_mm_vmalloc(size, gfp_mask, prot) __vmalloc(size, gfp_mask, prot)
#endif

#ifdef __cplusplus
extern "C" {
#endif
void *ka_mm_vmalloc(size_t size);
void ka_mm_vfree(void *addr);
#ifdef __cplusplus
}
#endif
#define ka_mm_kvmalloc_node(size, gfp_flags, node) kvmalloc_node(size, gfp_flags, node)
#define ka_mm_kvzalloc(size, gfp_flags) kvzalloc(size, gfp_flags)
#define ka_mm_kvmalloc(size, gfp_flags) kvmalloc(size, gfp_flags)
#define ka_mm_kvfree(addr) kvfree(addr)

#define ka_mm_ioremap(addr, size)    ioremap(addr, size)
#define ka_mm_ioremap_nocache(addr, size)    ioremap_nocache(addr, size)
#define ka_mm_ioremap_wc(addr, size)    ioremap_wc(addr, size)

#define ka_mm_ioremap_cache(phys_addr, size)    ioremap_cache(phys_addr, size)
#define ka_mm_iounmap(va)    iounmap(va)
#endif
