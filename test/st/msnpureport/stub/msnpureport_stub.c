/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "msnpureport_stub.h"
#include "msnpureport_level.h"
#include "msn_operate_log_level.h"
#include "dsmi_common_interface.h"
#include "bbox_dump_lib.h"


drvError_t drvGetDevNum(uint32_t *num_dev)
{
    *num_dev = 2;
    return 0;
}

drvError_t drvGetDevIDs(uint32_t *devices, uint32_t len)
{
    devices[0] = 0;
    devices[1] = 1;
    return 0;
}

drvError_t drvDeviceGetIndexByPhyId(uint32_t phyId, uint32_t *devIndex)
{
    *devIndex = phyId + 1;
    return 0;
}


drvError_t drvDeviceStatus(uint32_t devId, drvStatus_t *status)
{
    *status = DRV_STATUS_COMMUNICATION_LOST;
    return DRV_ERROR_NONE;
}

int BboxStartDump(int32_t devId, const char *path, int pSize, const struct BboxDumpOpt *opt)
{
    int32_t maxCmdLen = 1024;
    char cmd[1024]  = {0};
    sprintf_s(cmd, maxCmdLen, "mkdir -p %s/hisi_log", path);
    system(cmd);
    sprintf_s(cmd, maxCmdLen, "echo 'device_info' > %s/hisi_log/device_info.txt", path);
    system(cmd);
    uint32_t phyId = 0;
    int32_t devNum = 1;
    if (devId == -1) {
        drvGetDevNum(&devNum);
    }
    uint32_t devIds[64] = {0};
    drvGetDevIDs(devIds, devNum);
    for (int32_t i = 0; i < devNum; i++) {
        drvDeviceGetPhyIdByIndex(devIds[i], &phyId);
        if (opt->all) {
            sprintf_s(cmd, maxCmdLen, "mkdir -p %s/hisi_log/device-%u/all_5345435-5435435", path, phyId);
            system(cmd);
            sprintf_s(cmd, maxCmdLen, "echo 'all' > %s/hisi_log/device-%u/history.log", path, phyId);
            system(cmd);
        } else if (opt->force) {
            sprintf_s(cmd, maxCmdLen, "mkdir -p %s/hisi_log/device-%u/force_5345435-5435435", path, phyId);
            system(cmd);
            sprintf_s(cmd, maxCmdLen, "echo 'force' > %s/hisi_log/device-%u/history.log", path, phyId);
            system(cmd);
        } else if (opt->heartBeatLost) {
            sprintf_s(cmd, maxCmdLen, "mkdir -p %s/hisi_log/device-%u/hb_5345435-5435435", path, phyId);
            system(cmd);
            sprintf_s(cmd, maxCmdLen, "echo 'heart beat lost exception' > %s/hisi_log/device-%u/history.log", path, phyId);
            system(cmd);
        }
    }
    return 0;
}

void BboxStopDump(void)
{

}

drvError_t halGetDeviceInfoByBuff(uint32_t devId, int32_t moduleType, int32_t infoType, void *buf, int32_t *size)
{
    return 0;
}

drvError_t halGetDeviceInfo_stub(uint32_t devId, int32_t moduleType, int32_t infoType, int64_t *value)
{
    *value = 0; // pooling
    return 0;
}

int32_t LogCmdSendLogMsgStub(LogCmdMsg *rcvMsg, const char *msg, uint16_t devId)
{
    char *setLevel = "SetLogLevel";
    char *getLevel = "GetLogLevel";
    char *getLevelNew = "GetLogLevelTableFormat";
    char *result = NULL;
    if (strncmp(msg, setLevel, strlen(setLevel)) == 0) {
        result = LEVEL_SETTING_SUCCESS;
    } else if (strncmp(msg, getLevelNew, strlen(getLevelNew)) == 0) {
        result = "Global:Error,Event:Enable,PROFILING:Error,";
    } else if (strncmp(msg, getLevel, strlen(getLevel)) == 0) {
        result = "[global]\nERROR\n[event]\nENABLE\n[module]\nIMP:ERROR IMU:ERROR LP:ERROR TSDUMP:ERROR";
    }
    strcpy_s(rcvMsg->msgData, MSG_MAX_LEN, result);
    return 0;
}

int dsmi_subscribe_fault_event(int device_id, struct dsmi_event_filter filter, fault_event_callback handler)
{
    struct dsmi_event event = {DMS_FAULT_EVENT, {1234, 0}};
    if (handler == NULL) {
        return -1;
    }
    handler(&event);
    event.event_t.dms_event.assertion = 1;
    handler(&event);
    return 0;
}

extern int MsnTest(int argc, char **argv);

static void *MainThreadFunc(void *arg)
{
    Args *in = (Args *)arg;
    MsnTest(in->argc, in->argv);
    return NULL;
}

pthread_t StartThread(Args *arg)
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    (void)pthread_create(&tid, NULL, MainThreadFunc, (void *)arg);
    return tid;
}

void *DlopenStub(const char *filename, int flags)
{
    if (strcmp(filename, "libdrvdsmi_host.so") == 0) {
        return (void *)0x12345;
    }
    return NULL;
}

void *DlsymStub(void *handle, const char *symbol)
{
    if (strcmp(symbol, "dsmi_subscribe_fault_event") == 0) {
        return (void *)dsmi_subscribe_fault_event;
    }
    return NULL;
}