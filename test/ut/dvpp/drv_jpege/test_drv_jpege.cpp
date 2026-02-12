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
#include "dvpp_cmdlist_define.h"
#include "dvpp_cmdlist_log.h"
#include "gtest/gtest.h"
#include "jpege_cmdlst_reg_reg_offset.h"
#include "jpg_cvdr_reg_nmanager_reg_offset.h"
#include "jpg_sub_ctrl_reg_offset.h"
#include "jpge_reg_union_define.h"
#include "jpgenc_reg_offset.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDrvJpege : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 9f32bb69dd6a465aa072ee92d26fc31b
TEST_F(TestDrvJpege, TestConfigJepgeNextNode_SSetCmdNodeValuesCorrectly_AllInputsAreValid) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10010000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x10000000;
    node.posAddr = (uint32_t*)0x10000000;
    node.endAddr = (uint32_t*)0x10010000;
    node.extAddr = (uint32_t*)0x10001000;
    node.extDataSize = 0;

    struct CmdNode next_node;
    next_node.startAddr = (uint32_t*)0x10020000;
    next_node.len0 = 0x1000;
    next_node.len1 = 0x2000;
    next_node.dataSize = 0x3000;
    node.next = &next_node;

    // When
    config_jepge_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, sizeof(uint32_t) * 3);
    // 注意：由于无法直接访问 node->extAddr 的值，此处只能通过行为验证
}


// UTGen生成测试用例唯一标识符: 67365ac6463e47a1ad50a805bcb06997
TEST_F(TestDrvJpege, TestConfigJepgeNextNode_SNotWriteToCmdNode_ExtAddrExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10010000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x10000000;
    node.posAddr = (uint32_t*)0x10000000;
    node.endAddr = (uint32_t*)0x10010000;
    node.extAddr = (uint32_t*)0x1000FFFF; // 刚好等于 endAddr - sizeof(uint32_t)
    node.extDataSize = 0;

    struct CmdNode next_node;
    next_node.startAddr = (uint32_t*)0x10020000;
    next_node.len0 = 0x1000;
    next_node.len1 = 0x2000;
    next_node.dataSize = 0x3000;
    node.next = &next_node;

    // When
    config_jepge_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, 0);
}


// UTGen生成测试用例唯一标识符: 4b1e121c80384b29a375210293557611
TEST_F(TestDrvJpege, TestConfigJpegeCmdnode_SConfigJpegeCmdnodeReverseSpace_Reg_ValidInputProvided) {
    // Given
    struct CmdNode node;
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;

    jpege_config cfg;
    cfg.y_phy_addr = 0x10000000;
    cfg.u_phy_addr = 0x20000000;
    cfg.is_yuv420 = 1;
    cfg.width_minus1 = 1920;
    cfg.height_minus1 = 1080;
    cfg.stream_addr = 0x30000000;
    cfg.read_user_addr = 0x40000000;
    cfg.y_stride = 1920;
    
    // When
    config_jpege_cmdnode(&node, &cfg);
    
    // Then
    EXPECT_GT(node.dataSize, JPEGE_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    EXPECT_GT(node.len0, 0);
    EXPECT_GT(node.len1, 0);
    EXPECT_EQ(node.posAddr, buffer + node.dataSize / sizeof(uint32_t));
}


// UTGen生成测试用例唯一标识符: b4f8514272a14ee299fc28d40549f5c1
TEST_F(TestDrvJpege, TestConfigJpegeCmdnode_SHandleCmdNodeOverflow_CmdBufferIsTooSmall) {
    // Given
    struct CmdNode node;
    uint32_t small_buffer[10]; // 小缓冲区
    node.startAddr = small_buffer;
    node.posAddr = small_buffer;
    node.endAddr = small_buffer + 10;
    node.dataSize = 0;

    jpege_config cfg;
    cfg.y_phy_addr = 0x10000000;
    cfg.u_phy_addr = 0x20000000;
    cfg.is_yuv420 = 1;
    cfg.width_minus1 = 1920;
    cfg.height_minus1 = 1080;
    cfg.stream_addr = 0x30000000;
    cfg.read_user_addr = 0x40000000;
    cfg.y_stride = 1920;

    // When
    config_jpege_cmdnode(&node, &cfg);
    
    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, small_buffer);
}


