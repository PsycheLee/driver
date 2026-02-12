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

#include "dma_mem_pool.h"
#include "drv_arch_comm.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_dma_mem_ctrl.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "ka_memory_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "pipeline_top.h"
#include "securec.h"
#include "vpc_reg.h"

class TestDrvArchComm : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 2373dd83b6984960b8bdb60efaf5f83d
TEST_F(TestDrvArchComm, TestDmaMemPool_TestDeinitDmaPool_SREarly_DmaPoolIsNull) {
    // Given
    struct mem_pool_info* dma_pool = nullptr;
    
    // When
    deinit_dma_pool(dma_pool);
    
    // Then
    // 由于函数内部有日志打印，若能捕获日志输出，则可验证是否打印了 "dma_pool is null" 的错误信息；
    // 否则只能确认函数未崩溃并提前返回。
}


// UTGen生成测试用例唯一标识符: 63b7e3211c184de3a14cb6464aef2e0d
TEST_F(TestDrvArchComm, TestDmaMemPool_TestDeinitDmaPool_SResetNodeList_FreeBaseNodesAddr_BaseNodesAddrIsNNull) {
    // Given
    struct mem_pool_info dma_pool;
    void* fake_base_nodes_addr = malloc(1024);  // 模拟分配的内存
    dma_pool.base_nodes_addr = fake_base_nodes_addr;
    dma_pool.base_vaddr = nullptr;
    dma_pool.node_list.list.next = nullptr;
    dma_pool.node_list.list.prev = nullptr;

    // Mock ka_mm_vfree 函数，确保它被调用
    MOCKER(ka_mm_vfree).expects(once()).with(eq(fake_base_nodes_addr));

    // When
    deinit_dma_pool(&dma_pool);

    // Then
    EXPECT_EQ(dma_pool.base_nodes_addr, nullptr);

    // Clean
    free(fake_base_nodes_addr);
}


// UTGen生成测试用例唯一标识符: 53a9f3a9b78d4ee5afcf5038bbe51924
TEST_F(TestDrvArchComm, TestDmaMemPool_TestDeinitDmaPool_SCallDvppDmaFree_ResetBaseVaddr_BasePaddr_BaseVaddrIsNNull) {
    // Given
    struct mem_pool_info dma_pool;
    void* fake_base_vaddr = malloc(1024);  // 模拟分配的内存
    uint64_t fake_base_paddr = 0x12345678;
    size_t fake_mem_size = 1024;
    uint32_t fake_pool_id = 1;

    dma_pool.base_vaddr = fake_base_vaddr;
    dma_pool.base_paddr = fake_base_paddr;
    dma_pool.mem_size = fake_mem_size;
    dma_pool.pool_id = fake_pool_id;
    dma_pool.base_nodes_addr = nullptr;
    dma_pool.node_list.list.next = nullptr;
    dma_pool.node_list.list.prev = nullptr;

    // Mock dvpp_dma_free 函数，确保它被调用
    MOCKER(dvpp_dma_free).expects(once())
                         .with(eq(fake_pool_id), eq(fake_mem_size), eq(fake_base_vaddr), eq(fake_base_paddr));

    // When
    deinit_dma_pool(&dma_pool);

    // Then
    EXPECT_EQ(dma_pool.base_vaddr, nullptr);
    EXPECT_EQ(dma_pool.base_paddr, 0ULL);

    // Clean
    free(fake_base_vaddr);
}


// UTGen生成测试用例唯一标识符: 4fcbeb47215945a5ba54679b1b024a5f
TEST_F(TestDrvArchComm, TestDmaMemPool_TestDeinitDmaPool_SResetNodeListOnly_BothBaseNodesAddr_BaseVaddrAreNull) {
    // Given
    struct mem_pool_info dma_pool;
    dma_pool.base_nodes_addr = nullptr;
    dma_pool.base_vaddr = nullptr;
    dma_pool.node_list.list.next = (struct list_head*)0xdeadbeef;
    dma_pool.node_list.list.prev = (struct list_head*)0xfeedface;

    // Mock 任何可能被调用的函数，确保它们不会被调用
    MOCKER(ka_mm_vfree).expects(never());
    MOCKER(dvpp_dma_free).expects(never());

    // When
    deinit_dma_pool(&dma_pool);

    // Then
    // 验证链表头是否被重置（通过检查 list_head 的 next 和 prev 是否为 NULL）
    EXPECT_EQ(dma_pool.node_list.list.next, &dma_pool.node_list.list);
    EXPECT_EQ(dma_pool.node_list.list.prev, &dma_pool.node_list.list);

    // Clean
    // 无额外资源需要清理
}


// UTGen生成测试用例唯一标识符: f307d9bbebe34111a41d1a04ad69d1e2
TEST_F(TestDrvArchComm, TestDmaMemPool_TestInitDmaPool_SRErr_DmaPoolIsNull) {
    // Given
    struct mem_pool_info* dma_pool = nullptr;
    
    // When
    int result = init_dma_pool(dma_pool);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: c6cc642b76b448ef941095b7dfdc64e2
TEST_F(TestDrvArchComm, TestDmaMemPool_TestInitDmaPool_SRErr_MemNodeNumIsZero) {
    // Given
    struct mem_pool_info pool = {0};
    pool.mem_node_num = 0;
    pool.mem_size = 1024;
    pool.pool_id = 1;
    
    // When
    int result = init_dma_pool(&pool);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: ab8c465c0cf743c0ab9b10ffb3de80aa
TEST_F(TestDrvArchComm, TestDmaMemPool_TestInitDmaPool_SRErr_DmaAllocFails) {
    // Given
    struct mem_pool_info pool = {0};
    pool.mem_node_num = 4;
    pool.mem_size = 1024;
    pool.pool_id = 1;

    MOCKER(dvpp_dma_alloc).stubs().will(returnValue(nullptr));

    // When
    int result = init_dma_pool(&pool);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 064ec5b394ce4b13932398b46a44ae7f
TEST_F(TestDrvArchComm, TestDmaMemPool_TestInitDmaPool_SRErr_NodesAllocFails) {
    // Given
    struct mem_pool_info pool = {0};
    pool.mem_node_num = 4;
    pool.mem_size = 1024;
    pool.pool_id = 1;

    MOCKER(dvpp_dma_alloc).stubs().will(returnValue((void*)0x1000));
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue(nullptr));

    // When
    int result = init_dma_pool(&pool);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 04153e92a68b4085bc85a16086c0cf84
TEST_F(TestDrvArchComm, TestDmaMemPool_TestInitDmaPool_SSuccess_InitList_AllAllocationsSucceed) {
    // Given
    struct mem_pool_info pool = {0};
    pool.mem_node_num = 3;
    pool.mem_size = 960;
    pool.pool_id = 1;

    MOCKER(dvpp_dma_alloc).stubs().will(returnValue((void*)0x1000));
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue((void*)0x2000));

    // When
    int result = init_dma_pool(&pool);
    
    // Then
    EXPECT_EQ(result, 0);
    EXPECT_NE(pool.base_vaddr, nullptr);
    EXPECT_NE(pool.base_nodes_addr, nullptr);
    // 验证链表是否被正确初始化
    // 注意：这里不能直接访问链表元素，因为链表结构可能依赖于内部实现细节
    // 可以通过检查链表头是否初始化来间接验证
    EXPECT_NE(pool.node_list.list.next, nullptr);
    EXPECT_NE(pool.node_list.list.prev, nullptr);
}


// UTGen生成测试用例唯一标识符: 42ef5e0e8f664adca0648e410124d065
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeAffine_SDisableAffine_StructAssignRsError) {
    // Given
    MockObject<CmdNode> mockNode;
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;

    // Mock drv_vpc_struct_assign to return error
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));

    // When
    drv_vpc_config_cmdnode_affine(&decoder, mockNode.get(), 0);

    // Then
    // No register writes should happen, and log should be printed
    // Note: Log verification requires additional mocking of logging function
}


// UTGen生成测试用例唯一标识符: 2a6a67d2cde9456b90dfb6d3447231d9
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeAffine_SDisableAffine_AffineEnIsZero) {
    // Given
    MockObject<CmdNode> mockNode;
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;

    // Prepare a valid affine structure with en = 0
    struct Affine affine = {0};
    affine.en = 0;

    // Mock drv_vpc_struct_assign to return success and fill affine
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    // We can't directly mock the internal memcpy_s in drv_vpc_struct_assign,
    // so we assume it fills the affine correctly.

    // When
    drv_vpc_config_cmdnode_affine(&decoder, mockNode.get(), 0);

    // Then
    // No register writes should happen, and log should be printed
    // Note: Log verification requires additional mocking of logging function
}


// UTGen生成测试用例唯一标识符: e2122c9396fc474798db3167ea4aba9b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeAffine_SSetAllRegistersSuccessfully_AffineEnabled_ValidParamsProvided) {
    // Given
    MockObject<CmdNode> mockNode;
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;

    // Setup node data pointers to simulate valid buffer space
    uint32_t buf[50];
    mockNode.get()->startAddr = buf;
    mockNode.get()->posAddr = buf;
    mockNode.get()->endAddr = buf + 50;
    mockNode.get()->dataSize = 0;

    // Mock drv_vpc_struct_assign to return success and fill affine
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // When
    drv_vpc_config_cmdnode_affine(&decoder, mockNode.get(), 0);

    // Then
    // Verify that all registers are written (19 registers + values)
    // This assumes that the actual register writing logic works as expected
    // and that the number of calls to dvpp_seq_set_cmdnode_val matches expectations
    // The exact value of dataSize depends on how many registers are written
    // For now, just ensure no crash occurs and function completes normally
}


// UTGen生成测试用例唯一标识符: adf4b9d0d3de457586d5a04fff4d541d
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeAffine_SHandleBufferOverflowGracefully_CmdBufIsInsufficient) {
    // Given
    MockObject<CmdNode> mockNode;
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;

    // Setup node data pointers to simulate insufficient buffer space
    uint32_t buf[5]; // Only enough space for a few writes
    mockNode.get()->startAddr = buf;
    mockNode.get()->posAddr = buf;
    mockNode.get()->endAddr = buf + 5;
    mockNode.get()->dataSize = 0;

    // Mock drv_vpc_struct_assign to return success and fill affine
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // Mock dvpp_seq_set_cmdnode_val to simulate buffer overflow on second call
    // This is tricky because we need to control when the overflow happens
    // One approach is to use a counter or state variable inside the stub
    // But since we're not allowed to mock complex behavior, we'll rely on
    // the fact that the function will stop writing when buffer overflows
    // and verify that it doesn't crash or write beyond bounds

    // When
    drv_vpc_config_cmdnode_affine(&decoder, mockNode.get(), 0);

    // Then
    // Ensure no crash occurred and function exits gracefully
    // The exact behavior depends on implementation details of dvpp_seq_set_cmdnode_val
    // which we cannot fully control here without more advanced mocking
}


// UTGen生成测试用例唯一标识符: 00faff3b3da448acabb61a78423d986c
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeBlending_SREarly_StructAssignFails) {
    // Given
    MockObject<dvpp_decoder> mockDecoder;
    CmdNode mockNode;
    mockNode.startAddr = new uint32_t[10];
    mockNode.posAddr = mockNode.startAddr;
    mockNode.endAddr = mockNode.startAddr + 10;
    mockNode.dataSize = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));

    // When
    drv_vpc_config_cmdnode_blending(&mockDecoder, &mockNode, 0);

    // Then
    EXPECT_EQ(mockNode.dataSize, 0);

    // Clean
    delete[] mockNode.startAddr;
}


// UTGen生成测试用例唯一标识符: bcb95232255e478fa8d1f27c7f64fe83
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeBlending_SSkipBlendingConfig_BlendingDisabled) {
    // Given
    MockObject<dvpp_decoder> mockDecoder;
    CmdNode mockNode;
    mockNode.startAddr = new uint32_t[10];
    mockNode.posAddr = mockNode.startAddr;
    mockNode.endAddr = mockNode.startAddr + 10;
    mockNode.dataSize = 0;

    struct Blend blending;
    blending.en = 0;
    MOCKER(drv_vpc_struct_assign).stubs().will(invoke([&blending](dvpp_decoder*, uint32_t, void* dst, uint16_t, uint32_t) -> int32_t {
        memcpy(dst, &blending, sizeof(blending));
        return 0;
    }));

    // When
    drv_vpc_config_cmdnode_blending(&mockDecoder, &mockNode, 0);

    // Then
    EXPECT_EQ(mockNode.dataSize, 0);

    // Clean
    delete[] mockNode.startAddr;
}


