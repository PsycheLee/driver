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

#ifndef VPC_PIPE_RESIZE_H
#define VPC_PIPE_RESIZE_H

#include "vpc_pipe_types.h"

typedef struct {
    uint32_t func_type;
    uint32_t align_mode;
    uint32_t rnd_ctrl;
} resize_method_cfg_t;

uint32_t get_func_type(vpc_pipe_resize_mode_e mode);
uint32_t get_align_mode(vpc_pipe_resize_mode_e mode);
uint32_t get_rnd_ctrl(vpc_pipe_resize_mode_e mode);

#endif // #ifndef VPC_PIPE_RESIZE_H