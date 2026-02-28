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
#include "log_file_util.h"
#include "adcore_api.h"
#include "securec.h"
#include "mmpa_api.h"
#include "ascend_hal.h"
#include "msnpureport_print.h"
#include "msnpureport_options.h"
#include "msnpureport_config.h"
#include "msnpureport_stub.h"
#include "msnpureport_file_mgr.h"
#include "msnpureport_utils.h"
#include "log_cmd.h"
#include "errno.h"
#include <string>
#include <vector>
#include <fstream>
#include <thread>
#include <chrono>
#include "adcore_api_stub.h"
#include "log_communication.h"
#include "log_system_api.h"
#include <sys/statvfs.h>

extern "C" {
extern DeviceInfo g_deviceInfo;
extern char g_logPath[MMPA_MAX_PATH + 1];
extern mmStructOption g_reportOptions[23];
extern int MsnTest(int argc, char **argv);
extern bool IsHaveExecPermission(void);
extern bool IsHaveRootPermission(void);
extern bool MsnIsDockerEnv(void);
extern void GetHostDrvLog(void);
extern int32_t MsnFileMgrWriteData(const char *writeFile, const LogReportMsg *reportMsg);
}

class MsnpureportStest : public testing::Test
{
    protected:
        static void SetUpTestCase()
        {
            std::cout << "msnpureport_main SetUP" << std::endl;
            system("mkdir -p " PATH_ROOT);
            chdir(PATH_ROOT);
        }
        static void TearDownTestCase()
        {
            std::cout << "msnpureport_main TearDown" << std::endl;
        }
        virtual void SetUp()
        {
            optind = 1;
            MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
            MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
            MOCKER(dlopen).stubs().will(invoke(DlopenStub));
            MOCKER(dlsym).stubs().will(invoke(DlsymStub));
            MOCKER(dlclose).stubs().will(returnValue(0));
            std::cout << "a test SetUP" << std::endl;
        }
        virtual void TearDown()
        {
            system("rm -rf " PATH_ROOT "/*");
            std::cout << "a test TearDown" << std::endl;
            GlobalMockObject::verify();
            memset(&g_deviceInfo, 0, sizeof(g_deviceInfo));
            MsnFileMgrExit();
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
        void CheckLogContent(std::string &filename, std::string &msg, uint32_t &countLine)
        {
            std::ifstream file(filename);
            if (file.is_open()) {
                std::string line;
                while (std::getline(file, line)) {
                    if (line.empty()) {
                        break;
                    }
                    EXPECT_EQ(msg, line);
                    countLine++;
                }
                file.close();
            }
        }
        void CheckLogFile(std::string filePath, std::string msg, int32_t logNum, int32_t maxFileSize,
            int32_t expectFileNum)
        {
            std::string path = std::string(g_logPath) + filePath;
            std::vector<std::string> fileList;
            GetFileList(path, fileList);
            uint32_t countLine = 0;
            EXPECT_EQ(expectFileNum, fileList.size());
            for (auto &filename : fileList) {
                struct stat file_info;
                if (stat(filename.c_str(), &file_info) == 0) {
                    off_t fileSize = file_info.st_size;
                    EXPECT_GE(maxFileSize, fileSize);
                }
                if (filePath.find("hisi_logs") == std::string::npos) {
                    std::string head = filePath.substr(filePath.find_last_of('/') + 1);
                    std::string tmp = filename.substr(filename.find_last_of('/') + 1);
                    EXPECT_EQ(0, tmp.find(head));
                }
                CheckLogContent(filename, msg, countLine);
            }
            EXPECT_EQ(logNum, countLine);
        }
        void CheckFileNum(std::string filePath, std::string filename, int32_t num)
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
            EXPECT_EQ(num, fileCount);
        }
        bool CheckFaultEvent(std::string filePath)
        {
            std::string fullPath = std::string(g_logPath) + filePath;
            std::vector<std::string> dirList;
            GetFileList(fullPath, dirList);
            if (dirList[0].substr(dirList[0].find_last_of('/') + 1, dirList[0].size()).find("fault_event") != 0) {
                return false;
            }

            std::vector<std::string> checkFileList = {
                "/message/messages",
                "/message/messages.0",
                "/event_sched/cpu_cur_thread",
                "/event_sched/node_id",
                "/dvpp/dvpp_proc.log",
                "/hal/svm/hal_proc_svm.log",
                "/tee/LOG@744C9CD85AEC450CA9BC733189D3B3A0-0"
            };
            std::string log("test");
            for (std::string &file : checkFileList) {
                std::ifstream ifs(dirList[0] + file);
                EXPECT_EQ(true, ifs.is_open());
                std::string line;
                std::getline(ifs, line);
                EXPECT_EQ(log, line);
            }
            return true;
        }
        void CheckBboxLog(std::string device, std::string type)
        {
            std::string rootPath = std::string(g_logPath) + "/hisi_log";

            uint32_t countLine = 0;
            std::string deviceInfoFilePath = rootPath + "/device_info.txt";
            std::string msg("device_info");
            CheckLogContent(deviceInfoFilePath, msg, countLine);
            EXPECT_EQ(1, countLine);

            countLine = 0;
            std::string historyFile = rootPath + "/" + device + "/history.log";
            CheckLogContent(historyFile, type, countLine);
            EXPECT_EQ(1, countLine);

            std::string path = rootPath + "/" + device;
            std::vector<std::string> fileList;
            GetFileList(path, fileList);
            EXPECT_LT(1, fileList.size());  // history.log + 时间戳目录
        }
};