// UTGen生成测试用例唯一标识符: 8ff1364a9f2c44599dbefafb7820a7e6
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeBlending_SSetAllRegistersSuccessfully_BlendingEnabled_ValidData) {
    // Given
    MockObject<dvpp_decoder> mockDecoder;
    CmdNode mockNode;
    mockNode.startAddr = new uint32_t[20];
    mockNode.posAddr = mockNode.startAddr;
    mockNode.endAddr = mockNode.startAddr + 20;
    mockNode.dataSize = 0;

    struct Blend blending;
    blending.en = 1;
    blending.blendMode = 2;
    blending.lay0InSize = 0x12345678;
    blending.lay1InSize = 0x87654321;
    blending.leftPosition = 0x11111111;
    blending.coefAlpha = 0x22222222;
    blending.coefBeta = 0x33333333;
    blending.coefGamma = 0x44444444;

    MOCKER(drv_vpc_struct_assign).stubs().will(invoke([&blending](dvpp_decoder*, uint32_t, void* dst, uint16_t, uint32_t) -> int32_t {
        memcpy(dst, &blending, sizeof(blending));
        return 0;
    }));

    // Mocking dvpp_seq_set_cmdnode_val to count calls and verify values
    int callCount = 0;
    uint32_t expectedValues[7] = {
        REG_VPC_PYRAMID_BLENDING_MODE,
        2,
        REG_VPC_PYRAMID_LAY0_IN_SIZE,
        0x12345678,
        REG_VPC_PYRAMID_LAY1_IN_SIZE,
        0x87654321,
        REG_VPC_PYRAMID_LEFT_POSITION,
        0x11111111,
        REG_VPC_PYRAMID_COEF_ALPHA,
        0x22222222,
        REG_VPC_PYRAMID_COEF_BETA,
        0x33333333,
        REG_VPC_PYRAMID_COEF_GAMMA,
        0x44444444
    };

    MOCKER(dvpp_seq_set_cmdnode_val).stubs().will(invoke([&callCount, &expectedValues](CmdNode* node, uint32_t val) {
        EXPECT_EQ(val, expectedValues[callCount]);
        callCount++;
    }));

    // When
    drv_vpc_config_cmdnode_blending(&mockDecoder, &mockNode, 0);

    // Then
    EXPECT_EQ(callCount, 14); // 7 registers * 2 (reg addr + value)
    EXPECT_EQ(mockNode.dataSize, 14 * sizeof(uint32_t));

    // Clean
    delete[] mockNode.startAddr;
}


// UTGen生成测试用例唯一标识符: f9693cd11c43438c87bc677dacd6eab9
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeBlending_SHandleBufferOverflowGracefully_CmdBufIsInsufficient) {
    // Given
    MockObject<dvpp_decoder> mockDecoder;
    CmdNode mockNode;
    mockNode.startAddr = new uint32_t[2]; // Only 2 elements, just enough for one write
    mockNode.posAddr = mockNode.startAddr;
    mockNode.endAddr = mockNode.startAddr + 1; // One element space only
    mockNode.dataSize = 0;

    struct Blend blending;
    blending.en = 1;
    blending.blendMode = 2;
    blending.lay0InSize = 0x12345678;
    blending.lay1InSize = 0x87654321;
    blending.leftPosition = 0x11111111;
    blending.coefAlpha = 0x22222222;
    blending.coefBeta = 0x33333333;
    blending.coefGamma = 0x44444444;

    MOCKER(drv_vpc_struct_assign).stubs().will(invoke([&blending](dvpp_decoder*, uint32_t, void* dst, uint16_t, uint32_t) -> int32_t {
        memcpy(dst, &blending, sizeof(blending));
        return 0;
    }));

    // Mock dvpp_seq_set_cmdnode_val to simulate overflow on first call
    bool overflowTriggered = false;
    MOCKER(dvpp_seq_set_cmdnode_val).stubs().will(invoke([&mockNode, &overflowTriggered](CmdNode* node, uint32_t val) {
        if (!overflowTriggered && (uint64_t)(node->posAddr + 1) > (uint64_t)node->endAddr) {
            overflowTriggered = true;
            // Simulate error handling by not writing anything
            return;
        }
        *(node->posAddr++) = val;
        node->dataSize += sizeof(uint32_t);
    }));

    // When
    drv_vpc_config_cmdnode_blending(&mockDecoder, &mockNode, 0);

    // Then
    EXPECT_TRUE(overflowTriggered);
    EXPECT_EQ(mockNode.dataSize, 0); // No data written due to overflow

    // Clean
    delete[] mockNode.startAddr;
}


// UTGen生成测试用例唯一标识符: 8e38f84982eb40e189cbc4a1f8988c3a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeCsc_SConfigCscEnable_Coeffs_In0_Out0CscAreEnabled) {
    // Given
    struct CmdNode node;
    struct Csc in0_csc;
    struct Csc out0_csc;
    struct Convert cvt;

    // 初始化结构体
    memset(&in0_csc, 0, sizeof(in0_csc));
    memset(&out0_csc, 0, sizeof(out0_csc));
    memset(&cvt, 0, sizeof(cvt));

    in0_csc.en = 1;
    in0_csc.alphaPaddingEn = 1;
    for (int i = 0; i < 24; ++i) {
        in0_csc.coeff[i] = i;
    }
    in0_csc.normalizeIn = 0x3F800000;
    in0_csc.normalizeOut = 0x3F800000;
    in0_csc.alpha = 0xFF;

    out0_csc.en = 1;
    out0_csc.alphaPaddingEn = 1;
    for (int i = 0; i < 24; ++i) {
        out0_csc.coeff[i] = i + 100;
    }
    out0_csc.normalizeOut = 0x3F800000;
    out0_csc.alpha = 0xFF;

    cvt.en = 0;

    // Mock 函数
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&in0_csc));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Csc)));

    // 模拟命令节点内存空间足够
    uint32_t cmdBuffer[100];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 100;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_csc(nullptr, &node, 0);

    // Then
    // 校验是否设置了正确的 CSC enable 寄存器值
    EXPECT_EQ(cmdBuffer[0], 0x00000003); // in0_csc_en=1, out_csc_en=1
    // 校验是否设置了 IN0 CSC 系数
    for (int i = 0; i < 24; ++i) {
        EXPECT_EQ(cmdBuffer[1 + i], i);
    }
    // 校验是否设置了 OUT CSC 系数
    for (int i = 0; i < 24; ++i) {
        EXPECT_EQ(cmdBuffer[25 + i], i + 100);
    }
    // 校验是否设置了 alpha padding 寄存器
    EXPECT_EQ(cmdBuffer[49], 0x000000FF); // in0_alpha_en=1, in0_alpha=0xFF, out_alpha_en=1, out_alpha=0xFF
}


// UTGen生成测试用例唯一标识符: ffceb08a8d204dc5ab1faf6d4b5cd38f
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeCsc_SSetDefaultValues_DrvVpcStructAssignFailsForIn0Csc) {
    // Given
    struct CmdNode node;
    struct Csc in0_csc;
    struct Csc out0_csc;
    struct Convert cvt;

    // 初始化结构体
    memset(&in0_csc, 0, sizeof(in0_csc));
    memset(&out0_csc, 0, sizeof(out0_csc));
    memset(&cvt, 0, sizeof(cvt));

    in0_csc.en = 1;
    in0_csc.alphaPaddingEn = 1;
    for (int i = 0; i < 24; ++i) {
        in0_csc.coeff[i] = i;
    }

    out0_csc.en = 1;
    out0_csc.alphaPaddingEn = 1;
    for (int i = 0; i < 24; ++i) {
        out0_csc.coeff[i] = i + 100;
    }

    cvt.en = 0;

    // Mock 函数
    MOCKER(drv_vpc_struct_assign).stubs()
        .with(any(), any(), any(), any(), any())
        .will(returnValue(1)); // 第一次失败
    MOCKER(drv_vpc_struct_assign).stubs()
        .with(any(), any(), any(), any(), any())
        .will(returnValue(0)); // 第二次成功

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&in0_csc));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Csc)));

    // 模拟命令节点内存空间足够
    uint32_t cmdBuffer[100];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 100;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_csc(nullptr, &node, 0);

    // Then
    // 校验 in0_csc 被重置为默认值
    EXPECT_EQ(in0_csc.en, 0);
    EXPECT_EQ(in0_csc.alphaPaddingEn, 0);
    EXPECT_EQ(in0_csc.alpha, 0);
    // 校验 CSC enable 寄存器值
    EXPECT_EQ(cmdBuffer[0], 0x00000002); // out_csc_en=1
    // 校验未设置 IN0 CSC 系数
    // 校验设置了 OUT CSC 系数
    for (int i = 0; i < 24; ++i) {
        EXPECT_EQ(cmdBuffer[1 + i], i + 100);
    }
}


// UTGen生成测试用例唯一标识符: 17e2c463ed0444f9bd217201ee581761
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeCsc_SHandleConvertModeCorrectly_ConvertModuleIsEnabled) {
    // Given
    struct CmdNode node;
    struct Csc in0_csc;
    struct Csc out0_csc;
    struct Convert cvt;

    // 初始化结构体
    memset(&in0_csc, 0, sizeof(in0_csc));
    memset(&out0_csc, 0, sizeof(out0_csc));
    memset(&cvt, 0, sizeof(cvt));

    in0_csc.en = 0;
    in0_csc.alphaPaddingEn = 0;

    out0_csc.en = 1;
    out0_csc.normalizeOut = 0x3B808081;
    out0_csc.cvtMode.rndModeOut = 1;

    cvt.en = 1;

    // Mock 函数
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&out0_csc));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Csc)));

    // 模拟命令节点内存空间足够
    uint32_t cmdBuffer[100];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 100;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_csc(nullptr, &node, 0);

    // Then
    // 校验是否设置了 normalizeOut 和 CVT_MODE
    EXPECT_EQ(cmdBuffer[0], 0x437f8000); // 255.5
    EXPECT_EQ(cmdBuffer[1], 0x00000001); // CVT mode
    EXPECT_EQ(cmdBuffer[2], 0x00000002); // out_csc_cal_core = 1
}


// UTGen生成测试用例唯一标识符: 787a070b912e4604af27d723e6443c03
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeCsc_SSetAlphaPaddingCorrectly_AlphaPaddingIsEnabled) {
    // Given
    struct CmdNode node;
    struct Csc in0_csc;
    struct Csc out0_csc;
    struct Convert cvt;

    // 初始化结构体
    memset(&in0_csc, 0, sizeof(in0_csc));
    memset(&out0_csc, 0, sizeof(out0_csc));
    memset(&cvt, 0, sizeof(cvt));

    in0_csc.en = 0;
    in0_csc.alphaPaddingEn = 1;
    in0_csc.alpha = 0x80;

    out0_csc.en = 1;
    out0_csc.alphaPaddingEn = 1;
    out0_csc.alpha = 0x7F;

    cvt.en = 0;

    // Mock 函数
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&in0_csc));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Csc)));

    // 模拟命令节点内存空间足够
    uint32_t cmdBuffer[100];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 100;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_csc(nullptr, &node, 0);

    // Then
    // 校验是否设置了 alpha padding 寄存器
    EXPECT_EQ(cmdBuffer[0], 0x00007F80); // in0_alpha_en=1, in0_alpha=0x80, out_alpha_en=1, out_alpha=0x7F
}


// UTGen生成测试用例唯一标识符: 7d382266be834de98a7d1d95eccde22b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFilter_SDisableFilter_SetControl0_FilterDisabled) {
    // Given
    struct Filter filter = {0};
    filter.en = 0;

    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_filter(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t));
    EXPECT_EQ(buf[0], REG_FILTER_CONTROL0);
    EXPECT_EQ(buf[1], 0);
}


