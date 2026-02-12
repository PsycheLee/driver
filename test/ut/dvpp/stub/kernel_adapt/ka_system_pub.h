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

#ifndef KA_SYSTEM_PUB_H
#define KA_SYSTEM_PUB_H

#include <linux/time64.h>
#include <linux/timekeeping.h>

typedef struct timespec64    ka_timespec64_t;
static inline void ka_system_ktime_get_real_ts64(struct timespec64 *ts) {}
void ka_system_usleep_range(unsigned long min, unsigned long max);

#endif
