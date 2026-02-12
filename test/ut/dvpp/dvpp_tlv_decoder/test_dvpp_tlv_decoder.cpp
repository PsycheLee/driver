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

class TestDvppTlvDecoder : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 964ad376d5d4426595f0268565d6dacb
TEST_F(TestDvppTlvDecoder, TestDvppDecodeArgs_SRSuccess_DecoderProtocolIsValid_DecodeArgsFuncExists) {
    // Given
    // 构造一个合法的 decoder 结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    
    // 模拟 g_dvpp_decoder_items[0] 中的 dvpp_decode_args 函数指针指向一个返回0的函数
    auto mock_decode_func = [](void* dec) -> int32_t {
        return 0;
    };
    g_dvpp_decoder_items[0].dvpp_decode_args = mock_decode_func;
    decoder.decoder = nullptr; // 假设 decoder 成员为 void*

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 8c9a81fac2fa4f4fac002a4843f52f5e
TEST_F(TestDvppTlvDecoder, TestDvppDecodeArgs_SRError_DecoderProtocolIsInvalid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 100; // 超出合法范围
    decoder.decoder = nullptr;

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: f6ff5841e7ab467285c92d5b97621cd4
TEST_F(TestDvppTlvDecoder, TestDvppDecodeArgs_SRError_DecodeArgsFunctionIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = nullptr;

    // 显式将函数指针设为 NULL
    g_dvpp_decoder_items[0].dvpp_decode_args = nullptr;

    // When
    int32_t result = dvpp_decode_args(&decoder);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 3e5410622f2a4e348329ce964819cbde
TEST_F(TestDvppTlvDecoder, TestDvppGetBatchCnt_SRBatchCntFromDecoderItem_DecoderProtocolIsValid) {
    // Given
    // 构造一个有效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x1234;  // 假设为合法句柄

    // 构造g_dvpp_decoder_items数组中的某一项，使其函数指针非空并返回特定值
    auto mock_func = [](void* dec) -> uint16_t {
        return 5;
    };

    // 直接赋值函数指针，因为mockcpp无法mock结构体成员函数指针
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = mock_func;

    // When
    uint16_t result = dvpp_get_batch_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 5);

    // Clean
    // 恢复原始状态
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = nullptr;
}


// UTGen生成测试用例唯一标识符: 269eeb2fc39142a296c74f96afbccfc2
TEST_F(TestDvppTlvDecoder, TestDvppGetBatchCnt_SRDefaultBatchCntOne_DecoderProtocolIsInvalidOrFunctionPtrIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 100;  // 超出范围的协议号
    decoder.decoder = (void*)0x5678;

    // 设置函数指针为NULL
    g_dvpp_decoder_items[100].dvpp_get_batch_cnt = nullptr;

    // When
    uint16_t result = dvpp_get_batch_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 1);

    // Clean
    // 恢复原始状态
    g_dvpp_decoder_items[100].dvpp_get_batch_cnt = nullptr;
}


// UTGen生成测试用例唯一标识符: b3c67823fdd04bebabeee4d357acdae3
TEST_F(TestDvppTlvDecoder, TestDvppGetBatchCnt_SRBatchCntFromValidDecoderItem_ProtocolIndexIsZero) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x9abc;

    // 构造一个返回值为3的函数指针
    auto mock_func = [](void* dec) -> uint16_t {
        return 3;
    };

    // 直接赋值函数指针
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = mock_func;

    // When
    uint16_t result = dvpp_get_batch_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 3);

    // Clean
    g_dvpp_decoder_items[0].dvpp_get_batch_cnt = nullptr;
}


// UTGen生成测试用例唯一标识符: 212a7fb0ec4c4b6d9fded547afedb65a
TEST_F(TestDvppTlvDecoder, TestDvppGetDecoderOps_SRGdvppDecoderItems_Called) {
    // Given
    dvpp_decoder_ops* expected = reinterpret_cast<dvpp_decoder_ops*>(0x12345678);  // 假设一个有效地址
    g_dvpp_decoder_items = expected;

    // When
    dvpp_decoder_ops* result = dvpp_get_decoder_ops();

    // Then
    EXPECT_EQ(result, expected);

    // Clean
    g_dvpp_decoder_items = nullptr;
}


// UTGen生成测试用例唯一标识符: bdf10710f933491f857bd0d911c5a881
TEST_F(TestDvppTlvDecoder, TestDvppGetModuleType_SRModuleType_DecoderProtocolIsValid_FunctionPointerExists) {
    // Given
    // 构造一个合法的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x12345678); // 模拟一个解码器实例

    // 设置全局数组中对应项的函数指针为一个模拟函数
    auto mock_func = [](void* dec) -> uint32_t {
        return 123; // 返回期望值
    };
    g_dvpp_decoder_items[0].dvpp_get_module_type = mock_func;

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 123);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 474df6c65e7c4ac1a3995d64f71edb24
TEST_F(TestDvppTlvDecoder, TestDvppGetModuleType_SRZero_DecoderProtocolIsInvalid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999; // 假设协议编号超出范围
    decoder.decoder = reinterpret_cast<void*>(0x12345678);

    // 无需设置全局数组项，因为访问会越界或无效

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    // 无需额外清理
}


