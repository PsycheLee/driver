/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "mmpa_api.h"
#include "adcore_api.h"
#include "msnpureport_config.h"
#include "msnpureport_file_mgr.h"
#include "msnpureport_report.h"
#include "msnpureport_stub.h"
#include "bbox_dump_lib.h"
#include "msnpureport_print.h"
#include "msnpureport_utils.h"
#include "adcore_api_stub.h"

extern "C" {
extern int MsnTest(int argc, char **argv);
extern void *MsnMalloc(size_t size);
extern bool MsnIsDockerEnv(void);
extern bool IsHaveExecPermission(void);
extern int32_t MsnReportPermanent(uint32_t devId, FileAgeingParam *param);
extern int CreateLogRootPath();
extern void *MsnReportRecvSlogd(void *args);
extern void *MsnReportRecvLogDaemon(void *args);
extern void* SlogSyncThread(void *arg);
extern int32_t SyncDeviceLog(uint32_t logicId, const struct BboxDumpOpt *opt, int32_t logType);
extern char g_logPath[MMPA_MAX_PATH + 1];
extern mmStructOption g_reportOptions[23];
}

static int32_t AdxDevCommShortLinkError1(AdxHdcServiceType type, AdxTlvConReq req, AdxStringBuffer result,
    uint32_t length, uint32_t timeout)
{
    struct ConfigInfo *configInfo = (struct ConfigInfo *)result;
    configInfo->isError = true;
    const char *msg = "failed";
    configInfo->len = strlen(msg);
    strcpy_s(configInfo->value, length - sizeof(struct ConfigInfo), msg);
    return 0;
}

static int32_t AdxDevCommShortLinkError2(AdxHdcServiceType type, AdxTlvConReq req, AdxStringBuffer result,
    uint32_t length, uint32_t timeout)
{
    struct ConfigInfo *configInfo = (struct ConfigInfo *)result;
    configInfo->isError = true;
    const char *msg = "failed";
    configInfo->len = strlen(msg) + 1;
    strcpy_s(configInfo->value, length - sizeof(struct ConfigInfo), msg);
    return 0;
}

class MsnExcpStest : public testing::Test
{
    protected:
        static void SetUpTestCase()
        {
            std::cout << "msn_excp_stest SetUP" << std::endl;
            system("mkdir -p " PATH_ROOT);
            chdir(PATH_ROOT);
        }
        static void TearDownTestCase()
        {
            std::cout << "msn_excp_stest TearDown" << std::endl;
        }
        virtual void SetUp()
        {
            optind = 1;
            MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
            MOCKER(dlopen).stubs().will(invoke(DlopenStub));
            MOCKER(dlsym).stubs().will(invoke(DlsymStub));
            MOCKER(dlclose).stubs().will(returnValue(0));
            std::cout << "a test SetUP" << std::endl;
        }
        virtual void TearDown()
        {
            system("rm -rf " PATH_ROOT "/*");
            std::cout << "a test TearDown" << std::endl;
            GlobalMockObject::reset();
        }
        public:
        void GetFileList(std::string &filePath, std::vector<std::string> &fileList)
        {
            DIR* dir = opendir(filePath.c_str());
            if (dir == NULL) {
                return;
            }
            struct dirent *entry;
            while ((entry = readdir(dir)) != nullptr) {
                if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                    continue;
                }
                fileList.emplace_back(filePath + "/" + std::string(entry->d_name));
            }
            closedir(dir);
        }
        int32_t GetFileNum(std::string filePath, std::string filename)
        {
            std::string path = std::string(g_logPath) + filePath;
            std::vector<std::string> fileList;
            GetFileList(path, fileList);
            int32_t fileCount = 0;
            for (std::string &file : fileList) {
                if (file.substr(file.find_last_of('/') + 1, filename.size()) == filename) {
                    fileCount++;
                }
            }
            return fileCount;
        }
};

TEST_F(MsnExcpStest, MsnConfigError)
{
    EXPECT_EQ(EN_ERROR, MsnConfig(NULL));
    ArgInfo argInfo = {INVALID_CMD, 0, 0, 0, 0, -1, false, {0}};
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // invalid cmd
    argInfo.cmdType = REPORT;

    MOCKER(AdxDevCommShortLink)
        .stubs()
        .will(returnValue(-1))
        .then(invoke(AdxDevCommShortLinkError1))
        .then(invoke(AdxDevCommShortLinkError2));

    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // AdxDevCommShortLink return error
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // configInfo->len error
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // configInfo->isError = true 1
    argInfo.cmdType = CONFIG_GET;
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // configInfo->isError = true 2

    argInfo.cmdType = CONFIG_SET;
    MOCKER(memcpy_s).stubs().will(returnValue(EN_ERROR));
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // memcpy error

    MOCKER(MsnMalloc).stubs().will(returnValue((void*)NULL));
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));   // MsnMalloc error
}

