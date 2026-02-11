/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#ifndef __MSNPUREPORT_STUB_H__
#define __MSNPUREPORT_STUB_H__

#include "adx_api.h"
#include "ascend_hal.h"
#include "log_level.h"
#include "msg_queue.h"
#include "log_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define REPORT_OPTION_INDEX     8
#define CONFIG_MAX_NUM 5U
#define MODULE_MAX_NUM 100U   // print up to 100 modules
#define DEFAULT_LOG_NUM 10
#define DEFAULT_LOG_SIZE (10 * 1024 * 1024)

typedef struct {
    const char *key;
    const char *value;
} InfoCache;

typedef struct {
    InfoCache configInfo[CONFIG_MAX_NUM];
    InfoCache logLevel[MODULE_MAX_NUM];
} DeviceInfo;

typedef struct {
    int32_t logType;
    uint32_t logicId;
    int64_t devOsId;
    uint32_t phyId;
    bool isThreadExit;
} ThreadArgInfo;

typedef struct {
    int32_t argc;
    char **argv;
} Args;

typedef struct {
    uint32_t magic;
    uint32_t version;
    int32_t retCode;
    uint8_t reserve[116];  // reserve 124 bytes
    char retMsg[128]; // msg length 128 bytes
} MsnServerResultInfo;

int32_t LogCmdSendLogMsgStub(LogCmdMsg *rcvMsg, const char *msg, uint16_t devId);
pthread_t StartThread(Args *arg);
pthread_t StartLogDaemonThread(Args *arg);
void *DlopenStub(const char *filename, int flags);
void *DlsymStub(void *handle, const char *symbol);
drvError_t halGetDeviceInfo_stub(uint32_t devId, int32_t moduleType, int32_t infoType, int64_t *value);
#ifdef __cplusplus
}
#endif

#endif
