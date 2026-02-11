/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "adcore_api_stub.h"
#include "msn_config.h"
#include "ascend_hal.h"
#include "adcore_api.h"
#include "log_drv.h"
#include <string>
#include <queue>
#include <unordered_map>
#include <mutex>
#include <future>
#include <thread>
#include <chrono>
#include <iostream>
#include <fstream>
#include <condition_variable>
#include <atomic>
#include <vector>
#include "securec.h"
#include "log_communication.h"
#include <unistd.h>
#include "server_mgr.h"
#include "ide_daemon_api.h"

#define MSG_STATUS_LONG_LINK 12 // define in adump/adcore/protocol/adx_msg.h
#define HBL_MSG "heart beat lost"

hdcError_t drvHdcAllocMsg(HDC_SESSION session, struct drvHdcMsg **ppMsg, int count)
{
    *ppMsg = (struct drvHdcMsg*)0x12345678;
    return DRV_ERROR_NONE;
}

hdcError_t drvHdcGetCapacity(struct drvHdcCapacity *capacity)
{
    capacity->maxSegment = 32 * 1024;
    return DRV_ERROR_NONE;
}

hdcError_t drvHdcReuseMsg(struct drvHdcMsg *msg)
{
    return DRV_ERROR_NONE;
}

hdcError_t drvHdcFreeMsg(struct drvHdcMsg *msg)
{
    return DRV_ERROR_NONE;
}

hdcError_t drvHdcAddMsgBuffer(struct drvHdcMsg *msg, char *pBuf, int len)
{
    return DRV_ERROR_NONE;
}

hdcError_t halHdcSend(HDC_SESSION session, struct drvHdcMsg *msg,
                      unsigned long long flag, unsigned int timeout)
{
    return DRV_ERROR_NONE;
}

hdcError_t drvHdcSessionClose(HDC_SESSION session)
{
    return DRV_ERROR_NONE;
}

hdcError_t halHdcGetSessionAttr(HDC_SESSION session, int attr, int *value)
{
    if (attr == HDC_SESSION_ATTR_DEV_ID) {
        *value = 0;
    } else if (attr == HDC_SESSION_ATTR_RUN_ENV) {
        *value = RUN_ENV_PHYSICAL;
    } else {
        *value = 0;
    }
    return DRV_ERROR_NONE;
}

drvError_t drvDeviceGetPhyIdByIndex(uint32_t devIndex, uint32_t *phyId)
{
    // test phyId != logic id 场景，AdxGetDeviceFileTimeout 和 AdxGetSpecifiedFile 接口需传 phyId
    if (devIndex == 0) {
        *phyId = 2;
    } else {
        *phyId = devIndex;
    }
    return DRV_ERROR_NONE;
}