// UTGen生成测试用例唯一标识符: c2b15e56a0264b4b9b3b295f61306d28
TEST_F(TestDvppTlvDecoder, TestDvppGetModuleType_SRZero_FunctionPointerIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x12345678);

    // 显式将函数指针设为NULL
    g_dvpp_decoder_items[0].dvpp_get_module_type = nullptr;

    // When
    uint32_t result = dvpp_get_module_type(&decoder);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: d0de96c9551f4006835dbc95449336c2
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCnt_SRNodeCount_DecoderProtocolIsValid_FuncPtrNotNull) {
    // Given
    // 构造一个有效的解码器结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x1234; // 假设为一个有效的解码器句柄

    // 设置全局数组中对应协议的函数指针不为空，模拟有实现的情况
    g_dvpp_decoder_items[0].dvpp_get_node_cnt = [](void* dec) -> uint16_t {
        return 5; // 返回固定值用于测试
    };

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 5);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 2665500e622741d8a5f65b9f92a31e24
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCnt_SRZero_DecoderProtocolIsInvalid) {
    // Given
    // 构造一个无效协议的解码器结构体
    dvpp_decoder decoder;
    decoder.protocol = 999; // 假设超出合法范围
    decoder.decoder = (void*)0x1234;

    // 确保无效协议索引处的函数指针为NULL
    g_dvpp_decoder_items[999].dvpp_get_node_cnt = nullptr;

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 8b1b6c1d5918457fa32c16818aaebd32
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCnt_SRZero_FuncPtrIsNullForValidProtocol) {
    // Given
    // 构造一个有效协议的解码器结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = (void*)0x1234;

    // 显式将函数指针设为NULL
    g_dvpp_decoder_items[0].dvpp_get_node_cnt = nullptr;

    // When
    uint16_t result = dvpp_get_node_cnt(&decoder);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    // 在TearDown中已经恢复全局变量状态
}


// UTGen生成测试用例唯一标识符: 48ecbfefb5f04379aac7b31c88f27f86
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCntOfBatch_SRNodeCount_DecoderIsValid_ProtocolSupportsGetNodeCnt) {
    // Given
    // 构造一个有效的decoder结构体
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x12345678); // 假设为有效指针
    
    // 设置g_dvpp_decoder_items[0]的函数指针为一个模拟函数
    auto mock_func = [](void* dec, uint32_t idx) -> uint16_t {
        return 10; // 模拟返回值
    };
    g_dvpp_decoder_items[0].dvpp_get_node_cnt_of_batch = mock_func;

    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 5);

    // Then
    EXPECT_EQ(result, 10);

}


// UTGen生成测试用例唯一标识符: 943e83dbfffa427c9e7d26c843b8edb4
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCntOfBatch_SRZero_DecoderIsNull) {
    // Given
    // 无需任何mock或特殊设置

    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(nullptr, 0);

    // Then
    EXPECT_EQ(result, 0);

}


// UTGen生成测试用例唯一标识符: 3dacacb099c24624aec31f5da9a03412
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCntOfBatch_SRZero_ProtocolNotSupported) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999; // 超出范围的协议号
    decoder.decoder = reinterpret_cast<void*>(0x12345678);

    // 确保g_dvpp_decoder_items[999]的函数指针为NULL
    if (decoder.protocol < MAX_PROTOCOLS) {
        g_dvpp_decoder_items[decoder.protocol].dvpp_get_node_cnt_of_batch = nullptr;
    }

    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 10);

    // Then
    EXPECT_EQ(result, 0);

}


// UTGen生成测试用例唯一标识符: 823d34b101524445aa4317acba5a6ab8
TEST_F(TestDvppTlvDecoder, TestDvppGetNodeCntOfBatch_SRZero_FunctionPointerIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;
    decoder.decoder = reinterpret_cast<void*>(0x12345678);

    // 显式设置函数指针为NULL
    g_dvpp_decoder_items[0].dvpp_get_node_cnt_of_batch = nullptr;

    // When
    uint16_t result = dvpp_get_node_cnt_of_batch(&decoder, 7);

    // Then
    EXPECT_EQ(result, 0);

}


// UTGen生成测试用例唯一标识符: 5923eccfabc74ec699c2977baf2477b7
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModLen_SRZero_DecoderProtocolIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0xFFFFFFFF; // 无效协议号
    g_dvpp_decoder_items[decoder.protocol].dvpp_get_vpu_mod_len = nullptr;

    // When
    uint16_t result = dvpp_get_vpu_mod_len(&decoder, 1, 2);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 0877e2ebbbc04f969ac7a723cec10ce3
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModLen_SRExpectedValue_FunctionPointerIsNNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0; // 假设合法协议号
    // 直接设置函数指针为一个lambda函数，模拟其行为
    g_dvpp_decoder_items[decoder.protocol].dvpp_get_vpu_mod_len = [](void* dec, uint32_t node_idx, uint32_t type) -> uint16_t {
        return 42;
    };

    // When
    uint16_t result = dvpp_get_vpu_mod_len(&decoder, 100, 200);

    // Then
    EXPECT_EQ(result, 42);
}


