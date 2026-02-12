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

#include "comm_kernel_interface.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_vcm_host.h"
#include "dvpp_vmng.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "vmng_kernel_interface.h"

class TestDvppVcmHost : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
        // 清理全局变量g_dvpp_vcm_recv_cbs
        for (int i = 0; i < DVPP_VCM_MAXCMD; ++i) {
            g_dvpp_vcm_recv_cbs[i] = nullptr;
        }
    }

public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }
};


// UTGen生成测试用例唯一标识符: a3269666f3e44b0c88effc148898da7a
TEST_F(TestDvppVcmHost, TestDvppVcmRegisterMsgRecvCb_SRErr_CmdIndexExceedsMaxCmd) {
    // Given
    DVPP_VCM_RECV_F dummy_func = [](int, void*) -> int { return 0; };
    enum dvpp_vcm_cmd invalid_cmd = static_cast<enum dvpp_vcm_cmd>(DVPP_VCM_MAXCMD);

    // When
    int result = dvpp_vcm_register_msg_recv_cb(invalid_cmd, dummy_func);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 63eff0722fc5460c95bb95dcd466a1e2
TEST_F(TestDvppVcmHost, TestDvppVcmRegisterMsgRecvCb_SRErr_FuncIsNull) {
    // Given
    enum dvpp_vcm_cmd valid_cmd = DVPP_VCM_GEN_CMDLIST;

    // When
    int result = dvpp_vcm_register_msg_recv_cb(valid_cmd, nullptr);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 01856b45370d42789ea0794db22b5c08
TEST_F(TestDvppVcmHost, TestDvppVcmRegisterMsgRecvCb_SRegisterCallbackSuccessfully_ValidCmd_FuncProvided) {
    // Given
    enum dvpp_vcm_cmd valid_cmd = DVPP_VCM_GEN_CMDLIST;
    DVPP_VCM_RECV_F dummy_func = [](int, void*) -> int { return 0; };

    // When
    int result = dvpp_vcm_register_msg_recv_cb(valid_cmd, dummy_func);

    // Then
    EXPECT_EQ(result, 0);
    EXPECT_EQ(g_dvpp_vcm_recv_cbs[valid_cmd], dummy_func);
}


// UTGen生成测试用例唯一标识符: d1f57e9b3c354103bccf55a9d8ee70a9
TEST_F(TestDvppVcmHost, TestDvppVcmRegisterMsgRecvCb_SNotOverwriteExistingCallback_SameCmdRegisteredTwice) {
    // Given
    enum dvpp_vcm_cmd valid_cmd = DVPP_VCM_GEN_CMDLIST;
    DVPP_VCM_RECV_F func1 = [](int, void*) -> int { return 1; };
    DVPP_VCM_RECV_F func2 = [](int, void*) -> int { return 2; };

    // 第一次注册
    dvpp_vcm_register_msg_recv_cb(valid_cmd, func1);
    EXPECT_EQ(g_dvpp_vcm_recv_cbs[valid_cmd], func1);

    // When
    int result = dvpp_vcm_register_msg_recv_cb(valid_cmd, func2);

    // Then
    EXPECT_EQ(result, 0);
    EXPECT_EQ(g_dvpp_vcm_recv_cbs[valid_cmd], func2);
}


// UTGen生成测试用例唯一标识符: 05f3a5c313454b69a2fdcd75afe65043
TEST_F(TestDvppVcmHost, TestDvppVcmVpcRegisterClient_SRSuccess_RegisterClientSucceeds) {
    // Given
    MOCKER(vmngh_vpc_register_client_safety).stubs().will(returnValue(0));

    // When
    int32_t result = dvpp_vcm_vpc_register_client(1, 2);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: f11f845be78248c98653f5ae0abb7271
TEST_F(TestDvppVcmHost, TestDvppVcmVpcRegisterClient_SRError_RegisterClientFails) {
    // Given
    MOCKER(vmngh_vpc_register_client_safety).stubs().will(returnValue(-1));

    // When
    int32_t result = dvpp_vcm_vpc_register_client(3, 4);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: ad63e3bb6d4d4e56a2e25f92d1496ba0
TEST_F(TestDvppVcmHost, TestDvppVcmVpcRegisterClient_SLogError_RegisterClientFails) {
    // Given
    MOCKER(vmngh_vpc_register_client_safety).stubs().will(returnValue(-1));

    // When
    int32_t result = dvpp_vcm_vpc_register_client(5, 6);

    // Then
    // 注意：这里无法直接验证日志是否被打印，但可以通过mock验证函数是否被调用
    // 如果需要验证日志输出，可能需要更复杂的mock机制或替换日志函数
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 5567a8eae4b64deab4c86efb84808126
TEST_F(TestDvppVcmHost, TestDvppVcmVpcUnregisterClient_SRSuccess_UnregisterClientSucceeds) {
    // Given
    MOCKER(vmngh_vpc_unregister_client).stubs().will(returnValue(0));

    // When
    int32_t ret = dvpp_vcm_vpc_unregister_client(1, 2);

    // Then
    EXPECT_EQ(ret, 0);

    // Clean
    // 无需额外清理，因为mock已自动恢复
}


// UTGen生成测试用例唯一标识符: 783e6c5a3f024962b9c254cc992e4d58
TEST_F(TestDvppVcmHost, TestDvppVcmVpcUnregisterClient_SRError_UnregisterClientFails) {
    // Given
    MOCKER(vmngh_vpc_unregister_client).stubs().will(returnValue(-1));

    // When
    int32_t ret = dvpp_vcm_vpc_unregister_client(3, 4);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    // 无需额外清理，因为mock已自动恢复
}