static int32_t LogDaemonInit()
{
    return 0;
}
static int32_t LogDaemonProcess(const CommHandle* handle, const void*msg, uint32_t len)
{
    // send ack
    ServerResultInfo retInfo = { 0 };
    retInfo.retCode = 0;
    (void)memcpy_s(retInfo.retMsg, SERVER_MSG_SIZE, HDC_END_MSG, strlen(HDC_END_MSG));
    int32_t ret = AdxSendMsg(handle, (const char*)&retInfo, sizeof(retInfo));
    // receive device os id
    uint32_t bufLen = 1024U;
    char *buffer = (char *)malloc(bufLen);
    memset_s(buffer, bufLen, 0, bufLen);
    ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    if (ret != IDE_DAEMON_OK) {
        free(buffer);
        printf("receive device os id failed\n");
        return ret;
    }
    std::string devOsId(buffer);
    if (devOsId.find("dev-os-") != 0) {
        free(buffer);
        printf("receive device os id failed, receive:%s\n", devOsId.c_str());
        return -1;
    }

    // send file name and file data
    std::string fileData = "test log";
    for (int32_t i = 0; i < 60; i++) {
        std::string fileName = std::string("stackcore/") + devOsId + "/./" + "stackcore.log-daemon." + std::to_string(i);
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        // send same file
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);

        fileName = std::string("slog/") + devOsId + "/slogd/slogdlog_" + std::to_string(i);
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        fileName = std::string("slog/") + devOsId + "/run/device-app-" + std::to_string(i) + "/device-app-" + std::to_string(i) + "_3213.log";
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        fileName = std::string("slog/") + devOsId + "/debug/device-app-" + std::to_string(i) + "/device-app-" + std::to_string(i) + "_3213.log";
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    }

    // send same file
    for (int32_t i = 0; i < 5; i++) {
        std::string fileName = std::string("stackcore/") + devOsId + "/./" + "stackcore.log-daemon." + std::to_string(i);
        AdxSendMsg(handle, fileName.c_str(), fileName.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        AdxSendMsg(handle, fileData.c_str(), fileData.size());
        ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    }

    std::string fileName = std::string("slog/") + devOsId + "/slogd/slogdlog";
    AdxSendMsg(handle, fileName.c_str(), fileName.size());
    ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    AdxSendMsg(handle, fileData.c_str(), fileData.size());
    ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);

    free(buffer);
    ProcessStop();
    return ret;
}

static int32_t LogDaemonProcessHBL(const CommHandle* handle, const void*msg, uint32_t len)
{
    // send ack
    ServerResultInfo retInfo = { 0 };
    retInfo.retCode = 0;
    (void)memcpy_s(retInfo.retMsg, SERVER_MSG_SIZE, HDC_END_MSG, strlen(HDC_END_MSG));
    int32_t ret = AdxSendMsg(handle, (const char*)&retInfo, sizeof(retInfo));
    // receive device os id
    uint32_t bufLen = 1024U;
    char *buffer = (char *)malloc(bufLen);
    memset_s(buffer, bufLen, 0, bufLen);
    ret = AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    if (ret != IDE_DAEMON_OK) {
        free(buffer);
        printf("receive device os id failed\n");
        return ret;
    }
    std::string devOsId(buffer);
    if (devOsId.find("dev-os-") != 0) {
        free(buffer);
        printf("receive device os id failed, receive:%s\n", devOsId.c_str());
        return -1;
    }

    for (int32_t i = 0; i < 11; i++) {
        AdxSendMsg((CommHandle*)handle, HBL_MSG, strlen(HBL_MSG));
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 1000);
    }
    free(buffer);
    return 0;
}

static int32_t LogDaemonUninit(void)
{
    return 0;
}

static int32_t SlogdInit()
{
    return 0;
}
static int32_t SlogdProcess(const CommHandle* handle, const void*msg, uint32_t len)
{
    // send ack
    int32_t ret = AdxSendMsg(handle, HDC_END_MSG, strlen(HDC_END_MSG) + 1);
    // send log
    int32_t sendNum = 60;
    int32_t bufSize = 512 * 1024;

    char *testLog = "hi, all. SYSTEM,pid is 0, My name is IDEDD. Now I am testing system log to file\n";
    size_t msgLen = sizeof(LogReportMsg) + bufSize;
    LogReportMsg *reportMsg = (LogReportMsg *)malloc(msgLen);
    memset_s(reportMsg, msgLen, 0, msgLen);
    reportMsg->magic = LOG_REPORT_MAGIC;
    reportMsg->devId = 0;
    for (int32_t i = 0; i < 5000; i++) {
        strcat_s(reportMsg->buf, bufSize, testLog);
    }
    reportMsg->bufLen = strlen(reportMsg->buf);

    uint32_t bufLen = 64;
    char *buffer = (char *)malloc(bufLen);
    reportMsg->logType = 0;
    for (int32_t i = 0; i < sendNum; i++) {
        AdxSendMsg(handle, (AdxString)reportMsg, msgLen);
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
    }

    reportMsg->logType = 1;
    for (int32_t i = 0; i < sendNum; i++) {
        AdxSendMsg(handle, (AdxString)reportMsg, msgLen);
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        usleep(1000);
    }

    reportMsg->logType = 2;
    for (int32_t i = 0; i < sendNum; i++) {
        AdxSendMsg(handle, (AdxString)reportMsg, msgLen);
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        usleep(1000);
    }

    reportMsg->logType = 3;
    for (int32_t i = 0; i < sendNum; i++) {
        AdxSendMsg(handle, (AdxString)reportMsg, msgLen);
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        usleep(1000);
    }

    reportMsg->logType = 4;
    for (int32_t i = 0; i < sendNum; i++) {
        reportMsg->devId = i % 2;
        AdxSendMsg(handle, (AdxString)reportMsg, msgLen);
        AdxRecvMsg((CommHandle*)handle, &buffer, &bufLen, 2000);
        usleep(1000);
    }

    free(buffer);
    free(reportMsg);
    ProcessStop();
    return 0;
}

