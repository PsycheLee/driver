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

#include "drv_jpegd.h"
#include "drv_jpegd_comm.h"
#include "dvpp_cmdlist_num_define.h"
#include "dvpp_tlv_types.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDrvJpegd : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: e21aa4a76e0340189d75bf42cab9caee
TEST_F(TestDrvJpegd, TestDrvJpegdBuildCmdnode_SREarly_JpegdConfigIsNull) {
    // Given
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));
    
    dvpp_decoder decoder;
    CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buf[100];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 100;
    node.dataSize = 0;

    // When
    drv_jpegd_build_cmdnode(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: d4cb97fd32074b889807948e949efe7b
TEST_F(TestDrvJpegd, TestDrvJpegdBuildCmdnode_SConfigureCmdNodeSuccessfully_ValidJpegdConfigProvided) {
    // Given
    JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.outputType = 1;
    config.yPhyAddr = 0x10000000;
    config.cPhyAddr = 0x10100000;
    config.yStride = 1920;
    config.cStride = 1920;
    config.phyStrStart = 0x20000000;
    config.phyStrEnd = 0x20100000;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.dri = 0;
    config.yFac = 1;
    config.uFac = 1;
    config.vFac = 1;
    config.quantTable[0] = 0x12345678;
    config.huffmanTable[0] = 0x87654321;
    config.huffmanMinTable[0] = 0x11111111;
    config.huffmanBaseTable[0] = 0x22222222;
    config.huffmanSymbolTable[0] = 0x33333333;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&config));

    dvpp_decoder decoder;
    CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buf[1000];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 1000;
    node.dataSize = 0;

    // When
    drv_jpegd_build_cmdnode(&decoder, &node, node_idx);

    // Then
    EXPECT_GT(node.dataSize, 0);
    EXPECT_NE(node.posAddr, buf);
}


// UTGen生成测试用例唯一标识符: 6d7a794d09ef49feb9caf464dfd1b16c
TEST_F(TestDrvJpegd, TestDrvJpegdBuildCmdnode_SHandleBufferOverflowGracefully_CmdBufIsInsufficient) {
    // Given
    JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.outputType = 1;
    config.yPhyAddr = 0x10000000;
    config.cPhyAddr = 0x10100000;
    config.yStride = 1920;
    config.cStride = 1920;
    config.phyStrStart = 0x20000000;
    config.phyStrEnd = 0x20100000;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.dri = 0;
    config.yFac = 1;
    config.uFac = 1;
    config.vFac = 1;
    config.quantTable[0] = 0x12345678;
    config.huffmanTable[0] = 0x87654321;
    config.huffmanMinTable[0] = 0x11111111;
    config.huffmanBaseTable[0] = 0x22222222;
    config.huffmanSymbolTable[0] = 0x33333333;

    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(&config));

    // Mock dvpp_seq_set_cmdnode_val 来模拟缓冲区不足
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once()).with(any(), any()).will(ignoreReturnValue());

    dvpp_decoder decoder;
    CmdNode node;
    uint32_t node_idx = 0;

    // 设置很小的缓冲区，确保写入会失败
    uint32_t buf[2];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 2;
    node.dataSize = 0;

    // When
    drv_jpegd_build_cmdnode(&decoder, &node, node_idx);

    // Then
    EXPECT_EQ(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 9f56c53771434e579fa152977d7ba670
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetInterrupt_SSetInterruptForLastNode_IsLastNodeIsTrue) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[12];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 12;
    node.extAddr = node.startAddr;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    drv_jpegd_cmdnode_set_interrupt(&node, 1);

    // Then
    EXPECT_EQ(*(node.extAddr - 12), SOC_jpg_sub_ctrl_JPGDEC_CRG_CFG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 11), ENABLE);
    EXPECT_EQ(*(node.extAddr - 10), SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 9), IRQ_CLEAR);
    EXPECT_EQ(*(node.extAddr - 8), SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 7), 0xB0002); // isLastNode == 1
    EXPECT_EQ(*(node.extAddr - 6), SOC_jpg_sub_ctrl_JPGDEC_SHIM_AWUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 5), SMMU_VALUE);
    EXPECT_EQ(*(node.extAddr - 4), SOC_jpg_sub_ctrl_JPGDEC_SHIM_ARUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 3), SMMU_VALUE);
    EXPECT_EQ(*(node.extAddr - 2), SOC_jpg_sub_ctrl_JPGCMDLST0_CLK_EN_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 1), ENABLE);
    EXPECT_EQ(node.extDataSize, 12 * sizeof(uint32_t));

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: fd8b7ad6637f4494a8ed73ee60d19d7c
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetInterrupt_SSetInterruptForNonLastNode_IsLastNodeIsFalse) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[12];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 12;
    node.extAddr = node.startAddr;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    drv_jpegd_cmdnode_set_interrupt(&node, 0);

    // Then
    EXPECT_EQ(*(node.extAddr - 12), SOC_jpg_sub_ctrl_JPGDEC_CRG_CFG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 11), ENABLE);
    EXPECT_EQ(*(node.extAddr - 10), SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 9), IRQ_CLEAR);
    EXPECT_EQ(*(node.extAddr - 8), SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 7), MASK_IRQ); // isLastNode != 1
    EXPECT_EQ(*(node.extAddr - 6), SOC_jpg_sub_ctrl_JPGDEC_SHIM_AWUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 5), SMMU_VALUE);
    EXPECT_EQ(*(node.extAddr - 4), SOC_jpg_sub_ctrl_JPGDEC_SHIM_ARUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 3), SMMU_VALUE);
    EXPECT_EQ(*(node.extAddr - 2), SOC_jpg_sub_ctrl_JPGCMDLST0_CLK_EN_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(*(node.extAddr - 1), ENABLE);
    EXPECT_EQ(node.extDataSize, 12 * sizeof(uint32_t));

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 5931a98e808d461e8870c0309071e353
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetInterrupt_SNotWriteToCmdBuffer_CmdBufferIsFull) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[2]; // 只有2个元素的空间
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 1; // 只有一个元素的空间
    node.extAddr = node.startAddr;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    drv_jpegd_cmdnode_set_interrupt(&node, 1);

    // Then
    // 由于缓冲区不足，不会写入任何数据，extDataSize 应为0
    EXPECT_EQ(node.extDataSize, 0);

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 04fd86b150d74370ba6e07a7dd70b625
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetNextNode_SSetNextNodeSuccessfully_CmdBuf_NodeAreValid) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.posAddr = (uint32_t *)0x10001000;
    cmd_buf.endAddr = (uint32_t *)0x10010000;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct CmdNode node;
    node.startAddr = (uint32_t *)0x10001000;
    node.posAddr = (uint32_t *)0x10001000;
    node.endAddr = (uint32_t *)0x10002000;
    node.dataSize = 0x1000;
    node.extAddr = (uint32_t *)0x10002000;
    node.extDataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;
    node.headInfo = {0};
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    struct CmdNode next_node;
    next_node.startAddr = (uint32_t *)0x10003000;
    next_node.posAddr = (uint32_t *)0x10003000;
    next_node.endAddr = (uint32_t *)0x10004000;
    next_node.dataSize = 0x2000;
    next_node.extAddr = (uint32_t *)0x10004000;
    next_node.extDataSize = 0;
    next_node.next = nullptr;
    next_node.prev = nullptr;
    next_node.headInfo = {0};
    next_node.len0 = 0;
    next_node.len1 = 0;
    next_node.isNeedWrBack = 0;
    next_node.wrBackRegAddr = 0;
    next_node.wrBackSize = 0;
    next_node.wrBackValAddr = 0;

    node.next = &next_node;

    // Mock external function calls
    uint32_t expected_len = ALIGN_UP(next_node.dataSize, ADDR_ALIGN_SIZE);
    uint64_t baseAddr = (uint64_t)(uintptr_t)(next_node.startAddr) -
                        (uint64_t)(uintptr_t)(cmd_buf.startAddr) + cmd_buf.ioStartAddr;

    // Expectations for dvpp_ext_set_cmdnode_val calls
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(6))
        .with(any(), eq(SOC_CMDLST_REG_CMDLST_HW_BUF_LEN_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(6))
        .with(any(), eq(expected_len >> LOW_BIT))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(6))
        .with(any(), eq(SOC_CMDLST_REG_CMDLST_HW_AXI_ADDR_H_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(6))
        .with(any(), eq(baseAddr >> 39))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(6))
        .with(any(), eq((baseAddr >> NUM_7) & 0xFFFFFFFF))
        .will(ignoreReturnValue());

    // When
    drv_jpegd_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, 3 * sizeof(uint32_t));
}