TEST_F(MsnExcpStest, ConfigError)
{
    char *argv[] = {"msnpureport", "config", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv));
    char *argv1[] = {"msnpureport", "config", "--set", "--icachecheck", "256", "-d", "0", "--get"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv1));
    char *argv2[] = {"msnpureport", "config", "--get", "--set", "--icachecheck", "256", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv2));
    char *argv3[] = {"msnpureport", "config", "--get", "-d", "2"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv3));
    char *argv4[] = {"msnpureport", "config", "--icachecheck", "256", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv4));
    char *argv8[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "--icachecheck", "123"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv8));
    char *argv9[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "--singlecommit", "1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv9));
    char *argv10[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "--accelerator_recover", "1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv10));
    char *argv11[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "--aiv_switch", "1", "--coreid", "1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(10, argv11));
}

TEST_F(MsnExcpStest, SetLogLevel)
{
    char *argv1[] = {"msnpureport", "config", "--set", "--global", "error", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv1));
    char *argv2[] = {"msnpureport", "config", "--set", "--log", "--global", "error", "-d", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv2));
    char *argv3[] = {"msnpureport", "config", "--set", "--log", "--module", "IDEDDinfo", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv3));
    char *argv4[] = {"msnpureport", "config", "--set", "--log", "--module", "test:info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv4));
    char *argv5[] = {"msnpureport", "config", "--set", "--module", "IDEDD:info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv5));
    char *argv6[] = {"msnpureport", "config", "--set", "--icachecheck", "12345", "--log", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv6));
    char *argv7[] = {"msnpureport", "config", "--set", "--log", "info"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv7));
    char *argv8[] = {"msnpureport", "config", "--set", "--log", "--module", "test", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv8));
}

TEST_F(MsnExcpStest, ReportError)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "-a", "--permanent"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv));
    char *argv1[] = {"msnpureport", "report", "--permanent", "-f"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv1));
    char *argv2[] = {"msnpureport", "report", "--permanent", "-t", "1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv2));
    char *argv3[] = {"msnpureport", "report", "-t", "6"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv3));
    char *argv4[] = {"msnpureport", "report", "-t", "1", "-a"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv4));
    char *argv5[] = {"msnpureport", "report", "--print", "-1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv5));
    char *argv6[] = {"msnpureport", "report", "--print", "3"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv6));
    char *argv7[] = {"msnpureport", "report", "--print", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv7));
    char *argv8[] = {"msnpureport", "report", "--log_level", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv8));
    char *argv9[] = {"msnpureport", "report", "-d", "8"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv9));
    char *argv10[] = {"msnpureport", "report", "-d", "-1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv10));
    char *argv11[] = {"msnpureport", "report", "-d", "1.5"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv11));
    char *argv12[] = {"msnpureport", "report", "-d", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv12));
    char *argv13[] = {"msnpureport", "report", "--device", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv13));
    char *argv14[] = {"msnpureport", "report", "--type", "01", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv14));
}

TEST_F(MsnExcpStest, ReportPermanentParamError)
{
    MOCKER(AdxRecvMsg).stubs().will(returnValue(IDE_DAEMON_ERROR));
    char *argv[] = {"msnpureport", "report", "--permanent", "--sys_log_num", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv));
    char *argv1[] = {"msnpureport", "report", "--permanent", "--sys_log_size", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv1));
    char *argv2[] = {"msnpureport", "report", "--sys_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv2));
    char *argv3[] = {"msnpureport", "report", "--permanent", "--permanent"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv3));
    char *argv4[] = {"msnpureport", "report", "--permanent", "--sys_log_size", "10", "--sys_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv4));
    char *argv5[] = {"msnpureport", "report", "--permanent", "--device", "99"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv5));
}

TEST_F(MsnExcpStest, ReportPermanentDavidPoolError)
{
    MOCKER(MsnIsPoolEnv).stubs().will(returnValue(true));
    char *argv1[] = {"msnpureport", "report", "--permanent"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv1));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv2[] = {"msnpureport", "report", "--permanent", "--sys_log_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv2));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv3[] = {"msnpureport", "report", "--permanent", "--sys_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv3));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv4[] = {"msnpureport", "report", "--permanent", "--fw_log_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv4));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv5[] = {"msnpureport", "report", "--permanent", "--fw_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv5));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv6[] = {"msnpureport", "report", "--permanent", "--event_log_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv6));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv7[] = {"msnpureport", "report", "--permanent", "--event_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv7));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv8[] = {"msnpureport", "report", "--permanent", "--sec_log_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv8));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv9[] = {"msnpureport", "report", "--permanent", "--sec_log_size", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv9));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv10[] = {"msnpureport", "report", "--permanent", "--stackcore_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv10));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv11[] = {"msnpureport", "report", "--permanent", "--fault_event_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv11));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv12[] = {"msnpureport", "report", "--permanent", "--bbox_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv12));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv13[] = {"msnpureport", "report", "--permanent", "--slogd_log_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv13));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
    char *argv14[] = {"msnpureport", "report", "--permanent", "--app_dir_num", "10"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv14));
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
}