static int32_t SlogdUninit(void)
{
    return 0;
}

struct DataBuff {
    uint32_t len;
    std::string buffer;

    DataBuff(uint32_t len, const char*data) : len(len), buffer(data, len) {}
};

typedef struct {
    AdxComponentInit init;
    AdxComponentProcess process;
    AdxComponentUnInit uninit;
} RegFunc;

class AdcoreStub {
public:
    AdcoreStub() {}
    ~AdcoreStub() {Clean();}
    // long link
    AdxCommHandle AdxCreateCommHandle(AdxHdcServiceType type, int32_t devId, ComponentType compType);
    int32_t AdxIsCommHandleValid(AdxCommConHandle handle);
    void AdxDestroyCommHandle(AdxCommHandle handle);
    int32_t AdxSendMsg(AdxCommConHandle handle, AdxString data, uint32_t len);
    int32_t AdxRecvMsg(AdxCommHandle handle, char **data, uint32_t *len, uint32_t timeout);
    int32_t AdxGetAttrByCommHandle(AdxCommConHandle handle, int32_t attr, int32_t *value);
    int32_t AdxRecvDevFileTimeout(AdxCommHandle handle, AdxString desPath, uint32_t timeout, char *fileName,
        uint32_t fileNameLen);

    // short link
    int32_t AdxSendMsgAndGetResultByType(AdxHdcServiceType type, IdeTlvConReq req, const AdxStringBuffer result,
        uint32_t resultLen);
    int32_t AdxSendMsgAndNoResultByType(AdxHdcServiceType type, IdeTlvConReq req);
    int32_t AdxSendMsgByHandle(AdxCommConHandle handle, CmdClassT type, AdxString data, uint32_t len);
    int32_t AdxSendFileByHandle(AdxCommConHandle handle, CmdClassT type, AdxString srcPath, AdxString desPath,
        SendFileType flag);
    int32_t AdxDevCommShortLink(AdxHdcServiceType type, AdxTlvConReq req, AdxStringBuffer result, uint32_t length,
        uint32_t timeout);
    int32_t AdxGetDeviceFileTimeout(uint16_t devId, IdeString desPath, IdeString logType, uint32_t timeout);

    // server
    int32_t AdxRegisterService(int32_t serverType, ComponentType componentType, AdxComponentInit init,
        AdxComponentProcess process, AdxComponentUnInit uninit);
    int32_t AdxUnRegisterService(int32_t serverType, ComponentType componentType);
    void ProcessStop(void);

private:
    void Clean();
    std::mutex startLock_;
    std::atomic<int32_t> processStopFlag_{0};
    std::vector<std::thread> threadList_;
    std::unordered_map<AdxCommConHandle, std::mutex> mutexMap_;                     // 队列锁
    std::unordered_map<AdxCommConHandle, std::condition_variable> cvMap_;           // 锁条件变量
    std::unordered_map<AdxCommConHandle, std::queue<struct DataBuff>> dataBuffer_;  // host device 通信队列
    std::unordered_map<AdxCommConHandle, AdxCommConHandle> handleMap_;
    RegFunc regFuncMap[HDC_SERVICE_TYPE_MAX][NR_COMPONENTS] = {0};
};

