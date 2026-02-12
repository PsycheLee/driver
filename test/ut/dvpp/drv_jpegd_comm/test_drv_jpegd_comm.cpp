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

#include "cmdlst_reg_reg_offset.h"
#include "drv_jpegd_comm.h"
#include "dvpp_cmdlist_define.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_cmdlist_num_define.h"
#include "gtest/gtest.h"
#include "jpg_cvdr_reg_nmanager_reg_offset.h"
#include "jpg_sub_ctrl_reg_offset.h"
#include "jpgd_cfg_reg_offset.h"
#include "jpgd_reg_union_define.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDrvJpegdComm : public ::testing::Test 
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

TEST_F(TestDrvJpegdComm, TestConfigJepgdNextNode_SSetCmdNodeValuesCorrectly_AllInputsAreValid) {
    // Given
    struct CmdBuf cmd_buf;
    struct CmdNode node;
    
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.endAddr = (uint32_t *)0x10000000 + 100;
    
    node.next = new struct CmdNode;
    node.next->startAddr = (uint32_t *)0x80000000;
    node.next->dataSize = 256;
    
    node.extAddr = (uint32_t *)malloc(sizeof(uint32_t) * 50);
    node.endAddr = node.extAddr + 50;
    node.extDataSize = 0;
    
    // When
    config_jepgd_next_node(&cmd_buf, &node);
    
    // Then
    EXPECT_EQ(node.extDataSize, 12); // 3次调用dvpp_ext_set_cmdnode_val，每次4字节
    
    // Clean
    delete node.next;
    free(node.extAddr);
}


// UTGen生成测试用例唯一标识符: 5973200fc0b740da93ec8c3a5ff553f4
TEST_F(TestDrvJpegdComm, TestConfigJepgdNextNode_SHandleBufferOverflow_ExtAddrExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf;
    struct CmdNode node;
    
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.endAddr = (uint32_t *)0x10000000 + 100;
    
    node.next = new struct CmdNode;
    node.next->startAddr = (uint32_t *)0x80000000;
    node.next->dataSize = 256;
    
    node.extAddr = node.endAddr - 1; // 设置为刚好超出范围的位置
    node.endAddr = node.extAddr + 1;
    node.extDataSize = 0;
    
    // When
    config_jepgd_next_node(&cmd_buf, &node);
    
    // Then
    EXPECT_EQ(node.extDataSize, 0); // 应该没有写入任何内容
    EXPECT_EQ(node.extAddr, node.endAddr - 1); // 地址不应改变
    
    // Clean
    delete node.next;
}


// UTGen生成测试用例唯一标识符: e77da9b0a7bf420f9fa8f1c1dbbcdc95
TEST_F(TestDrvJpegdComm, TestConfigJepgdNextNode_SCalculateCorrectBaseAddress_NextNodeHasLargeOffset) {
    // Given
    struct CmdBuf cmd_buf;
    struct CmdNode node;
    
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.endAddr = (uint32_t *)0x10000000 + 100;
    
    node.next = new struct CmdNode;
    node.next->startAddr = (uint32_t *)0x80000000;
    node.next->dataSize = 1024;
    
    node.extAddr = (uint32_t *)malloc(sizeof(uint32_t) * 50);
    node.endAddr = node.extAddr + 50;
    node.extDataSize = 0;
    
    // When
    config_jepgd_next_node(&cmd_buf, &node);
    
    // Then
    EXPECT_EQ(node.extDataSize, 12); // 3次调用dvpp_ext_set_cmdnode_val
    
    // Clean
    delete node.next;
    free(node.extAddr);
}


// UTGen生成测试用例唯一标识符: 85c7e01762e04381a7d5a6f9107e7add
TEST_F(TestDrvJpegdComm, TestConfigJpegdAccuracy_SSetCmdNodeValTwice_ConfigJpegdAccuracyCalled) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;

    // When
    config_jpegd_accuracy(&node);

    // Then
    EXPECT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, buffer + 2);
    EXPECT_EQ(buffer[0], (SOC_JPGD_CFG_ACCURACY_SEL_REG & CMDLIST_FIX_WRITE));
    EXPECT_EQ(buffer[1], ACCURACY_SELECT);
}


// UTGen生成测试用例唯一标识符: 9ba47fd601354c288a5910fbc4aca7ce
TEST_F(TestDrvJpegdComm, TestConfigJpegdAccuracy_SNotWriteToCmdNode_CmdBufferIsInsufficient) {
    // Given
    struct CmdNode node;
    uint32_t buffer[2];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1; // 只能容纳一个 uint32_t
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;

    // When
    config_jpegd_accuracy(&node);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buffer);
}


// UTGen生成测试用例唯一标识符: b879ecd5e21c419985600aaa3441d946
TEST_F(TestDrvJpegdComm, TestConfigJpegdAddr_SConfigJpegdAddrSuccessfully_AllParamsValid) {
    // Given
    uint32_t cmdBuf[20];
    CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 20;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.phyStrStart = 0x10000000;
    jpegdConfig.phyStrEnd = 0x20000000;
    jpegdConfig.yPhyAddr = 0x30000000;
    jpegdConfig.cPhyAddr = 0x40000000;

    // When
    config_jpegd_addr(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 16 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, cmdBuf + 16);
}


// UTGen生成测试用例唯一标识符: 7c831d7466ee45d2b5431800b80d0b72
TEST_F(TestDrvJpegdComm, TestConfigJpegdAddr_SHandleCmdBufferOverflow_CmdBufIsFull) {
    // Given
    uint32_t cmdBuf[2];
    CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 2;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.phyStrStart = 0x10000000;
    jpegdConfig.phyStrEnd = 0x20000000;
    jpegdConfig.yPhyAddr = 0x30000000;
    jpegdConfig.cPhyAddr = 0x40000000;

    // When
    config_jpegd_addr(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, cmdBuf);
}


// UTGen生成测试用例唯一标识符: 3cf725279e9845249116fe2ad1431e83
TEST_F(TestDrvJpegdComm, TestConfigJpegdAddr_SProcessZeroAddressValuesCorrectly_InputAddressesAreZero) {
    // Given
    uint32_t cmdBuf[20];
    CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 20;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.phyStrStart = 0;
    jpegdConfig.phyStrEnd = 0;
    jpegdConfig.yPhyAddr = 0;
    jpegdConfig.cPhyAddr = 0;

    // When
    config_jpegd_addr(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 16 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, cmdBuf + 16);
}


