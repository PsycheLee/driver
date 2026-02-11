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
#include "msnpureport_common.h"
#include "msnpureport_report.h"
#include "msnpureport_options_old.h"
#include "msnpureport_print.h"
#include "bbox_dump_lib.h"

extern "C" {
#include "securec.h"
#include "mmpa_api.h"
#include "msn_operate_log_level.h"
#include "ascend_hal.h"
#include "log_level.h"
#include "msnpureport_stub.h"
#include "errno.h"

extern int MsnTest(int argc, char **argv);
extern int GetOptions(int argc, char **argv, ArgInfo *opts);
extern int RequestHandle(const ArgInfo *argInfo);
extern int InitArgInfoLevel(ArgInfo *opts, const char *optarg);
extern void OptionsUsage(void);
extern int GetHelpInfo(ArgInfo *opts);
extern int InitArgInfoLevelByNoParameterOption(ArgInfo *opts);
extern int CreateLogRootPath();
extern bool MsnIsDockerEnv(void);
extern bool IsHaveExecPermission(void);
extern int SetDockerFlag(ArgInfo *opts);
extern int32_t SyncDeviceLog(const struct BboxDumpOpt *opt, int32_t logType);
}

using namespace std;
using namespace testing;

class MsnpureportMain : public testing::Test
{
    protected:
        static void SetUpTestCase()
        {
            cout << "msnpureport_main SetUP" <<endl;
            system("mkdir -p " PATH_ROOT);
            chdir(PATH_ROOT);
        }
        static void TearDownTestCase()
        {
            cout << "msnpureport_main TearDown" << endl;
        }
        virtual void SetUp()
        {
            optind = 1;
            MOCKER(dlopen).stubs().will(invoke(DlopenStub));
            MOCKER(dlsym).stubs().will(invoke(DlsymStub));
            MOCKER(dlclose).stubs().will(returnValue(0));
            cout << "a test SetUP" << endl;
        }
        virtual void TearDown()
        {
            system("rm -rf " PATH_ROOT "/*");
            cout << "a test TearDown" << endl;
        }
};

TEST_F(MsnpureportMain, test)
{
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "--docker"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(2, argv));
    char *argv1[] = {"msnpureport"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(1, argv1));
    char *argv2[] = {"msnpureport", "-a"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(2, argv2));
    char *argv3[] = {"msnpureport", "-f"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(2, argv3));
    char *argv4[] = {"msnpureport", "-t", "0"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv4));
    char *argv5[] = {"msnpureport", "-t", "1"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv5));
    char *argv6[] = {"msnpureport", "-t", "2"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv6));
    char *argv7[] = {"msnpureport", "-t", "3"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv7));
    char *argv8[] = {"msnpureport", "-r"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(2, argv8));
    char *argv9[] = {"msnpureport", "-d", "0"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv9));
    char *argv10[] = {"msnpureport", "-d", "1"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv10));

    char *argv11[] = {"msnpureport", "report", "-t", "4"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(4, argv11));
    char *argv12[] = {"msnpureport", "-t", "4"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv12));
    char *argv13[] = {"msnpureport", "-g", "info", "test"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(4, argv13));
    char *argv14[] = {"msnpureport", "-t", "5"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv14));
    char *argv15[] = {"msnpureport", "-t", "6"};
    optind = 1;
    EXPECT_EQ(EN_ERROR, MsnTest(3, argv15));
}