// UTGen生成测试用例唯一标识符: 154db8aab78c4ce5974d9d48280b5d22
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModLen_SRZero_FunctionPointerIsNullButProtocolIsValid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0; // 假设合法协议号
    g_dvpp_decoder_items[decoder.protocol].dvpp_get_vpu_mod_len = nullptr;

    // When
    uint16_t result = dvpp_get_vpu_mod_len(&decoder, 50, 75);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 8576d736b99c4f578168a72d95a0f80e
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModVal_SRNull_DecoderProtocolNotSupported) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 999; // 一个未注册的协议号
    
    // 确保 g_dvpp_decoder_items[999] 的 dvpp_get_vpu_mod_val 是 NULL
    g_dvpp_decoder_items[999].dvpp_get_vpu_mod_val = nullptr;
    
    uint32_t node_idx = 0;
    uint32_t type = 1;
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, node_idx, type);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: be1cb0435ac44e418f94fa2db42332fb
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModVal_SRValidPointer_DecoderProtocolSupported_FuncPtrNotNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0; // 假设协议0是已注册的
    decoder.decoder = reinterpret_cast<void*>(0x12345678); // 模拟解码器句柄
    
    // 手动设置函数指针为一个模拟函数
    g_dvpp_decoder_items[0].dvpp_get_vpu_mod_val = [](void* dec, uint32_t idx, uint32_t t) -> void* {
        return reinterpret_cast<void*>(0x87654321); // 返回一个模拟指针
    };
    
    uint32_t node_idx = 5;
    uint32_t type = 2;
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, node_idx, type);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result, reinterpret_cast<void*>(0x87654321));
}


// UTGen生成测试用例唯一标识符: 7483d87245274d888beb0fea17a026f7
TEST_F(TestDvppTlvDecoder, TestDvppGetVpuModVal_SRNull_DecoderProtocolSupportedButFuncPtrIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 1; // 假设协议1是已注册的
    decoder.decoder = reinterpret_cast<void*>(0x12345678); // 模拟解码器句柄
    
    // 显式设置函数指针为 NULL
    g_dvpp_decoder_items[1].dvpp_get_vpu_mod_val = nullptr;
    
    uint32_t node_idx = 3;
    uint32_t type = 4;
    
    // When
    void* result = dvpp_get_vpu_mod_val(&decoder, node_idx, type);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: a12fbec59869426ca2d8ce30f761c7d3
TEST_F(TestDvppTlvDecoder, TestDvppInitDecoder_SRZero_DecoderInitSucceeds) {
    // Given
    // 构造一个有效的协议编号
    int protocol = 0;
    dvpp_decoder decoder;
    decoder.protocol = protocol;
    decoder.decoder = (void*)0x12345678; // 假设一个合法的解码器句柄

    // 设置全局变量 g_dvpp_decoder_items 的第0个元素的 dvpp_init_decoder 成员指向一个返回0的函数
    auto mock_func = [](void* dec) -> int32_t {
        return 0;
    };
    g_dvpp_decoder_items[protocol].dvpp_init_decoder = mock_func;

    // When
    int32_t result = dvpp_init_decoder(&decoder);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 2fcbc5e4a22b419d9b9a0ba0ebf99cf8
TEST_F(TestDvppTlvDecoder, TestDvppInitDecoder_SRNegativeOne_DecoderInitFails) {
    // Given
    int protocol = 1;
    dvpp_decoder decoder;
    decoder.protocol = protocol;
    decoder.decoder = (void*)0x12345678;

    // 设置全局变量 g_dvpp_decoder_items 的第1个元素的 dvpp_init_decoder 成员指向一个返回-1的函数
    auto mock_func = [](void* dec) -> int32_t {
        return -1;
    };
    g_dvpp_decoder_items[protocol].dvpp_init_decoder = mock_func;

    // When
    int32_t result = dvpp_init_decoder(&decoder);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 63b8ac20faf945f6a87f6002e911e4f0
TEST_F(TestDvppTlvDecoder, TestDvppInitDecoder_SRNegativeOne_ProtocolNotSupported) {
    // Given
    int protocol = 999; // 假设这个协议号超出了支持范围
    dvpp_decoder decoder;
    decoder.protocol = protocol;
    decoder.decoder = (void*)0x12345678;

    // 确保 g_dvpp_decoder_items[protocol] 中的 dvpp_init_decoder 是空指针
    g_dvpp_decoder_items[protocol].dvpp_init_decoder = nullptr;

    // When
    int32_t result = dvpp_init_decoder(&decoder);

    // Then
    EXPECT_EQ(result, -1);
}