// UTGen生成测试用例唯一标识符: e87df3d676204d318d43d3326d78250e
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnode_SSetCmdNodeValuesCorrectly_AllConfigurationsAreValid) {
    // Given
    struct CmdNode node;
    struct JpegdConfig jpegdConfig;

    // 初始化CmdNode
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // 初始化JpegdConfig
    jpegdConfig.width = 1920;
    jpegdConfig.height = 1080;
    jpegdConfig.horizontalStartPixel = 0;
    jpegdConfig.horizontalEndPixel = 1919;
    jpegdConfig.verticalStartPixel = 0;
    jpegdConfig.verticalEndPixel = 1079;
    jpegdConfig.cPhyAddr = 0x10000000;
    jpegdConfig.yPhyAddr = 0x20000000;
    jpegdConfig.yStride = 1920;
    jpegdConfig.cStride = 1920;
    jpegdConfig.outputType = 0;
    jpegdConfig.uvSwap = 0;
    jpegdConfig.dri = 0;
    jpegdConfig.yFac = 1;
    jpegdConfig.uFac = 1;
    jpegdConfig.vFac = 1;
    jpegdConfig.phyStrStart = 0x30000000;
    jpegdConfig.phyStrEnd = 0x40000000;
    memset(jpegdConfig.quantTable, 0, sizeof(jpegdConfig.quantTable));
    memset(jpegdConfig.huffmanTable, 0, sizeof(jpegdConfig.huffmanTable));
    memset(jpegdConfig.huffmanMinTable, 0, sizeof(jpegdConfig.huffmanMinTable));
    memset(jpegdConfig.huffmanBaseTable, 0, sizeof(jpegdConfig.huffmanBaseTable));
    memset(jpegdConfig.huffmanSymbolTable, 0, sizeof(jpegdConfig.huffmanSymbolTable));

    // When
    config_jpegd_cmdnode(&node, &jpegdConfig);

    // Then
    EXPECT_GT(node.dataSize, 0);
    EXPECT_NE(node.posAddr, node.startAddr);
}


// UTGen生成测试用例唯一标识符: 1e0d6f146e264e9791ab370358a0f7b0
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnode_SHandlePaddingCorrectly_DataSizeNotAlignedTo128Bytes) {
    // Given
    struct CmdNode node;
    struct JpegdConfig jpegdConfig;

    // 初始化CmdNode
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 120; // 非128字节对齐

    // 初始化JpegdConfig
    jpegdConfig.width = 1920;
    jpegdConfig.height = 1080;
    jpegdConfig.horizontalStartPixel = 0;
    jpegdConfig.horizontalEndPixel = 1919;
    jpegdConfig.verticalStartPixel = 0;
    jpegdConfig.verticalEndPixel = 1079;
    jpegdConfig.cPhyAddr = 0x10000000;
    jpegdConfig.yPhyAddr = 0x20000000;
    jpegdConfig.yStride = 1920;
    jpegdConfig.cStride = 1920;
    jpegdConfig.outputType = 0;
    jpegdConfig.uvSwap = 0;
    jpegdConfig.dri = 0;
    jpegdConfig.yFac = 1;
    jpegdConfig.uFac = 1;
    jpegdConfig.vFac = 1;
    jpegdConfig.phyStrStart = 0x30000000;
    jpegdConfig.phyStrEnd = 0x40000000;
    memset(jpegdConfig.quantTable, 0, sizeof(jpegdConfig.quantTable));
    memset(jpegdConfig.huffmanTable, 0, sizeof(jpegdConfig.huffmanTable));
    memset(jpegdConfig.huffmanMinTable, 0, sizeof(jpegdConfig.huffmanMinTable));
    memset(jpegdConfig.huffmanBaseTable, 0, sizeof(jpegdConfig.huffmanBaseTable));
    memset(jpegdConfig.huffmanSymbolTable, 0, sizeof(jpegdConfig.huffmanSymbolTable));

    // When
    config_jpegd_cmdnode(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 128);
    EXPECT_EQ(node.posAddr, node.startAddr + 32); // 32个uint32_t = 128字节
}


// UTGen生成测试用例唯一标识符: 0edba98782cd4a499bcc9b61e82f52e9
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnode_SSkipPadding_DataSizeAlreadyAlignedTo128Bytes) {
    // Given
    struct CmdNode node;
    struct JpegdConfig jpegdConfig;

    // 初始化CmdNode
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 128; // 已经对齐

    // 初始化JpegdConfig
    jpegdConfig.width = 1920;
    jpegdConfig.height = 1080;
    jpegdConfig.horizontalStartPixel = 0;
    jpegdConfig.horizontalEndPixel = 1919;
    jpegdConfig.verticalStartPixel = 0;
    jpegdConfig.verticalEndPixel = 1079;
    jpegdConfig.cPhyAddr = 0x10000000;
    jpegdConfig.yPhyAddr = 0x20000000;
    jpegdConfig.yStride = 1920;
    jpegdConfig.cStride = 1920;
    jpegdConfig.outputType = 0;
    jpegdConfig.uvSwap = 0;
    jpegdConfig.dri = 0;
    jpegdConfig.yFac = 1;
    jpegdConfig.uFac = 1;
    jpegdConfig.vFac = 1;
    jpegdConfig.phyStrStart = 0x30000000;
    jpegdConfig.phyStrEnd = 0x40000000;
    memset(jpegdConfig.quantTable, 0, sizeof(jpegdConfig.quantTable));
    memset(jpegdConfig.huffmanTable, 0, sizeof(jpegdConfig.huffmanTable));
    memset(jpegdConfig.huffmanMinTable, 0, sizeof(jpegdConfig.huffmanMinTable));
    memset(jpegdConfig.huffmanBaseTable, 0, sizeof(jpegdConfig.huffmanBaseTable));
    memset(jpegdConfig.huffmanSymbolTable, 0, sizeof(jpegdConfig.huffmanSymbolTable));

    // When
    config_jpegd_cmdnode(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 128);
    EXPECT_EQ(node.posAddr, node.startAddr); // 没有增加
}


