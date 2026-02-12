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

#include "comm_kernel_interface.h"
#include "ka_memory_pub.h"

struct device *hal_kernel_devdrv_get_pci_dev_by_devid(u32 dev_id)
{
}

void *hal_kernel_devdrv_dma_zalloc_coherent(struct device * dev, size_t size, dma_addr_t * dma_addr, gfp_t gfp)
{
}

int hal_kernel_devdrv_dma_sync_link_copy_extend(u32 dev_id, enum devdrv_dma_data_type type, int wait_type,
    struct devdrv_dma_node * dma_node, u32 node_cnt)
{
}

void *ka_mm_vmalloc(size_t size)
{
}

void ka_mm_vfree(void *addr)
{
}