TEST_F(MsnpureportStest, Docker)
{
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    char *argv[] = {"msnpureport", "config", "--get", "--docker"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv));
    char *argv1[] = {"msnpureport", "report", "--docker"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv1));

    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(true));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));

    char *argv2[] = {"msnpureport", "config", "--get", "--docker"};
    optind = 1;
    memset(&g_deviceInfo, 0, sizeof(g_deviceInfo));
    EXPECT_EQ(EN_OK, MsnTest(4, argv2));
    char *argv3[] = {"msnpureport", "report", "--docker"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv3));

    char *argv4[] = {"msnpureport", "config", "--get"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv4));
    char *argv5[] = {"msnpureport", "report"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(2, argv5));

    char *argv6[] = {"msnpureport", "report", "--docker", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(5, argv6));
}

TEST_F(MsnpureportStest, Help)
{
    char *argv[] = {"msnpureport", "help"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(2, argv));
    char *argv1[] = {"msnpureport", "config", "--help"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv1));
    char *argv2[] = {"msnpureport", "report", "--help"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv2));
}

TEST_F(MsnpureportStest, Version)
{
    int argc = 2;
    char *argv[] = {"msnpureport", "version"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv));
}

TEST_F(MsnpureportStest, Error)
{
    int argc = 2;
    char *argv[] = {"msnpureport", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv));
    char *argv1[] = {"msnpureport", "config", "--get", "test", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv1));
    char *argv2[] = {"msnpureport", "config", "--set"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv2));
    char *argv3[] = {"msnpureport", "config", "--get", "--log", "--event", "enable"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv3));
    char *argv4[] = {"msnpureport", "config", "--log", "--event", "--global", "-m"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv4));
}

TEST_F(MsnpureportStest, SetLogLevel)
{
    char *argv1[] = {"msnpureport", "config", "--set", "--log", "--global", "error", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv1));
    char *argv2[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv2));
    char *argv3[] = {"msnpureport", "config", "--set", "--log", "--global", "warning", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv3));
    char *argv4[] = {"msnpureport", "config", "--set", "--log", "--global", "debug", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv4));
    char *argv5[] = {"msnpureport", "config", "--set", "--log", "--global", "event", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv5));
    char *argv6[] = {"msnpureport", "config", "--set", "--log", "--event", "disable", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv6));
    char *argv7[] = {"msnpureport", "config", "--set", "--log", "--module", "IDEDD:info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv7));
    char *argv8[] = {"msnpureport", "config", "--set", "--log", "--module", "IDEDD:info", "-g", "info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(10, argv8));
}

TEST_F(MsnpureportStest, SetIcacheCkeck)
{
    int argc = 7;
    char *argv[] = {"msnpureport", "config", "--set", "--icachecheck", "12345", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(argc, argv));
    optind = 1;
    char *argv1[] = {"msnpureport", "config", "--set", "--icachecheck", "-128", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv1));
    optind = 1;
    char *argv2[] = {"msnpureport", "config", "--set", "--icachecheck", "000000000128", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv2));
}

