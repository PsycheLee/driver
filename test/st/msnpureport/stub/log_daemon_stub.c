/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include <stdint.h>
#include "ascend_hal.h"
#include "msnpureport_stub.h"
// stub for bbox_proc
void BboxStartMainThread(void)
{
    return;
}

void BboxStopMainThread(void)
{
    return;
}

int32_t SysmonitorInit(void)
{
   return 0;
}

int32_t SysmonitorProcess(void)
{
    return 0;
}

void SysmonitorExit(void)
{
    return;
}

int32_t FileDumpInit(void)
{
    return 0;
}

void FileDumpExit(void)
{
    return;
}

drvError_t halGetDevNumEx(uint32_t hw_type, uint32_t *devNum)
{
    if (hw_type == 0) {
        *devNum = 1;
        return 0;
    } else {
        *devNum = 0;
        return 1;
    }
}

drvError_t halGetDevIDsEx(uint32_t hw_type, uint32_t *devices, uint32_t len)
{
    if (hw_type == 0) {
        devices[0] = 0;
        return 0;
    } else {
        return 1;
    }
}

drvError_t drvGetDevIDByLocalDevID(uint32_t localDevId, uint32_t *devId)
{
    devId = 0;
    return 0;
}

extern int LogDaemonTest(int argc, char **argv);

static void *MainThreadFunc(void *arg)
{
    Args *in = (Args *)arg;
    LogDaemonTest(in->argc, in->argv);
    return NULL;
}

pthread_t StartLogDaemonThread(Args *arg)
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    (void)pthread_create(&tid, NULL, MainThreadFunc, (void *)arg);
    return tid;
}

void AddBboxFile(void)
{
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/history.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-1/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-1/log/test1.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-2/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-2/log/test1.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-3/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-3/log/test1.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-4/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-4/log/test1.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-5/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-5/log/test1.log");
    system("mkdir -p " PATH_ROOT "/hisi_logs/device-0/2024080931434-6/log");
    system("echo 'test' > " PATH_ROOT "/hisi_logs/device-0/2024080931434-6/log/test1.log");
}

void AddStackcoreFile(void)
{
    system("mkdir -p " CORE_DEFAULT_PATH "udf");
    char cmd[1024] = { 0 };
    for (int i = 0; i < 5; i++) {
        (void)memset_s(cmd, 1024, 0, 1024);
        (void)sprintf_s(cmd, 1024, "echo 'test' > %sstackcore.slogd.11.%d", CORE_DEFAULT_PATH, i);
        system(cmd);
        (void)memset_s(cmd, 1024, 0, 1024);
        (void)sprintf_s(cmd, 1024, "chmod 440 %sstackcore.slogd.11.%d", CORE_DEFAULT_PATH, i);
        system(cmd);
        (void)memset_s(cmd, 1024, 0, 1024);
        (void)sprintf_s(cmd, 1024, "echo 'test' > %sudf/stackcore.slogd.11.%d", CORE_DEFAULT_PATH, i);
        system(cmd);
        (void)memset_s(cmd, 1024, 0, 1024);
        (void)sprintf_s(cmd, 1024, "chmod 440 %sudf/stackcore.slogd.11.%d", CORE_DEFAULT_PATH, i);
        system(cmd);
    }
}

void AddSlogdLogFile(void)
{
    system("mkdir -p " PATH_ROOT "/slog/slogd");
    system("echo 'test' > " PATH_ROOT "/slog/slogd/slogdlog");
    sleep(1);
    system("mv " PATH_ROOT "/slog/slogd/slogdlog " PATH_ROOT "/slog/slogd/slogdlog.old");
    system("echo 'test' > " PATH_ROOT "/slog/slogd/slogdlog");
    sleep(1);
    system("mv " PATH_ROOT "/slog/slogd/slogdlog " PATH_ROOT "/slog/slogd/slogdlog.old");
    system("echo 'test' > " PATH_ROOT "/slog/slogd/slogdlog");
    sleep(1);
    system("mv " PATH_ROOT "/slog/slogd/slogdlog " PATH_ROOT "/slog/slogd/slogdlog.old");
    system("echo 'test' > " PATH_ROOT "/slog/slogd/slogdlog");
}

void AddDeviceAppFile1(void)
{
    system("mkdir -p " PATH_ROOT "/slog/run/device-app-1");
    system("echo 'test' > " PATH_ROOT "/slog/run/device-app-1/device-app-1_123.log");
    system("mkdir -p " PATH_ROOT "/slog/run/device-app-2");
    system("echo 'test' > " PATH_ROOT "/slog/run/device-app-2/device-app-2_123.log");
    system("mkdir -p " PATH_ROOT "/slog/debug/device-app-1");
    system("echo 'test' > " PATH_ROOT "/slog/debug/device-app-1/device-app-1_123.log");
    system("mkdir -p " PATH_ROOT "/slog/debug/device-app-2");
    system("echo 'test' > " PATH_ROOT "/slog/debug/device-app-2/device-app-2_123.log");
}

void AddDeviceAppFile2(void)
{
    system("mkdir -p " PATH_ROOT "/slog/run/device-app-3");
    system("echo 'test' > " PATH_ROOT "/slog/run/device-app-3/device-app-3_456.log");
    system("mkdir -p " PATH_ROOT "/slog/debug/device-app-3");
    system("echo 'test' > " PATH_ROOT "/slog/debug/device-app-3/device-app-3_456.log");
}