// UTGen生成测试用例唯一标识符: f9a324cc1f3048b59cdce7395a37099d
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetNextNode_SNotWriteBeyondBuffer_ExtAddrExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.posAddr = (uint32_t *)0x10001000;
    cmd_buf.endAddr = (uint32_t *)0x10010000;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct CmdNode node;
    node.startAddr = (uint32_t *)0x10001000;
    node.posAddr = (uint32_t *)0x10001000;
    node.endAddr = (uint32_t *)0x10002000;
    node.dataSize = 0x1000;
    node.extAddr = (uint32_t *)0x10001FF0; // close to endAddr
    node.extDataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;
    node.headInfo = {0};
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    struct CmdNode next_node;
    next_node.startAddr = (uint32_t *)0x10003000;
    next_node.posAddr = (uint32_t *)0x10003000;
    next_node.endAddr = (uint32_t *)0x10004000;
    next_node.dataSize = 0x2000;
    next_node.extAddr = (uint32_t *)0x10004000;
    next_node.extDataSize = 0;
    next_node.next = nullptr;
    next_node.prev = nullptr;
    next_node.headInfo = {0};
    next_node.len0 = 0;
    next_node.len1 = 0;
    next_node.isNeedWrBack = 0;
    next_node.wrBackRegAddr = 0;
    next_node.wrBackSize = 0;
    next_node.wrBackValAddr = 0;

    node.next = &next_node;

    // Mock external function calls to ensure they are not called due to overflow
    MOCKER(dvpp_ext_set_cmdnode_val).expects(never());

    // When
    drv_jpegd_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, 0);
}


// UTGen生成测试用例唯一标识符: b41ae3521db74784930be8990e05cdcc
TEST_F(TestDrvJpegd, TestDrvJpegdCmdnodeSetNextNode_SHandleNullNextNode_NextNodeIsNull) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.posAddr = (uint32_t *)0x10001000;
    cmd_buf.endAddr = (uint32_t *)0x10010000;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct CmdNode node;
    node.startAddr = (uint32_t *)0x10001000;
    node.posAddr = (uint32_t *)0x10001000;
    node.endAddr = (uint32_t *)0x10002000;
    node.dataSize = 0x1000;
    node.extAddr = (uint32_t *)0x10002000;
    node.extDataSize = 0;
    node.next = nullptr; // null next node
    node.prev = nullptr;
    node.headInfo = {0};
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // Mock external function calls to ensure they are not called when next is null
    MOCKER(dvpp_ext_set_cmdnode_val).expects(never());

    // When
    drv_jpegd_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    // No crash expected, no writes should happen
}