TEST_F(MsnpureportStest, SetAcceleratorRecover)
{
    int argc = 7;
    char *argv[] = { "msnpureport", "config", "--set", "--accelerator_recover", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(argc, argv));
    optind = 1;
    char *argv1[] = { "msnpureport", "config", "--set", "--accelerator_recover", "128", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv1));
    optind = 1;
    char *argv2[] = { "msnpureport", "config", "--accelerator_recover", "128", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv2));
    char *argv3[] = { "msnpureport", "config", "--set", "--accelerator_recover", "00000", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv3));
}

TEST_F(MsnpureportStest, SetSingleCommit)
{
    int argc = 7;
    char *argv[] = { "msnpureport", "config", "--set", "--singlecommit", "1", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(argc, argv));
    optind = 1;
    char *argv1[] = { "msnpureport", "config", "--set", "--singlecommit", "128", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv1));
    optind = 1;
    char *argv2[] = { "msnpureport", "config", "--singlecommit", "1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv2));
    optind = 1;
    char *argv3[] = { "msnpureport", "config", "--set", "--singlecommit", "0001", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv3));
}

TEST_F(MsnpureportStest, ConfigSetRootPermission)
{
    // Test CONFIG_SET requires root permission
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    
    // Test 1: Non-root user tries to set icachecheck
    MOCKER(geteuid).stubs().will(returnValue((uid_t)1000)); // non-root user
    char *argv1[] = {"msnpureport", "config", "--set", "--icachecheck", "12345", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv1));
    
    // Test 2: Root user can set icachecheck
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)0)); // root user
    char *argv2[] = {"msnpureport", "config", "--set", "--icachecheck", "12345", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(7, argv2));
    
    // Test 3: Non-root user tries to set log level
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)500)); // non-root user
    char *argv3[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv3));
    
    // Test 4: Root user can set log level
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)0)); // root user
    char *argv4[] = {"msnpureport", "config", "--set", "--log", "--global", "info", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(8, argv4));
    
    // Test 5: Non-root user tries to set accelerator recover
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)1001)); // non-root user
    char *argv5[] = {"msnpureport", "config", "--set", "--accelerator_recover", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv5));
    
    // Test 6: Non-root user tries to set core mask
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)2000)); // non-root user
    char *argv6[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "1,2", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv6));
}

TEST_F(MsnpureportStest, ConfigGetNoRootPermissionRequired)
{
    // Test CONFIG_GET does not require root permission
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    
    // Non-root user can execute config --get
    MOCKER(geteuid).stubs().will(returnValue((uid_t)1000)); // non-root user
    char *argv1[] = {"msnpureport", "config", "--get", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(5, argv1));
    
    // Different non-root user can also execute config --get
    GlobalMockObject::reset();
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(LogCmdSendLogMsg).stubs().will(invoke(LogCmdSendLogMsgStub));
    MOCKER(dlopen).stubs().will(invoke(DlopenStub));
    MOCKER(dlsym).stubs().will(invoke(DlsymStub));
    MOCKER(dlclose).stubs().will(returnValue(0));
    MOCKER(geteuid).stubs().will(returnValue((uid_t)500)); // another non-root user
    char *argv2[] = {"msnpureport", "config", "--get", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(5, argv2));
}

