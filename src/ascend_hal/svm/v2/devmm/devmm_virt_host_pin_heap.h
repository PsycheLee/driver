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
w
 * Create: 2019-11-19
 */

#ifndef DEVMM_VIRT_HOST_PIN_HEAP_H
#define DEVMM_VIRT_HOST_PIN_HEAP_H

#include "devmm_virt_interface.h"
#include "devmm_rbtree/devmm_rbtree.h"

DVresult devmm_init_host_pin_heap_by_devid(uint32_t device, uint32_t heap_sub_type);
void devmm_fill_host_pin_heap_type(uint32_t heap_sub_type, struct devmm_virt_heap_type *heap_type);

#endif /* DEVMM_VIRT_HOST_PIN_HEAP_H */
