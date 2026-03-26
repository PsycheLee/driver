/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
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

#include <linux/types.h>

#include "svm_kernel_msg.h"
#include "svm_msg_client.h"
#include "svm_master_soma_pool_mng.h"

int devmm_ioctl_soma_create_pool(struct devmm_svm_process *svm_proc, struct devmm_ioctl_arg *args)
{
    struct devmm_soma_pool_create_para *para = &args->data.soma_pool_create_para;
    struct devmm_devid *devids = &args->head;
    struct devmm_chan_soma_pool_create msg = {{{0}}};
    int ret = 0;

    devmm_drv_debug("devmm ioctl create pool. (devId=%u; pool_id=0x%llx)\n", devids->devid, para->pool_id);

    msg.head.msg_id = DEVMM_CHAN_SOMA_CREATE_POOL_H2D_ID;
    msg.head.process_id.hostpid = svm_proc->process_id.hostpid;
    msg.head.dev_id = (u16)devids->devid;
    msg.pool_id = (u64)para->pool_id;
    msg.va = (u64)para->va;
    msg.size = (u64)para->size;
    ret = devmm_chan_msg_send(&msg, sizeof(struct devmm_chan_soma_pool_create), sizeof(struct devmm_chan_soma_pool_create));
    if (ret != 0) {
        devmm_drv_err("Mem pool create msg send failed. (ret=%d; hostpid=%d; devid=%u; pool_id=0x%llx)\n",
                        ret, svm_proc->process_id.hostpid, devids->devid, para->pool_id);
        return ret;
    }

    return 0;
}

int devmm_ioctl_soma_destroy_pool(struct devmm_svm_process *svm_proc, struct devmm_ioctl_arg *args)
{
    struct devmm_soma_pool_destroy_para *para = &args->data.soma_pool_destroy_para;
    struct devmm_devid *devids = &args->head;
    struct devmm_chan_soma_pool_destroy msg = {{{0}}};
    int ret = 0;

    devmm_drv_debug("devmm ioctl destroy pool. (devId=%u; pool_id=0x%llx)\n", devids->devid, para->pool_id);

    msg.head.msg_id = DEVMM_CHAN_SOMA_DESTROY_POOL_H2D_ID;
    msg.head.process_id.hostpid = svm_proc->process_id.hostpid;
    msg.head.dev_id = (u16)devids->devid;
    msg.pool_id = (u64)para->pool_id;
    ret = devmm_chan_msg_send(&msg, sizeof(struct devmm_chan_soma_pool_destroy), sizeof(struct devmm_chan_soma_pool_destroy));
    if (ret != 0) {
        devmm_drv_err("Mem pool destroy msg send failed. (ret=%d; hostpid=%d; devid=%u; pool_id=0x%llx)\n",
                        ret, svm_proc->process_id.hostpid, devids->devid, para->pool_id);
        return ret;
    }

    return 0;
}

int devmm_ioctl_soma_trim_pool(struct devmm_svm_process *svm_proc, struct devmm_ioctl_arg *args)
{
    struct devmm_soma_pool_trim_para *para = &args->data.soma_pool_trim_para;
    struct devmm_devid *devids = &args->head;
    struct devmm_chan_soma_pool_trim msg = {{{0}}};
    int ret = 0;

    devmm_drv_debug("devmm ioctl trim pool. (devId=%u; pool_id=0x%llx)\n", devids->devid, para->pool_id);

    msg.head.msg_id = DEVMM_CHAN_SOMA_TRIM_POOL_H2D_ID;
    msg.head.process_id.hostpid = svm_proc->process_id.hostpid;
    msg.head.dev_id = (u16)devids->devid;
    msg.pool_id = (u64)para->pool_id;
    msg.reserved_size = (u64)para->reserved_size;
    msg.used_size = (u64)para->used_size;
    msg.free_size = (u64)para->free_size;
    ret = devmm_chan_msg_send(&msg, sizeof(struct devmm_chan_soma_pool_trim), sizeof(struct devmm_chan_soma_pool_trim));
    if (ret != 0) {
        devmm_drv_err("Mem pool trim msg send failed. (ret=%d; hostpid=%d; devid=%u; pool_id=0x%llx)\n",
        ret, svm_proc->process_id.hostpid, devids->devid, para->pool_id);
        return ret;
    }

    para->reserved_size = msg.reserved_size;

    return 0;
}
