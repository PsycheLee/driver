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
#ifndef LINUX_SHARE_POOL_H
#define LINUX_SHARE_POOL_H


#define MMAP_SHARE_POOL_RO_END          (0x600000000UL)
#define MMAP_SHARE_POOL_RO_START        (0x400000000UL)

#ifndef NULL
#define NULL ((void*)0)
#endif

void *mg_sp_make_share_u2k(unsigned long uva, unsigned long size, int pid)
{
return NULL;
}


static inline int mg_sp_id_of_current(void)
{
        return 0;
}

static inline int mg_sp_unshare(unsigned long va, unsigned long size, int id)
{
        return 0;
}



#endif /* LINUX_SHARE_POOL_H */
