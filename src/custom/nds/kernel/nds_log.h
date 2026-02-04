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
 
#ifndef __NDS_LOG_H__
#define __NDS_LOG_H__
 
 
#include "dmc/dmc_log.h"
 
#define MODULE_NDS "ascend_ndsfs"
 
#define nds_err(fmt, ...) drv_err(MODULE_NDS, fmt, ##__VA_ARGS__)
#define nds_warn(fmt, ...) drv_warn(MODULE_NDS, fmt, ##__VA_ARGS__)
#define nds_info(fmt, ...) drv_info(MODULE_NDS, fmt, ##__VA_ARGS__)
#define nds_event(fmt, ...) drv_event(MODULE_NDS, fmt, ##__VA_ARGS__)
#define nds_debug(fmt, ...) drv_pr_debug(MODULE_NDS, fmt, ##__VA_ARGS__)
 
 
#endif