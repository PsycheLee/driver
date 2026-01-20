/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Description:
 * Author: huawei
 * Create: 2019-10-15
 */

#include "ascend_hal.h"
#include "devmm_virt_com_heap.h"
#include "devmm_virt_comm.h"
#include "devmm_virt_interface.h"
#include "devmm_svm_init.h"
#include "devmm_virt_host_pin_heap.h"

static void devmm_fill_host_pin_heap_info(struct devmm_virt_heap_mgmt *mgmt,
    struct devmm_virt_heap_type *heap_type, uint32_t device, struct devmm_virt_heap_para *heap_info)
{
    (void)mgmt;
    (void)heap_type;
    (void)device;
    heap_info->start = DEVMM_HOST_PIN_START;
    heap_info->heap_size = DEVMM_HOST_PIN_SIZE;
    heap_info->kernel_page_size = DEVMM_2M_PAGE_SIZE;
    heap_info->map_size = DEVMM_2M_PAGE_SIZE;
    heap_info->is_limited = true;
    heap_info->is_base_heap = false;
}

void devmm_fill_host_pin_heap_type(uint32_t heap_sub_type, struct devmm_virt_heap_type *heap_type)
{
    /* host pin just has one heap, arrangement attribute hbm mem_type/huge heap type */
    heap_type->heap_type = DEVMM_HEAP_PINNED_HOST;
    heap_type->heap_list_type = HOST_LIST;
    heap_type->heap_sub_type = heap_sub_type;
    heap_type->heap_mem_type = DEVMM_DDR_MEM;
}

DVresult devmm_init_host_pin_heap_by_devid(uint32_t device, uint32_t heap_sub_type)
{
    struct devmm_virt_heap_type heap_type = {0};
    struct devmm_virt_heap_para heap_info = {0};
    struct devmm_virt_heap_mgmt *mgmt = NULL;

    (void)heap_sub_type;
    mgmt = (struct devmm_virt_heap_mgmt *)devmm_virt_get_heap_mgmt();
    if (mgmt == NULL) {
        DEVMM_DRV_ERR("Get heap management error.\n");
        return DRV_ERROR_INVALID_HANDLE;
    }

    devmm_fill_host_pin_heap_type(SUB_HOST_TYPE, &heap_type);
    devmm_fill_host_pin_heap_info(mgmt, &heap_type, device, &heap_info);
    return DRV_ERROR_NONE;
}