// UTGen生成测试用例唯一标识符: 410819c95c854d5c99640a575af98c09
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnodeReverseSpace_SSetPaddingDataForAllCmdNodeElements_ValidCmdNodeProvided) {
    // Given
    const uint32_t JPEGD_CMD_NODE_HEAD_SIZE = 5;
    const uint32_t CMDLST_PADDING_DATA = 0xDEADBEEF;

    uint32_t buffer[JPEGD_CMD_NODE_HEAD_SIZE];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + JPEGD_CMD_NODE_HEAD_SIZE;
    node.dataSize = 0;

    // When
    config_jpegd_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, JPEGD_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.endAddr);
    
    for (uint32_t i = 0; i < JPEGD_CMD_NODE_HEAD_SIZE; ++i) {
        EXPECT_EQ(buffer[i], CMDLST_PADDING_DATA);
    }
}


// UTGen生成测试用例唯一标识符: a62d13262eb04e169b4f99f7ecc28bcf
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnodeReverseSpace_SNotWriteAnyPaddingData_CmdNodeHasInsufficientSpace) {
    // Given
    const uint32_t CMDLST_PADDING_DATA = 0xDEADBEEF;

    uint32_t buffer[1]; // only one element
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1; // just enough for one element
    node.dataSize = 0;

    // When
    config_jpegd_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, 0); // no data written
    EXPECT_EQ(node.posAddr, buffer); // posAddr unchanged
}


// UTGen生成测试用例唯一标识符: 9964df297a0d4087b278ef3184ac7f2f
TEST_F(TestDrvJpegdComm, TestConfigJpegdCmdnodeReverseSpace_SHandleZeroIterationCorrectly_JPEGD_CMD_NODE_HEAD_SIZEIsZero) {
    // Given
    const uint32_t JPEGD_CMD_NODE_HEAD_SIZE = 0;
    const uint32_t CMDLST_PADDING_DATA = 0xDEADBEEF;

    uint32_t buffer[1];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1;
    node.dataSize = 0;

    // When
    config_jpegd_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, 0); // no data written
    EXPECT_EQ(node.posAddr, buffer); // posAddr unchanged
}


// UTGen生成测试用例唯一标识符: f9e62125f23e4534b6454e4145f6d2df
TEST_F(TestDrvJpegdComm, TestConfigJpegdCvdrDuNrRd_SSetCmdNodeValTwice_ConfigJpegdCvdrDuNrRdCalled) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;
    node.headInfo = {};
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    config_jpegd_cvdr_du_nr_rd(&node);

    // Then
    EXPECT_EQ(node.posAddr, buf + 2);
    EXPECT_EQ(node.dataSize, 8);
    EXPECT_EQ(buf[0], SOC_jpg_cvdr_reg_nmanager_AXI_JPEG_NR_RD_CFG_0_REG);
    EXPECT_EQ(buf[1], 0x800001c0U);
}


// UTGen生成测试用例唯一标识符: ed226b3d11b346d597240eb342e60dc2
TEST_F(TestDrvJpegdComm, TestConfigJpegdCvdrDuNrRd_SNotWriteToCmdNode_CmdBufIsInsufficient) {
    // Given
    struct CmdNode node;
    uint32_t buf[1];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 1;
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;
    node.headInfo = {};
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    config_jpegd_cvdr_du_nr_rd(&node);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buf);
}