TEST_F(MsnpureportStest, SetCoreMask)
{
    char *argv[] = {"msnpureport", "config", "--set", "--aic_switch", "0", "--coreid", "3,5", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(9, argv));
    char *argv1[] = {"msnpureport", "config", "--set", "--aiv_switch", "0", "--coreid", "3,5", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(9, argv1));
    char *argv2[] = {"msnpureport", "config", "--set", "--aiv_switch", "4", "--coreid", "3,5", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv2));
    optind = 1;
    char *argv3[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "5345534", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv3));
    optind = 1;
    char *argv4[] = {"msnpureport", "config", "--set", "--coreid", "5", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv4));
    optind = 1;
    char *argv5[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "1,2,3,4,5,6", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv5));
    optind = 1;
    char *argv6[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv6));
    optind = 1;
    char *argv7[] = {"msnpureport", "config", "--set", "--aic_switch", "0", "--coreid", "0xFFFF", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv7));
    optind = 1;
    char *argv8[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "0xFFFF,1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv8));
    optind = 1;
    char *argv9[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "0xFFFF,1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv9));
    optind = 1;
    char *argv10[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "1,,,", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv10));
    optind = 1;
    char *argv11[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "0xFFFF", "-d", "0"};
    EXPECT_EQ(EN_OK, MsnTest(9, argv11));
    optind = 1;
    char *argv12[] = {"msnpureport", "config", "--aic_switch", "1", "--coreid", "1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(8, argv12));
    optind = 1;
    char *argv13[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "1,1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv13));
    optind = 1;
    char *argv14[] = {"msnpureport", "config", "--set", "--aic_switch", "00001", "--coreid", "1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv14));
    optind = 1;
    char *argv15[] = {"msnpureport", "config", "--set", "--aic_switch", "1", "--coreid", "00001", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv15));
    char *argv16[] = {"msnpureport", "config", "--set", "--aiv_switch", "00001", "--coreid", "1", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv16));
    optind = 1;
    char *argv17[] = {"msnpureport", "config", "--set", "--aiv_switch", "1", "--coreid", "00001", "-d", "0"};
    EXPECT_EQ(EN_ERROR, MsnTest(9, argv17));
}

TEST_F(MsnpureportStest, ConfigGet)
{
    int argc = 5;
    char *argv[] = {"msnpureport", "config", "--get", "-d", "0"};
    optind = 1;
    memset(&g_deviceInfo, 0, sizeof(g_deviceInfo));
    EXPECT_EQ(EN_OK, MsnTest(argc, argv));
    optind = 1;
    char *argv1[] = {"msnpureport", "config", "--get", "-d", "90"};
    EXPECT_EQ(EN_ERROR, MsnTest(argc, argv1));
    optind = 1;
    char *argv2[] = {"msnpureport", "config", "--get", "-d", "0", "--device", "2"};
    EXPECT_EQ(EN_ERROR, MsnTest(7, argv2));
    optind = 1;
    char *argv3[] = {"msnpureport", "config", "--get", "-d", "0000"};
    EXPECT_EQ(EN_ERROR, MsnTest(5, argv3));
}

TEST_F(MsnpureportStest, reportDefault)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
}

TEST_F(MsnpureportStest, reportDefaultPool)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(MsnIsPoolEnv).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 0);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    g_reportOptions[REPORT_OPTION_INDEX] = (mmStructOption){"permanent", MMPA_NO_ARGUMENT, NULL, 3};  // 恢复全局变量 REPORT_ARGS_PERMANENT:3
}

TEST_F(MsnpureportStest, reportDefaultDevice)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv1[] = {"msnpureport", "report", "--print", "1", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv1));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    char *argv2[] = {"msnpureport", "report", "--print", "1", "-d", "2"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv2));
}

TEST_F(MsnpureportStest, reportDefaultWithDevice)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv1[] = {"msnpureport", "report", "--print", "1", "--device", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv1));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    char *argv2[] = {"msnpureport", "report", "--print", "1", "--device", "2"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(6, argv2));
}

TEST_F(MsnpureportStest, reportAll)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "-a", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(5, argv));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    CheckFileNum("/hisi_log/device-2", "all_5345435", 1);
    CheckFileNum("/hisi_log/device-1", "all_5345435", 1);
}

TEST_F(MsnpureportStest, reportAllDevice)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv1[] = {"msnpureport", "report", "--print", "1", "-a", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(7, argv1));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    CheckFileNum("/hisi_log/device-2", "all_5345435", 1);
}

TEST_F(MsnpureportStest, reportForce)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "-f", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(5, argv));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    CheckFileNum("/hisi_log/device-2", "force_5345435", 1);
    CheckFileNum("/hisi_log/device-1", "force_5345435", 1);
}

TEST_F(MsnpureportStest, reportForceDevice)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "report", "-f", "--print", "1", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(7, argv));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    CheckFileNum("/hisi_log/device-2", "force_5345435", 1);
}