TEST_F(MsnExcpStest, ReportPermanentError)
{
    FileAgeingParam param = {10};
    EXPECT_EQ(EN_ERROR, MsnReportPermanent(0, &param));

    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(mmCreateTaskWithThreadAttr).stubs().will(returnValue(EN_ERROR));
    EXPECT_EQ(EN_ERROR, MsnReportPermanent(0, &param));
    EXPECT_EQ(EN_ERROR, MsnReportPermanent(MAX_DEV_NUM, &param));
    MOCKER(MsnFileMgrInit).stubs().will(returnValue(EN_ERROR));
    EXPECT_EQ(EN_ERROR, MsnReportPermanent(0, &param));
    MOCKER(CreateLogRootPath).stubs().will(returnValue(EN_ERROR));
    EXPECT_EQ(EN_ERROR, MsnReportPermanent(0, &param));
}

static int32_t AdxRecvMsgError(AdxCommHandle handle, char **data, uint32_t *len, uint32_t timeout)
{
    static int32_t callCount = 0;
    char *error1 = "The connection is occupied";        // CONNECT_OCCUPIED_MESSAGE
    char *error2 = "not support container environment"; // CONTAINER_NO_SUPPORT_MESSAGE
    char *error3 = "ERROR";
    if (callCount == 0) {
        (void)memcpy_s(*data, *len, error1, strlen(error1));
        *len = strlen(error1) + 1;
    } else if (callCount == 1) {
        (void)memcpy_s(*data, *len, error2, strlen(error2));
        *len = strlen(error2) + 1;
    } else if (callCount == 2) {
        (void)memcpy_s(*data, *len, error3, strlen(error3));
        *len = strlen(error3) + 1;
    } else {
        (void)memcpy_s(*data, *len, HDC_END_MSG, strlen(HDC_END_MSG));
        *len = strlen(HDC_END_MSG) + 1;
    }
    callCount++;
    return 0;
}

TEST_F(MsnExcpStest, MsnReportReceiveError)
{
    ThreadArgInfo args = {4, 0, 0, 0, false};
    MOCKER(AdxIsCommHandleValid).stubs().will(repeat(0, 5)).then(returnValue(-1));
    MOCKER(AdxRecvMsg)
        .stubs()
        .will(returnValue(-1))
        .then(invoke(AdxRecvMsgError))
        .then(invoke(AdxRecvMsgError))
        .then(invoke(AdxRecvMsgError))
        .then(invoke(AdxRecvMsgError))
        .then(returnValue(IDE_DAEMON_SOCK_CLOSE));
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));   // AdxRecvMsg failed
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));   // Another msnpureport
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));   // docker
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));   // Get start messages failed
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));
}

TEST_F(MsnExcpStest, MsnReportSendError)
{
    ThreadArgInfo args = {4, 0, 0, 0, false};
    MOCKER(AdxSendMsg).stubs().will(returnValue(-1));
    EXPECT_EQ(NULL, MsnReportRecvSlogd(&args));   // AdxRecvMsg failed
    args.isThreadExit = true;
    sleep(2);
}

TEST_F(MsnExcpStest, MsnSingleExportError)
{
    MOCKER(AdxGetSpecifiedFile).stubs().will(returnValue(-1));
    MOCKER(AdxGetDeviceFileTimeout).stubs().will(returnValue(-1));
    ThreadArgInfo info = {ALL_LOG, 0, 0, 0, false};
    EXPECT_EQ(NULL, SlogSyncThread((void *)(&info)));
}

TEST_F(MsnExcpStest, GetMasterIdFailed)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    uint32_t devNum = 2;
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum)).will(returnValue(EN_OK));

    int64_t masterId = 0;
    MOCKER(halGetDeviceInfo).stubs()
        .with(any(), any(), any(), outBoundP(&masterId))
        .will(returnValue(DRV_ERROR_INVALID_VALUE))
        .then(returnValue(DRV_ERROR_NONE));
    MOCKER(mmCreateTaskWithThreadAttr).stubs().will(returnValue(EN_OK));
    FileAgeingParam param = {10};
    EXPECT_EQ(EN_OK, MsnReportPermanent(64, &param));

    GlobalMockObject::reset();
    struct BboxDumpOpt bboxDumpOpt = { false, false, false, false, 0, 0 };
    int logType = 0;
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));

    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum)).will(returnValue(EN_OK));
    MOCKER(halGetDeviceInfo).stubs()
        .with(any(), any(), any(), outBoundP(&masterId))
        .will(returnValue(DRV_ERROR_INVALID_VALUE))
        .then(returnValue(DRV_ERROR_NONE));
    MOCKER(mmCreateTaskWithThreadAttr).stubs().will(returnValue(EN_OK));

    EXPECT_EQ(EN_ERROR, SyncDeviceLog(0, &bboxDumpOpt, logType));
}