static AdcoreStub g_adcoreStub;

void AdcoreStub::Clean()
{
    std::lock_guard<std::mutex> lk(startLock_);
    for (std::thread &t : threadList_) {
        t.join();
    }
    threadList_.clear();
    for (auto &it : dataBuffer_) {
        std::lock_guard<std::mutex> lk(mutexMap_[it.first]);
        free((void *)it.first);
    }
    mutexMap_.clear();
    cvMap_.clear();
    printf("start clear handleMap_.\n");
    handleMap_.clear();
    printf("end clear handleMap_.\n");
    dataBuffer_.clear();
}

void AdcoreStub::ProcessStop(void)
{
    processStopFlag_.fetch_add(1, std::memory_order_relaxed);
    printf("change flag:%d\n", processStopFlag_.load());
}

AdxCommHandle AdcoreStub::AdxCreateCommHandle(AdxHdcServiceType type, int32_t devId, ComponentType compType)
{
    if (regFuncMap[type][compType].process == nullptr) {
        printf("not register process func, type:%d, compType:%d\n", (int32_t)type, (int32_t)compType);
        return nullptr;
    }

    AdxCommHandle hostHandle = static_cast<AdxCommHandle>(malloc(sizeof(CommHandle)));
    hostHandle->type = OptType::COMM_HDC;
    hostHandle->session = reinterpret_cast<OptHandle>(0x123456LU);
    hostHandle->client = nullptr;
    hostHandle->comp = compType;
    hostHandle->timeout = 0;

    AdxCommHandle deviceHandle = static_cast<AdxCommHandle>(malloc(sizeof(CommHandle)));
    deviceHandle->type = OptType::COMM_HDC;
    deviceHandle->session = reinterpret_cast<OptHandle>(0x123456LU);
    deviceHandle->client = nullptr;
    deviceHandle->comp = compType;
    deviceHandle->timeout = 0;

    std::unique_lock<std::mutex> lk(startLock_);
    dataBuffer_.emplace(hostHandle, std::queue<struct DataBuff>());
    std::mutex &initMutex = mutexMap_[hostHandle];
    std::condition_variable &cv = cvMap_[hostHandle];
    dataBuffer_.emplace(deviceHandle, std::queue<struct DataBuff>());
    std::mutex &initMutex1 = mutexMap_[deviceHandle];
    std::condition_variable &cv1 = cvMap_[deviceHandle];
    handleMap_.emplace(hostHandle, deviceHandle);
    handleMap_.emplace(deviceHandle, hostHandle);

    // call process
    threadList_.emplace_back(std::thread([this, type, compType, deviceHandle]() {
        printf("async start, compType = %d.\n", (int32_t)compType);
        char *data = "process message";
        size_t len = sizeof(LogDataMsg) + strlen(data) + 1;
        LogDataMsg *msg = (LogDataMsg *)malloc(len);
        memset_s(msg, len, 0, len);
        msg->sliceLen = strlen(data) + 1;
        strcpy_s((char*)msg->data, strlen(data), data);
        if (regFuncMap[type][compType].init != nullptr) {
            regFuncMap[type][compType].init();
            regFuncMap[type][compType].init = nullptr;
        }
        regFuncMap[type][compType].process(deviceHandle, msg, len);
        regFuncMap[type][compType].process = nullptr;
        if (regFuncMap[type][compType].uninit != nullptr) {
            regFuncMap[type][compType].uninit();
            regFuncMap[type][compType].uninit = nullptr;
        }
        free(msg);
        printf("async end, compType = %d.\n", (int32_t)compType);
    }));
    lk.unlock();

    while (dataBuffer_[hostHandle].empty()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    printf("not async, compType = %d.\n", (int32_t)compType);

    return hostHandle;
}

int32_t AdcoreStub::AdxIsCommHandleValid(AdxCommConHandle handle)
{
    if ((handle == nullptr) || (handle->session == 0)) {
        return IDE_DAEMON_ERROR;
    }
    return IDE_DAEMON_OK;
}

void AdcoreStub::AdxDestroyCommHandle(AdxCommHandle handle)
{
    if (handle == nullptr) {
        return;
    }

    std::unique_lock<std::mutex> lk(mutexMap_[handle]);
    dataBuffer_.erase(dataBuffer_.find(handle));
    if (handle->session != 0) {
        free(handle);
    }
    handleMap_.erase(handleMap_.find(handle));
    lk.unlock();
    printf("destroy handle:%p\n", handle);
}

int32_t AdcoreStub::AdxSendMsg(AdxCommConHandle handle, AdxString data, uint32_t len)
{
    AdxCommConHandle peerHandle = handleMap_[handle];   // 获取对端 handle, 将数据写入对端 buffer
    std::lock_guard<std::mutex> lk(mutexMap_[peerHandle]);
    const auto &it = dataBuffer_.find(peerHandle);
    if (it == dataBuffer_.end()) {
        return IDE_DAEMON_SOCK_CLOSE;
    }
    it->second.emplace(len, data);
    cvMap_[peerHandle].notify_one();

    return 0;
}

int32_t AdcoreStub::AdxRecvMsg(AdxCommHandle handle, char **data, uint32_t *len, uint32_t timeout)
{
    std::unique_lock<std::mutex> lk(mutexMap_[handle], std::defer_lock);
    lk.lock();
    const auto &it = dataBuffer_.find(handle);
    if (it == dataBuffer_.end()) {
        lk.unlock();
        *len = 0;
        return IDE_DAEMON_SOCK_CLOSE;
    }
    if (it->second.empty()) {
        cvMap_[handle].wait_for(lk, std::chrono::milliseconds(timeout));

        if (dataBuffer_.find(handle) == dataBuffer_.end()) {
            lk.unlock();
            return IDE_DAEMON_SOCK_CLOSE;
        }
        if (it->second.empty()) {
            lk.unlock();
            *len = 0;
            if (processStopFlag_.load() == 2) {
                return IDE_DAEMON_SOCK_CLOSE;
            } else {
                return IDE_DAEMON_RECV_NODATA;
            }
        }
    }

    memcpy_s(*data, *len, it->second.front().buffer.data(), it->second.front().len);
    *len = it->second.front().len;
    it->second.pop();
    lk.unlock();

    if (strcmp(*data, HBL_MSG) == 0) {
        return (int32_t)IDE_DAEMON_HDC_TIMEOUT;
    }

    return 0;
}

int32_t AdcoreStub::AdxGetAttrByCommHandle(AdxCommConHandle handle, int32_t attr, int32_t *value)
{
    if (attr == 6) { // HDC_SESSION_ATTR_STATUS
        *value = 1; // connect
    } else if (attr == 2) { // HDC_SESSION_ATTR_RUN_ENV
        *value = 1; // NON_DOCKER
    } else {
        *value = 0;
    }
    return 0;
}

int32_t AdcoreStub::AdxRecvDevFileTimeout(AdxCommHandle handle, AdxString desPath, uint32_t timeout, char *fileName,
    uint32_t fileNameLen)
{
    uint32_t len = fileNameLen;
    int32_t ret = AdxRecvMsg(handle, &fileName, &len, 2000);
    if (ret != IDE_DAEMON_OK) {
        printf("receive filename failed, ret:%d, flag:%d\n", ret, processStopFlag_.load());
        return ret;
    }
    ret = AdxSendMsg(handle, HDC_END_MSG, strlen(HDC_END_MSG) + 1);
    std::string value(fileName);
    if (value.compare(HDC_END_MSG) == 0) {
        printf("recv end message\n");
        return IDE_DAEMON_ERROR;
    }
    value = std::string(desPath) + "/" + value;

    uint32_t bufLen = 1024;
    char *buffer = (char *)malloc(bufLen);
    (void)memset_s(buffer, bufLen, 0, bufLen);
    ret = AdxRecvMsg(handle, &buffer, &bufLen, 2000);
    if (ret != IDE_DAEMON_OK) {
        printf("receive data failed, ret:%d\n", ret);
        free(buffer);
        return ret;
    }
    ret = AdxSendMsg(handle, HDC_END_MSG, strlen(HDC_END_MSG) + 1);
    std::string directory = value.substr(0, value.find_last_of('/'));
    directory = "mkdir -p " + directory;
    system(directory.c_str());
    printf("save filename:%s, data:%s\n", fileName, buffer);

    std::ofstream file(value);
    if (!file.is_open()) {
        printf("file open failed");
        free(buffer);
        return IDE_DAEMON_ERROR;
    }
    file.write(buffer, bufLen);
    file.close();
    free(buffer);
    return IDE_DAEMON_OK;
}

int32_t AdcoreStub::AdxSendMsgAndGetResultByType(AdxHdcServiceType type, IdeTlvConReq req, const AdxStringBuffer result, uint32_t resultLen)
{
    return 0;
}

int32_t AdcoreStub::AdxSendMsgAndNoResultByType(AdxHdcServiceType type, IdeTlvConReq req)
{
    return 0;
}

int32_t AdcoreStub::AdxSendMsgByHandle(AdxCommConHandle handle, CmdClassT type, AdxString data, uint32_t len)
{
    AdxCommConHandle peerHandle = handleMap_[handle];   // 获取对端 handle
    std::lock_guard<std::mutex> lk(mutexMap_[peerHandle]);
    const auto &it = dataBuffer_.find(peerHandle);
    if (it == dataBuffer_.end()) {
        return -1;
    }
    if (strcmp(data, HDC_END_MSG) == 0) {
        return 0;
    }
    it->second.emplace(len, data);
    return 0;
}

int32_t AdcoreStub::AdxSendFileByHandle(AdxCommConHandle handle, CmdClassT type, AdxString srcPath, AdxString desPath,
    SendFileType flag)
{
    std::ifstream file(srcPath);
    if (!file.is_open()) {
        printf("open file failed, file = %s.\n", srcPath);
        return IDE_DAEMON_ERROR;
    }
    int32_t ret = AdxSendMsg(handle, desPath, strlen(desPath) + 1);
    uint32_t bufLen = 1024;
    char *buffer = (char *)malloc(bufLen);
    (void)memset_s(buffer, bufLen, 0, bufLen);
    file.read(buffer, bufLen - 1);
    ret = AdxSendMsg(handle, buffer, strlen(buffer));
    file.close();
    ret = AdxRecvMsg((AdxCommHandle)handle, &buffer, &bufLen, 2000);
    free(buffer);
    printf("AdxSendFileByHandle, srcPath = %s, desPath=%s.\n", srcPath, desPath);
    return 0;
}

int32_t AdcoreStub::AdxDevCommShortLink(AdxHdcServiceType type, AdxTlvConReq req, AdxStringBuffer result, uint32_t length,
    uint32_t timeout)
{
    AdxRegisterService(static_cast<int32_t>(HDC_SERVICE_TYPE_IDE_FILE_TRANS),
        ComponentType::COMPONENT_MSNPUREPORT, MsnCmdInit, MsnCmdProcess, MsnCmdDestory);

    if (regFuncMap[type][req->type].init == nullptr) {
        return -1;      // 未注册
    }
    std::lock_guard<std::mutex> lk(startLock_);
    CommHandle handle = {OptType::COMM_HDC, reinterpret_cast<OptHandle>(0x123456LU), COMPONENT_MSNPUREPORT, 0, nullptr};
    std::mutex &initMutex = mutexMap_[&handle];
    auto ret = dataBuffer_.emplace(&handle, std::queue<struct DataBuff>());
    handleMap_.emplace(&handle, &handle);

    uint32_t len = sizeof(LogDataMsg) + req->len;
    LogDataMsg *msg = (LogDataMsg *)malloc(len);
    memset_s(msg, len, 0, len);
    msg->sliceLen = req->len;
    memcpy_s(msg->data, req->len, req->value, req->len);

    regFuncMap[type][req->type].init();
    regFuncMap[type][req->type].process(&handle, msg, len);
    regFuncMap[type][req->type].uninit();
    free(msg);

    uint32_t writePtr = 0;
    while (!ret.first->second.empty()) {
        memcpy_s(result + writePtr, length - writePtr, ret.first->second.front().buffer.data(), ret.first->second.front().len);
        writePtr += ret.first->second.front().len;
        ret.first->second.pop();
    }
    dataBuffer_.erase(ret.first);
    handleMap_.erase(handleMap_.find(&handle));

    return 0;
}

int32_t AdcoreStub::AdxGetDeviceFileTimeout(uint16_t devId, IdeString desPath, IdeString logType, uint32_t timeout)
{
    if (devId != 2) {       // check if use phyId
        return DRV_ERROR_INVALID_DEVICE;
    }
    int32_t maxCmdLen = 1024;
    char cmd[maxCmdLen] = {0};

    if (strcmp(logType, "slog") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s/run/device-os", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/run/device-os/device-os_20250419065531064.log", desPath);
        system(cmd);
    } else if (strcmp(logType, "message") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/messages", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/messages.0", desPath);
        system(cmd);
    } else if (strcmp(logType, "event_sched") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/cpu_cur_thread", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/node_id", desPath);
        system(cmd);
    } else if (strcmp(logType, "dvpp") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s/dvpp", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/dvpp/dvpp_proc.log", desPath);
        system(cmd);
    } else if (strcmp(logType, "hal") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s/hal/svm", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/hal/svm/hal_proc_svm.log", desPath);
        system(cmd);
    } else if (strcmp(logType, "tee") == 0) {
        sprintf_s(cmd, maxCmdLen, "mkdir -p %s/tee", desPath);
        system(cmd);
        sprintf_s(cmd, maxCmdLen, "echo 'test' > %s/tee/LOG@744C9CD85AEC450CA9BC733189D3B3A0-0", desPath);
        system(cmd);
    }

    return DRV_ERROR_NONE;
}