TEST_F(MsnpureportStest, reportType)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv3[] = {"msnpureport", "report", "-t", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv3));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    system("rm -rf " PATH_ROOT "/*");
    sleep(1);
    char *argv4[] = {"msnpureport", "report", "--type", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv4));
    CheckFileNum("/slog/dev-os-2/run/device-os", "device-os_20250419065531064.log", 1);
    CheckFileNum("/system_info/dev-os-2", "hal", 1);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 1);
    CheckFileNum("/system_info/dev-os-2", "tee", 1);
    CheckFileNum("/message/dev-os-2", "messages", 2);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 1);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 1);
    system("rm -rf " PATH_ROOT "/*");
    sleep(1);
    char *argv5[] = {"msnpureport", "report", "-t", "2", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv5));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    CheckFileNum("/message/dev-os-2", "messages", 0);
    CheckFileNum("/system_info/dev-os-2/event_sched", "cpu_cur_thread", 0);
    CheckFileNum("/system_info/dev-os-2/event_sched", "node_id", 0);
    system("rm -rf " PATH_ROOT "/*");
    sleep(1);
    char *argv6[] = {"msnpureport", "report", "-t", "3"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv6));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    system("rm -rf " PATH_ROOT "/*");
    sleep(1);
    char *argv7[] = {"msnpureport", "report", "-t", "4"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv7));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    system("rm -rf " PATH_ROOT "/*");
    sleep(1);
    char *argv8[] = {"msnpureport", "report", "-t", "5"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv8));
    CheckFileNum("/system_info/dev-os-2", "hal", 1);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 1);
    CheckFileNum("/system_info/dev-os-2", "tee", 1);
    system("rm -rf " PATH_ROOT "/*");
    char *argv9[] = {"msnpureport", "report", "--print", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv9));
    char *argv10[] = {"msnpureport", "report", "--print", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv10));
    char *argv11[] = {"msnpureport", "report", "--log_level", "debug"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv11));
}

TEST_F(MsnpureportStest, reportTypeDevice)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv3[] = {"msnpureport", "report", "-t", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv3));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    sleep(1);
    char *argv4[] = {"msnpureport", "report", "--type", "1", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv4));
    CheckFileNum("/system_info/dev-os-2", "hal", 1);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 1);
    CheckFileNum("/system_info/dev-os-2", "tee", 1);
    sleep(1);
    char *argv5[] = {"msnpureport", "report", "-t", "2", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv5));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    sleep(1);
    char *argv6[] = {"msnpureport", "report", "-t", "3", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv6));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    sleep(1);
    char *argv7[] = {"msnpureport", "report", "-t", "4", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv7));
    CheckFileNum("/system_info/dev-os-2", "hal", 0);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 0);
    CheckFileNum("/system_info/dev-os-2", "tee", 0);
    sleep(1);
    char *argv8[] = {"msnpureport", "report", "-t", "5", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv8));
    CheckFileNum("/system_info/dev-os-2", "hal", 1);
    CheckFileNum("/system_info/dev-os-2", "dvpp", 1);
    CheckFileNum("/system_info/dev-os-2", "tee", 1);
    char *argv9[] = {"msnpureport", "report", "--print", "0", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv9));
    char *argv10[] = {"msnpureport", "report", "--print", "1", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv10));
    char *argv11[] = {"msnpureport", "report", "--log_level", "debug", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(6, argv11));
}

static void EXPECT_CheckErrLogNum(int32_t num)
{
    MOCKER(MsnGetLogPrintMode).expects(exactly(num)).will(returnValue(0));
}

TEST_F(MsnpureportStest, GetHostDrvLogError)
{
    EXPECT_CheckErrLogNum(3);
    MOCKER(halGetDeviceInfoByBuff).stubs().will(returnValue(1)).then(returnValue(DRV_ERROR_NONE));
    GetHostDrvLog();
    MOCKER(mmAccess).stubs().will(returnValue(EN_ERROR));
    MOCKER(mmMkdir).stubs().will(returnValue(EN_ERROR)).then(returnValue(EN_OK));
    GetHostDrvLog();
    MOCKER(calloc).stubs().will(returnValue((void *)NULL));
    GetHostDrvLog();
}