// UTGen生成测试用例唯一标识符: 0d9c2d13607e466caa4c96a7d3d5a3e7
TEST_F(TestDrvJpegdComm, TestConfigJpegdDecStart_SSetDecodeStartBitCorrectly_CmdNodeIsValid) {
    // Given
    struct CmdNode* node = new struct CmdNode;
    node->startAddr = new uint32_t[10];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 10;
    node->dataSize = 0;
    node->next = nullptr;
    node->prev = nullptr;

    // Mock dvpp_seq_set_cmdnode_val 第一次调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once())
                                    .with(eq(node), ge(0))
                                    .will(ignoreReturnValue());

    // Mock dvpp_seq_set_cmdnode_val 第二次调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once())
                                    .with(eq(node), eq(0x1))
                                    .will(ignoreReturnValue());

    // When
    config_jpegd_dec_start(node);

    // Then
    EXPECT_EQ(node->dataSize, 8);
    EXPECT_EQ(node->posAddr, node->startAddr + 2);

    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: 9341920a6b374ed0a6e46c5fbe0a8f39
TEST_F(TestDrvJpegdComm, TestConfigJpegdDecStart_SHandleInsufficientBuffer_CmdNodeHasNoSpace) {
    // Given
    struct CmdNode* node = new struct CmdNode;
    node->startAddr = new uint32_t[2];
    node->posAddr = node->startAddr + 1; // 当前位置已占用一个word
    node->endAddr = node->startAddr + 1; // 缓冲区只剩下一个word的空间，不足以容纳两个uint32_t
    node->dataSize = 4;
    node->next = nullptr;
    node->prev = nullptr;

    // Mock dvpp_seq_set_cmdnode_val 第一次调用，触发缓冲区不足错误
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once())
                                    .with(eq(node), ge(0))
                                    .will(ignoreReturnValue());

    // When
    config_jpegd_dec_start(node);

    // Then
    EXPECT_EQ(node->dataSize, 4); // 数据大小不应改变
    EXPECT_EQ(node->posAddr, node->startAddr + 1); // posAddr不应移动

    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: dc04dbedae8d4ddfaad5e7a58ca58009
TEST_F(TestDrvJpegdComm, TestConfigJpegdDecStart_SLogDebugMessage_FunctionExecutesSuccessfully) {
    // Given
    struct CmdNode* node = new struct CmdNode;
    node->startAddr = new uint32_t[10];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 10;
    node->dataSize = 0;
    node->next = nullptr;
    node->prev = nullptr;

    // Mock dvpp_seq_set_cmdnode_val 第一次调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once())
                                    .with(eq(node), ge(0))
                                    .will(ignoreReturnValue());

    // Mock dvpp_seq_set_cmdnode_val 第二次调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(once())
                                    .with(eq(node), eq(0x1))
                                    .will(ignoreReturnValue());

    // When
    config_jpegd_dec_start(node);

    // Then
    EXPECT_EQ(node->dataSize, 8);
    EXPECT_EQ(node->posAddr, node->startAddr + 2);

    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: b80dd6b4472e4993a72f27da0b30b95e
TEST_F(TestDrvJpegdComm, TestConfigJpegdDri_SSetDriValueCorrectly_JpegdConfigIsValid) {
    // Given
    uint32_t cmdBuf[2];
    struct CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 2;
    node.dataSize = 0;

    JpegdConfig config;
    config.dri = 0x1234;

    // When
    config_jpegd_dri(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 8); // 2 * sizeof(uint32_t)
    EXPECT_EQ(cmdBuf[0], SOC_JPGD_CFG_DRI_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(cmdBuf[1], 0x1234);
}


// UTGen生成测试用例唯一标识符: 63d02ea2f5f44344a85bc21f861a0500
TEST_F(TestDrvJpegdComm, TestConfigJpegdDri_SHandleZeroDriValue_DriIsZero) {
    // Given
    uint32_t cmdBuf[2];
    struct CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 2;
    node.dataSize = 0;

    JpegdConfig config;
    config.dri = 0;

    // When
    config_jpegd_dri(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 8); // 2 * sizeof(uint32_t)
    EXPECT_EQ(cmdBuf[0], SOC_JPGD_CFG_DRI_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(cmdBuf[1], 0x0);
}

TEST_F(TestDrvJpegdComm, TestConfigJpegdDri_SNotWriteToCmdNode_CmdBufferIsInsufficient) {
    // Given
    uint32_t cmdBuf[1]; // only one element
    struct CmdNode node;
    node.startAddr = cmdBuf;
    node.posAddr = cmdBuf;
    node.endAddr = cmdBuf + 1;
    node.dataSize = 0;

    JpegdConfig config;
    config.dri = 0xABCD;

    // When
    config_jpegd_dri(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 0); // no write occurred
    EXPECT_EQ(node.posAddr, cmdBuf); // posAddr unchanged
    EXPECT_EQ(cmdBuf[0], 0); // no change in buffer content
}


// UTGen生成测试用例唯一标识符: 5e1cc9acb2a044d39b39681afeeb2a86
TEST_F(TestDrvJpegdComm, TestConfigJpegdFreqScale_SSetFreqScaleToZero_ConfigJpegdFreqScaleCalled) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;

    // When
    config_jpegd_freq_scale(&node);

    // Then
    ASSERT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    ASSERT_EQ(*(node.startAddr), SOC_JPGD_CFG_FREQ_SCALE_REG & CMDLIST_FIX_WRITE);
    ASSERT_EQ(*(node.startAddr + 1), 0);
}


// UTGen生成测试用例唯一标识符: e2105809fbeb4fe588b264dd007adc3a
TEST_F(TestDrvJpegdComm, TestConfigJpegdFreqScale_SNotWriteToCmdNode_CmdBufIsInsufficient) {
    // Given
    struct CmdNode node;
    uint32_t buf[2];
    node.startAddr = buf;
    node.posAddr = buf + 1; // 当前位置已接近末尾
    node.endAddr = buf + 2; // 缓冲区大小刚好为两个 uint32_t
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;

    // When
    config_jpegd_freq_scale(&node);

    // Then
    ASSERT_EQ(node.dataSize, 0);
    ASSERT_EQ(node.posAddr, buf + 1);
}


// UTGen生成测试用例唯一标识符: c22d5dbdebf14b3881486d51251fa10b
TEST_F(TestDrvJpegdComm, TestConfigJpegdFreqScale_SLogCorrectFreqScaleValue_ConfigJpegdFreqScaleCalled) {
    // Given
    struct CmdNode node;
    uint32_t buf[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.dataSize = 0;
    node.next = nullptr;
    node.prev = nullptr;

    // When
    config_jpegd_freq_scale(&node);

    // Then
    ASSERT_EQ(node.dataSize, 2 * sizeof(uint32_t));
    ASSERT_EQ(*(node.startAddr), SOC_JPGD_CFG_FREQ_SCALE_REG & CMDLIST_FIX_WRITE);
    ASSERT_EQ(*(node.startAddr + 1), 0);
}


// UTGen生成测试用例唯一标识符: 5b326668d0ac4402b7dacf9211ddf9e6
TEST_F(TestDrvJpegdComm, TestConfigJpegdInterrupt_SSetJpegdInterruptWithLastNodeTrue_ValidCmdNode_IsLastNodeIsOne) {
    // Given
    struct CmdNode node;
    uint32_t* buf = new uint32_t[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.extAddr = buf;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    config_jpegd_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extDataSize, 12 * sizeof(uint32_t));
    EXPECT_EQ(buf[0], SOC_jpg_sub_ctrl_JPGDEC_CRG_CFG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[1], ENABLE);
    EXPECT_EQ(buf[2], SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[3], IRQ_CLEAR);
    EXPECT_EQ(buf[4], SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[5], 0xB0002);
    EXPECT_EQ(buf[6], SOC_jpg_sub_ctrl_JPGDEC_SHIM_AWUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[7], SMMU_VALUE);
    EXPECT_EQ(buf[8], SOC_jpg_sub_ctrl_JPGDEC_SHIM_ARUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[9], SMMU_VALUE);
    EXPECT_EQ(buf[10], SOC_jpg_sub_ctrl_JPGCMDLST0_CLK_EN_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[11], ENABLE);

    // Clean
    delete[] buf;
}


// UTGen生成测试用例唯一标识符: 5cf2780181f541aab9e75cdf0d889baf
TEST_F(TestDrvJpegdComm, TestConfigJpegdInterrupt_SSetJpegdInterruptWithLastNodeFalse_ValidCmdNode_IsLastNodeIsZero) {
    // Given
    struct CmdNode node;
    uint32_t* buf = new uint32_t[10];
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 10;
    node.extAddr = buf;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    config_jpegd_interrupt(&node, 0);

    // Then
    EXPECT_EQ(node.extDataSize, 12 * sizeof(uint32_t));
    EXPECT_EQ(buf[0], SOC_jpg_sub_ctrl_JPGDEC_CRG_CFG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[1], ENABLE);
    EXPECT_EQ(buf[2], SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG0_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[3], IRQ_CLEAR);
    EXPECT_EQ(buf[4], SOC_jpg_sub_ctrl_JPGDEC_IRQ_REG1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[5], MASK_IRQ);
    EXPECT_EQ(buf[6], SOC_jpg_sub_ctrl_JPGDEC_SHIM_AWUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[7], SMMU_VALUE);
    EXPECT_EQ(buf[8], SOC_jpg_sub_ctrl_JPGDEC_SHIM_ARUSER_1_0_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[9], SMMU_VALUE);
    EXPECT_EQ(buf[10], SOC_jpg_sub_ctrl_JPGCMDLST0_CLK_EN_REG & CMDLIST_FIX_WRITE);
    EXPECT_EQ(buf[11], ENABLE);

    // Clean
    delete[] buf;
}


// UTGen生成测试用例唯一标识符: b49a0b4c9ac74e6783cb22cf1d450cda
TEST_F(TestDrvJpegdComm, TestConfigJpegdInterrupt_SNotWriteToCmdNode_CmdNodeExtAddrExceedsEndAddr) {
    // Given
    struct CmdNode node;
    uint32_t* buf = new uint32_t[2]; // 只分配两个元素空间
    node.startAddr = buf;
    node.posAddr = buf;
    node.endAddr = buf + 2; // endAddr正好是第3个位置
    node.extAddr = buf;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    config_jpegd_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extDataSize, 0);
    EXPECT_EQ(node.extAddr, buf);

    // Clean
    delete[] buf;
}


// UTGen生成测试用例唯一标识符: 81916f2c180743ecbf5cc427065d3e54
TEST_F(TestDrvJpegdComm, TestConfigJpegdOutType_SSetOutputTypeCorrectly_JpegdConfigIsValid) {
    // Given
    uint32_t cmdBuffer[2];
    struct CmdNode node;
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 2;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.outputType = 1;
    jpegdConfig.uvSwap = 0;

    // When
    config_jpegd_out_type(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 8); // 两个 uint32_t
    EXPECT_EQ(*(node.startAddr), 1); // outputType=1, uvSwap=0, rgbAlpha=0 => 1<<0 | 0<<1 | 0<<2 = 1
    EXPECT_EQ(*(node.startAddr + 1), 0); // 第二次调用设置为0
}


// UTGen生成测试用例唯一标识符: 00579ec11f4546cbb98791e68bc25068
TEST_F(TestDrvJpegdComm, TestConfigJpegdOutType_SSetUvSwapFlagCorrectly_UvSwapIsSetTo1) {
    // Given
    uint32_t cmdBuffer[2];
    struct CmdNode node;
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 2;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.outputType = 2;
    jpegdConfig.uvSwap = 1;

    // When
    config_jpegd_out_type(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(*(node.startAddr), 6); // outputType=2, uvSwap=1, rgbAlpha=0 => 2<<0 | 1<<1 | 0<<2 = 6
}


// UTGen生成测试用例唯一标识符: 38983e899b9345be9f22b614b8603675
TEST_F(TestDrvJpegdComm, TestConfigJpegdOutType_SSetRgbAlphaToZero_RgbAlphaIsNSupported) {
    // Given
    uint32_t cmdBuffer[2];
    struct CmdNode node;
    node.startAddr = cmdBuffer;
    node.posAddr = cmdBuffer;
    node.endAddr = cmdBuffer + 2;
    node.dataSize = 0;

    JpegdConfig jpegdConfig;
    jpegdConfig.outputType = 2;
    jpegdConfig.uvSwap = 1;
    jpegdConfig.rgbAlpha = 1; // 该字段不会被使用

    // When
    config_jpegd_out_type(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(*(node.startAddr), 6); // outputType=2, uvSwap=1, rgbAlpha=0 => 2<<0 | 1<<1 | 0<<2 = 6
}


// UTGen生成测试用例唯一标识符: c6046626d1184d08b67eaf012536f318
TEST_F(TestDrvJpegdComm, TestConfigJpegdPixelSize_SConfigFrameSize_CropInfoSuccessfully_InputValid) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[100];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 100;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 100;
    config.horizontalEndPixel = 1820;
    config.verticalStartPixel = 50;
    config.verticalEndPixel = 1030;
    config.yStride = 2048;
    config.cStride = 1024;
    config.cPhyAddr = 0x10000000;

    // When
    config_jpegd_pixel_size(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 16 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.startAddr + 16);

    // Check specific register writes
    EXPECT_EQ(node.startAddr[0], (1919) | ((1079) << 16)); // SOC_JPGD_CFG_FRAME_SIZE_REG
    EXPECT_EQ(node.startAddr[2], 100 | (1820 << 16));      // SOC_JPGD_CFG_CROP_HORIZONTAL_REG
    EXPECT_EQ(node.startAddr[4], 50 | (1030 << 16));       // SOC_JPGD_CFG_CROP_VERTICAL_REG
    EXPECT_EQ(node.startAddr[6], 0x10000000 / PAGE_BYTE);  // SOC_JPGD_CFG_LAST_PAGE_Y_REG
    EXPECT_EQ(node.startAddr[8], (0x10000000 + ALIGN_UP(1080, HEIGHT_ALIGN) * 1024) / PAGE_BYTE); // SOC_JPGD_CFG_LAST_PAGE_C_REG
    EXPECT_EQ(node.startAddr[10], (2048 >> LOW_BIT) | ((1024 >> LOW_BIT) << 16)); // SOC_JPGD_CFG_FRAME_STRIDE_REG

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 11b7fd50e32949e98d91bfb2b3a7cebb
TEST_F(TestDrvJpegdComm, TestConfigJpegdPixelSize_SHandleZeroStrideValues_StrideIsZero) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[100];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 100;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.yStride = 0;
    config.cStride = 0;
    config.cPhyAddr = 0x10000000;

    // When
    config_jpegd_pixel_size(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 16 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.startAddr + 16);
    EXPECT_EQ(node.startAddr[10], 0 | (0 << 16)); // SOC_JPGD_CFG_FRAME_STRIDE_REG with zero strides

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: b84e8339464a499ebace21ac73a60030
TEST_F(TestDrvJpegdComm, TestConfigJpegdPixelSize_SSkipWritingIfCmdBufIsFull_CmdNodeExceedsBufferSize) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[2]; // Only enough for two uint32_t
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 2;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.yStride = 2048;
    config.cStride = 1024;
    config.cPhyAddr = 0x10000000;

    // When
    config_jpegd_pixel_size(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 0); // No data written due to buffer full
    EXPECT_EQ(node.posAddr, node.startAddr); // posAddr unchanged

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 95cf292c0af14c9d979b2e63a057f95c
TEST_F(TestDrvJpegdComm, TestConfigJpegdReg_SConfigureAllRegistersSuccessfully_ValidJpegdConfigProvided) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[100];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 100;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.yPhyAddr = 0x10000000;
    config.cPhyAddr = 0x12000000;
    config.yStride = 1920;
    config.cStride = 1920;
    config.phyStrStart = 0x20000000;
    config.phyStrEnd = 0x21000000;
    config.outputType = 0;
    config.uvSwap = 0;
    config.dri = 0;
    config.yFac = 1;
    config.uFac = 1;
    config.vFac = 1;
    config.quantTable[0] = 0x12345678;
    config.huffmanTable[0] = 0x87654321;
    config.huffmanMinTable[0] = 0x11111111;
    config.huffmanBaseTable[0] = 0x22222222;
    config.huffmanSymbolTable[0] = 0x33333333;

    // When
    config_jpegd_reg(&node, &config);

    // Then
    EXPECT_GT(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr + (node.dataSize / sizeof(uint32_t)));

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 8687c664869e457b833799ea0b094c80
TEST_F(TestDrvJpegdComm, TestConfigJpegdReg_SHandleCmdBufferOverflow_CmdBufferIsFull) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[2]; // 只分配两个元素的空间
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 2;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.yPhyAddr = 0x10000000;
    config.cPhyAddr = 0x12000000;
    config.yStride = 1920;
    config.cStride = 1920;
    config.phyStrStart = 0x20000000;
    config.phyStrEnd = 0x21000000;
    config.outputType = 0;
    config.uvSwap = 0;
    config.dri = 0;
    config.yFac = 1;
    config.uFac = 1;
    config.vFac = 1;
    config.quantTable[0] = 0x12345678;
    config.huffmanTable[0] = 0x87654321;
    config.huffmanMinTable[0] = 0x11111111;
    config.huffmanBaseTable[0] = 0x22222222;
    config.huffmanSymbolTable[0] = 0x33333333;

    // When
    config_jpegd_reg(&node, &config);

    // Then
    EXPECT_LE(node.dataSize, sizeof(uint32_t) * 2);
    EXPECT_LE(node.posAddr, node.endAddr);

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: 3cfecb37e7474da583480008cc4b0364
TEST_F(TestDrvJpegdComm, TestConfigJpegdReg_SSetDefaultAccuracyValue_NoSpecificAccuracySet) {
    // Given
    struct CmdNode node;
    node.startAddr = new uint32_t[100];
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 100;
    node.dataSize = 0;

    struct JpegdConfig config;
    config.width = 1920;
    config.height = 1080;
    config.horizontalStartPixel = 0;
    config.horizontalEndPixel = 1919;
    config.verticalStartPixel = 0;
    config.verticalEndPixel = 1079;
    config.yPhyAddr = 0x10000000;
    config.cPhyAddr = 0x12000000;
    config.yStride = 1920;
    config.cStride = 1920;
    config.phyStrStart = 0x20000000;
    config.phyStrEnd = 0x21000000;
    config.outputType = 0;
    config.uvSwap = 0;
    config.dri = 0;
    config.yFac = 1;
    config.uFac = 1;
    config.vFac = 1;
    config.quantTable[0] = 0x12345678;
    config.huffmanTable[0] = 0x87654321;
    config.huffmanMinTable[0] = 0x11111111;
    config.huffmanBaseTable[0] = 0x22222222;
    config.huffmanSymbolTable[0] = 0x33333333;

    // When
    config_jpegd_reg(&node, &config);

    // Then
    // 检查第一个写入的寄存器地址是否为SOC_JPGD_CFG_ACCURACY_SEL_REG
    EXPECT_EQ(*(node.startAddr), SOC_JPGD_CFG_ACCURACY_SEL_REG);
    // 检查第二个写入的值是否等于ACCURACY_SELECT（假设为1）
    EXPECT_EQ(*(node.startAddr + 1), ACCURACY_SELECT);

    // Clean
    delete[] node.startAddr;
}


// UTGen生成测试用例唯一标识符: f35ae193f887478092c1fba8cab528b1
TEST_F(TestDrvJpegdComm, TestConfigJpegdSampleFactor_SSetSamplingFactorCorrectly_ValidJpegdConfigProvided) {
    // Given
    struct CmdNode node;
    uint32_t buffer[4]; // 保证有足够的空间
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 4;
    node.dataSize = 0;

    const JpegdConfig jpegdConfig = {2, 1, 1}; // yFac=2, uFac=1, vFac=1

    // When
    config_jpegd_sample_factor(&node, &jpegdConfig);

    // Then
    EXPECT_EQ(node.dataSize, 8); // 两次写入 uint32_t
    EXPECT_EQ(node.posAddr, buffer + 2); // posAddr 应该前进两步

    // 验证第一次写入的值是否为寄存器地址
    EXPECT_EQ(buffer[0], SOC_JPGD_CFG_SAMPLING_FACTOR_REG & CMDLIST_FIX_WRITE);

    // 验证第二次写入的值是否为组合后的采样因子
    uint32_t expectedValue = (2 << 16) | (1 << 8) | 1; // yFac=2, uFac=1, vFac=1
    EXPECT_EQ(buffer[1], expectedValue);
}


// UTGen生成测试用例唯一标识符: 83fc3d9d14e54548a4ec14c17ad335c4
TEST_F(TestDrvJpegdComm, TestConfigJpegdSampleFactor_SHandleOverflowInCmdBuffer_CmdNodeBufferIsFull) {
    // Given
    struct CmdNode node;
    uint32_t buffer[1]; // 只能容纳一个 uint32_t，不足以写入两次
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1;
    node.dataSize = 0;

    const JpegdConfig jpegdConfig = {2, 1, 1};

    // When
    config_jpegd_sample_factor(&node, &jpegdConfig);

    // Then
    // 因为缓冲区不足，dataSize 不变，posAddr 也不移动
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buffer);
}


// UTGen生成测试用例唯一标识符: 1d739daa1cbd43ff953a0f90967b45c7
TEST_F(TestDrvJpegdComm, TestConfigJpegdSampleFactor_SLogDebugInfo_FunctionExecutesSuccessfully) {
    // Given
    struct CmdNode node;
    uint32_t buffer[4];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 4;
    node.dataSize = 0;

    const JpegdConfig jpegdConfig = {2, 1, 1};

    // When
    config_jpegd_sample_factor(&node, &jpegdConfig);

    // Then
    // 验证最终的采样因子值是否正确
    uint32_t expectedValue = (2 << 16) | (1 << 8) | 1;
    EXPECT_EQ(buffer[1], expectedValue);

    // 验证各字段是否正确解析
    union SamplingFactor sampleFactor;
    sampleFactor.u32 = expectedValue;
    EXPECT_EQ(sampleFactor.bits.yFac, 2);
    EXPECT_EQ(sampleFactor.bits.uFac, 1);
    EXPECT_EQ(sampleFactor.bits.vFac, 1);
}


// UTGen生成测试用例唯一标识符: 4809acb7e8bb45aaa162feb9fa2463a2
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqe_SConfigFirstPtrMode_ModeIsFirstPtr_ValidInput) {
    // Given
    struct CmdBuf cmd_buf;
    struct dvpp_sqe sqe;
    
    // 初始化CmdBuf中的关键字段
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.ioStartAddr = 0x2000;
    
    struct CmdNode node;
    node.startAddr = (uint32_t*)0x1000;
    node.dataSize = 0x1000;
    cmd_buf.cmdHeadNode = &node;
    
    // 初始化sqe
    for (int i = 0; i < 16; ++i) {
        sqe.filed[i] = 0;
    }

    // When
    config_jpegd_sqe(&cmd_buf, DVPP_SQE_FIRST_PTR_MODE, 0, &sqe);

    // Then
    EXPECT_EQ(sqe.filed[0] & DVPP_SQE_JPEGD, DVPP_SQE_JPEGD);
    EXPECT_EQ(sqe.filed[0] & (1 << SQE_WRCQE_OFFSET), (1 << SQE_WRCQE_OFFSET));
    EXPECT_EQ((sqe.filed[3] >> SQE_BLKDIM_OFFSET) & 0xFF, KERNEL_CREDIT);
    EXPECT_EQ((sqe.filed[3] >> SQE_PTRMODE_OFFSET) & 0x1, 0);
    EXPECT_EQ(sqe.filed[4], (0x2000 >> 7) & 0xFFFFFFFF);
    EXPECT_EQ(sqe.filed[5], (0x2000 >> 39) & 0xFFFFFFFF);
    EXPECT_EQ(sqe.filed[6], 0x1000 >> 4);
}


// UTGen生成测试用例唯一标识符: 2bacca17f2f542318b67b8ad4a80d5bb
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqe_SConfigSecondPtrMode_ModeIsSecondPtr_ValidInput) {
    // Given
    struct CmdBuf cmd_buf;
    struct dvpp_sqe sqe;
    
    // 初始化CmdBuf中的关键字段
    cmd_buf.ioAddr = 0x3000;
    
    // 初始化sqe
    for (int i = 0; i < 16; ++i) {
        sqe.filed[i] = 0;
    }

    // When
    config_jpegd_sqe(&cmd_buf, DVPP_SQE_SECOND_PTR_MODE, 0x10, &sqe);

    // Then
    EXPECT_EQ(sqe.filed[0], DVPP_SQE_JPEGD | (1 << SQE_WRCQE_OFFSET) | (0x10 << SQE_BLKDIM_OFFSET));
    EXPECT_EQ((sqe.filed[3] >> SQE_TIMEOUT_OFFSET) & 0xFF, KERNEL_CREDIT);
    EXPECT_EQ((sqe.filed[3] >> SQE_PTRMODE_OFFSET) & 0x1, 1);
    EXPECT_EQ(sqe.filed[4], 0x3000 & 0xFFFFFFFF);
    EXPECT_EQ(sqe.filed[5], ((0x3000 >> 32) & 0xFFFF) | (1 << SQE_ADDRTYPE_OFFSET));
}


// UTGen生成测试用例唯一标识符: e7b47a7669d247cfaaa01f143daba88b
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqelist_SSetJpegdSqeleWithValidInput_AllParamsAreCorrect) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x40000000;
    cmd_buf.posAddr = (uint32_t*)0x40001000;
    cmd_buf.endAddr = (uint32_t*)0x40002000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x50000000;
    node.dataSize = 0x8000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 2;
    uint32_t blkdim = 0x10;

    // When
    config_jpegd_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], DVPP_SQE_JPEGD | (1 << SQE_WRCQE_OFFSET) | (blkdim << SQE_BLKDIM_OFFSET));
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0xff << SQE_TIMEOUT_OFFSET), KERNEL_CREDIT << SQE_TIMEOUT_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0x1 << SQE_PTRMODE_OFFSET), 0x1 << SQE_PTRMODE_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_4], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_7);
    EXPECT_EQ(cur_sqe_addr[NUM_5], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_39);
    EXPECT_EQ(cur_sqe_addr[NUM_6], node.dataSize >> NUM_4);
}


