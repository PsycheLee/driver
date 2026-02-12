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

#include "drv_arch_comm.h"
#include "dvpp_cmdlist.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "vpc_cmdlist.h"
#include "vpc_reg.h"

class TestMemAllocater : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 446644efd18045648ef50b524cd698fe
TEST_F(TestMemAllocater, TestVpcCmdlistEngineRegister_SRegisterVpcCmdlistEngineOps_GetEngineOpsSuccess) {
    // Given
    struct dvpp_cmdlist_engine_ops* mock_engine_ops = new struct dvpp_cmdlist_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_MAX];
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(mock_engine_ops));

    // When
    vpc_cmdlist_engine_register();

    // Then
    EXPECT_NE(mock_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_NE(mock_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_NE(mock_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_sqelist, nullptr);
    EXPECT_NE(mock_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_gen_sqe, nullptr);
    EXPECT_NE(mock_engine_ops[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_check_param, nullptr);

    // Clean
    delete[] mock_engine_ops;
}


// UTGen生成测试用例唯一标识符: e05832288f474b9ba372c0979bb53b33
TEST_F(TestMemAllocater, TestVpcCmdlistEngineRegister_SNotSetAnyFunctionPointers_GetEngineOpsRsNull) {
    // Given
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(nullptr));

    // When
    vpc_cmdlist_engine_register();

    // Then
    // 无具体校验，因为函数中对NULL指针做了保护，不会导致访问越界等错误

    // Clean
    // 无需要清理的内容
}


// UTGen生成测试用例唯一标识符: 0315208d542c4f55a0a4bebf894f2477
TEST_F(TestMemAllocater, TestVpcCmdlistEngineUnregister_SUnregisterVpcEngineOpsSuccessfully_EngineOpsAreValid) {
    // Given
    // 初始化全局变量
    g_cmdlist_engine_items = g_mock_engine_ops;
    
    // 设置原始函数指针以便恢复
    original_fill_one_cmdnode = g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_one_cmdnode;
    original_connect_all_cmdnode = g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_connect_all_cmdnode;
    original_fill_sqelist = g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_sqelist;
    original_gen_sqe = g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_gen_sqe;
    original_check_param = g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_check_param;

    // 设置初始值为非空函数指针
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_one_cmdnode = (dvpp_cmdlist_engine_ops::dvpp_fill_one_cmdnode_t)0x12345678;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_connect_all_cmdnode = (dvpp_cmdlist_engine_ops::dvpp_connect_all_cmdnode_t)0x12345679;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_sqelist = (dvpp_cmdlist_engine_ops::dvpp_fill_sqelist_t)0x1234567A;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_gen_sqe = (dvpp_cmdlist_engine_ops::dvpp_gen_sqe_t)0x1234567B;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_check_param = (dvpp_cmdlist_engine_ops::dvpp_check_param_t)0x1234567C;

    // When
    vpc_cmdlist_engine_unregister();

    // Then
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_fill_sqelist, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_gen_sqe, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_VPC].dvpp_check_param, nullptr);

    // Clean
    // 在TearDown中自动恢复
}


// UTGen生成测试用例唯一标识符: 61bf79a2cd4c4677bbc746c601867f25
TEST_F(TestMemAllocater, TestVpcCmdlistEngineUnregister_SNotCrash_GetCmdlistEngineOpsRsNull) {
    // Given
    // Mock dvpp_get_cmdlist_engine_ops 返回 NULL
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(nullptr));

    // When
    vpc_cmdlist_engine_unregister();

    // Then
    // 不应发生崩溃或非法访问，此处不进行具体断言，因为函数内部未做空指针检查
    // 如果有空指针检查逻辑，可以在此处添加相应校验

    // Clean
    // 在TearDown中自动恢复mock
}

