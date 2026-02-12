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
#ifndef TS_AGENT_DVPP_VCAST_H
#define TS_AGENT_DVPP_VCAST_H

typedef struct ts_agent_dvpp_ops {
    int (*dvpp_sqe_update_pre)(void *vsqe);
    int (*dvpp_sqe_update)(void *vsqe);
} ts_agent_dvpp_ops_t;

static inline void tsagent_dvpp_register(ts_agent_dvpp_ops_t *ops) {};

static inline void tsagent_dvpp_unregister(void) {};

#endif // TS_AGENT_DVPP__VCAST_H