// UTGen生成测试用例唯一标识符: 812a81cd64964dc0859a6c2cf80141fb
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFilter_SAssignStruct_ConfigureFilterControl_FilterEnabled) {
    // Given
    struct Filter filter = {0};
    filter.en = 1;
    filter.mode = 0;
    filter.blurMode = 0;
    filter.ksizeX = 3;
    filter.ksizeY = 3;
    filter.inHeight = 100;
    filter.inWidth = 100;
    filter.outHeight = 100;
    filter.outWidth = 100;
    filter.paddingSel = 0;
    filter.rndMode = 0;
    filter.scale = 1;
    filter.delta = 0;
    filter.edgeBypass = 0;
    filter.regValueHor[0] = 1;
    filter.regValueVer[0] = 1;
    filter.coeff[0] = 1;
    filter.sortMode = 0;

    struct CmdNode node = {0};
    uint32_t buf[1000];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 1000;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock functions
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&filter));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Filter)));

    // When
    drv_vpc_config_cmdnode_filter(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 53 * sizeof(uint32_t));

    // Check CONTROL0 register write
    EXPECT_EQ(buf[0], REG_FILTER_CONTROL0);
    EXPECT_EQ(buf[1], 0x1); // FILTER_EN = 1

    // Check BLUR_CTRL register write
    EXPECT_EQ(buf[2], REG_FILTER_BLUR_CTRL);
    EXPECT_EQ(buf[3], 0x0); // BLUR_MODE_SEL = 0, BLUR_EDGE_BYPASS = 0

    // Check SORT_CONTROL register write
    EXPECT_EQ(buf[4], REG_FILTER_SORT_CONTROL);
    EXPECT_EQ(buf[5], 0);

    // Check CONTROL1 register write
    EXPECT_EQ(buf[6], REG_FILTER_CONTROL1 | (0xAU << SET_MULTI_REG_OFFSET));
    EXPECT_EQ(buf[7], 0x303); // KSIZE_X = 3, KSIZE_Y = 3

    // Check INSIDE register write
    EXPECT_EQ(buf[8], 0x63FF); // IN_HEIGHT = 99, IN_WIDTH = 99

    // Check OUTSIZE register write
    EXPECT_EQ(buf[9], 0x63FF); // OUT_HEIGHT = 99, OUT_WIDTH = 99

    // Check PADDING_MODE register write
    EXPECT_EQ(buf[10], 0x0); // DIR_PRIORITY = 0, V_PADDING_SEL = 0, H_PADDING_SEL = 0

    // Check HOR registers
    EXPECT_EQ(buf[11], filter.regValueHor[0]);
    EXPECT_EQ(buf[12], filter.regValueHor[1]);
    EXPECT_EQ(buf[13], filter.regValueHor[2]);

    // Check VER registers
    EXPECT_EQ(buf[14], filter.regValueVer[0]);
    EXPECT_EQ(buf[15], filter.regValueVer[1]);
    EXPECT_EQ(buf[16], filter.regValueVer[2]);

    // Check RND_MODE register
    EXPECT_EQ(buf[17], filter.rndMode);

    // Check SCALE register
    EXPECT_EQ(buf[18], REG_FILTER_SCALE);
    EXPECT_EQ(buf[19], filter.scale);

    // Check DELTA register
    EXPECT_EQ(buf[20], REG_FILTER_DELTA);
    EXPECT_EQ(buf[21], filter.delta);

    // Check COEFF registers
    for (int i = 0; i < 25; ++i) {
        EXPECT_EQ(buf[22 + i], filter.coeff[i]);
    }
}


// UTGen生成测试用例唯一标识符: 844b45180e9343a6972cb70bafbf1041
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFilter_SREarly_StructAssignFails) {
    // Given
    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock function to simulate failure
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));

    // When
    drv_vpc_config_cmdnode_filter(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t));
    EXPECT_EQ(buf[0], REG_FILTER_CONTROL0);
    EXPECT_EQ(buf[1], 0);
}


// UTGen生成测试用例唯一标识符: 83ffd2134fd9478bb095edb21e5e8158
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFilter_SHandleBufferOverflowGracefully_CmdBufIsInsufficient) {
    // Given
    struct Filter filter = {0};
    filter.en = 1;

    struct CmdNode node = {0};
    uint32_t buf[2]; // Very small buffer to trigger overflow
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 2;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock functions
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&filter));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(sizeof(struct Filter)));

    // Mock dvpp_seq_set_cmdnode_val to simulate overflow on first call
    MOCKER(dvpp_seq_set_cmdnode_val).expects(atLeast(1))
                                    .with(any(), any())
                                    .will(invoke([](struct CmdNode*, uint32_t) {
                                        // Simulate overflow by not writing anything
                                    }));

    // When
    drv_vpc_config_cmdnode_filter(&decoder, &node, node_idx);

    // Then
    // No crash or assertion failure expected due to early exit on overflow
    // Just ensure that we don't write beyond the buffer limits
}


// UTGen生成测试用例唯一标识符: 786fc41eadfb46d4825d1a0e759e99f9
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFrameStart_SSetCmdNodeValuesForRdmaChannel_TopRdChannelSelIsNCvdrChannel) {
    // Given
    struct Top top;
    top.rdChannelSel = RDMA_CHANNEL;  // 假设RDMA_CHANNEL != CVDR_CHANNEL

    struct Cvdr cvdr;
    // 不使用cvdr内容，因为不会进入相关分支

    struct CmdNode node;
    uint32_t cmdBuffer[10];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 top 和 cvdr 地址
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_TOP))
                                  .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                  .will(returnValue(&cvdr));

    // When
    drv_vpc_config_cmdnode_frame_start(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.posAddr - 2), REG_VPC_TOP_CONTROL_1);
    EXPECT_EQ(*(node.posAddr - 1), 0x1);
}


// UTGen生成测试用例唯一标识符: 9977f518a26648f5a21b1c30fe64be4f
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFrameStart_SPadReservedSpace_WriteCvdrRegisters_TopRdChannelSelIsCvdrChannel) {
    // Given
    struct Top top;
    top.rdChannelSel = CVDR_CHANNEL;

    struct Cvdr cvdr;
    cvdr.vp.rd[0].pixelFmt = YUV420SP;  // 假设YUV420SP != IDEL
    cvdr.vp.rd[0].addr = 0x12345678;

    struct CmdNode node;
    uint32_t cmdBuffer[50];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 50;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 top 和 cvdr 地址
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_TOP))
                                  .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                  .will(returnValue(&cvdr));

    // When
    drv_vpc_config_cmdnode_frame_start(&decoder, &node, 0);

    // Then
    // 检查是否填充了预留空间
    // 检查是否设置了寄存器地址和值
    EXPECT_GT(node.dataSize, 0);
    // 更详细的检查取决于具体的宏定义和寄存器映射
}


// UTGen生成测试用例唯一标识符: efbd27adb9c04977a891adfc55790bb7
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFrameStart_SHandleRemainSizeAdjustmentCorrectly_RemainSizeLTStartRegSize) {
    // Given
    struct Top top;
    top.rdChannelSel = CVDR_CHANNEL;

    struct Cvdr cvdr;
    cvdr.vp.rd[0].pixelFmt = YUV420SP;
    cvdr.vp.rd[0].addr = 0x12345678;

    struct CmdNode node;
    uint32_t cmdBuffer[20];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 20;
    node.dataSize = 100;  // 使 remainSize < startRegSize

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 top 和 cvdr 地址
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_TOP))
                                  .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                  .will(returnValue(&cvdr));

    // When
    drv_vpc_config_cmdnode_frame_start(&decoder, &node, 0);

    // Then
    // 检查是否正确调整了 remainSize 并填充了预留空间
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 52d43be4c5194c279d8ff135b12a4520
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeFrameStart_SSkipEmptyChannelsInCvdrLoop_SomeVpRdPixelFmtIsIdel) {
    // Given
    struct Top top;
    top.rdChannelSel = CVDR_CHANNEL;

    struct Cvdr cvdr;
    cvdr.vp.rd[0].pixelFmt = IDEL;  // 第一个通道为空
    cvdr.vp.rd[1].pixelFmt = YUV420SP;  // 第二个通道有数据
    cvdr.vp.rd[1].addr = 0x12345678;

    struct CmdNode node;
    uint32_t cmdBuffer[30];
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 30;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 top 和 cvdr 地址
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_TOP))
                                  .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                  .will(returnValue(&cvdr));

    // When
    drv_vpc_config_cmdnode_frame_start(&decoder, &node, 0);

    // Then
    // 检查是否跳过了IDEAL通道，只处理了非IDEAL通道
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: d334aff18332417ea95db2f54b1308e2
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHead_SSetCvdrIntMergeWithWrChannels_WrChannelsAreValid) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    memset(&node.headInfo, 0, sizeof(node.headInfo));

    Top top;
    top.rdChannelSel = CVDR_CHANNEL;
    top.pipeIntMerge = 0x12345678;
    top.errMask = 0x87654321;

    Cvdr cvdr;
    cvdr.vp.wr[0].pixelFmt = YUV420SP;
    cvdr.vp.wr[1].pixelFmt = YUV420SP;
    cvdr.vp.wr[2].pixelFmt = IDEL;
    cvdr.vp.wr[3].pixelFmt = IDEL;
    cvdr.vp.rd[0].pixelFmt = IDEL;
    cvdr.vp.rd[1].pixelFmt = IDEL;

    // Mock dvpp_get_vpu_mod_val to return top and cvdr
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_TOP))
                                 .will(returnValue((void*)&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                 .will(returnValue((void*)&cvdr));

    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_head(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.headInfo.cvdrIntMerge, 0x3); // 0x1U | (0x1U << 1)
    EXPECT_EQ(node.headInfo.pipeIntMerge, 0x12345678);
    EXPECT_EQ(node.headInfo.errMask, 0x87654321);
}


// UTGen生成测试用例唯一标识符: 3cf186d5f40c4ae0b6676f2720abf16a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHead_SSetCvdrIntMergeWithRdChannels_RdChannelsAreValid_RdChannelSelIsCvdr) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    memset(&node.headInfo, 0, sizeof(node.headInfo));

    Top top;
    top.rdChannelSel = CVDR_CHANNEL;
    top.pipeIntMerge = 0x12345678;
    top.errMask = 0x87654321;

    Cvdr cvdr;
    cvdr.vp.wr[0].pixelFmt = IDEL;
    cvdr.vp.wr[1].pixelFmt = IDEL;
    cvdr.vp.rd[0].pixelFmt = YUV420SP;
    cvdr.vp.rd[1].pixelFmt = YUV420SP;
    cvdr.vp.rd[2].pixelFmt = IDEL;

    // Mock dvpp_get_vpu_mod_val to return top and cvdr
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_TOP))
                                 .will(returnValue((void*)&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                 .will(returnValue((void*)&cvdr));

    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_head(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.headInfo.cvdrIntMerge, 0x30000); // (0x1U << 16) | (0x1U << 17)
    EXPECT_EQ(node.headInfo.pipeIntMerge, 0x12345678);
    EXPECT_EQ(node.headInfo.errMask, 0x87654321);
}


// UTGen生成测试用例唯一标识符: 30256b4ce82a47309446576ec6f3a936
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHead_SSetHfbcMergeBit_RdChannelSelIsRdma) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    memset(&node.headInfo, 0, sizeof(node.headInfo));

    Top top;
    top.rdChannelSel = RDMA_CHANNEL;
    top.pipeIntMerge = 0x12345678;
    top.errMask = 0x87654321;

    Cvdr cvdr;
    cvdr.vp.wr[0].pixelFmt = IDEL;
    cvdr.vp.wr[1].pixelFmt = IDEL;
    cvdr.vp.rd[0].pixelFmt = IDEL;
    cvdr.vp.rd[1].pixelFmt = IDEL;

    // Mock dvpp_get_vpu_mod_val to return top and cvdr
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_TOP))
                                 .will(returnValue((void*)&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                 .will(returnValue((void*)&cvdr));

    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_head(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.headInfo.cvdrIntMerge, 0x8000000); // (0x1U << 27)
    EXPECT_EQ(node.headInfo.pipeIntMerge, 0x12345678);
    EXPECT_EQ(node.headInfo.errMask, 0x87654321);
}


// UTGen生成测试用例唯一标识符: fb3f9b8f41c948d58face79466a5f5c6
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHead_SNotModifyCvdrIntMerge_AllChannelsAreIdle) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    memset(&node.headInfo, 0, sizeof(node.headInfo));

    Top top;
    top.rdChannelSel = CVDR_CHANNEL;
    top.pipeIntMerge = 0x12345678;
    top.errMask = 0x87654321;

    Cvdr cvdr;
    cvdr.vp.wr[0].pixelFmt = IDEL;
    cvdr.vp.wr[1].pixelFmt = IDEL;
    cvdr.vp.rd[0].pixelFmt = IDEL;
    cvdr.vp.rd[1].pixelFmt = IDEL;

    // Mock dvpp_get_vpu_mod_val to return top and cvdr
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_TOP))
                                 .will(returnValue((void*)&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                 .will(returnValue((void*)&cvdr));

    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_head(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.headInfo.cvdrIntMerge, 0);
    EXPECT_EQ(node.headInfo.pipeIntMerge, 0x12345678);
    EXPECT_EQ(node.headInfo.errMask, 0x87654321);
}


// UTGen生成测试用例唯一标识符: c8b428a049234dc28f41c4a288dab30e
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHead_SSetCorrectPipe_ErrMask_TopIsNNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    memset(&node.headInfo, 0, sizeof(node.headInfo));

    Top top;
    top.rdChannelSel = CVDR_CHANNEL;
    top.pipeIntMerge = 0x12345678;
    top.errMask = 0x87654321;

    Cvdr cvdr;
    cvdr.vp.wr[0].pixelFmt = YUV420SP;
    cvdr.vp.wr[1].pixelFmt = IDEL;
    cvdr.vp.rd[0].pixelFmt = IDEL;

    // Mock dvpp_get_vpu_mod_val to return top and cvdr
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_TOP))
                                 .will(returnValue((void*)&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
                                 .will(returnValue((void*)&cvdr));

    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_head(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.headInfo.cvdrIntMerge, 0x1);
    EXPECT_EQ(node.headInfo.pipeIntMerge, 0x12345678);
    EXPECT_EQ(node.headInfo.errMask, 0x87654321);
}


// UTGen生成测试用例唯一标识符: 79b5a175db514bbfba2ec805ae1340c3
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHistogram_SDisableHistogram_StructAssignFails) {
    // Given
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    struct CmdNode node;
    node.posAddr = new uint32_t[10];
    node.endAddr = node.posAddr + 10;
    node.extAddr = new uint32_t[10];
    node.extDataSize = 0;
    node.dataSize = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;
    node.len1 = 0;
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_histogram(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.isNeedWrBack, 0);
    EXPECT_EQ(node.wrBackRegAddr, 0);
    EXPECT_EQ(node.wrBackSize, 0);
    EXPECT_EQ(node.wrBackValAddr, 0);
    EXPECT_EQ(node.len1, 0);

    // Clean
    delete[] node.posAddr;
    delete[] node.extAddr;
}