TEST_F(MsnpureportStest, ReportPermanentDefault)
{
    AdxRegisterSlogd();
    AdxRegisterLogDeamon();
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    // 拉起msnpureport main函数
    int argc = 5;
    char *argv[] = {"msnpureport", "report", "--permanent", "--print", "1", nullptr};
    Args arg = { argc, argv };
    optind = 1;
    ToolThread tid = StartThread(&arg);
    ToolJoinTask(&tid);
    int32_t sendNum = 300000;   //  22M
    char *logMsg = "hi, all. SYSTEM,pid is 0, My name is IDEDD. Now I am testing system log to file";
    CheckLogFile("/slog/dev-os-2/debug/device-os", logMsg, sendNum, DEFAULT_LOG_SIZE, 3);
    CheckLogFile("/slog/dev-os-2/run/device-os", logMsg, sendNum, DEFAULT_LOG_SIZE, 3);
    CheckLogFile("/slog/dev-os-2/run/event", logMsg, sendNum, DEFAULT_LOG_SIZE, 3);
    CheckLogFile("/slog/dev-os-2/debug/device-0", logMsg, sendNum / 2, DEFAULT_LOG_SIZE, 2);
    CheckLogFile("/slog/dev-os-2/debug/device-1", logMsg, sendNum / 2, DEFAULT_LOG_SIZE, 2);
    CheckLogFile("/slog/dev-os-2/security/device-os", logMsg, sendNum, DEFAULT_LOG_SIZE, 3);
    CheckFileNum("/stackcore/dev-os-2", "stackcore", 50);
    CheckFileNum("/slog/dev-os-2/run", "device-app", 8);
    CheckFileNum("/slog/dev-os-2/debug", "device-app", 8);
}

TEST_F(MsnpureportStest, ReportPermanentAging)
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
    ToolJoinTask(&tid);
    // 共60包数据，每包 5000条日志，400000 byte
    char *logMsg = "hi, all. SYSTEM,pid is 0, My name is IDEDD. Now I am testing system log to file";
    CheckLogFile("/slog/dev-os-2/debug/device-os", logMsg, 210000, 7 * ONE_MEGABYTE, 3);    // 剩下42包数据
    CheckLogFile("/slog/dev-os-2/run/device-os", logMsg, 210000, 7 * ONE_MEGABYTE, 3);
    CheckLogFile("/slog/dev-os-2/run/event", logMsg, 190000, 1 * ONE_MEGABYTE, 19);     // send 60, left 38
    CheckLogFile("/slog/dev-os-2/debug/device-0", logMsg, 125000, 2 * ONE_MEGABYTE, 5); // send 30, left 25
    CheckLogFile("/slog/dev-os-2/debug/device-1", logMsg, 125000, 2 * ONE_MEGABYTE, 5); // send 30, left 25
    CheckLogFile("/slog/dev-os-2/security/device-os", logMsg, 105000, 5 * ONE_MEGABYTE, 2); // send 60, left 21
    CheckFileNum("/slog/dev-os-2/run", "device-app", 3);
    CheckFileNum("/slog/dev-os-2/debug", "device-app", 3);
    CheckFileNum("/stackcore/dev-os-2", "stackcore", 14);
    CheckFileNum("/slog/dev-os-2/slogd", "slogdlog", 10);
}

#include "log_pm_sig.h"
#include "log_daemon_stub.h"

static int32_t ToolCondTimedWaitStub(ToolCond *cond, ToolMutex *mutex, UINT32 milliSecond)
{
    usleep(100);
    return 0;
}

