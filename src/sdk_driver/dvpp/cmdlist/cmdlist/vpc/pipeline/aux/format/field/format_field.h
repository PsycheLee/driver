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
#ifndef VPC_FORMAT_FIELD_H
#define VPC_FORMAT_FIELD_H

#include "dvpp_cmdlist_num_define.h"
#include "vpc_pipe_format.h"
int32_t vpc_pipe_init_gray_field_format_info(vpc_fmt_info_t *fmt_info, vpc_pipe_pic_fmt_t fmt);
int32_t vpc_pipe_init_rgb_field_format_info(vpc_fmt_info_t *fmt_info, vpc_pipe_pic_fmt_t fmt);
int32_t vpc_pipe_init_yuv_field_format_info(vpc_fmt_info_t *fmt_info, vpc_pipe_pic_fmt_t fmt);
int32_t vpc_pipe_init_raw_field_format_info(vpc_fmt_info_t *fmt_info, vpc_pipe_pic_fmt_t fmt);

#endif // #ifndef VPC_FORMAT_FIELD_H