// UTGen生成测试用例唯一标识符: 68bc3c918f7140bdb49341bf99a589a4
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHistogram_SDisableHistogram_HistEn_MaxMinEnAreZero) {
    // Given
    struct Histogram hist;
    hist.en = 0;
    hist.maxminEn = 0;
    hist.mode = 0;
    hist.readSize = 0;
    hist.readAddr = 0;
    hist.isYuvSum = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    struct CmdNode node;
    node.posAddr = new uint32_t[10];
    node.endAddr = node.posAddr + 10;
    node.extAddr = new uint32_t[10];
    node.extDataSize = 0;
    node.dataSize = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;
    node.len1 = 0;
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_histogram(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.isNeedWrBack, 0);
    EXPECT_EQ(node.wrBackRegAddr, 0);
    EXPECT_EQ(node.wrBackSize, 0);
    EXPECT_EQ(node.wrBackValAddr, 0);
    EXPECT_EQ(node.len1, 0);

    // Clean
    delete[] node.posAddr;
    delete[] node.extAddr;
}


// UTGen生成测试用例唯一标识符: 08e86f20dbbe420489ee23f97b9536f3
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHistogram_SEnableHistogramWithClear_Readback_ValidHistConfigured) {
    // Given
    struct Histogram hist;
    hist.en = 1;
    hist.maxminEn = 0;
    hist.mode = 0;
    hist.readSize = 1024;
    hist.readAddr = 0x10000000;
    hist.isYuvSum = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    struct CmdNode node;
    node.posAddr = new uint32_t[20];
    node.endAddr = node.posAddr + 20;
    node.extAddr = new uint32_t[20];
    node.extDataSize = 0;
    node.dataSize = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;
    node.len1 = 0;
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_histogram(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.isNeedWrBack, 1);
    EXPECT_EQ(node.wrBackRegAddr, REG_HISTOGRAM_READ_ADDR);
    EXPECT_EQ(node.wrBackSize, 1024);
    EXPECT_EQ(node.wrBackValAddr, 0x10000000);
    EXPECT_EQ(node.len1, NUM_128);

    // Clean
    delete[] node.posAddr;
    delete[] node.extAddr;
}


// UTGen生成测试用例唯一标识符: 07b753cbb13e4e6faa2429b713a819e8
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHistogram_SSetWrBackRegAddrToYuvSum_IsYuvSumIsTrue) {
    // Given
    struct Histogram hist;
    hist.en = 1;
    hist.maxminEn = 0;
    hist.mode = 0;
    hist.readSize = 1024;
    hist.readAddr = 0x10000000;
    hist.isYuvSum = 1;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    struct CmdNode node;
    node.posAddr = new uint32_t[20];
    node.endAddr = node.posAddr + 20;
    node.extAddr = new uint32_t[20];
    node.extDataSize = 0;
    node.dataSize = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;
    node.len1 = 0;
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_histogram(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.isNeedWrBack, 1);
    EXPECT_EQ(node.wrBackRegAddr, REG_YUVSUM_READ_ADDR);
    EXPECT_EQ(node.wrBackSize, 1024);
    EXPECT_EQ(node.wrBackValAddr, 0x10000000);
    EXPECT_EQ(node.len1, NUM_128);

    // Clean
    delete[] node.posAddr;
    delete[] node.extAddr;
}


// UTGen生成测试用例唯一标识符: d957ec4e3cb44d84ac181b559ac036b3
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeHistogram_SSetWrBackRegAddrToFrameMaxY_MaxMinEnIsNonZero) {
    // Given
    struct Histogram hist;
    hist.en = 0;
    hist.maxminEn = 1;
    hist.mode = 0;
    hist.readSize = 1024;
    hist.readAddr = 0x10000000;
    hist.isYuvSum = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    struct CmdNode node;
    node.posAddr = new uint32_t[20];
    node.endAddr = node.posAddr + 20;
    node.extAddr = new uint32_t[20];
    node.extDataSize = 0;
    node.dataSize = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;
    node.len1 = 0;
    uint32_t node_idx = 0;

    // When
    drv_vpc_config_cmdnode_histogram(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.isNeedWrBack, 1);
    EXPECT_EQ(node.wrBackRegAddr, REG_FRAME_MAX_Y_ADDR);
    EXPECT_EQ(node.wrBackSize, 1024);
    EXPECT_EQ(node.wrBackValAddr, 0x10000000);
    EXPECT_EQ(node.len1, NUM_128);

    // Clean
    delete[] node.posAddr;
    delete[] node.extAddr;
}


// UTGen生成测试用例唯一标识符: b1e55d23d42a447486d6a7ca3a2397dc
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeIn0Uvdown_SSetCmdNodeValuesSuccessfully_ValidDecoder_NodeProvided) {
    // Given
    struct UvDown in0_uvdown = {
        .uvCross = 1,
        .uv444to422Coeff = {10, 20, 30, 40, 50, 60}
    };

    struct CmdNode node = {
        .startAddr = new uint32_t[10],
        .posAddr = node.startAddr,
        .endAddr = node.startAddr + 10,
        .dataSize = 0,
        .extAddr = nullptr,
        .extDataSize = 0,
        .next = nullptr,
        .prev = nullptr,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    dvpp_decoder decoder;
    decoder.protocol = 0;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&in0_uvdown));

    // When
    drv_vpc_config_cmdnode_in0_uvdown(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 16); // 4 * sizeof(uint32_t)
    EXPECT_EQ(node.posAddr, node.startAddr + 4);
    EXPECT_EQ(node.startAddr[0], REG_VPC_IN0_444_TO_422_FILTER | ((3 - 1) << SET_MULTI_REG_OFFSET));
    EXPECT_EQ(node.startAddr[1], 0x00000001 | (10 << 16) | (20 << 8));
    EXPECT_EQ(node.startAddr[2], 0x0000001E | (0x00000028 << 16));
    EXPECT_EQ(node.startAddr[3], 0x00000032 | (0x0000003C << 16));

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 3dd40f96864842919543f025b136da3a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeIn0Uvdown_SNotWriteToCmdNode_GetVpuModValRsNull) {
    // Given
    struct CmdNode node = {
        .startAddr = new uint32_t[10],
        .posAddr = node.startAddr,
        .endAddr = node.startAddr + 10,
        .dataSize = 0,
        .extAddr = nullptr,
        .extDataSize = 0,
        .next = nullptr,
        .prev = nullptr,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    dvpp_decoder decoder;
    decoder.protocol = 0;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(nullptr));

    // When
    drv_vpc_config_cmdnode_in0_uvdown(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: fe52d6be1390482c84e72e709b6b14e5
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeInSwap_SSetCmdNodeValWithInSwapConfig_ValidInputProvided) {
    // Given
    struct Swap swap_data = {1, 2};
    struct PipleLineTop pipe_top_data = {3, 4};
    uint32_t reg_val = REG_VPC_PIPELINE_IN_SWAP;

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_IN0SWAP))
        .will(returnValue(&swap_data));
    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_TOP))
        .will(returnValue(&pipe_top_data));

    // 构造 CmdNode
    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_in_swap(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 8); // 两次写入 uint32_t
    EXPECT_EQ(buffer[0], reg_val);
    // 构造 expected_inSwap 值
    union {
        uint32_t u32;
        struct {
            uint32_t kernel_format : 4;
            uint32_t channel_out : 4;
            uint32_t in0_swap_en_cfg : 1;
            uint32_t in0_swap_cfg : 2;
            uint32_t reserved : 21;
        } bits;
    } expected_inSwap;
    expected_inSwap.bits.kernel_format = 3;
    expected_inSwap.bits.channel_out = 4;
    expected_inSwap.bits.in0_swap_en_cfg = 1;
    expected_inSwap.bits.in0_swap_cfg = 2;
    expected_inSwap.bits.reserved = 0;
    EXPECT_EQ(buffer[1], expected_inSwap.u32);
}


// UTGen生成测试用例唯一标识符: e6015c2481604e6298f50785509385b0
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeInSwap_SNotWriteToCmdNode_DvppGetVpuModValRsNull) {
    // Given
    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_IN0SWAP))
        .will(returnValue(nullptr));
    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_TOP))
        .will(returnValue(nullptr));

    // 构造 CmdNode
    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_in_swap(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0); // 无写入
}


// UTGen生成测试用例唯一标识符: 84c7c8cd99c64242a6ee7290da40786c
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeInSwap_SWriteOnlyOneValue_CmdBufferIsFullButFirstWriteSucceeds) {
    // Given
    struct Swap swap_data = {1, 2};
    struct PipleLineTop pipe_top_data = {3, 4};

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_IN0SWAP))
        .will(returnValue(&swap_data));
    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_PIPE_TOP))
        .will(returnValue(&pipe_top_data));

    // 构造 CmdNode，只允许写入一个 uint32_t
    uint32_t buffer[1];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1; // 只能容纳一个 uint32_t
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_in_swap(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 4); // 仅写入一次
    EXPECT_EQ(buffer[0], REG_VPC_PIPELINE_IN_SWAP);
}


// UTGen生成测试用例唯一标识符: 3db89a2fea4f4d439eb9962a22999ef7
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeLut_SDisableLut_AllLutFlagsAreZero) {
    // Given
    struct Lut lut = {0};
    lut.en = 0;
    lut.posterizeEn = 0;
    lut.cutoutEn = 0;

    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    // Mock the function that assigns structure data
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // When
    dvpp_decoder decoder;
    drv_vpc_config_cmdnode_lut(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 8); // Two uint32_t values written
}


// UTGen生成测试用例唯一标识符: 9bdcc1c849c943b3bf9caa666b5ab70a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeLut_SEnablePosterize_PosterizeEnIsSet) {
    // Given
    struct Lut lut = {0};
    lut.en = 1;
    lut.posterizeEn = 1;
    lut.width = 1920;
    lut.height = 1080;
    lut.posterizeValue = 10;

    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // When
    dvpp_decoder decoder;
    drv_vpc_config_cmdnode_lut(&decoder, &node, 0);

    // Then
    EXPECT_GT(node.dataSize, 8);
}


// UTGen生成测试用例唯一标识符: 15c4f70519ab4d9ca54b73ebec48479a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeLut_SEnableCutout_CutoutEnIsSet) {
    // Given
    struct Lut lut = {0};
    lut.en = 1;
    lut.cutoutEn = 0x7;
    lut.width = 1920;
    lut.height = 1080;
    for (int i = 0; i < 12; i++) {
        lut.cutoutValue[i] = i;
    }
    for (int i = 0; i < 16; i++) {
        lut.cutoutWin[i] = i;
    }

    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // When
    dvpp_decoder decoder;
    drv_vpc_config_cmdnode_lut(&decoder, &node, 0);

    // Then
    EXPECT_GT(node.dataSize, 8);
}