TEST_F(MsnpureportStest, ReportPermanentFile)
{
    LogRecordSigNo(0);
    system("cp " CONF_PATH " " SLOG_CONF_FILE_PATH);
    system("mkdir -p " CORE_DEFAULT_PATH "udf");
    system("mkdir -p " PATH_ROOT "/slog/run");
    system("mkdir -p " PATH_ROOT "/slog/debug");
    AddDeviceAppFile1();
    AdxRegisterSlogd();
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(ToolCondTimedWait).stubs().will(invoke(ToolCondTimedWaitStub));

    // 拉起log-daemon函数
    int argcDaemon = 2;
    char *argvDaemon[] = { "log-daemon", "-n", nullptr };
    Args argDaemon = { argcDaemon, argvDaemon };
    optind = 1;
    ToolThread tidDaemon = StartLogDaemonThread(&argDaemon);
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // 拉起msnpureport main函数
    int argcMsn = 11;
    char *argvMsn[] = {"msnpureport", "report", "--permanent", "--print", "1",
        "--bbox_num", "3", "--stackcore_num", "3", "--slogd_log_num", "3", nullptr};
    Args argMsn = { argcMsn, argvMsn };
    optind = 1;
    ToolThread tidMsn = StartThread(&argMsn);
    std::this_thread::sleep_for(std::chrono::seconds(1));

    AddBboxFile();
    AddStackcoreFile();
    AddSlogdLogFile();
    AddDeviceAppFile2();
    std::this_thread::sleep_for(std::chrono::seconds(10));
    ProcessStop();

    // log-daemon进程退出
    LogRecordSigNo(15);
    ToolJoinTask(&tidDaemon);

    ToolJoinTask(&tidMsn);
    char *logMsg = "test";
    CheckLogFile("/hisi_logs/device-0/", logMsg, 1, DEFAULT_LOG_SIZE, 4); // 3 + 1
    CheckLogFile("/hisi_logs/device-0/2024080931434-4/log", logMsg, 1, DEFAULT_LOG_SIZE, 1);
    CheckLogFile("/hisi_logs/device-0/2024080931434-5/log", logMsg, 1, DEFAULT_LOG_SIZE, 1);
    CheckLogFile("/hisi_logs/device-0/2024080931434-6/log", logMsg, 1, DEFAULT_LOG_SIZE, 1);
    CheckFileNum("/stackcore/dev-os-2", "stackcore", 3);
    CheckFileNum("/stackcore/dev-os-2/udf", "stackcore", 3);
    CheckFileNum("/slog/dev-os-2/slogd", "slogdlog", 3);
    CheckFileNum("/slog/dev-os-2/run", "device-app", 3);
    CheckFileNum("/slog/dev-os-2/debug", "device-app", 3);
    EXPECT_EQ(true, CheckFaultEvent("/system_info/device-2"));
    system("rm -rf " PATH_ROOT "/*");
}

TEST_F(MsnpureportStest, DeviceHeartBeatLost)
{
    AdxRegisterSlogd();
    AdxRegisterHBLStub();
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    uint32_t devNum = 2;
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum, sizeof(devNum))).will(returnValue(0));
    // 拉起msnpureport main函数
    int argc = 7;
    char *argv[] = {"msnpureport", "report", "--permanent", "--stackcore_num", "8", "--print", "1", nullptr};
    Args arg = { argc, argv };
    optind = 1;
    ToolThread tid = StartThread(&arg);
    ToolJoinTask(&tid);
    CheckBboxLog("device-2", "heart beat lost exception");
}

TEST_F(MsnpureportStest, WriteFileError)
{
    int32_t paramNum = sizeof(FileAgeingParam) / sizeof(uint32_t);
    FileAgeingParam param = {0};
    uint32_t *item = (uint32_t*)&param;
    for (int32_t i = 0; i < paramNum; i++) {
        item[i] = 3;
    }
    system("mkdir -p /tmp/msnpureport_stest");
    const char *rootPath = "/tmp/msnpureport_stest";
    EXPECT_EQ(EN_OK, MsnFileMgrInit(&param, rootPath));

    const char *log = "test log";
    void *buffer = malloc(sizeof(LogReportMsg) + strlen(log) + 1);
    LogReportMsg *msg = (LogReportMsg *)buffer;
    msg->bufLen = strlen(log) + 1;
    strcpy_s(msg->buf, msg->bufLen, log); 
    MOCKER(ToolWrite).stubs().will(repeat(-1, 4)).then(returnValue((int32_t)msg->bufLen));
    errno = ENOSPC;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));    // ENOSPC: immediate early return
    errno = ENOSPC;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));    // ENOSPC: repeated, early return again
    ToolTimeval timeVal = { 0, 0 };
    ToolGetTimeOfDay(&timeVal, NULL);
    timeVal.tvSec += 15 * 60 + 1;
    MOCKER(ToolGetTimeOfDay).stubs().with(outBoundP(&timeVal), any()).will(returnValue(SYS_OK));
    errno = ENOSPC;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));    // ENOSPC: bypasses 15-min interval gate
    errno = ENOENT;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));    // non-ENOSPC: first-time log
    EXPECT_EQ(EN_OK, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));
    system("rm /tmp/msnpureport_stest/tmp");
    free(buffer);
}

