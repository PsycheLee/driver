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

#ifndef __ASCEND_NDS_LOG_H__
#define __ASCEND_NDS_LOG_H__

#include <stdio.h>

#ifndef NDS_LOG_STREAM
#define NDS_LOG_STREAM stderr
#endif

#define __NDS_LOG(level, fmt, ...)                                 \
    fprintf(NDS_LOG_STREAM,                                       \
            "[NDS][%s] %s:%d (%s): " fmt "\n",                    \
            level, __FILE__, __LINE__, __func__,                  \
            ##__VA_ARGS__)

#define nds_info(fmt, ...)   __NDS_LOG("INFO",  fmt, ##__VA_ARGS__)
#define nds_warn(fmt, ...)   __NDS_LOG("WARN",  fmt, ##__VA_ARGS__)
#define nds_err(fmt, ...)    __NDS_LOG("ERROR", fmt, ##__VA_ARGS__)
#define nds_debug(fmt, ...)  __NDS_LOG("DEBUG", fmt, ##__VA_ARGS__)

#endif