int32_t AdcoreStub::AdxRegisterService(int32_t serverType, ComponentType componentType, AdxComponentInit init,
    AdxComponentProcess process, AdxComponentUnInit uninit)
{
    regFuncMap[serverType][componentType] = {init, process, uninit};
    processStopFlag_.store(0, std::memory_order_relaxed);
    return 0;
}

int32_t AdcoreStub::AdxUnRegisterService(int32_t serverType, ComponentType componentType)
{
    return 0;
}
#ifdef __cplusplus
extern "C" {
#endif

int AdxGetDeviceFile(unsigned short devId, const char *desPath, const char *logType)
{
    return 0;
}

int32_t AdxGetSpecifiedFile(uint16_t devId, IdeString desPath, IdeString logType, int32_t hdcType, int32_t compType)
{
    return 0;
}

int32_t AdxSendMsgAndGetResultByType(AdxHdcServiceType type, IdeTlvConReq req, const AdxStringBuffer result,
    uint32_t resultLen)
{
    return g_adcoreStub.AdxSendMsgAndGetResultByType(type, req, result, resultLen);
}

int32_t AdxSendMsgByHandle(AdxCommConHandle handle, CmdClassT type, AdxString data, uint32_t len)
{
    return g_adcoreStub.AdxSendMsgByHandle(handle, type, data, len);
}

int32_t AdxDevCommShortLink(AdxHdcServiceType type, AdxTlvConReq req, AdxStringBuffer result, uint32_t length,
    uint32_t timeout)
{
    return g_adcoreStub.AdxDevCommShortLink(type, req, result, length, timeout);
}

AdxCommHandle AdxCreateCommHandle(AdxHdcServiceType type, int32_t devId, ComponentType compType)
{
    return g_adcoreStub.AdxCreateCommHandle(type, devId, compType);
}

int32_t AdxIsCommHandleValid(AdxCommConHandle handle)
{
    return g_adcoreStub.AdxIsCommHandleValid(handle);
}

int32_t AdxSendMsg(AdxCommConHandle handle, AdxString data, uint32_t len)
{
    return g_adcoreStub.AdxSendMsg(handle, data, len);
}

int32_t AdxRecvMsg(AdxCommHandle handle, char **data, uint32_t *len, uint32_t timeout)
{
    return g_adcoreStub.AdxRecvMsg(handle, data, len, timeout);
}

void AdxDestroyCommHandle(AdxCommHandle handle)
{
    return g_adcoreStub.AdxDestroyCommHandle(handle);
}

int32_t AdxGetDeviceFileTimeout(uint16_t devId, IdeString desPath, IdeString logType, uint32_t timeout)
{
    return g_adcoreStub.AdxGetDeviceFileTimeout(devId, desPath, logType, timeout);
}

int32_t AdxRegisterService(int32_t serverType, ComponentType componentType, AdxComponentInit init,
    AdxComponentProcess process, AdxComponentUnInit uninit)
{
    return g_adcoreStub.AdxRegisterService(serverType, componentType, init, process, uninit);
}

int32_t AdxUnRegisterService(int32_t serverType, ComponentType componentType)
{
    return g_adcoreStub.AdxUnRegisterService(serverType, componentType);
}

int32_t AdxRecvDevFileTimeout(AdxCommHandle handle, AdxString desPath, uint32_t timeout, char *fileName,
    uint32_t fileNameLen)
{
    return g_adcoreStub.AdxRecvDevFileTimeout(handle, desPath, timeout, fileName, fileNameLen);
}

void AdxRegisterLogDeamon(void)
{
    AdxRegisterService(HDC_SERVICE_TYPE_IDE_FILE_TRANS, COMPONENT_FILE_REPORT, LogDaemonInit, LogDaemonProcess, LogDaemonUninit);
}

void AdxRegisterSlogd(void)
{
    AdxRegisterService(HDC_SERVICE_TYPE_LOG, COMPONENT_SYS_REPORT, SlogdInit, SlogdProcess, SlogdUninit);
}

void AdxRegisterHBLStub(void)
{
    AdxRegisterService(HDC_SERVICE_TYPE_IDE_FILE_TRANS, COMPONENT_FILE_REPORT, LogDaemonInit, LogDaemonProcessHBL, LogDaemonUninit);
}

int AdxServiceStartup(ServerInitInfo info)
{
    return 0;
}

int32_t AdxGetAttrByCommHandle(AdxCommConHandle handle, int32_t attr, int32_t *value)
{
    return g_adcoreStub.AdxGetAttrByCommHandle(handle, attr, value);
}

int32_t AdxSendFileByHandle(AdxCommConHandle handle, CmdClassT type, AdxString srcPath, AdxString desPath,
        SendFileType flag)
{
    return g_adcoreStub.AdxSendFileByHandle(handle, type, srcPath, desPath, flag);
}

void ProcessStop(void)
{
    g_adcoreStub.ProcessStop();
}

#ifdef __cplusplus
}
#endif
