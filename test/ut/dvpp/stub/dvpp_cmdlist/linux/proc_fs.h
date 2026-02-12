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
#ifndef _LINUX_PROC_FS_H
#define _LINUX_PROC_FS_H

#include "fs.h"

#define proc_create(name, mode, parent, proc_fops) ({NULL;})
#define remove_proc_entry(name, parent) do {} while (0)
#endif /* _LINUX_PROC_FS_H */