// Verify that ENOSPC causes immediate early return without touching the 15-min interval gate,
// so that a subsequent non-ENOSPC error still fires on the "first time" path.
TEST_F(MsnpureportStest, WriteFileEnospc)
{
    int32_t paramNum = sizeof(FileAgeingParam) / sizeof(uint32_t);
    FileAgeingParam param = {0};
    uint32_t *item = (uint32_t*)&param;
    for (int32_t i = 0; i < paramNum; i++) {
        item[i] = 3;
    }
    system("mkdir -p /tmp/msnpureport_stest");
    EXPECT_EQ(EN_OK, MsnFileMgrInit(&param, "/tmp/msnpureport_stest"));

    const char *log = "test log";
    void *buffer = malloc(sizeof(LogReportMsg) + strlen(log) + 1);
    LogReportMsg *msg = (LogReportMsg *)buffer;
    msg->bufLen = strlen(log) + 1;
    strcpy_s(msg->buf, msg->bufLen, log);
    // 3 write failures then 1 success
    MOCKER(ToolWrite).stubs().will(repeat(-1, 3)).then(returnValue((int32_t)msg->bufLen));

    // ENOSPC call 1: must return EN_ERROR without entering time-interval gate
    errno = ENOSPC;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));
    // ENOSPC call 2: same immediate return — timeVal is still 0
    errno = ENOSPC;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));
    // Non-ENOSPC call: timeVal is still 0 because ENOSPC bypassed the gate,
    // so this must hit the "first time" log branch.
    errno = ENOENT;
    EXPECT_EQ(EN_ERROR, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));
    // Successful write after failures
    EXPECT_EQ(EN_OK, MsnFileMgrWriteData("/tmp/msnpureport_stest/tmp", msg));
    system("rm -f /tmp/msnpureport_stest/tmp");
    free(buffer);
}

// Verify that when disk free space < 10 MB at export entry, a warning is printed
// but the export flow continues normally.
TEST_F(MsnpureportStest, DiskSpaceWarningLow)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    struct statvfs lowStat;
    (void)memset(&lowStat, 0, sizeof(lowStat));
    lowStat.f_bsize  = 4096;     // 4 KB per block
    lowStat.f_bavail = 512;      // 512 blocks => 2 MB < 10 MB threshold
    MOCKER(statvfs).stubs().with(any(), outBoundP(&lowStat)).will(returnValue(0));
    char *argv[] = {"msnpureport", "report"};
    optind = 1;
    // Warning is printed but export should still complete successfully
    EXPECT_EQ(EN_OK, MsnTest(2, argv));
}

// Verify that when statvfs fails, the export entry point logs a warning
// without aborting the export.
TEST_F(MsnpureportStest, DiskSpaceWarningStatvfsFail)
{
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    MOCKER(statvfs).stubs().will(returnValue(-1));
    char *argv[] = {"msnpureport", "report"};
    optind = 1;
    // statvfs failure should not abort the export
    EXPECT_EQ(EN_OK, MsnTest(2, argv));
}

TEST_F(MsnpureportStest, MsnMkdir)
{
    system("mkdir -p /tmp/msnpureport_stest");
    EXPECT_EQ(EN_OK, MsnMkdir("/tmp/msnpureport_stest"));   // file access success

    MOCKER(mmAccess).stubs().will(returnValue(EN_ERROR));
    EXPECT_EQ(EN_OK, MsnMkdir("/tmp/msnpureport_stest"));   // file exist
    system("rm -r /tmp/msnpureport_stest");
}

TEST_F(MsnpureportStest, MsnUtilsIsPoolEnv)
{
    EXPECT_EQ(false, MsnIsPoolEnv());

    MOCKER(halGetDeviceInfo).stubs().will(invoke(halGetDeviceInfo_stub));
    EXPECT_EQ(false, MsnIsPoolEnv());
}