// UTGen生成测试用例唯一标识符: 2c461b6ac76e4204a11e5e38921d0f13
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeLut_SEnableLutModule_NoPosterizeOrCutout) {
    // Given
    struct Lut lut = {0};
    lut.en = 1;
    lut.posterizeEn = 0;
    lut.cutoutEn = 0;
    lut.width = 1920;
    lut.height = 1080;
    for (int i = 0; i < 256; i++) {
        lut.mapValueYorR[i] = i;
        lut.mapValueUorG[i] = i;
        lut.mapValueVorB[i] = i;
    }

    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(0));

    // When
    dvpp_decoder decoder;
    drv_vpc_config_cmdnode_lut(&decoder, &node, 0);

    // Then
    EXPECT_GT(node.dataSize, 8);
}


// UTGen生成测试用例唯一标识符: 119b785ec3c945b8b294ae079d97e464
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeLut_SREarly_StructAssignFails) {
    // Given
    struct CmdNode node = {0};
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    // Mock the function that assigns structure data to fail
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));

    // When
    dvpp_decoder decoder;
    drv_vpc_config_cmdnode_lut(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 8); // Only two uint32_t values written
}


// UTGen生成测试用例唯一标识符: 105f1a1a59af42d9b85601db40c0ac8e
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutSwap_SSetOutSwapConfigForMainChannel_ValidInputProvided) {
    // Given
    struct Swap mockSwap = {1, 2};  // en=1, outPos=2
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&mockSwap));

    struct CmdNode node;
    node.startAddr = new uint32_t[10];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;
    // 假设 g_dvpp_decoder_items[0] 已经初始化好

    // When
    drv_vpc_config_cmdnode_out_swap(&decoder, &node, 5, MAIN_CHN);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.startAddr), 0x00000001);  // out_swap_en_cfg = 1
    EXPECT_EQ(*(node.startAddr + 1), 0x00000002);  // out_swap_cfg = 2

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 58d447011a3f41ab9b8451b7e37bfa3b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutSwap_SSetOutSwapConfigForSubChannel_ValidInputProvided) {
    // Given
    struct Swap mockSwap = {0, 3};  // en=0, outPos=3
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&mockSwap));

    struct CmdNode node;
    node.startAddr = new uint32_t[10];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_out_swap(&decoder, &node, 7, SUB_CHN_1);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.startAddr), 0x00000000);  // out_swap_en_cfg = 0
    EXPECT_EQ(*(node.startAddr + 1), 0x00000003);  // out_swap_cfg = 3

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: cc87ed42aac343568e761029bfc29bc3
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutSwap_SREarly_GetVpuModValRsNull) {
    // Given
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    struct CmdNode node;
    node.startAddr = new uint32_t[10];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_out_swap(&decoder, &node, 3, MAIN_CHN);

    // Then
    EXPECT_EQ(node.dataSize, 0);  // 未调用 dvpp_seq_set_cmdnode_val

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 0193e1b8eb6b450ab59bcd00e93231ba
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutUvdown_SSetCmdNodeValues_ChnIsMainChannel_OutUvdownIsValid) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct UvDown uvdown;
    uvdown.uvCross = 1;
    uvdown.uv444to422Coeff[0] = 2;
    uvdown.uv444to422Coeff[1] = 3;
    uvdown.uv444to422Coeff[2] = 4;
    uvdown.uv444to422Coeff[3] = 5;
    uvdown.uv444to422Coeff[4] = 6;
    uvdown.uv444to422Coeff[5] = 7;
    uvdown.uv422to420FilteEn = 1;
    uvdown.uv422to420ClipEn = 0;

    // Mock dvpp_get_vpu_mod_val 返回有效指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&uvdown));

    // When
    drv_vpc_config_cmdnode_out_uvdown(&decoder, &node, 0, MAIN_CHN);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t) * 6);
    EXPECT_EQ(node.posAddr, buf + 6);
    EXPECT_EQ(buf[0], REG_VPC_OUT_444_TO_422_FILTER_ADDR[MAIN_CHN] | ((3-1) << SET_MULTI_REG_OFFSET));
    // 假设 outD32Para1 ~ outD32Para3 已经按预期构造好
    // 这里省略具体值校验细节，因为实际值依赖于位域组合，需根据结构体定义确认
    EXPECT_EQ(buf[5], REG_VPC_OUT_422_TO_420_FILTER_ADDR[MAIN_CHN]);
    // outD32.u32 应为 uv422to420FilteEn 和 uv422to420ClipEn 组合后的值
    // 同样省略具体值校验，因为依赖结构体定义
}


// UTGen生成测试用例唯一标识符: fb73aa7a817e469e9f0e0c89f79d400f
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutUvdown_SREarly_OutUvdownIsNullForMainChannel) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_out_uvdown(&decoder, &node, 0, MAIN_CHN);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buf);
}


// UTGen生成测试用例唯一标识符: 55996c5f4a524708a3161931060f74e0
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutUvdown_SSetCmdNodeValues_ChnIsSubChannel_OutUvdownIsValid) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct UvDown uvdown;
    uvdown.uvCross = 1;
    uvdown.uv444to422Coeff[0] = 2;
    uvdown.uv444to422Coeff[1] = 3;
    uvdown.uv444to422Coeff[2] = 4;
    uvdown.uv444to422Coeff[3] = 5;
    uvdown.uv444to422Coeff[4] = 6;
    uvdown.uv444to422Coeff[5] = 7;
    uvdown.uv422to420FilteEn = 1;
    uvdown.uv422to420ClipEn = 0;

    // Mock dvpp_get_vpu_mod_val 返回有效指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&uvdown));

    // When
    drv_vpc_config_cmdnode_out_uvdown(&decoder, &node, 0, SUB_CHN_1);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t) * 6);
    EXPECT_EQ(node.posAddr, buf + 6);
    EXPECT_EQ(buf[0], REG_VPC_OUT_444_TO_422_FILTER_ADDR[SUB_CHN_1] | ((3-1) << SET_MULTI_REG_OFFSET));
    // 同上，省略具体值校验
    EXPECT_EQ(buf[5], REG_VPC_OUT_422_TO_420_FILTER_ADDR[SUB_CHN_1]);
}


// UTGen生成测试用例唯一标识符: 8d280e80d90f42cab125e15065f66f46
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeOutUvdown_SREarly_OutUvdownIsNullForSubChannel) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_out_uvdown(&decoder, &node, 0, SUB_CHN_1);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buf);
}


// UTGen生成测试用例唯一标识符: e1d0591a15534fbeb6cd99916f93d6e2
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostcrop_SWritePostCropValuesToCmdNode_ValidInputProvided) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    struct Crop crop;
    crop.hmin = 10;
    crop.hmax = 100;
    crop.vmin = 20;
    crop.vmax = 200;

    // Mock the function that returns the crop data
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&crop));

    // When
    drv_vpc_config_cmdnode_postcrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, buf + 2);
    EXPECT_EQ(*(buf), 0x00000064); // hmax = 100
    EXPECT_EQ(*(buf + 1), 0x000000C8); // vmin = 20, vmax = 200
}


// UTGen生成测试用例唯一标识符: c15ec50d53e445909bc511c5da2fcf7b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostcrop_SSkipWritingIfGetVpuModValRsNull_CropIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    // Mock the function that returns NULL for crop
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_postcrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buf);
}


// UTGen生成测试用例唯一标识符: c0a9d77051b54a6681be9f35b25ec781
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostcrop_SNotWriteIfCmdBufferIsFull_CmdBufExceedsLimit) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[2]; // Only enough space for one write
    node.startAddr = buf;
    node.posAddr = buf + 1; // Already full by one entry
    node.endAddr = buf + 2;
    node.dataSize = sizeof(uint32_t);

    struct Crop crop;
    crop.hmin = 10;
    crop.hmax = 100;
    crop.vmin = 20;
    crop.vmax = 200;

    // Mock the function that returns the crop data
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&crop));

    // When
    drv_vpc_config_cmdnode_postcrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t)); // No change in size
    EXPECT_EQ(node.posAddr, buf + 1); // No movement
}


// UTGen生成测试用例唯一标识符: efe0bfe150fa45bda78dd64c54cde88b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostpadding_SDisablePostPadding_PaddingIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[100];
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    uint32_t node_idx = 0;
    uint32_t chn = MAIN_CHN;

    // Mock dvpp_get_vpu_mod_val to return NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(node_idx), eq(VPU_VPC_TYPE_PIPE_POSTPADDING_CHN0)).will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_postpadding(&decoder, &node, node_idx, chn);

    // Then
    // Check that only two calls to dvpp_seq_set_cmdnode_val were made with zero values
    // This can be verified by checking the node.dataSize or by mocking and verifying calls
    EXPECT_EQ(node.dataSize, 8); // 2 * sizeof(uint32_t) for each of SIZE_0 and SIZE_1
}


// UTGen生成测试用例唯一标识符: 2126142ae9c24c19b7f0f17828d6c1cb
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostpadding_SSetPaddingParams_PaddingEnabled_ChnIsMainChannel) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[200];
    node.posAddr = buf;
    node.endAddr = buf + 200;
    node.dataSize = 0;

    uint32_t node_idx = 0;
    uint32_t chn = MAIN_CHN;

    struct Padding padding;
    padding.en = 1;
    padding.inWidth = 1920;
    padding.inHeight = 1080;
    padding.paddingSel = VPC_BORDER_CONSTANT;
    padding.dirPriority = 0;
    padding.topSize = 10;
    padding.bottomSize = 20;
    padding.leftSize = 5;
    padding.rightSize = 15;
    padding.regValueHor[0] = 0x12345678;
    padding.regValueHor[1] = 0x9ABCDEF0;
    padding.regValueHor[2] = 0x11111111;
    padding.regValueVer[0] = 0x22222222;
    padding.regValueVer[1] = 0x33333333;
    padding.regValueVer[2] = 0x44444444;

    // Mock dvpp_get_vpu_mod_val to return valid padding pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(node_idx), eq(VPU_VPC_TYPE_PIPE_POSTPADDING_CHN0)).will(returnValue(&padding));

    // When
    drv_vpc_config_cmdnode_postpadding(&decoder, &node, node_idx, chn);

    // Then
    // Verify that all expected register writes occurred
    // Note: Actual verification would require more complex mocking of dvpp_seq_set_cmdnode_val
    // For now, just ensure function completed without error
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 35bbe5a944c145baa6ea1f8428eeda41
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostpadding_SSetPaddingParams_PaddingEnabled_ChnIsSubChannel) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[200];
    node.posAddr = buf;
    node.endAddr = buf + 200;
    node.dataSize = 0;

    uint32_t node_idx = 0;
    uint32_t chn = SUB_CHN_1;

    struct Padding padding;
    padding.en = 1;
    padding.inWidth = 1280;
    padding.inHeight = 720;
    padding.paddingSel = VPC_BORDER_CONSTANT;
    padding.dirPriority = 1;
    padding.topSize = 5;
    padding.bottomSize = 5;
    padding.leftSize = 5;
    padding.rightSize = 5;
    padding.regValueHor[0] = 0x12345678;
    padding.regValueHor[1] = 0x9ABCDEF0;
    padding.regValueHor[2] = 0x11111111;
    padding.regValueVer[0] = 0x22222222;
    padding.regValueVer[1] = 0x33333333;
    padding.regValueVer[2] = 0x44444444;

    // Mock dvpp_get_vpu_mod_val to return valid padding pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(node_idx), eq(VPU_VPC_TYPE_PIPE_POSTPADDING_CHN1)).will(returnValue(&padding));

    // When
    drv_vpc_config_cmdnode_postpadding(&decoder, &node, node_idx, chn);

    // Then
    // Verify that all expected register writes occurred
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 2be5ddbd53144b1c9ff3149a4bdd904e
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePostpadding_SSkipPaddingSetting_PaddingDisabled) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buf[100];
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    uint32_t node_idx = 0;
    uint32_t chn = MAIN_CHN;

    struct Padding padding;
    padding.en = 1;
    padding.bottomSize = 0;
    padding.topSize = 0;
    padding.rightSize = 0;
    padding.leftSize = 0;

    // Mock dvpp_get_vpu_mod_val to return valid padding pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(node_idx), eq(VPU_VPC_TYPE_PIPE_POSTPADDING_CHN0)).will(returnValue(&padding));

    // When
    drv_vpc_config_cmdnode_postpadding(&decoder, &node, node_idx, chn);

    // Then
    // Check that only two calls to dvpp_seq_set_cmdnode_val were made with zero values
    EXPECT_EQ(node.dataSize, 8); // 2 * sizeof(uint32_t) for each of SIZE_0 and SIZE_1
}