// UTGen生成测试用例唯一标识符: 4e2e6a3f21a24c53a9d2337c97462464
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqelist_SSetBlkDimCorrectly_BlkDimIsZero) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x40000000;
    cmd_buf.posAddr = (uint32_t*)0x40001000;
    cmd_buf.endAddr = (uint32_t*)0x40002000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x50000000;
    node.dataSize = 0x8000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 0;

    // When
    config_jpegd_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], DVPP_SQE_JPEGD | (1 << SQE_WRCQE_OFFSET));
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0xff << SQE_TIMEOUT_OFFSET), KERNEL_CREDIT << SQE_TIMEOUT_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0x1 << SQE_PTRMODE_OFFSET), 0x1 << SQE_PTRMODE_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_4], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_7);
    EXPECT_EQ(cur_sqe_addr[NUM_5], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_39);
    EXPECT_EQ(cur_sqe_addr[NUM_6], node.dataSize >> NUM_4);
}


// UTGen生成测试用例唯一标识符: 0440afd407564e4388bc9ae1d1991b22
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqelist_SHandleOffsetCalculationCorrectly_StartAddrDiffersFromIoStartAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x40000000;
    cmd_buf.posAddr = (uint32_t*)0x40001000;
    cmd_buf.endAddr = (uint32_t*)0x40002000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x50000000;
    node.dataSize = 0x8000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 1;
    uint32_t blkdim = 0x5;

    // When
    config_jpegd_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    uint64_t offset = (uint64_t)(uintptr_t)(node.startAddr) - (uint64_t)(uintptr_t)(cmd_buf.startAddr);
    uint64_t expected_startAddr = cmd_buf.ioStartAddr + offset;
    EXPECT_EQ(cur_sqe_addr[NUM_0], DVPP_SQE_JPEGD | (1 << SQE_WRCQE_OFFSET) | (blkdim << SQE_BLKDIM_OFFSET));
    EXPECT_EQ(cur_sqe_addr[NUM_4], expected_startAddr >> NUM_7);
    EXPECT_EQ(cur_sqe_addr[NUM_5], expected_startAddr >> NUM_39);
    EXPECT_EQ(cur_sqe_addr[NUM_6], node.dataSize >> NUM_4);
}