TEST_F(MsnExcpStest, GetDevNumFailed)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(BboxStartDump).expects(once()).will(returnValue(0));
    uint32_t devNum = 0;
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum)).will(returnValue(EN_OK));
    struct BboxDumpOpt bboxDumpOpt = { false, false, false, false, 0, 0 };
    int logType = 0;
    EXPECT_EQ(EN_ERROR, SyncDeviceLog(0, &bboxDumpOpt, logType));
}

TEST_F(MsnExcpStest, ReportPermanentAgingFailed)
{
    AdxRegisterSlogd();
    AdxRegisterLogDeamon();
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    int argc = 27;
    char *argv[] = {"msnpureport", "report", "--permanent",
        "--sys_log_num", "3", "--sys_log_size", "7",
        "--fw_log_num", "5", "--fw_log_size", "2",
        "--event_log_num", "19", "--event_log_size", "1",
        "--sec_log_num", "2", "--sec_log_size", "5",
        "--slogd_log_num", "10", "--app_dir_num", "3", "--stackcore_num", "14",
        "--print", "1", "--log_level", "debug", nullptr};
    Args arg = { argc, argv };
    optind = 1;
    ToolThread tid = StartThread(&arg);
    MOCKER(ToolUnlink).stubs().will(returnValue(-1));
    ToolJoinTask(&tid);
    // 共60包数据，每包 5000条日志，400000 byte
    EXPECT_LE(3, GetFileNum("/slog/dev-os-2/run", "device-app"));
    EXPECT_LE(3, GetFileNum("/slog/dev-os-2/debug", "device-app"));
    EXPECT_LE(14, GetFileNum("/stackcore/dev-os-2", "stackcore"));
    EXPECT_LE(10, GetFileNum("/slog/dev-os-2/slogd", "slogdlog"));
}

static int32_t AdxRecvMsgStub(AdxCommHandle handle, char **data, uint32_t *len, uint32_t timeout)
{
    static int32_t callCount = 0;
    MsnServerResultInfo retInfo = { 0 };
    char *error1 = CONNECT_OCCUPIED_MESSAGE;
    char *error2 = CONTAINER_NO_SUPPORT_MESSAGE;
    char *error3 = "ERROR";
    const uint32_t msgSize = 128;
    if (callCount == 0) {
        retInfo.retCode = 1;
        (void)memcpy_s(retInfo.retMsg, msgSize, error1, strlen(error1));
    } else if (callCount == 1) {
        retInfo.retCode = 2;
        (void)memcpy_s(retInfo.retMsg, msgSize, error2, strlen(error2));
    } else if (callCount == 2) {
        retInfo.retCode = 3;
        (void)memcpy_s(retInfo.retMsg, msgSize, error3, strlen(error3));
    } else {
        retInfo.retCode = 0;
        (void)memcpy_s(retInfo.retMsg, msgSize, HDC_END_MSG, strlen(HDC_END_MSG));
    }
    (void)memcpy_s(*data, *len, &retInfo, sizeof(retInfo));
    *len = sizeof(retInfo);
    callCount++;
    return 0;
}

TEST_F(MsnExcpStest, MsnReportRecvLogDaemonError)
{
    ThreadArgInfo args = {4, 0, 2, 2, false};
    uint32_t devNum = 2;
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum, sizeof(devNum))).will(returnValue(0));
    MOCKER(AdxIsCommHandleValid).stubs().will(returnValue(0));
    MOCKER(AdxRecvMsg)
        .stubs()
        .will(returnValue(-1))
        .then(invoke(AdxRecvMsgStub))
        .then(invoke(AdxRecvMsgStub))
        .then(invoke(AdxRecvMsgStub))
        .then(invoke(AdxRecvMsgStub))
        .then(invoke(AdxRecvMsgStub))
        .then(returnValue(IDE_DAEMON_SOCK_CLOSE));
    EXPECT_EQ(NULL, MsnReportRecvLogDaemon(&args));   // AdxRecvMsg failed
    EXPECT_EQ(NULL, MsnReportRecvLogDaemon(&args));   // Another msnpureport
    EXPECT_EQ(NULL, MsnReportRecvLogDaemon(&args));   // docker
    EXPECT_EQ(NULL, MsnReportRecvLogDaemon(&args));   // Get start messages failed
}