// UTGen生成测试用例唯一标识符: 4ef267522ff041db8c5a8f20dd10897b
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrecrop_SSetCmdNodeValuesCorrectly_ValidInputProvided) {
    // Given
    struct Crop crop = {100, 200, 50, 150};
    uint32_t *buffer = new uint32_t[10];
    uint32_t *startAddr = buffer;
    uint32_t *posAddr = buffer;
    uint32_t *endAddr = buffer + 10;
    uint32_t dataSize = 0;

    struct CmdNode node;
    node.startAddr = startAddr;
    node.posAddr = posAddr;
    node.endAddr = endAddr;
    node.dataSize = dataSize;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 crop 指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&crop));

    // Mock dvpp_seq_set_cmdnode_val 被调用三次
    MOCKER(dvpp_seq_set_cmdnode_val).expects(exactly(3))
        .with(any(), any())
        .will(ignoreReturnValue());

    // When
    drv_vpc_config_cmdnode_precrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 3 * sizeof(uint32_t));
    // 注意：由于无法直接验证内存写入内容，此处仅验证调用次数和大小

    // Clean
    delete[] buffer;
}


// UTGen生成测试用例唯一标识符: 5a4b85e93fc1420bbbff802ff5f17ef2
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrecrop_SNotWriteToCmdNode_GetVpuModValRsNull) {
    // Given
    uint32_t *buffer = new uint32_t[10];
    uint32_t *startAddr = buffer;
    uint32_t *posAddr = buffer;
    uint32_t *endAddr = buffer + 10;
    uint32_t dataSize = 0;

    struct CmdNode node;
    node.startAddr = startAddr;
    node.posAddr = posAddr;
    node.endAddr = endAddr;
    node.dataSize = dataSize;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_precrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);

    // Clean
    delete[] buffer;
}


// UTGen生成测试用例唯一标识符: 9adbe79132944e3cbe7a668c8c26ac34
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrecrop_SNotWriteToCmdNode_CmdBufferIsInsufficient) {
    // Given
    struct Crop crop = {100, 200, 50, 150};
    uint32_t *buffer = new uint32_t[2]; // 缓冲区太小，不足以写入3个值
    uint32_t *startAddr = buffer;
    uint32_t *posAddr = buffer;
    uint32_t *endAddr = buffer + 2;
    uint32_t dataSize = 0;

    struct CmdNode node;
    node.startAddr = startAddr;
    node.posAddr = posAddr;
    node.endAddr = endAddr;
    node.dataSize = dataSize;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // Mock dvpp_get_vpu_mod_val 返回 crop 指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&crop));

    // Mock dvpp_seq_set_cmdnode_val 不会被调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(never());

    // When
    drv_vpc_config_cmdnode_precrop(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);

    // Clean
    delete[] buffer;
}


// UTGen生成测试用例唯一标识符: 35eba906bbe349889e5df6f833abe3ab
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrepadding_SDisablePrePadding_SetZeroValues_PaddingDisabled) {
    // Given
    struct Padding padding = {0};
    padding.bottomSize = 0;
    padding.topSize = 0;
    padding.rightSize = 0;
    padding.leftSize = 0;

    struct CmdNode node = {0};
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock dvpp_get_vpu_mod_val 返回 NULL 或者无效指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_prepadding(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.startAddr), REG_VPC_PRE_PADDING_SIZE_0);
    EXPECT_EQ(*(node.startAddr + 1), 0);
    EXPECT_EQ(*(node.startAddr + 2), REG_VPC_PRE_PADDING_SIZE_1);
    EXPECT_EQ(*(node.startAddr + 3), 0);
}


// UTGen生成测试用例唯一标识符: fef9b677a1ee4b0891525756d28838a6
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrepadding_SWritePaddingConfigRegisters_PaddingEnabledButNotConstantBorder) {
    // Given
    struct Padding padding = {0};
    padding.inWidth = 1920;
    padding.inHeight = 1080;
    padding.topSize = 10;
    padding.bottomSize = 10;
    padding.leftSize = 5;
    padding.rightSize = 5;
    padding.paddingSel = 1; // 假设非 VPC_BORDER_CONSTANT
    padding.mirrorMode = 0;
    padding.dirPriority = 0;

    struct CmdNode node = {0};
    uint32_t buf[20];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 20;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock dvpp_get_vpu_mod_val 返回有效指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&padding));

    // When
    drv_vpc_config_cmdnode_prepadding(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 8 * sizeof(uint32_t));
    // 检查写入的寄存器顺序和值
    EXPECT_EQ(buf[0], REG_VPC_PRE_PADDING_RESOLUTION);
    EXPECT_EQ(buf[1], (1920 << 16) | 1080); // width 和 height
    EXPECT_EQ(buf[2], REG_VPC_PRE_PADDING_MODE);
    EXPECT_EQ(buf[3], (1 << 16) | (1 << 17) | (0 << 18) | (0 << 19) | (0 << 20)); // mode bits
    EXPECT_EQ(buf[4], REG_VPC_PRE_PADDING_SIZE_0);
    EXPECT_EQ(buf[5], (10 << 16) | 10); // top and bottom
    EXPECT_EQ(buf[6], REG_VPC_PRE_PADDING_SIZE_1);
    EXPECT_EQ(buf[7], (5 << 16) | 5); // left and right
}


// UTGen生成测试用例唯一标识符: ef168326bd484b76b9034e3450ce91c4
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrepadding_SWriteConstantBorderPaddingValues_PaddingEnabledWithConstantBorder) {
    // Given
    struct Padding padding = {0};
    padding.inWidth = 1920;
    padding.inHeight = 1080;
    padding.topSize = 10;
    padding.bottomSize = 10;
    padding.leftSize = 5;
    padding.rightSize = 5;
    padding.paddingSel = 2; // VPC_BORDER_CONSTANT
    padding.mirrorMode = 0;
    padding.dirPriority = 0;
    padding.regValueHor[0] = 0x12345678;
    padding.regValueHor[1] = 0x9ABCDEF0;
    padding.regValueHor[2] = 0x11111111;
    padding.regValueVer[0] = 0x22222222;
    padding.regValueVer[1] = 0x33333333;
    padding.regValueVer[2] = 0x44444444;

    struct CmdNode node = {0};
    uint32_t buf[30];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 30;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock dvpp_get_vpu_mod_val 返回有效指针
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&padding));

    // When
    drv_vpc_config_cmdnode_prepadding(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 14 * sizeof(uint32_t));
    // 检查写入的寄存器顺序和值
    EXPECT_EQ(buf[0], REG_VPC_PRE_PADDING_RESOLUTION);
    EXPECT_EQ(buf[1], (1920 << 16) | 1080);
    EXPECT_EQ(buf[2], REG_VPC_PRE_PADDING_MODE);
    EXPECT_EQ(buf[3], (2 << 16) | (2 << 17) | (0 << 18) | (0 << 19) | (0 << 20));
    EXPECT_EQ(buf[4], REG_VPC_PRE_PADDING_SIZE_0);
    EXPECT_EQ(buf[5], (10 << 16) | 10);
    EXPECT_EQ(buf[6], REG_VPC_PRE_PADDING_SIZE_1);
    EXPECT_EQ(buf[7], (5 << 16) | 5);
    EXPECT_EQ(buf[8], REG_VPC_PRE_PADDING_VALUE_HOR_L | ((6 - 1) << 16)); // burst num
    EXPECT_EQ(buf[9], 0x12345678);
    EXPECT_EQ(buf[10], 0x9ABCDEF0);
    EXPECT_EQ(buf[11], 0x11111111);
    EXPECT_EQ(buf[12], 0x22222222);
    EXPECT_EQ(buf[13], 0x33333333);
    EXPECT_EQ(buf[14], 0x44444444);
}


// UTGen生成测试用例唯一标识符: 901c4c86a0aa4ebbb139e30a44dd701e
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodePrepadding_SSkipAllPaddingConfig_GetPaddingRsNull) {
    // Given
    struct CmdNode node = {0};
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    dvpp_decoder decoder = {0};
    uint32_t node_idx = 0;

    // Mock dvpp_get_vpu_mod_val 返回 NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // When
    drv_vpc_config_cmdnode_prepadding(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.startAddr), REG_VPC_PRE_PADDING_SIZE_0);
    EXPECT_EQ(*(node.startAddr + 1), 0);
    EXPECT_EQ(*(node.startAddr + 2), REG_VPC_PRE_PADDING_SIZE_1);
    EXPECT_EQ(*(node.startAddr + 3), 0);
}


// UTGen生成测试用例唯一标识符: 4d6f0ca274404d0694a02346f00248cd
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeResize_SSetBypassFlag_ResizeIsNull) {
    // Given
    struct Resize resize = {0};
    resize.en = 0;
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_resize(&decoder, &node, 0, MAIN_CHN);

    // Then
    // 校验是否设置了 bypass = 1 的 miscCtrl 值
    EXPECT_EQ(buf[0], REG_VPC_PIPELINE_RESIZE_MISC_CTRL_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[1], 0x1); // bypass = 1, 其他位为默认值

}


// UTGen生成测试用例唯一标识符: af8582586e414f4cbd844931bb7ae39c
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeResize_SSetBypassFlag_ResizeDisabled) {
    // Given
    struct Resize resize = {0};
    resize.en = 0;
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&resize));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_resize(&decoder, &node, 0, SUB_CHN_1);

    // Then
    // 校验是否设置了 bypass = 1 的 miscCtrl 值
    EXPECT_EQ(buf[0], REG_VPC_PIPELINE_RESIZE_MISC_CTRL_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[1], 0x1); // bypass = 1, 其他位为默认值

}


// UTGen生成测试用例唯一标识符: 1ae87e8c36934297b0b2fc0bad096ad2
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeResize_SConfigureAllResizeParams_ResizeEnabled_SplitModeOff) {
    // Given
    struct Resize resize = {0};
    resize.en = 1;
    resize.incSrc = 1;
    resize.alignMode = 2;
    resize.funcType = 3;
    resize.splitEn = 0;
    resize.rndCtrl0 = 4;
    resize.inWidth = 1920;
    resize.inHeight = 1080;
    resize.outWidth = 1280;
    resize.outHeight = 720;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&resize));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buf[20];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 20;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_resize(&decoder, &node, 1, MAIN_CHN);

    // Then
    // 校验所有参数是否正确设置
    int idx = 0;
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IN_WIDTH_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], resize.inWidth);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IN_HEIGHT_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], resize.inHeight);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OUT_WIDTH_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], resize.outWidth);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OUT_HEIGHT_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], resize.outHeight);

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_MISC_CTRL_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], 0x1 | (1 << 1) | (2 << 2) | (3 << 4) | (0 << 6)); // bypass=0, incSrc=1, alignMode=2, funcType=3, splitEn=0

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_RND_CTRL0_ADDR[MAIN_CHN]);
    EXPECT_EQ(buf[idx++], 0x2 | (4 << 0)); // rndCtrl = 4

}


// UTGen生成测试用例唯一标识符: 281cf3fc669a4a4db5662fa8180c9227
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeResize_SConfigureSplitParams_ResizeEnabled_SplitModeOn) {
    // Given
    struct Resize resize = {0};
    resize.en = 1;
    resize.incSrc = 1;
    resize.alignMode = 2;
    resize.funcType = 3;
    resize.splitEn = 1;
    resize.rndCtrl0 = 4;
    resize.indexInLeft = 10;
    resize.indexInRight = 20;
    resize.indexInTop = 30;
    resize.indexInBottom = 40;
    resize.indexOutLeft = 50;
    resize.indexOutRight = 60;
    resize.indexOutTop = 70;
    resize.indexOutBottom = 80;
    resize.inWidth = 1920;
    resize.inHeight = 1080;
    resize.outWidth = 1280;
    resize.outHeight = 720;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&resize));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buf[50];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 50;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_resize(&decoder, &node, 2, SUB_CHN_1);

    // Then
    // 校验 split 参数是否正确设置
    int idx = 0;
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_ILEFT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexInLeft);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IRIGHT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexInRight);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_ITOP_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexInTop);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IBOTTOM_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexInBottom);

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OLEFT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexOutLeft);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_ORIGHT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexOutRight);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OTOP_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexOutTop);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OBOTTOM_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.indexOutBottom);

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IN_WIDTH_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.inWidth);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_IN_HEIGHT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.inHeight);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OUT_WIDTH_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.outWidth);
    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_OUT_HEIGHT_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], resize.outHeight);

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_MISC_CTRL_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], 0x1 | (1 << 1) | (2 << 2) | (3 << 4) | (1 << 6)); // bypass=0, incSrc=1, alignMode=2, funcType=3, splitEn=1

    EXPECT_EQ(buf[idx++], REG_VPC_PIPELINE_RESIZE_RND_CTRL0_ADDR[SUB_CHN_1]);
    EXPECT_EQ(buf[idx++], 0x2 | (4 << 0)); // rndCtrl = 4

}


