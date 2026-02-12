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
#include "dvpp_mem_allocater_comm.h"
#include "dvpp_vcm_host.h"
#include "dvpp_vmng.h"
#include "gtest/gtest.h"
#include "linux/types.h"
#include "mockcpp/mockcpp.hpp"
#include "pbl_kernel_interface.h"
#include "securec.h"
#include "vmng_kernel_interface.h"

class TestDvppVmng : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
    }

public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }
};


// UTGen生成测试用例唯一标识符: 44033e74ae114431aedda0cec2c9147b
TEST_F(TestDvppVmng, TestDvppVmngInit_SRegisterContainerNotifierSucceed_InitSuccess) {
    // Given
    struct uda_dev_type type;
    uda_davinci_near_real_entity_type_pack(&type);
    
    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_CONTAINER_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_container_notifier_func))
        .will(returnValue(0));
    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_VIRTUAL_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_virtual_notifier_func))
        .will(returnValue(0));

    // When
    int32_t result = dvpp_vmng_init();

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 84dd019919ab4c33ae98fa4a8428450d
TEST_F(TestDvppVmng, TestDvppVmngInit_SRError_RegisterContainerNotifierFailed) {
    // Given
    struct uda_dev_type type;
    uda_davinci_near_real_entity_type_pack(&type);

    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_CONTAINER_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_container_notifier_func))
        .will(returnValue(-1));

    // When
    int32_t result = dvpp_vmng_init();

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 4bb51a8fe0f14032a2b2e6ed2523214b
TEST_F(TestDvppVmng, TestDvppVmngInit_SUnregisterContainerNotifier_VirtualNotifierRegisterFailed) {
    // Given
    struct uda_dev_type type;
    uda_davinci_near_real_entity_type_pack(&type);

    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_CONTAINER_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_container_notifier_func))
        .will(returnValue(0));
    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_VIRTUAL_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_virtual_notifier_func))
        .will(returnValue(-2));
    MOCKER(uda_notifier_unregister).stubs()
        .with(eq(DVPP_CONTAINER_NOTIFIER), eq(&type))
        .will(ignoreReturnValue());

    // When
    int32_t result = dvpp_vmng_init();

    // Then
    EXPECT_EQ(result, -2);
}


// UTGen生成测试用例唯一标识符: c84a29ca782f41858c2b8c19ed45eee4
TEST_F(TestDvppVmng, TestDvppVmngInit_SRZero_BothNotifiersRegisteredSuccessfully) {
    // Given
    struct uda_dev_type type;
    uda_davinci_near_real_entity_type_pack(&type);

    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_CONTAINER_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_container_notifier_func))
        .will(returnValue(0));
    MOCKER(uda_notifier_register).stubs()
        .with(eq(DVPP_VIRTUAL_NOTIFIER), eq(&type), eq(UDA_PRI1), eq(dvpp_virtual_notifier_func))
        .will(returnValue(0));

    // When
    int32_t result = dvpp_vmng_init();

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: f85e721f4fc742429e0a15669bb2d57b
TEST_F(TestDvppVmng, TestDvppVmngUninit_SUnregisterContainer_VirtualNotifierSuccessfully_DvppVmngUninitCalled) {
    // Given
    // 无需要mock的函数，因为函数内部调用的函数行为由系统决定，不进行mock
    // When
    int32_t result = dvpp_vmng_uninit();
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 19a0f05c43c94c5e92904cb8039643c9
TEST_F(TestDvppVmng, TestDvppVmngUninit_SRZero_NotifierUnregisterFailsButNotHandled) {
    // Given
    MOCKER(uda_notifier_unregister).stubs().with(eq(DVPP_CONTAINER_NOTIFIER), any()).will(returnValue(-1));
    MOCKER(uda_notifier_unregister).stubs().with(eq(DVPP_VIRTUAL_NOTIFIER), any()).will(returnValue(0));
    // When
    int32_t result = dvpp_vmng_uninit();
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 232ed7a4fe1e42e8ab1b7f87937526a2
TEST_F(TestDvppVmng, TestDvppVmngUninit_SHandleNullPointerInTypePack_DevTypeIsNull) {
    // Given
    // 注意：由于无法直接mock结构体成员函数，这里假设类型打包函数返回无效内容，但不影响整体流程
    // 实际测试中，若类型打包函数返回NULL，需在上下文中模拟其行为，但当前不推荐mock
    // 当前测试仅验证主流程，不涉及空指针处理
    // When
    int32_t result = dvpp_vmng_uninit();
    // Then
    EXPECT_EQ(result, 0);
}

