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

#include "dvpp_cmdlist_log.h"
#include "dvpp_decoder.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppDecoder : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
        // 清理全局变量状态
        g_dvpp_decoder_items[0].dvpp_decode_args = nullptr;
    }

public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }
};


// UTGen生成测试用例唯一标识符: baf60a7ef923426bb126f677f5d3e4c8
TEST_F(TestDvppDecoder, TestDvppDecodeArgs_SRSuccess_DecoderProtocolIsValid_DecodeArgsFuncExists) {
    // Given
    // 构造一个合法的 dvpp_decoder 实例
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x12345678; // 假设为有效指针
    
    // 设置全局数组中的函数指针为非空，模拟存在解码函数
    auto mock_func = [](void* dec) -> int32_t {
        return 0;
    };
    g_dvpp_decoder_items[0].dvpp_decode_args = mock_func;

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 174f126cb30b41c19b0e410e2b9be18d
TEST_F(TestDvppDecoder, TestDvppDecodeArgs_SRError_DecoderProtocolIsInvalid) {
    // Given
    // 构造一个非法协议的 dvpp_decoder 实例
    dvpp_decoder decoder;
    decoder.protocol = 999; // 假设超出数组范围
    decoder.decoder = (void*)0x12345678;

    // 不初始化 g_dvpp_decoder_items[999]，保持默认NULL

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    // 无需额外清理，因为未修改全局状态
}


// UTGen生成测试用例唯一标识符: ed96f7eb55ad44ab9bdff6daed5feed6
TEST_F(TestDvppDecoder, TestDvppDecodeArgs_SRError_DecodeArgsFunctionIsNull) {
    // Given
    // 构造一个合法协议的 dvpp_decoder 实例
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x12345678;

    // 显式将函数指针设为NULL
    g_dvpp_decoder_items[0].dvpp_decode_args = nullptr;

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 59ad5f9c92a8446bbbc8fd052038cadc
TEST_F(TestDvppDecoder, TestDvppGetBatchCnt_SRBatchCntFromDecoderItem_DecoderProtocolIsValid) {
    // Given
    // 构造一个有效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x12345678; // 模拟decoder句柄

    // 构造g_dvpp_decoder_items数组，设置第一个元素的函数指针
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = [](void* dec) -> uint16_t {
        return 42; // 模拟返回值
    };

    // When
    uint16_t result = dvpp_get_batch_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 42);
}


// UTGen生成测试用例唯一标识符: 8bcb8274aefc46cb8007b32c362fbe33
TEST_F(TestDvppDecoder, TestDvppGetBatchCnt_SROne_DecoderProtocolIsInvalidOrFunctionPtrIsNull) {
    // Given
    // 构造一个无效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 999; // 超出范围的协议号
    decoder.decoder = (void*)0x12345678;

    // 确保对应的函数指针为NULL
    g_dvpp_decoder_items[999].dvpp_get_batch_cnt = nullptr;

    // When
    uint16_t result = dvpp_get_batch_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 8c205c8664104ad9bd37905d706b96b6
TEST_F(TestDvppDecoder, TestDvppGetBatchCnt_SRCorrectValue_MultipleProtocolsAreUsed) {
    // Given
    // 构造两个decoder结构体，分别使用不同的协议
    dvpp_decoder decoder1, decoder2;
    decoder1.protocol = 0;
    decoder1.decoder = (void*)0x11111111;
    decoder2.protocol = 1;
    decoder2.decoder = (void*)0x22222222;

    // 设置不同协议的函数指针
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = [](void* dec) -> uint16_t {
        return 100;
    };
    g_dvpp_decoder_items[1].dvpp_get_batch_cnt = [](void* dec) -> uint16_t {
        return 200;
    };

    // When
    uint16_t result1 = dvpp_get_batch_cnt(&decoder1);
    uint16_t result2 = dvpp_get_batch_cnt(&decoder2);

    // Then
    EXPECT_EQ(result1, 100);
    EXPECT_EQ(result2, 200);
}


// UTGen生成测试用例唯一标识符: 5960d297df5c4823a74d869fce322c9f
TEST_F(TestDvppDecoder, TestDvppGetDecoderOps_SRGdvppDecoderItems_Called) {
    // Given
    // 假设g_dvpp_decoder_items已经被正确初始化为指向某个dvpp_decoder_ops结构体
    static dvpp_decoder_ops mock_ops;
    g_dvpp_decoder_items = &mock_ops;  // 设置全局变量

    // When
    dvpp_decoder_ops* result = dvpp_get_decoder_ops();

    // Then
    EXPECT_EQ(result, &mock_ops);

    // Clean
    g_dvpp_decoder_items = nullptr;  // 恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 442edeb693ee44d1ab7db53248eb0165
TEST_F(TestDvppDecoder, TestDvppGetDecoderOps_SRNullptr_GdvppDecoderItemsIsNull) {
    // Given
    g_dvpp_decoder_items = nullptr;  // 显式设置为空

    // When
    dvpp_decoder_ops* result = dvpp_get_decoder_ops();

    // Then
    EXPECT_EQ(result, nullptr);

    // Clean
    g_dvpp_decoder_items = nullptr;  // 确保恢复状态
}


// UTGen生成测试用例唯一标识符: 841d4bdada4942e1a405d7531edabc40
TEST_F(TestDvppDecoder, TestDvppGetModuleType_SRModuleType_DecoderProtocolIsValid_FunctionPointerExists) {
    // Given
    // 构造一个有效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // 初始化全局数组项，设置函数指针为一个模拟函数
    auto mock_func = [](void* dec) -> uint32_t {
        return 123;
    };
    g_dvpp_decoder_items[0].dvpp_get_module_type = mock_func;

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 123);
}


// UTGen生成测试用例唯一标识符: 9d7614cf6baf469e82a487ea5225841a
TEST_F(TestDvppDecoder, TestDvppGetModuleType_SRZero_DecoderProtocolIsInvalid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999;  // 假设超出数组范围
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // 确保该索引处没有设置有效的函数指针
    g_dvpp_decoder_items[999].dvpp_get_module_type = nullptr;

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 058732c6b73b4205908b30a534f8d965
TEST_F(TestDvppDecoder, TestDvppGetModuleType_SRZero_FunctionPointerIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // 显式设置函数指针为NULL
    g_dvpp_decoder_items[0].dvpp_get_module_type = nullptr;

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: d42ca1e6cc4f495a83248f3f16416c09
TEST_F(TestDvppDecoder, TestDvppGetNodeCnt_SRNodeCount_DecoderProtocolIsValid_FuncPtrNotNull) {
    // Given
    // 构造一个有效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // 设置全局数组项，使其函数指针指向一个模拟函数
    auto mock_func = [](void* dec) -> uint16_t {
        return 5;
    };
    g_dvpp_decoder_items[0].dvpp_get_node_cnt = mock_func;

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 5);
}


// UTGen生成测试用例唯一标识符: cdd7a1583b83481689fb2e2a0477d633
TEST_F(TestDvppDecoder, TestDvppGetNodeCnt_SRZero_DecoderProtocolIsInvalid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = -1;  // 无效协议
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: c3bccd6724294e10b7c24139f94b063a
TEST_F(TestDvppDecoder, TestDvppGetNodeCnt_SRZero_FuncPtrIsNullForValidProtocol) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x1234);

    // 显式将函数指针设为NULL
    g_dvpp_decoder_items[0].dvpp_get_node_cnt = nullptr;

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: e9d3f27637b24e2a995c22ebbd400813
TEST_F(TestDvppDecoder, TestDvppGetNodeCntOfBatch_SRZero_DecoderProtocolIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;  // 无效协议
    decoder.decoder = reinterpret_cast<void*>(0x1234);  // 任意非空指针
    
    // 设置全局函数指针为 NULL
    g_dvpp_decoder_items[0].dvpp_get_node_cnt_of_batch = nullptr;
    
    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 5);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 9e78f4a932494b92a2a43d72516041d4
TEST_F(TestDvppDecoder, TestDvppGetNodeCntOfBatch_SRExpectedValue_DecoderProtocolIsValid_FuncPtrNotNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 1;  // 有效协议
    decoder.decoder = reinterpret_cast<void*>(0x5678);  // 任意非空指针
    
    // 定义一个桩函数返回 42
    auto stub_func = [](void* dec, uint32_t idx) -> uint16_t {
        return 42;
    };
    
    // 直接赋值函数指针
    g_dvpp_decoder_items[1].dvpp_get_node_cnt_of_batch = stub_func;
    
    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 10);
    
    // Then
    EXPECT_EQ(result, 42);
}


// UTGen生成测试用例唯一标识符: 95987ca4676e469d964ca4fbe8a48edc
TEST_F(TestDvppDecoder, TestDvppGetNodeCntOfBatch_SRZero_DecoderProtocolIsOutOfBounds) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999;  // 超出范围
    decoder.decoder = reinterpret_cast<void*>(0x9abc);  // 任意非空指针
    
    // 假设 g_dvpp_decoder_items[999] 未初始化或函数指针为 NULL
    // 不需要特别设置，因为访问越界会直接返回 0
    
    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 0);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: e8d41d030234491b8c05233621b3ec82
TEST_F(TestDvppDecoder, TestDvppGetNodeCntOfBatch_SRZero_FuncPtrIsNullButProtocolValid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 2;  // 有效协议
    decoder.decoder = reinterpret_cast<void*>(0xdef0);  // 任意非空指针
    
    // 显式设置函数指针为 NULL
    g_dvpp_decoder_items[2].dvpp_get_node_cnt_of_batch = nullptr;
    
    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 7);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 5c4b7f323b1b4d8b917f22b7a3d28a48
TEST_F(TestDvppDecoder, TestDvppGetVpuModVal_SRNullPtr_DecoderProtocolNotSupported) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999;  // 一个未注册的协议号
    decoder.decoder = reinterpret_cast<void*>(0x12345678);  // 任意非空指针
    
    // 确保 g_dvpp_decoder_items[999] 的 dvpp_get_vpu_mod_val 为 NULL
    g_dvpp_decoder_items[999].dvpp_get_vpu_mod_val = nullptr;
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, 0, 0);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 9814661602964fbaa148f9c14897ab4f
TEST_F(TestDvppDecoder, TestDvppGetVpuModVal_SRValidPointer_DecoderProtocolSupported_FuncPtrNotNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;  // 已注册的协议号
    decoder.decoder = reinterpret_cast<void*>(0x12345678);  // 任意非空指针
    
    // 设置函数指针为一个模拟函数
    g_dvpp_decoder_items[0].dvpp_get_vpu_mod_val = [](void* dec, uint32_t idx, uint32_t typ) -> void* {
        return reinterpret_cast<void*>(0x87654321);  // 返回特定值
    };
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, 1, 2);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result, reinterpret_cast<void*>(0x87654321));
}


// UTGen生成测试用例唯一标识符: 5eb7d8c5e0954fbf837a9c9caa852151
TEST_F(TestDvppDecoder, TestDvppGetVpuModVal_SRNullPtr_FuncPtrIsNullInTable) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 1;  // 已注册的协议号
    decoder.decoder = reinterpret_cast<void*>(0x12345678);  // 任意非空指针
    
    // 显式设置函数指针为 NULL
    g_dvpp_decoder_items[1].dvpp_get_vpu_mod_val = nullptr;
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, 3, 4);
    
    // Then
    EXPECT_EQ(result, nullptr);
}