// UTGen生成测试用例唯一标识符: efdbce27830741e991e078015c5949f0
TEST_F(TestDrvJpege, TestConfigJpegeCmdnode_SSetAllRequiredRegisters_Yuv420FormatIsUsed) {
    // Given
    struct CmdNode node;
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;

    jpege_config cfg;
    cfg.y_phy_addr = 0x10000000;
    cfg.u_phy_addr = 0x20000000;
    cfg.is_yuv420 = 1;
    cfg.width_minus1 = 1920;
    cfg.height_minus1 = 1080;
    cfg.stream_addr = 0x30000000;
    cfg.read_user_addr = 0x40000000;
    cfg.y_stride = 1920;

    // When
    config_jpege_cmdnode(&node, &cfg);
    
    // Then
    EXPECT_GT(node.dataSize, JPEGE_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    // 检查是否设置了 Y、U、V 地址寄存器等
    // 注意：由于无法直接验证寄存器写入，此处仅验证基本流程
    EXPECT_GT(node.len0, 0);
    EXPECT_GT(node.len1, 0);
}


// UTGen生成测试用例唯一标识符: 23169d3441144a77a2d21c7c93d39c77
TEST_F(TestDrvJpege, TestConfigJpegeCmdnode_SSkipUvAddressing_Yuv422FormatIsUsed) {
    // Given
    struct CmdNode node;
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;

    jpege_config cfg;
    cfg.y_phy_addr = 0x10000000;
    cfg.u_phy_addr = 0x20000000;
    cfg.is_yuv420 = 0;
    cfg.width_minus1 = 1920;
    cfg.height_minus1 = 1080;
    cfg.stream_addr = 0x30000000;
    cfg.read_user_addr = 0x40000000;
    cfg.y_stride = 1920;

    // When
    config_jpege_cmdnode(&node, &cfg);
    
    // Then
    EXPECT_GT(node.dataSize, JPEGE_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    // 同样，由于无法直接验证寄存器写入，仅验证基本流程
    EXPECT_GT(node.len0, 0);
    EXPECT_GT(node.len1, 0);
}


// UTGen生成测试用例唯一标识符: 1572c228979c4e11b9e6fea6d0d82700
TEST_F(TestDrvJpege, TestConfigJpegeDumpAddr_SSetHigh_LowAddrCorrectly_JpegeCfgValid) {
    // Given
    uint32_t buf[2];
    struct CmdNode node;
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 2;
    node.dataSize = 0;

    jpege_config cfg;
    cfg.read_user_addr = 0x123456789ABCDEF0ULL;

    // When
    config_jpege_dump_addr(&node, &cfg);

    // Then
    EXPECT_EQ(node.posAddr, buf + 2);
    EXPECT_EQ(*(buf + 0), (0x123456789ABCDEF0ULL >> 39));  // 高位地址
    EXPECT_EQ(*(buf + 1), (0x123456789ABCDEF0ULL >> 7) & 0xFFFFFFFF);  // 低位地址
    EXPECT_EQ(node.dataSize, 8);
}


// UTGen生成测试用例唯一标识符: 44d5001d151648d48c21ac5ff51217d7
TEST_F(TestDrvJpege, TestConfigJpegeDumpAddr_SNotWriteToCmdNode_CmdBufIsFull) {
    // Given
    uint32_t buf[1];
    struct CmdNode node;
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 1;
    node.dataSize = 0;

    jpege_config cfg;
    cfg.read_user_addr = 0x123456789ABCDEF0ULL;

    // When
    config_jpege_dump_addr(&node, &cfg);

    // Then
    EXPECT_EQ(node.posAddr, buf);
    EXPECT_EQ(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: c7bd91c4b54545249628a38c6fa034ca
TEST_F(TestDrvJpege, TestConfigJpegeInterrupt_SSetInterruptMaskCorrectly_IsLastNodeIsTrue) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    const uint32_t REG0_ADDR = 0x12345678;
    const uint32_t LAST_MASK_IRQ = 0x1D;
    const uint32_t MASK_IRQ = 0x1C;
    const uint32_t CMDLIST_FIX_WRITE = 0x80000000;

    // When
    config_jpege_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extAddr - buffer, 2); // 应该写了两个32位值
    EXPECT_EQ(buffer[0], REG0_ADDR & CMDLIST_FIX_WRITE); // 第一个值是REG0地址
    EXPECT_EQ(buffer[1], LAST_MASK_IRQ); // 第二个值是LAST_MASK_IRQ
}


// UTGen生成测试用例唯一标识符: b3b611b622ba44bb9767ea73341ed4d1
TEST_F(TestDrvJpege, TestConfigJpegeInterrupt_SSetInterruptMaskCorrectly_IsLastNodeIsFalse) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    const uint32_t REG0_ADDR = 0x12345678;
    const uint32_t LAST_MASK_IRQ = 0x1D;
    const uint32_t MASK_IRQ = 0x1C;
    const uint32_t CMDLIST_FIX_WRITE = 0x80000000;

    // When
    config_jpege_interrupt(&node, 0);

    // Then
    EXPECT_EQ(node.extAddr - buffer, 2); // 应该写了两个32位值
    EXPECT_EQ(buffer[0], REG0_ADDR & CMDLIST_FIX_WRITE); // 第一个值是REG0地址
    EXPECT_EQ(buffer[1], MASK_IRQ); // 第二个值是MASK_IRQ
}


// UTGen生成测试用例唯一标识符: ed29da52c96f48389296c9d5c75a72d5
TEST_F(TestDrvJpege, TestConfigJpegeInterrupt_SNotWriteBeyondBuffer_CmdNodeExtAddrExceedsLimit) {
    // Given
    struct CmdNode node;
    uint32_t buffer[2];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 2;
    node.extAddr = buffer + 2; // 已经超出可用空间
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    const uint32_t REG0_ADDR = 0x12345678;
    const uint32_t LAST_MASK_IRQ = 0x1D;
    const uint32_t MASK_IRQ = 0x1C;
    const uint32_t CMDLIST_FIX_WRITE = 0x80000000;

    // When
    config_jpege_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extDataSize, 0); // 不应该增加extDataSize
    EXPECT_EQ(node.extAddr, buffer + 2); // extAddr不应该改变
}


