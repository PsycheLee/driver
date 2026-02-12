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

#ifndef KA_DRIVER_PUB_H
#define KA_DRIVER_PUB_H

#include "ka_type.h"
#include "ka_common_pub.h"
#include "ka_fs_pub.h"

static inline ka_class_t *ka_driver_class_create(ka_module_t *owner, const char *name) {};
static inline void ka_driver_class_destroy(ka_class_t *cls)  {};
static inline ka_device_t *ka_driver_device_create(ka_class_t *class, ka_device_t *parent,
            unsigned int devt, void *drvdata, const char *fmt, ...) {};
static inline void ka_driver_device_destroy(ka_class_t *class, unsigned int devt) {};

#endif
