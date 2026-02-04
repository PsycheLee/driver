/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026-2026. All rights reserved.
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

#ifndef __NDS_IOCTL_H__
#define __NDS_IOCTL_H__

#include <linux/types.h>
#include <asm/ioctl.h>

struct nds_ioctl_map {
    uint64_t dev_id;
    uint64_t c_vaddr;
    uint64_t c_size;
    uint64_t n_vaddr;
    uint64_t n_size;
};

#define NDS_CHAR_DEV_NAME "ascend_ndsfs"
#define NDS_IOCTL       0x88 /* 0x4c */
#define NDS_IOCTL_MAP   _IOW(NDS_IOCTL, 0x1, struct nds_ioctl_map)
#define NDS_IOCTL_UNMAP _IOW(NDS_IOCTL, 0x2, struct nds_ioctl_map)


#endif