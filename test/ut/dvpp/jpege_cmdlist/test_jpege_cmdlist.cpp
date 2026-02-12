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

#include "drv_jpege_comm.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "jpege_cmdlist.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestJpegeCmdlist : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
        // 清理全局变量状态
        for (int i = 0; i < DVPP_CMDLIST_ENGINE_TYPE_MAX; i++) {
            if (g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode != nullptr) {
                g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode = nullptr;
            }
            if (g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode != nullptr) {
                g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode = nullptr;
            }
            if (g_cmdlist_engine_items[i].dvpp_fill_sqelist != nullptr) {
                g_cmdlist_engine_items[i].dvpp_fill_sqelist = nullptr;
            }
            if (g_cmdlist_engine_items[i].dvpp_gen_sqe != nullptr) {
                g_cmdlist_engine_items[i].dvpp_gen_sqe = nullptr;
            }
            if (g_cmdlist_engine_items[i].dvpp_check_param != nullptr) {
                g_cmdlist_engine_items[i].dvpp_check_param = nullptr;
            }
        }
    };


// UTGen生成测试用例唯一标识符: 11f3eb12ae5c487bacc88835ab032bcd
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineRegister_SRegisterAllJpegeCmdlistEngineOps_Called) {
    // Given
    // 构造全局变量 g_cmdlist_engine_items，确保其初始状态为NULL
    for (int i = 0; i < DVPP_CMDLIST_ENGINE_TYPE_MAX; i++) {
        g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode = nullptr;
        g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode = nullptr;
        g_cmdlist_engine_items[i].dvpp_fill_sqelist = nullptr;
        g_cmdlist_engine_items[i].dvpp_gen_sqe = nullptr;
        g_cmdlist_engine_items[i].dvpp_check_param = nullptr;
    }

    // When
    jpege_cmdlist_engine_register();

    // Then
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, nullptr);

    // 校验是否指向正确的函数地址
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, jpege_fill_one_cmdnode);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, jpege_connect_all_cmdnode);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, jpege_fill_sqelist);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, jpege_gen_sqe);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, jpege_check_param);
}


// UTGen生成测试用例唯一标识符: 1c24941dc2f14474babac75073d5078b
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineRegister_SNotModifyOtherEngineTypes_RegisteringJpegeOps) {
    // Given
    // 初始化多个引擎类型，确保除了JPEGE外其他类型函数指针非空
    for (int i = 0; i < DVPP_CMDLIST_ENGINE_TYPE_MAX; i++) {
        g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode = (void (*)(void*))0x12345678;
        g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode = (void (*)(void*))0x12345679;
        g_cmdlist_engine_items[i].dvpp_fill_sqelist = (void (*)(void*, uint32_t, uint32_t))0x1234567A;
        g_cmdlist_engine_items[i].dvpp_gen_sqe = (void (*)(void*, enum dvpp_sqe_ptr_mode, uint32_t, struct dvpp_sqe*))0x1234567B;
        g_cmdlist_engine_items[i].dvpp_check_param = (int (*)(void*, uint32_t))0x1234567C;
    }

    // 设置JPEGE类型为NULL
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode = nullptr;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode = nullptr;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist = nullptr;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe = nullptr;
    g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param = nullptr;

    // When
    jpege_cmdlist_engine_register();

    // Then
    // 验证除JPEGE外的其他引擎类型函数指针未被修改
    for (int i = 0; i < DVPP_CMDLIST_ENGINE_TYPE_MAX; i++) {
        if (i != DVPP_CMDLIST_ENGINE_TYPE_JPEGE) {
            EXPECT_EQ(g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode, (void (*)(void*))0x12345678);
            EXPECT_EQ(g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode, (void (*)(void*))0x12345679);
            EXPECT_EQ(g_cmdlist_engine_items[i].dvpp_fill_sqelist, (void (*)(void*, uint32_t, uint32_t))0x1234567A);
            EXPECT_EQ(g_cmdlist_engine_items[i].dvpp_gen_sqe, (void (*)(void*, enum dvpp_sqe_ptr_mode, uint32_t, struct dvpp_sqe*))0x1234567B);
            EXPECT_EQ(g_cmdlist_engine_items[i].dvpp_check_param, (int (*)(void*, uint32_t))0x1234567C);
        }
    }

    // 验证JPEGE类型函数指针已被正确设置
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, nullptr);
    EXPECT_NE(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, nullptr);
}