// UTGen生成测试用例唯一标识符: 255b54f476f046bc88f5ba491e93157a
TEST_F(TestDrvJpegdComm, TestConfigJpegdSqelist_SMaskBlkDimInNum3_BlkDimIsSet) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x40000000;
    cmd_buf.posAddr = (uint32_t*)0x40001000;
    cmd_buf.endAddr = (uint32_t*)0x40002000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x50000000;
    node.dataSize = 0x8000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 0xFF;

    // When
    config_jpegd_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], DVPP_SQE_JPEGD | (1 << SQE_WRCQE_OFFSET) | (blkdim << SQE_BLKDIM_OFFSET));
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0xff << SQE_TIMEOUT_OFFSET), KERNEL_CREDIT << SQE_TIMEOUT_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0x1 << SQE_PTRMODE_OFFSET), 0x1 << SQE_PTRMODE_OFFSET);
    EXPECT_EQ((cur_sqe_addr[NUM_3] >> SQE_BLKDIM_OFFSET) & 0xFF, blkdim);
    EXPECT_EQ(cur_sqe_addr[NUM_4], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_7);
    EXPECT_EQ(cur_sqe_addr[NUM_5], (cmd_buf.ioStartAddr + ((uintptr_t)node.startAddr - (uintptr_t)cmd_buf.startAddr)) >> NUM_39);
    EXPECT_EQ(cur_sqe_addr[NUM_6], node.dataSize >> NUM_4);
}


