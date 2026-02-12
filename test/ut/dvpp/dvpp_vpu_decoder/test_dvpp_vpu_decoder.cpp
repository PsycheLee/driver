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

#include "drv_jpegd_comm.h"
#include "drv_jpege_comm.h"
#include "dvpp_vpu_decoder.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "pipeline_top.h"
#include "securec.h"

class TestDvppVpuDecoder : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 8aa8cb2b729e409fa15825ee1e46ca39
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderRegister_SRegisterAllVpuDecoderOps_DecoderOpsAreValid) {
    // Given
    // 构造一个有效的 dvpp_decoder_ops 数组
    static struct dvpp_decoder_ops g_dvpp_decoder_items_test[DVPP_PROTOCOL_MAX];
    g_dvpp_decoder_items = g_dvpp_decoder_items_test;

    // When
    dvpp_vpu_decoder_register();

    // Then
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_init_decoder, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_decode_args, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_batch_cnt, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt_of_batch, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_module_type, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_val, nullptr);
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_len, nullptr);

    // Clean
    // 恢复原始全局变量
    g_dvpp_decoder_items = g_dvpp_decoder_items_backup;
}


// UTGen生成测试用例唯一标识符: 117b5345233a4b51a254af998810ec68
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderRegister_SNotModifyDecoderOps_GetDecoderOpsRsNull) {
    // Given
    // Mock dvpp_get_decoder_ops 返回 NULL
    MOCKER(dvpp_get_decoder_ops).stubs().will(returnValue(nullptr));

    // When
    dvpp_vpu_decoder_register();

    // Then
    // 由于返回NULL，不会修改任何内容，也不会触发空指针解引用
    // 此处无法进一步验证，但程序不应崩溃

    // Clean
    // 恢复原始mock
    GlobalMockObject::reset();
}


// UTGen生成测试用例唯一标识符: 4269d49b4a784affa64a0603f6076483
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderRegister_SSetCorrectModuleType_DecoderModIsSet) {
    // Given
    static struct dvpp_decoder_ops g_dvpp_decoder_items_test[DVPP_PROTOCOL_MAX];
    g_dvpp_decoder_items = g_dvpp_decoder_items_test;

    // 构造一个 dvpp_vpu_decoder 实例
    dvpp_vpu_decoder decoder;
    decoder.mod = DVPP_MOD_TYPE_VPC;

    // When
    dvpp_vpu_decoder_register();

    // Then
    // 验证函数指针是否被正确设置
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_module_type, nullptr);

    // Clean
    g_dvpp_decoder_items = g_dvpp_decoder_items_backup;
}


// UTGen生成测试用例唯一标识符: 45d603f16b54422691234211d0a4ed03
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderRegister_SHandleDifferentModTypesInDataGetValue) {
    // Given
    static struct dvpp_decoder_ops g_dvpp_decoder_items_test[DVPP_PROTOCOL_MAX];
    g_dvpp_decoder_items = g_dvpp_decoder_items_test;

    // 构造一个 dvpp_vpu_decoder 实例
    dvpp_vpu_decoder decoder;
    decoder.mod = DVPP_MOD_TYPE_JPEGD;

    // When
    dvpp_vpu_decoder_register();

    // Then
    // 验证函数指针是否被正确设置
    ASSERT_NE(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_val, nullptr);

    // Clean
    g_dvpp_decoder_items = g_dvpp_decoder_items_backup;
}


// UTGen生成测试用例唯一标识符: d35e9216d39c45488690c1d62436f8fe
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderUnregister_SUnregisterAllDecoderOps_Called) {
    // Given
    struct dvpp_decoder_ops* original_ops = g_dvpp_decoder_items;
    // 构造一个非空的decoder_ops数组，确保DVPP_PROTOCOL_VPU索引处的函数指针不为NULL
    struct dvpp_decoder_ops test_ops[DVPP_PROTOCOL_MAX];
    for (int i = 0; i < DVPP_PROTOCOL_MAX; ++i) {
        test_ops[i].dvpp_init_decoder = (void (*)(void*))0x12345678;
        test_ops[i].dvpp_decode_args = (void (*)(void*))0x12345679;
        test_ops[i].dvpp_get_node_cnt = (int (*)(void*))0x1234567A;
        test_ops[i].dvpp_get_batch_cnt = (int (*)(void*))0x1234567B;
        test_ops[i].dvpp_get_node_cnt_of_batch = (int (*)(void*))0x1234567C;
        test_ops[i].dvpp_get_module_type = (int (*)(void*))0x1234567D;
        test_ops[i].dvpp_get_vpu_mod_val = (int (*)(void*))0x1234567E;
        test_ops[i].dvpp_get_vpu_mod_len = (int (*)(void*))0x1234567F;
    }
    g_dvpp_decoder_items = test_ops;

    // When
    dvpp_vpu_decoder_unregister();

    // Then
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_init_decoder, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_decode_args, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_batch_cnt, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt_of_batch, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_module_type, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_val, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_len, nullptr);

    // Clean
    g_dvpp_decoder_items = original_ops;
}


// UTGen生成测试用例唯一标识符: 1611c2515072436fb487e51367d98668
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderUnregister_SNotCrash_DecoderOpsIsNull) {
    // Given
    struct dvpp_decoder_ops* original_ops = g_dvpp_decoder_items;
    g_dvpp_decoder_items = nullptr;

    // When
    dvpp_vpu_decoder_unregister();

    // Then
    // 无断言，仅确保不崩溃

    // Clean
    g_dvpp_decoder_items = original_ops;
}


// UTGen生成测试用例唯一标识符: f633734b06564a8ba6a404237585fc7f
TEST_F(TestDvppVpuDecoder, TestDvppVpuDecoderUnregister_SResetSpecificVpuOpsToNull_Called) {
    // Given
    struct dvpp_decoder_ops* original_ops = g_dvpp_decoder_items;
    struct dvpp_decoder_ops test_ops[DVPP_PROTOCOL_MAX];
    // 初始化为非空值
    test_ops[DVPP_PROTOCOL_VPU].dvpp_init_decoder = (void (*)(void*))0x12345678;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_decode_args = (void (*)(void*))0x12345679;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt = (int (*)(void*))0x1234567A;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_batch_cnt = (int (*)(void*))0x1234567B;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt_of_batch = (int (*)(void*))0x1234567C;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_module_type = (int (*)(void*))0x1234567D;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_val = (int (*)(void*))0x1234567E;
    test_ops[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_len = (int (*)(void*))0x1234567F;
    g_dvpp_decoder_items = test_ops;

    // When
    dvpp_vpu_decoder_unregister();

    // Then
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_init_decoder, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_decode_args, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_batch_cnt, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_node_cnt_of_batch, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_module_type, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_val, nullptr);
    EXPECT_EQ(g_dvpp_decoder_items[DVPP_PROTOCOL_VPU].dvpp_get_vpu_mod_len, nullptr);

    // Clean
    g_dvpp_decoder_items = original_ops;
}