TEST_F(MsnpureportMain, SetLogLevelOld)
{
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport", "-g", "info"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv));
    char *argv1[] = {"msnpureport", "-g", "info"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv1));
    char *argv2[] = {"msnpureport", "-e", "enable"};
    optind = 1;
    EXPECT_EQ(EN_OK, MsnTest(3, argv2));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetHelpInfo1)
{
    ArgInfo argInfo;
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    EXPECT_EQ(EN_INVALID_PARAM, GetHelpInfo(&argInfo));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test1)
{
    MOCKER(mmGetTimeOfDay).stubs().will(returnValue(EN_ERROR));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test2)
{
    MOCKER(mmLocalTimeR).stubs().will(returnValue(EN_ERROR));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test3)
{
    MOCKER(calloc).stubs().will(returnValue((void *)NULL));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test4)
{
    MOCKER(mmGetCwd).stubs().will(returnValue(EN_ERROR));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, CreateLogRootPathFailed)
{
    MOCKER(vsprintf_s).stubs().will(returnValue(-1));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test6)
{
    MOCKER(mmAccess).stubs().will(returnValue(EN_ERROR));
    MOCKER(mmMkdir).stubs().will(returnValue(EN_ERROR));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, drvGetDevNumFailed)
{
    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(drvGetDevNum).stubs().will(returnValue(1));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, drvGetDevIDsFailed)
{
    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(drvGetDevIDs).stubs().will(returnValue(1));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test10)
{
    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_OK, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, drvDeviceGetPhyIdByIndexFailed)
{
    unsigned int devNum = 4;
    unsigned int ids[64] = { 0 };
    ids[0] = 65;

    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum)).will(returnValue(EN_OK));
    MOCKER(drvGetDevIDs).stubs().with(outBoundP(ids), any()).will(returnValue(EN_OK));
    MOCKER(drvDeviceGetPhyIdByIndex).stubs().will(returnValue(1)).then(returnValue(0));
    MOCKER(halGetDeviceInfo).stubs().will(returnValue(1)).then(returnValue(0));
    MOCKER(mmCreateTaskWithThreadAttr).stubs().will(returnValue(EN_ERROR));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test12)
{
    unsigned int devNum = 1;
    unsigned int ids[64] = { 0 };

    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(drvGetDevNum).stubs().with(outBoundP(&devNum)).will(returnValue(EN_OK));
    MOCKER(drvGetDevIDs).stubs().with(outBoundP(ids), any()).will(returnValue(EN_OK));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_OK, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test_ExportFilesInDockerWithoutOperation)
{
    // export files in docker, but not use "--docker"
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(true));
    char *argv[] = {"msnpureport"};
    EXPECT_EQ(EN_ERROR, MsnTest(1, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, test_ExportFilesInVirtualDocker)
{
    // export files in virtual docker, get physical id from driver will failed
    MOCKER(drvDeviceGetPhyIdByIndex).stubs().will(returnValue(1));

    char *argv[2] = { "msnpureport", "--docker"};
    MOCKER(mmAccess).stubs().will(returnValue(EN_OK));
    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(true));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(true));
    EXPECT_EQ(EN_ERROR, MsnTest(2, argv));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());
    
    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};
    MOCKER(mmGetOptLong).stubs().will(invoke(getopt_long));

    char *argv[5] = { "msnpureport", "-d", "1", "-g", "info:FMK" };
    EXPECT_EQ(EN_ERROR, GetOptions(5, argv, &opts));
    MOCKER(mmGetOptLong).stubs().will(returnValue(-1));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions1)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};

    MOCKER(mmGetOptLong).stubs().will(returnValue(109));
    //MOCKER(mmGetOptLong).stubs().will(invoke(getopt_long));
    char *argv2[3] = { "msnpureport", "-m", "info" };
    EXPECT_EQ(EN_ERROR, GetOptions(3, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions2)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};

    MOCKER(mmGetOptLong).stubs().will(returnValue(109));
    //MOCKER(mmGetOptLong).stubs().will(invoke(getopt_long));
    char *argv2[3] = { "msnpureport", "-m", "info:FMK" };
    EXPECT_EQ(EN_ERROR, GetOptions(3, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions3)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, 0};
    MOCKER(mmGetOptLong).stubs().will(returnValue(101));
    //MOCKER(mmGetOptLong).stubs().will(invoke(getopt_long));
    char *argv2[3] = { "msnpureport", "-e", "hahha" };
    EXPECT_EQ(EN_ERROR, GetOptions(3, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions4)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};
    MOCKER(mmGetOptLong).stubs().will(returnValue(101));
    //MOCKER(mmGetOptLong).stubs().will(invoke(getopt_long));
    char *argv2[4] = { "msnpureport", "-r" , "-d", "1111111"};
    EXPECT_EQ(EN_ERROR, GetOptions(4, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions5)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};
    MOCKER(mmGetOptLong).stubs().will(returnValue(101));
    MOCKER(InitArgInfoLevelByNoParameterOption).stubs().will(returnValue(EN_OK));
    char *argv2[3] = { "msnpureport", "-f", "-r"};
    EXPECT_EQ(EN_ERROR, GetOptions(2, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions6)
{
    EXPECT_EQ(EN_ERROR, GetOptions(0, NULL, NULL));
    GlobalMockObject::reset();
    OptionsUsage();
    MOCKER(OptionsUsage).stubs().will(ignoreReturnValue());

    ArgInfo opts = {INVALID_CMD, (uint32_t)INVALID_TYPE, 0, 0, -1, 0, false, {0}};
    MOCKER(mmGetOptLong).stubs().will(returnValue(101));
    MOCKER(InitArgInfoLevelByNoParameterOption).stubs().will(returnValue(EN_ERROR));
    char *argv2[3] = { "msnpureport", "-f", "-r"};
    EXPECT_EQ(EN_ERROR, GetOptions(3, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, GetOptions7)
{
    GlobalMockObject::reset();
    ArgInfo opts;
    optind = 1;
    char *argv2[3] = { "msnpureport", "-t", "1" };
    EXPECT_EQ(EN_ERROR, GetOptions(3, argv2, &opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, RequestHandle)
{
    ArgInfo opts;
    char a[40] = "FMK:INFO";
    int32_t ret = sprintf_s(opts.value, MAX_VALUE_STR_LEN, "SetLogLevel(%d)[%s]", LOGLEVEL_MODULE, a);
    opts.deviceId = 0;
    MOCKER(MsnOperateDeviceLogLevel)
        .stubs()
        .will(returnValue(0))
        .then(returnValue(-1));
    EXPECT_EQ(EN_OK, RequestHandle(&opts));
    EXPECT_EQ(EN_ERROR, RequestHandle(&opts));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, SyncDeviceLogFailedInDocker)
{
    struct BboxDumpOpt bboxDumpOpt;
    bboxDumpOpt.force = false;
    int logType = 0;

    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(true));
    EXPECT_EQ(EN_ERROR, SyncDeviceLog(&bboxDumpOpt, logType));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, SyncDeviceLogFailedNoPermission)
{
    struct BboxDumpOpt bboxDumpOpt;
    bboxDumpOpt.force = false;
    int logType = 0;

    MOCKER(MsnIsDockerEnv).stubs().will(returnValue(false));
    MOCKER(IsHaveExecPermission).stubs().will(returnValue(false));
    EXPECT_EQ(EN_ERROR, SyncDeviceLog(&bboxDumpOpt, logType));
    GlobalMockObject::reset();
}

TEST_F(MsnpureportMain, SetDockerFlag)
{
    ArgInfo opts;
    MOCKER(MsnIsDockerEnv).stubs()
        .will(returnValue(true))
        .then(returnValue(false));
    EXPECT_EQ(EN_OK, SetDockerFlag(&opts));
    EXPECT_EQ(EN_ERROR, SetDockerFlag(&opts));
    GlobalMockObject::reset();
}
