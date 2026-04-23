/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#ifndef PROF_SAMPLE_TS_CHANNEL_H
#define PROF_SAMPLE_TS_CHANNEL_H

#include <stdint.h>
#include "ascend_hal_error.h"

/* Channel ID definitions*/
#define STARS_PROFILE_SOC_LOG_CHANNEL (50U) /* SOC log channel*/
#define STARS_ACC_PROFILE_BUFFER_CHANNEL (53U) /* ACC performance profile channel*/

/* Buffer parameters*/
#define PROFILE_LOG_BUFFER_NUM (16U) /* Sub channel number*/
#define STARS_LOG_BUF_UNIT (32U) /* SOC log buffer unit size*/
#define STARS_ACC_PROFILE_BUF_UNIT (128U) /* ACC profile buffer unit size*/
#define HOST_MOVE_PROFILE_CHANNEL_COUNT (2U) /* Total channel count*/
#define SINGLE_PROF_SAMPLE_BUFFER_LIMIT (0x80000U) /* Single prof sample limit: 512KB*/

#define MEM_ALIGN_4K_SIZE (0x1000ULL) /* Mem align 4K*/
#define ALIGN_MASK (~(uint64_t)(MEM_ALIGN_4K_SIZE - 1)) /* Mem align 4K mask: 0xffff ffff ffff f000*/

/* SVM registration entry table*/
#define PROF_SVM_REG_ENTRY_COUNT (3U)

enum prof_svm_reg_type {
    PROF_SVM_REG_WPTR = 0,
    PROF_SVM_REG_RPTR,
    PROF_SVM_REG_BUFFER_BASE
}

struct prof_svm_reg_entry {
    uint64_t user_va; /* 注册时传入的用户态虚拟地址 */
    uint64_t size; /* 注册时传入的内存大小 */
    const char *name; /* 条目名称， 用于日志输出 */
    uint64_t *access_va_ptr; /* 指向 host_info 中对应access_va字段的指针 */
};

/* Channel index enumeration*/
typedef enum {
    STARS_PROFILE_SOC_LOG_CHANNEL_IDX = 0,
    STARS_ACC_PROFILE_BUFFER_CHANNEL_IDX
} host_move_profile_channel;

type struct ts_user_profile_buffer_info_t {
    unsigned int buffer_index; /* Buffer index*/
    unsigned int buffer_size; /* Buffer size*/
    uint64_t buffer_base_user_va; /* Buffer base address (user VA)*/
    uint64_t buffer_read_ptr_user_va; /* Read pointer address (user VA)*/
    uint64_t buffer_write_ptr_user_va; /* Write pointer address (user VA)*/
} ts_user_profile_buffer_info_t;

/**
 * Host side buffer info
 */
typedef struct host_user_profile_buffer_info {
    ts_user_profile_buffer_info_t user_profile_buffer_info;
    uint32_t read_index;
    int host_pid; /* host侧运行的进程id*/
    uint64_t wptr_access_va;
    uint64_t rptr_access_va;
    uint64_t buffer_base_access_va;
} host_user_profile_buffer_info;

/* Register SOC log channel*/
int register_soc_log_channel(void);

/* Register ACC profile channel*/
int register_acc_profile_channel(void);


#endif