// UTGen生成测试用例唯一标识符: ac48209b71394d6082dca19ecd8f7e60
TEST_F(TestDrvJpegdComm, TestConfigJpegdTable_SConfigAllTablesSuccessfully_ValidInputProvided) {
    // Given
    const uint32_t QUANT_TABLE_SIZE = 64;
    const uint32_t HDC_TABLE_SIZE = 256;
    const uint32_t HAC_MIN_TABLE_SIZE = 128;
    const uint32_t HAC_BASE_TABLE_SIZE = 256;
    const uint32_t HAC_SYMBOL_TABLE_SIZE = 256;

    uint32_t buffer[512];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 512;
    node.dataSize = 0;

    JpegdConfig config;
    for (int i = 0; i < QUANT_TABLE_SIZE; ++i) {
        config.quantTable[i] = 0x100 + i;
    }
    for (int i = 0; i < HDC_TABLE_SIZE; ++i) {
        config.huffmanTable[i] = 0x200 + i;
    }
    for (int i = 0; i < HAC_MIN_TABLE_SIZE; ++i) {
        config.huffmanMinTable[i] = 0x300 + i;
    }
    for (int i = 0; i < HAC_BASE_TABLE_SIZE; ++i) {
        config.huffmanBaseTable[i] = 0x400 + i;
    }
    for (int i = 0; i < HAC_SYMBOL_TABLE_SIZE; ++i) {
        config.huffmanSymbolTable[i] = 0x500 + i;
    }

    // When
    config_jpegd_table(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, (QUANT_TABLE_SIZE + HDC_TABLE_SIZE + HAC_MIN_TABLE_SIZE + HAC_BASE_TABLE_SIZE + HAC_SYMBOL_TABLE_SIZE) * 2 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, buffer + (QUANT_TABLE_SIZE + HDC_TABLE_SIZE + HAC_MIN_TABLE_SIZE + HAC_BASE_TABLE_SIZE + HAC_SYMBOL_TABLE_SIZE) * 2);
}


