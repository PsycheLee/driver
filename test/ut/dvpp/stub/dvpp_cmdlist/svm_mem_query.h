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
#ifndef __SVM_MEM_QUERY_H__
#define __SVM_MEM_QUERY_H__

#define DEVMM_SVM_ADDR 0
#define DEVMM_SHM_ADDR 1

struct devmm_svm_process_id {
    int32_t hostpid;
    union {
        uint16_t devid;
        uint16_t vm_id;
    };
    uint16_t vfid;
};

static inline int devmm_get_mem_pa_list(struct devmm_svm_process_id *process_id, u64 addr, u64 size,
    u64 *pa_list, u32 pa_num) {return 0;};
static inline u32 devmm_get_mem_page_size(struct devmm_svm_process_id *process_id, u64 addr, u64 size) {return 0;};
static inline void devmm_put_mem_pa_list(struct devmm_svm_process_id *process_id, u64 addr, u64 size, u64 *pa_list, u32 pa_num) {};
#endif /* __SVM_MEM_QUERY_H__ */