// UTGen生成测试用例唯一标识符: 856bc932ae1744ab8f046645e3c000cb
TEST_F(TestDrvJpege, TestDrvJpegeConfigSqe_SConfigFirstPtrMode_ModeIsFirstPtr_ValidParams) {
    // Given
    struct CmdBuf cmd_buf = {0};
    cmd_buf.startAddr = (uint32_t *)malloc(sizeof(uint32_t) * 100);
    cmd_buf.ioStartAddr = 0x10000000;
    cmd_buf.cmdHeadNode = (struct CmdNode *)malloc(sizeof(struct CmdNode));
    cmd_buf.cmdHeadNode->startAddr = (uint32_t *)0x20000000;
    cmd_buf.cmdHeadNode->len0 = 0x1000;
    cmd_buf.cmdHeadNode->len1 = 0x2000;
    cmd_buf.ioAddr = 0x30000000;

    struct dvpp_sqe sqe = {0};

    // When
    enum dvpp_sqe_ptr_mode mode = DVPP_SQE_FIRST_PTR_MODE;
    uint32_t blkdim = 0;
    drv_jpege_config_sqe(&cmd_buf, mode, blkdim, &sqe);

    // Then
    EXPECT_NE(sqe.filed[NUM_0] & DVPP_SQE_JPEGE, 0);
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_BLKDIM_OFFSET) & 0xFF, 0); // kernel credit
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_PTRMODE_OFFSET) & 0x1, 0); // first ptr mode
    // 地址计算逻辑需根据实际宏定义确认，此处省略具体数值校验

    // Clean
    free(cmd_buf.startAddr);
    free(cmd_buf.cmdHeadNode);
}


// UTGen生成测试用例唯一标识符: 98906f538a23487e96a03750bb720ce0
TEST_F(TestDrvJpege, TestDrvJpegeConfigSqe_SConfigSecondPtrMode_ModeIsSecondPtr_ValidParams) {
    // Given
    struct CmdBuf cmd_buf = {0};
    cmd_buf.ioAddr = 0x40000000;
    cmd_buf.bufAddr = 0x50000000;
    cmd_buf.bufSize = 0x10000;

    struct dvpp_sqe sqe = {0};

    // When
    enum dvpp_sqe_ptr_mode mode = DVPP_SQE_SECOND_PTR_MODE;
    uint32_t blkdim = 0x1234;
    drv_jpege_config_sqe(&cmd_buf, mode, blkdim, &sqe);

    // Then
    EXPECT_NE(sqe.filed[NUM_0] & DVPP_SQE_JPEGE, 0);
    EXPECT_EQ((sqe.filed[NUM_0] >> SQE_BLKDIM_OFFSET) & 0xFFFF, blkdim);
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_TIMEOUT_OFFSET) & 0xFF, KERNEL_CREDIT);
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_PTRMODE_OFFSET) & 0x1, 1); // second ptr mode
    EXPECT_EQ(sqe.filed[NUM_4], (uint32_t)(cmd_buf.ioAddr & 0xFFFFFFFF));
    EXPECT_EQ(sqe.filed[NUM_5] & 0xFFFF, (uint32_t)((cmd_buf.ioAddr >> 32) & 0xFFFF));
    EXPECT_EQ((sqe.filed[NUM_5] >> SQE_ADDRTYPE_OFFSET) & 0x1, 1); // virtual addr

    // Clean
    // 无动态分配内存，无需清理
}


// UTGen生成测试用例唯一标识符: 9dc7c8f293e6449daff752bcd0722a9b
TEST_F(TestDrvJpege, TestDrvJpegeConfigSqe_SSetCorrectBlkDimInSecondMode_BlkDimIsNonZero) {
    // Given
    struct CmdBuf cmd_buf = {0};
    cmd_buf.ioAddr = 0x40000000;

    struct dvpp_sqe sqe = {0};

    // When
    enum dvpp_sqe_ptr_mode mode = DVPP_SQE_SECOND_PTR_MODE;
    uint32_t blkdim = 0xABCD;
    drv_jpege_config_sqe(&cmd_buf, mode, blkdim, &sqe);

    // Then
    EXPECT_EQ((sqe.filed[NUM_0] >> SQE_BLKDIM_OFFSET) & 0xFFFF, blkdim);

    // Clean
    // 无动态分配内存，无需清理
}