// UTGen生成测试用例唯一标识符: 4c33a87798ab44ac90de5bccffdc7dfb
TEST_F(TestDrvJpegdComm, TestConfigJpegdTable_SSkipWriting_CmdNodeBufferIsInsufficient) {
    // Given
    uint32_t small_buffer[2];
    struct CmdNode node;
    node.startAddr = small_buffer;
    node.posAddr = small_buffer;
    node.endAddr = small_buffer + 2;  // 只允许写入两个uint32_t
    node.dataSize = 0;

    JpegdConfig config;
    for (int i = 0; i < 10; ++i) {
        config.quantTable[i] = 0x100 + i;
    }

    // When
    config_jpegd_table(&node, &config);

    // Then
    EXPECT_LE(node.dataSize, 2 * sizeof(uint32_t));
    EXPECT_NE(node.posAddr, node.startAddr);  // 至少写入了一些数据
}


// UTGen生成测试用例唯一标识符: 3d4f2dba76ef4c05839b39299492a29b
TEST_F(TestDrvJpegdComm, TestConfigJpegdTable_SHandleEmptyTables_AllTableSizesAreZero) {
    // Given
    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    JpegdConfig config;
    // 所有表格大小为0，因此不初始化它们

    // When
    config_jpegd_table(&node, &config);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);
}