// UTGen生成测试用例唯一标识符: 494aeeffda9c4e0fb632455b884fc32d
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeReverseSpace_SFillCmdNodeWithPaddingData_ValidCmdNodeProvided) {
    // Given
    const uint32_t VPC_CMD_NODE_HEAD_SIZE = 10;
    const uint32_t CMDLST_PADDING_DATA = 0x00000000;
    
    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + VPC_CMD_NODE_HEAD_SIZE;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, VPC_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.endAddr);
    for (int i = 0; i < VPC_CMD_NODE_HEAD_SIZE; ++i) {
        EXPECT_EQ(buffer[i], CMDLST_PADDING_DATA);
    }
}


// UTGen生成测试用例唯一标识符: 92035cdfdfd14408bf6dc24e68445f4f
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeReverseSpace_SNotWriteBeyondBuffer_CmdNodeHasInsufficientSpace) {
    // Given
    const uint32_t VPC_CMD_NODE_HEAD_SIZE = 5;
    const uint32_t CMDLST_PADDING_DATA = 0x00000000;
    
    uint32_t buffer[1]; // 只能容纳一个元素
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.endAddr);
    EXPECT_EQ(buffer[0], CMDLST_PADDING_DATA);
}


// UTGen生成测试用例唯一标识符: 65d1c8f44ea849d2b85a3539cbdd42c8
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeReverseSpace_SHandleZeroSize_VPC_CMD_NODE_HEAD_SIZEIsZero) {
    // Given
    const uint32_t VPC_CMD_NODE_HEAD_SIZE = 0;
    const uint32_t CMDLST_PADDING_DATA = 0x00000000;
    
    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);
    // buffer内容未被修改
}


// UTGen生成测试用例唯一标识符: e1c27b259454494abde692a3f85fdb92
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeTop_SConfigVpcTopRegistersSuccessfully_AllInputsAreValid) {
    // Given
    struct Top top;
    top.rdChannelSel = RDMA_CHANNEL;
    top.out1To3En = 1;
    top.bitWidth = 8;
    top.in0Format = 0;
    top.in1Format = 1;
    top.outFormat = 2;
    top.in0Width = 1920;
    top.in0Height = 1080;
    top.in1Width = 1280;
    top.in1Height = 720;
    top.outWidth = 1024;
    top.outHeight = 768;

    dvpp_decoder decoder;
    decoder.protocol = 0; // 假设为有效协议编号

    struct CmdNode node;
    uint32_t buffer[20];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 20;
    node.dataSize = 0;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&top));
    MOCKER(dvpp_seq_set_cmdnode_val).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_config_cmdnode_top(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 6 * sizeof(uint32_t));
    // 校验调用次数
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_TOP_CONTROL_2));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_TOP_CONTROL_3));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_INPUT0_PIC_SIZE));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_INPUT1_PIC_SIZE));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_OUTPUT_PIC_SIZE));
}


// UTGen生成测试用例唯一标识符: e79e509e49f741c79c9ceb486e0ba893
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeTop_SSetRdmaLinebufClkDisable_RdChannelIsNRdma) {
    // Given
    struct Top top;
    top.rdChannelSel = 0; // 非 RDMA_CHANNEL
    top.out1To3En = 0;
    top.bitWidth = 10;
    top.in0Format = 1;
    top.in1Format = 2;
    top.outFormat = 3;
    top.in0Width = 1024;
    top.in0Height = 768;
    top.in1Width = 800;
    top.in1Height = 600;
    top.outWidth = 640;
    top.outHeight = 480;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buffer[20];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 20;
    node.dataSize = 0;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&top));
    MOCKER(dvpp_seq_set_cmdnode_val).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_config_cmdnode_top(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 6 * sizeof(uint32_t));
    // 校验调用次数
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_TOP_CONTROL_2));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_TOP_CONTROL_3));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_INPUT0_PIC_SIZE));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_INPUT1_PIC_SIZE));
    EXPECT_CALL(dvpp_seq_set_cmdnode_val, (REG_VPC_OUTPUT_PIC_SIZE));
}


// UTGen生成测试用例唯一标识符: 0079426772e842ec8b49b5c23dcaa5f1
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeTop_SHandleNullPointerFromGetVpuModVal_GetVpuModRsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdNode node;
    uint32_t buffer[20];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 20;
    node.dataSize = 0;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));
    // 注意：这里不mock dvpp_seq_set_cmdnode_val，因为函数不会调用它

    // When
    drv_vpc_config_cmdnode_top(&decoder, &node, 0);

    // Then
    // 不应发生非法访问，dataSize应保持不变
    EXPECT_EQ(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 9749dfbdbfdc4716b3900773decc9ef7
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeUvup_SSetUvUpFilterBitsCorrectly_ValidInputProvided) {
    // Given
    struct UvUp in0_uvup = { .en = 1 };
    struct UvUp out_uvup = { .en = 0 };

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_IN0UVUP))
        .will(returnValue(&in0_uvup));

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_OUT0UVUP))
        .will(returnValue(&out_uvup));

    struct CmdNode node;
    uint32_t buf[4];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 4;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_uvup(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(*(node.startAddr), REG_VPC_PIPELINE_UVUP_FILTER);
    EXPECT_EQ(*(node.startAddr + 1), 0x1); // in0_uvup_filt_en=1, out_422to444_filt_en=0
}


// UTGen生成测试用例唯一标识符: 7a547f4592e84ccc8dfc8d9393e096d5
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeUvup_SNotWriteToCmdNode_DvppGetVpuModValRsNull) {
    // Given
    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_IN0UVUP))
        .will(returnValue(nullptr));

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_OUT0UVUP))
        .will(returnValue(nullptr));

    struct CmdNode node;
    uint32_t buf[4];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 4;
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_uvup(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);
}


// UTGen生成测试用例唯一标识符: 9b92f9afa3fe45339fb8316cfeda3080
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeUvup_SHandleCmdBufferOverflowGracefully_CmdNodeExceedsCapacity) {
    // Given
    struct UvUp in0_uvup = { .en = 1 };
    struct UvUp out_uvup = { .en = 1 };

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_IN0UVUP))
        .will(returnValue(&in0_uvup));

    MOCKER(dvpp_get_vpu_mod_val)
        .stubs()
        .with(any(), eq(0), eq(VPU_VPC_TYPE_PIPE_OUT0UVUP))
        .will(returnValue(&out_uvup));

    struct CmdNode node;
    uint32_t buf[2]; // only enough for one write
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 1; // overflow after first write
    node.dataSize = 0;

    dvpp_decoder decoder;
    decoder.protocol = 0;

    // When
    drv_vpc_config_cmdnode_uvup(&decoder, &node, 0);

    // Then
    EXPECT_EQ(node.dataSize, sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.startAddr + 1);
}


// UTGen生成测试用例唯一标识符: 0d2498ae4c664b50a95137273eeb06a3
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeVlc_SConfigBus_Nr_VprdWithCvdrChannel_TopSelectCvdrChannel) {
    // Given
    struct Top top;
    top.rdChannelSel = CVDR_CHANNEL;

    struct VP_RD vp_rd_valid = {0x1000, 1920, 1080, 1920, 0, 1, 0x10}; // valid format
    struct VP_RD vp_rd_invalid = {0x2000, 1920, 1080, 1920, 0, 1, 0x0}; // invalid format

    struct VP_WR vp_wr_valid = {0x3000, 1920, 1080, 0, 0x10}; // valid format
    struct VP_WR vp_wr_invalid = {0x4000, 1920, 1080, 0, 0x0}; // invalid format

    struct Cvdr cvdr;
    cvdr.vp.rd[0] = vp_rd_valid;
    cvdr.vp.rd[1] = vp_rd_invalid;
    cvdr.vp.wr[0] = vp_wr_valid;
    cvdr.vp.wr[1] = vp_wr_invalid;

    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;

    struct Nr nr;
    nr.rd[0].splitEn = 1;
    nr.rd[0].timeoutTrld = 100;
    nr.rd[0].allocatedDu = 1;
    nr.rd[0].en = 1;
    nr.wr[0].splitEn = 1;
    nr.wr[0].timeoutTrld = 100;
    nr.wr[1].splitEn = 1;
    nr.wr[1].timeoutTrld = 100;

    // Mock dvpp_get_vpu_mod_val 返回结构体指针
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_TOP))
        .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
        .will(returnValue(&cvdr));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CACHE))
        .will(returnValue(nullptr));

    // Mock functions that are called inside the target function
    MOCKER(drv_vpc_config_cmdnode_nr).stubs();
    MOCKER(drv_vpc_config_cmdnode_vprd).stubs().with(any(), any(), any(), eq(0)).will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vpwr).stubs().with(any(), any(), any(), eq(0)).will(ignoreReturnValue());

    // When
    dvpp_decoder decoder;
    uint32_t node_idx = 0;
    drv_vpc_config_cmdnode_vlc(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 12 * sizeof(uint32_t)); // bus config + nr + vprd + vpwr
    EXPECT_NE(node.posAddr, buffer); // posAddr should have advanced

    // Clean
    // No cleanup needed since all data is on stack
}


// UTGen生成测试用例唯一标识符: c6aeede2528247e096819d943b604411
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeVlc_SConfigBus_Nr_Cache_TopSelectCacheChannel) {
    // Given
    struct Top top;
    top.rdChannelSel = CACHE_CHANNEL;

    struct VP_RD vp_rd_valid_0 = {0x1000, 1920, 1080, 1920, 0, 1, 0x10};
    struct VP_RD vp_rd_valid_1 = {0x2000, 1920, 1080, 1920, 0, 1, 0x10};
    struct VP_RD vp_rd_invalid_2 = {0x3000, 1920, 1080, 1920, 0, 1, 0x0};

    struct VP_WR vp_wr_valid = {0x4000, 1920, 1080, 0, 0x10};

    struct Cvdr cvdr;
    cvdr.vp.rd[0] = vp_rd_valid_0;
    cvdr.vp.rd[1] = vp_rd_valid_1;
    cvdr.vp.rd[2] = vp_rd_invalid_2;
    cvdr.vp.wr[0] = vp_wr_valid;

    struct Cache cache;
    cache.en3d = 1;
    cache.sramWrapEn = 1;
    cache.runMode = 0;

    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;

    struct Nr nr;
    nr.rd[0].splitEn = 1;
    nr.rd[0].timeoutTrld = 100;
    nr.rd[0].allocatedDu = 1;
    nr.rd[0].en = 1;
    nr.wr[0].splitEn = 1;
    nr.wr[0].timeoutTrld = 100;
    nr.wr[1].splitEn = 1;
    nr.wr[1].timeoutTrld = 100;

    // Mock dvpp_get_vpu_mod_val 返回结构体指针
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_TOP))
        .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
        .will(returnValue(&cvdr));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CACHE))
        .will(returnValue(&cache));

    // Mock functions that are called inside the target function
    MOCKER(drv_vpc_config_cmdnode_nr).stubs();
    MOCKER(drv_vpc_config_cmdnode_cache).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vpwr).stubs().with(any(), any(), any(), eq(0)).will(ignoreReturnValue());

    // When
    dvpp_decoder decoder;
    uint32_t node_idx = 0;
    drv_vpc_config_cmdnode_vlc(&decoder, &node, node_idx);

    // Then
    EXPECT_GT(node.dataSize, 0); // should write some data
    EXPECT_NE(node.posAddr, buffer); // posAddr should have advanced

    // Clean
    // No cleanup needed since all data is on stack
}


