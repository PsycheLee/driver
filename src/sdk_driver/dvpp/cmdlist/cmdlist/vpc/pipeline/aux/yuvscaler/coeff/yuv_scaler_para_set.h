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

#ifndef YUV_SCALER_SET_PARA
#define YUV_SCALER_SET_PARA

#include <linux/types.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

typedef struct scaler_range {
    uint32_t start;
    uint32_t end;
} scaler_range;

typedef struct yuv_scaler_array {
    struct scaler_range range;
    int16_t taps4[32];
    int16_t taps6[48];
} yuv_scaler_array;

typedef struct yuv_scaler_para {
    int16_t realcount;
    struct yuv_scaler_array scale[2048];
} yuv_scaler_para;

extern const int16_t COEFF_512NORM_32PHASE_4TAPS_BILINEAR[128];
extern const int16_t COEFF_512NORM_32PHASE_6TAPS_BILINEAR[192];
extern const int16_t COEFF_512NORM_32PHASE_8TAPS_BILINEAR[256];
extern const int16_t COEFF_512NORM_32PHASE_4TAPS[128];
extern const int16_t COEFF_512NORM_32PHASE_6TAPS[192];
extern const int16_t COEFF_512NORM_32PHASE_8TAPS[256];
const struct yuv_scaler_array* get_scaler_para(uint32_t para);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif // #ifndef YUV_SCALER_SET_PARA