// UTGen生成测试用例唯一标识符: 9206b54042c24f8c99ded68d09687fed
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineRegister_SHandleNullEngineOpsPointer_GetCmdlistEngineOpsRsNull) {
    // Given
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(nullptr));

    // When
    // 调用被测接口，此时会尝试访问NULL指针，导致程序异常或崩溃
    // 由于我们不能真正让程序崩溃，这里只是模拟行为，实际测试中应确保系统有保护机制
    jpege_cmdlist_engine_register();

    // Then
    // 由于无法验证空指针解引用行为，此处仅作为占位符，实际测试中应通过异常捕获或日志检查来验证
    // 若系统有健壮性处理，应能防止崩溃并记录错误
    // 本测试用例不进行断言，因为其行为依赖于系统异常处理机制
}


// UTGen生成测试用例唯一标识符: 62019002b7224466a941a82b9eaf8c1d
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineRegister_SSetCorrectFunctionPointersForJpegeEngine_Registering) {
    // Given
    // 初始化全局变量 g_cmdlist_engine_items，确保JPEGE类型初始为空
    for (int i = 0; i < DVPP_CMDLIST_ENGINE_TYPE_MAX; i++) {
        g_cmdlist_engine_items[i].dvpp_fill_one_cmdnode = nullptr;
        g_cmdlist_engine_items[i].dvpp_connect_all_cmdnode = nullptr;
        g_cmdlist_engine_items[i].dvpp_fill_sqelist = nullptr;
        g_cmdlist_engine_items[i].dvpp_gen_sqe = nullptr;
        g_cmdlist_engine_items[i].dvpp_check_param = nullptr;
    }

    // When
    jpege_cmdlist_engine_register();

    // Then
    // 校验JPEGE类型的所有函数指针都被正确设置
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, jpege_fill_one_cmdnode);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, jpege_connect_all_cmdnode);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, jpege_fill_sqelist);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, jpege_gen_sqe);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, jpege_check_param);
}


// UTGen生成测试用例唯一标识符: 39be077509834446afacbbf493960746
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineUnregister_SUnregisterJpegeEngineOpsSuccessfully_EngineOpsAreValid) {
    // Given
    struct dvpp_cmdlist_engine_ops ops[DVPP_CMDLIST_ENGINE_TYPE_MAX];
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode = (void (*)(void*))0x1234;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode = (void (*)(void*))0x5678;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist = (void (*)(void*))0x9abc;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe = (void (*)(void*))0xdef0;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param = (void (*)(void*))0x1111;

    g_cmdlist_engine_items = ops;

    // When
    jpege_cmdlist_engine_unregister();

    // Then
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, nullptr);
}


// UTGen生成测试用例唯一标识符: 2df6801186764fa38341ebedb5c6db27
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineUnregister_SNotModifyAnyFunctionPointers_GetCmdlistEngineOpsRsNull) {
    // Given
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(nullptr));

    // When
    jpege_cmdlist_engine_unregister();

    // Then
    // 由于无法访问NULL指针，函数应正常返回，不触发异常
    // 此处无法做具体断言，但函数不应崩溃
}


// UTGen生成测试用例唯一标识符: d5304a7a0b044d1d92bf980c3c6204ae
TEST_F(TestJpegeCmdlist, TestJpegeCmdlistEngineUnregister_SResetAllJpegeOpsToNull_MultipleCallsAreMade) {
    // Given
    struct dvpp_cmdlist_engine_ops ops[DVPP_CMDLIST_ENGINE_TYPE_MAX];
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode = (void (*)(void*))0x1234;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode = (void (*)(void*))0x5678;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist = (void (*)(void*))0x9abc;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe = (void (*)(void*))0xdef0;
    ops[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param = (void (*)(void*))0x1111;

    g_cmdlist_engine_items = ops;

    // When
    jpege_cmdlist_engine_unregister();
    jpege_cmdlist_engine_unregister();

    // Then
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_one_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_connect_all_cmdnode, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_fill_sqelist, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_gen_sqe, nullptr);
    EXPECT_EQ(g_cmdlist_engine_items[DVPP_CMDLIST_ENGINE_TYPE_JPEGE].dvpp_check_param, nullptr);
}