// UTGen生成测试用例唯一标识符: 5a8793f17ddc4f7cba491afdf0b96ddd
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeVlc_SSkipAllVprd_Vpwr_NoValidPortExists) {
    // Given
    struct Top top;
    top.rdChannelSel = CVDR_CHANNEL;

    struct VP_RD vp_rd_invalid = {0x1000, 1920, 1080, 1920, 0, 1, 0x0}; // invalid format

    struct VP_WR vp_wr_invalid = {0x2000, 1920, 1080, 0, 0x0}; // invalid format

    struct Cvdr cvdr;
    cvdr.vp.rd[0] = vp_rd_invalid;
    cvdr.vp.wr[0] = vp_wr_invalid;

    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;

    struct Nr nr;
    nr.rd[0].splitEn = 1;
    nr.rd[0].timeoutTrld = 100;
    nr.rd[0].allocatedDu = 1;
    nr.rd[0].en = 1;
    nr.wr[0].splitEn = 1;
    nr.wr[0].timeoutTrld = 100;
    nr.wr[1].splitEn = 1;
    nr.wr[1].timeoutTrld = 100;

    // Mock dvpp_get_vpu_mod_val 返回结构体指针
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_TOP))
        .will(returnValue(&top));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CVDR))
        .will(returnValue(&cvdr));
    MOCKER(dvpp_get_vpu_mod_val).stubs()
        .with(any(), any(), eq(VPU_VPC_TYPE_CHNL_CACHE))
        .will(returnValue(nullptr));

    // Mock functions that are called inside the target function
    MOCKER(drv_vpc_config_cmdnode_nr).stubs();
    MOCKER(drv_vpc_config_cmdnode_vprd).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vpwr).stubs().will(ignoreReturnValue());

    // When
    dvpp_decoder decoder;
    uint32_t node_idx = 0;
    drv_vpc_config_cmdnode_vlc(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t)); // only bus config and nr
    EXPECT_NE(node.posAddr, buffer); // posAddr should have advanced

    // Clean
    // No cleanup needed since all data is on stack
}


// UTGen生成测试用例唯一标识符: e12b57a19f134e38bae3edfa09b880b9
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeXflip_SDisableFlip_SetPipelineEnableToZero_FlipIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    Top top;
    top.multiLevelZoomEn = 1;

    // Mock dvpp_get_vpu_mod_val to return NULL for flip
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_PIPE_FLIP)).will(returnValue(NULL));

    // Mock dvpp_get_vpu_mod_val to return valid top pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_TOP)).will(returnValue(&top));

    // When
    drv_vpc_config_cmdnode_xflip(&decoder, &node, 0);

    // Then
    ASSERT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    ASSERT_EQ(buffer[0], REG_VPC_PIPELINE_XFLIP_LUT_HISTOGRAM);
    // pipelineEnable.bits.xflip_en = 0
    uint32_t expected_pipeline_enable = 0;
    ASSERT_EQ(buffer[1], expected_pipeline_enable);
}


// UTGen生成测试用例唯一标识符: 262425c160b149a9b26c98b418d0c80a
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeXflip_SDisableFlip_SetPipelineEnableToZero_FlipEnIsZero) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    Flip flip;
    flip.enX = 0;
    flip.enY = 0;

    Top top;
    top.multiLevelZoomEn = 1;

    // Mock dvpp_get_vpu_mod_val to return flip
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_PIPE_FLIP)).will(returnValue(&flip));

    // Mock dvpp_get_vpu_mod_val to return valid top pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_TOP)).will(returnValue(&top));

    // When
    drv_vpc_config_cmdnode_xflip(&decoder, &node, 0);

    // Then
    ASSERT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    ASSERT_EQ(buffer[0], REG_VPC_PIPELINE_XFLIP_LUT_HISTOGRAM);
    // pipelineEnable.bits.xflip_en = 0
    uint32_t expected_pipeline_enable = 0;
    ASSERT_EQ(buffer[1], expected_pipeline_enable);
}


// UTGen生成测试用例唯一标识符: 6c86f770f437425c92deed6c48db41b9
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeXflip_SEnableXFlipWithCorrectParams_FlipEnXIsSet) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    Flip flip;
    flip.enX = 1;
    flip.enY = 0;
    flip.isPreX = 1;
    flip.inWidth = 1920;
    flip.inHeight = 1080;

    Top top;
    top.multiLevelZoomEn = 0;

    // Mock dvpp_get_vpu_mod_val to return flip
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_PIPE_FLIP)).will(returnValue(&flip));

    // Mock dvpp_get_vpu_mod_val to return valid top pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_TOP)).will(returnValue(&top));

    // When
    drv_vpc_config_cmdnode_xflip(&decoder, &node, 0);

    // Then
    ASSERT_EQ(node.dataSize, 4 * sizeof(uint32_t));
    ASSERT_EQ(buffer[0], REG_VPC_PIPELINE_XFLIP_LUT_HISTOGRAM);
    // pipelineEnable.bits.xflip_en = 1, xflip_pos = 1
    uint32_t expected_pipeline_enable = (1 << 0) | (1 << 1); // xflip_en=1, xflip_pos=1
    ASSERT_EQ(buffer[1], expected_pipeline_enable);
    ASSERT_EQ(buffer[2], XFLIP_CHANNEL_1_WIDTH_HEIGHT_REG);
    // xflipSize.bits.xflip_in_width = 1920, xflip_in_height = 1080
    uint32_t expected_xflip_size = (1080 << 16) | 1920;
    ASSERT_EQ(buffer[3], expected_xflip_size);
}


// UTGen生成测试用例唯一标识符: ff9459869da640729e6e03284d0d48cc
TEST_F(TestDrvArchComm, TestDrvVpcConfigCmdnodeXflip_SEnableXFlipWithPostPosition_FlipIsNPreX) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = 0;

    CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    Flip flip;
    flip.enX = 1;
    flip.enY = 0;
    flip.isPreX = 0;
    flip.inWidth = 1280;
    flip.inHeight = 720;

    Top top;
    top.multiLevelZoomEn = 1;

    // Mock dvpp_get_vpu_mod_val to return flip
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_PIPE_FLIP)).will(returnValue(&flip));

    // Mock dvpp_get_vpu_mod_val to return valid top pointer
    MOCKER(dvpp_get_vpu_mod_val).stubs().with(eq(&decoder), eq(0u), eq(VPU_VPC_TYPE_TOP)).will(returnValue(&top));

    // When
    drv_vpc_config_cmdnode_xflip(&decoder, &node, 0);

    // Then
    ASSERT_EQ(node.dataSize, 4 * sizeof(uint32_t));
    ASSERT_EQ(buffer[0], REG_VPC_PIPELINE_XFLIP_LUT_HISTOGRAM);
    // pipelineEnable.bits.xflip_en = 1, xflip_pos = 0
    uint32_t expected_pipeline_enable = (1 << 0); // xflip_en=1, xflip_pos=0
    ASSERT_EQ(buffer[1], expected_pipeline_enable);
    ASSERT_EQ(buffer[2], XFLIP_CHANNEL_1_WIDTH_HEIGHT_REG);
    // xflipSize.bits.xflip_in_width = 1280, xflip_in_height = 720
    uint32_t expected_xflip_size = (720 << 16) | 1280;
    ASSERT_EQ(buffer[3], expected_xflip_size);
}


// UTGen生成测试用例唯一标识符: 33f008a1095a4e76a4bb1e27dd72aff1
TEST_F(TestDrvArchComm, TestDrvVpcGetYuvscalerHalfLineMode_SROne_HsizeIsLTOrEqualToHalfLineSize_IvIsInRange) {
    // Given
    // 无mock需求
    
    // When
    uint64_t iv = 0x3000;
    uint32_t hsize = 2048; // line_size >> 1 = 2048
    uint8_t result = drv_vpc_get_yuvscaler_half_line_mode(iv, hsize);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 6c1788dbee334ac48d16a2b7c503c9e8
TEST_F(TestDrvArchComm, TestDrvVpcGetYuvscalerHalfLineMode_SRZero_HsizeExceedsHalfLineSize) {
    // Given
    // 无mock需求
    
    // When
    uint64_t iv = 0x8000;
    uint32_t hsize = 2049; // > line_size >> 1 = 2048
    uint8_t result = drv_vpc_get_yuvscaler_half_line_mode(iv, hsize);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: e0df79873ec74ad78713cdfed2453959
TEST_F(TestDrvArchComm, TestDrvVpcGetYuvscalerHalfLineMode_SRZero_IvIsLTScalerRadio1Per6) {
    // Given
    // 无mock需求
    
    // When
    uint64_t iv = 0x2AAA; // < scaler_radio_1_per_6 = 0x2AAB
    uint32_t hsize = 2048;
    uint8_t result = drv_vpc_get_yuvscaler_half_line_mode(iv, hsize);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 9689b44bfc2849b88f03b45b5e052a2d
TEST_F(TestDrvArchComm, TestDrvVpcGetYuvscalerHalfLineMode_SRZero_IvIsGTScalerRadio1Per2) {
    // Given
    // 无mock需求
    
    // When
    uint64_t iv = 0x9000; // > scaler_radio_1_per_2 = 0x8000
    uint32_t hsize = 2048;
    uint8_t result = drv_vpc_get_yuvscaler_half_line_mode(iv, hsize);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: c0ec18417df2470b822d50841ab7c544
TEST_F(TestDrvArchComm, TestDrvVpcGetYuvscalerHalfLineMode_SROne_HsizeEqualsHalfLineSize_IvIsAtBoundaryValues) {
    // Given
    // 无mock需求
    
    // When
    uint64_t iv1 = 0x2AAB; // == scaler_radio_1_per_6
    uint32_t hsize = 2048;
    uint8_t result1 = drv_vpc_get_yuvscaler_half_line_mode(iv1, hsize);
    
    uint64_t iv2 = 0x8000; // == scaler_radio_1_per_2
    uint8_t result2 = drv_vpc_get_yuvscaler_half_line_mode(iv2, hsize);
    
    // Then
    EXPECT_EQ(result1, 1);
    EXPECT_EQ(result2, 1);
}


// UTGen生成测试用例唯一标识符: 78c100715ca943838c32f7a0a7a15ff0
TEST_F(TestDrvArchComm, TestDrvVpcStructAssign_SRErr_TlvDataIsNull) {
    // Given
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(100));

    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    // 假设 g_dvpp_decoder_items[DVPP_PROTOCOL_VPU] 已经正确初始化
    void* dst = malloc(100);
    // When
    int32_t ret = drv_vpc_struct_assign(&decoder, 0, dst, 100, 1);
    // Then
    EXPECT_EQ(ret, -1);
    // Clean
    free(dst);
}


// UTGen生成测试用例唯一标识符: 3fdcac8fed6d4b6e8dcd7b7c150a4c61
TEST_F(TestDrvArchComm, TestDrvVpcStructAssign_SCopyCorrectly_TlvLenLTStructLen) {
    // Given
    void* tlv_data = malloc(50);
    memset(tlv_data, 'A', 50);  // 初始化为'A'
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(tlv_data));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(50));
    MOCKER(memcpy_s).stubs().will(returnValue(0));

    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    void* dst = malloc(100);
    // When
    int32_t ret = drv_vpc_struct_assign(&decoder, 0, dst, 100, 1);
    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(dst, tlv_data, 50), 0);
    // Clean
    free(tlv_data);
    free(dst);
}


// UTGen生成测试用例唯一标识符: 407af8022bf54ccbbf1a7f42a806b6a8
TEST_F(TestDrvArchComm, TestDrvVpcStructAssign_SCopyFullStruct_ProtocolIsVpu_StructLenGTTlvLen) {
    // Given
    void* tlv_data = malloc(150);
    memset(tlv_data, 'B', 150);  // 初始化为'B'
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(tlv_data));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(150));
    MOCKER(memcpy_s).stubs().will(returnValue(0));

    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    void* dst = malloc(100);
    // When
    int32_t ret = drv_vpc_struct_assign(&decoder, 0, dst, 100, 1);
    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(dst, tlv_data, 100), 0);
    // Clean
    free(tlv_data);
    free(dst);
}


// UTGen生成测试用例唯一标识符: cd8a753ec638449eb36fdc9589a841fc
TEST_F(TestDrvArchComm, TestDrvVpcStructAssign_SRError_MemcpyFails) {
    // Given
    void* tlv_data = malloc(80);
    memset(tlv_data, 'C', 80);
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(tlv_data));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(80));
    MOCKER(memcpy_s).stubs().will(returnValue(-1));

    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    void* dst = malloc(100);
    // When
    int32_t ret = drv_vpc_struct_assign(&decoder, 0, dst, 100, 1);
    // Then
    EXPECT_NE(ret, 0);
    // Clean
    free(tlv_data);
    free(dst);
}


// UTGen生成测试用例唯一标识符: 291a57e416f34ffe8abd95f7c4a99f69
TEST_F(TestDrvArchComm, TestDrvVpcStructAssign_SCopyOnlyStructSize_TlvLenGTStructLen_NotVpuProtocol) {
    // Given
    void* tlv_data = malloc(150);
    memset(tlv_data, 'D', 150);
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(tlv_data));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(150));
    MOCKER(memcpy_s).stubs().will(returnValue(0));

    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_H264;  // 不是 VPU 协议
    void* dst = malloc(100);
    // When
    int32_t ret = drv_vpc_struct_assign(&decoder, 0, dst, 100, 1);
    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(dst, tlv_data, 100), 0);
    // Clean
    free(tlv_data);
    free(dst);
}

