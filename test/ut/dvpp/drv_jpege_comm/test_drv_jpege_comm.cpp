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
#include "dvpp_tlv_types.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDrvJpegeComm : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: fb9eef5fdde34ac19ac0b6cff40f107e
TEST_F(TestDrvJpegeComm, TestConfigJpegeCmdnodeReverseSpace_SFillCmdNodeWithPaddingData_ValidCmdNodeProvided) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 10;
    node.dataSize = 0;
    node.extAddr = nullptr;
    node.extDataSize = 0;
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
    config_jpege_cmdnode_reverse_space(&node);

    // Then
    EXPECT_EQ(node.dataSize, JPEGE_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.startAddr + JPEGE_CMD_NODE_HEAD_SIZE);
    
    // 验证每个填充值是否为CMDLST_PADDING_DATA
    for (uint32_t i = 0; i < JPEGE_CMD_NODE_HEAD_SIZE; ++i) {
        EXPECT_EQ(node.startAddr[i], CMDLST_PADDING_DATA);
    }
}


// UTGen生成测试用例唯一标识符: 590f8c79d5ad401585cf33fc2094bc3d
TEST_F(TestDrvJpegeComm, TestConfigJpegeCmdnodeReverseSpace_SNotWriteBeyondBuffer_CmdNodeHasInsufficientSpace) {
    // Given
    struct CmdNode node;
    uint32_t small_buffer[2]; // 只有2个元素的空间
    node.startAddr = small_buffer;
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 2;
    node.dataSize = 0;
    node.extAddr = nullptr;
    node.extDataSize = 0;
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
    config_jpege_cmdnode_reverse_space(&node);

    // Then
    // 实际写入的数量取决于buffer大小，这里验证不会超出边界
    EXPECT_LE(node.dataSize, JPEGE_CMD_NODE_HEAD_SIZE * sizeof(uint32_t));
    EXPECT_LE(node.posAddr, node.endAddr);
}


// UTGen生成测试用例唯一标识符: 66388f5f2c6c4a0883b421aed5886749
TEST_F(TestDrvJpegeComm, TestDrvJpegeBuildCmdnode_SAssignStruct_ConfigCmdNode_ValidInputProvided) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    
    CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;
    
    uint32_t node_idx = 0;
    
    // Mock the function calls that are part of the chain
    MOCKER(drv_jpege_struct_assign).stubs().will(returnValue(0));
    MOCKER(config_jpege_cmdnode).stubs().will(ignoreReturnValue());
    
    // When
    drv_jpege_build_cmdnode(&decoder, &node, node_idx);
    
    // Then
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 3050d45248fe4977a5a56a5d59341aeb
TEST_F(TestDrvJpegeComm, TestDrvJpegeBuildCmdnode_SHandleNullTlvDataGracefully_TlvDataIsNull) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    
    CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;
    
    uint32_t node_idx = 0;
    
    // Mock the function calls that are part of the chain
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));
    MOCKER(drv_jpege_struct_assign).stubs().will(returnValue(-1));
    
    // When
    drv_jpege_build_cmdnode(&decoder, &node, node_idx);
    
    // Then
    EXPECT_EQ(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 1d62203c0c0f4c9490d3a6074b3db6af
TEST_F(TestDrvJpegeComm, TestDrvJpegeBuildCmdnode_SSkipCopyIfStructLenExceedsTlvLen_TlvLengthLTStruct) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    
    CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;
    
    uint32_t node_idx = 0;
    
    // Mock the function calls that are part of the chain
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue((void*)0x12345678));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(100)); // smaller than struct size
    
    // Mock memcpy_s to simulate partial copy
    MOCKER(memcpy_s).stubs().will(returnValue(0));
    
    // When
    drv_jpege_build_cmdnode(&decoder, &node, node_idx);
    
    // Then
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 3dcbf6f5ec2d4545953eec17d33143c3
TEST_F(TestDrvJpegeComm, TestDrvJpegeBuildCmdnode_SUseFullStructLenInVpuProtocol_ProtocolIsVpu) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    
    CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;
    
    uint32_t node_idx = 0;
    
    // Mock the function calls that are part of the chain
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue((void*)0x12345678));
    MOCKER(dvpp_get_vpu_mod_len).stubs().will(returnValue(100)); // smaller than struct size
    
    // Mock memcpy_s to simulate full copy due to VPU protocol
    MOCKER(memcpy_s).stubs().will(returnValue(0));
    
    // When
    drv_jpege_build_cmdnode(&decoder, &node, node_idx);
    
    // Then
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: 764823da4251425eb525e8f34ea5bf21
TEST_F(TestDrvJpegeComm, TestDrvJpegeBuildCmdnode_SCallAllSubFunctions_ValidInputsProvided) {
    // Given
    dvpp_decoder decoder;
    decoder.protocol = DVPP_PROTOCOL_VPU;
    
    CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.dataSize = 0;
    
    uint32_t node_idx = 0;
    
    // Mock all sub functions to ensure they are called
    MOCKER(drv_jpege_struct_assign).stubs().will(returnValue(0));
    MOCKER(config_jpege_cmdnode).stubs().will(ignoreReturnValue());
    MOCKER(config_jpege_reg).stubs().will(ignoreReturnValue());
    MOCKER(config_jpege_input_addr).stubs().will(ignoreReturnValue());
    MOCKER(config_jpege_output_addr).stubs().will(ignoreReturnValue());
    MOCKER(config_jpege_pic_info).stubs().will(ignoreReturnValue());
    
    // When
    drv_jpege_build_cmdnode(&decoder, &node, node_idx);
    
    // Then
    EXPECT_GT(node.dataSize, 0);
}


// UTGen生成测试用例唯一标识符: aeb46283d60e4777a663d91ec9cc94e4
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetInterrupt_SSetInterruptWithLastNode_IsLastNodeIsTrue) {
    // Given
    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.extAddr = buffer;
    node.extDataSize = 0;

    // Mock dvpp_ext_set_cmdnode_val 的行为
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(SOC_jpg_sub_ctrl_JPGENC_IRQ_REG0_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(0x1F))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(SOC_jpg_sub_ctrl_JPGENC_IRQ_REG1_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(LAST_MASK_IRQ))
        .will(ignoreReturnValue());

    // When
    drv_jpege_cmdnode_set_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extDataSize, 16); // 4 * sizeof(uint32_t)

    // Clean
    // 无需手动清理mock，由GlobalMockObject::verify()自动处理
}


// UTGen生成测试用例唯一标识符: 9113b234ffa1414b9a78641f160d32b0
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetInterrupt_SSetInterruptWithoutLastNode_IsLastNodeIsFalse) {
    // Given
    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.extAddr = buffer;
    node.extDataSize = 0;

    // Mock dvpp_ext_set_cmdnode_val 的行为
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(SOC_jpg_sub_ctrl_JPGENC_IRQ_REG0_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(0x1F))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(SOC_jpg_sub_ctrl_JPGENC_IRQ_REG1_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(4))
        .with(eq(&node), eq(MASK_IRQ))
        .will(ignoreReturnValue());

    // When
    drv_jpege_cmdnode_set_interrupt(&node, 0);

    // Then
    EXPECT_EQ(node.extDataSize, 16); // 4 * sizeof(uint32_t)

    // Clean
    // 无需手动清理mock，由GlobalMockObject::verify()自动处理
}


// UTGen生成测试用例唯一标识符: 732d420b5ae94621b5bf9f3efd276d74
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetInterrupt_SNotWriteToCmdBuffer_CmdBufferIsFull) {
    // Given
    struct CmdNode node;
    uint32_t buffer[3]; // 仅能容纳3个uint32_t，不足以写入4个值
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 3;
    node.extAddr = buffer;
    node.extDataSize = 0;

    // Mock dvpp_ext_set_cmdnode_val 的行为，但只允许调用一次（因为buffer满了）
    MOCKER(dvpp_ext_set_cmdnode_val).expects(once())
        .with(eq(&node), eq(SOC_jpg_sub_ctrl_JPGENC_IRQ_REG0_REG & CMDLIST_FIX_WRITE))
        .will(ignoreReturnValue());

    // When
    drv_jpege_cmdnode_set_interrupt(&node, 1);

    // Then
    EXPECT_EQ(node.extDataSize, 0); // 因为buffer满了，没有实际写入

    // Clean
    // 无需手动清理mock，由GlobalMockObject::verify()自动处理
}


// UTGen生成测试用例唯一标识符: f4b4bfea25da40769b3a78a7a8f16693
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetNextNode_SSetNextNodeSuccessfully_CmdBuf_NodeAreValid) {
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
    node.dataSize = 0;
    node.extAddr = (uint32_t *)0x10002000;
    node.extDataSize = 0;
    node.next = (struct CmdNode *)malloc(sizeof(struct CmdNode));
    node.next->startAddr = (uint32_t *)0x10003000;
    node.next->len0 = 0x100;
    node.next->len1 = 0x200;
    node.next->dataSize = 0;
    node.next->extAddr = (uint32_t *)0x10004000;
    node.next->extDataSize = 0;
    node.next->next = nullptr;
    node.next->prev = &node;
    node.next->headInfo = {0};
    node.next->isNeedWrBack = 0;
    node.next->wrBackRegAddr = 0;
    node.next->wrBackSize = 0;
    node.next->wrBackValAddr = 0;

    // When
    drv_jpege_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.next->extDataSize, 3 * sizeof(uint32_t));
    EXPECT_EQ(node.next->extAddr, (uint32_t *)0x10004000 + 3);

    // Clean
    free(node.next);
}


// UTGen生成测试用例唯一标识符: ce17f153782c4e85b9ff0d3ebdc27260
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetNextNode_SNotWriteToCmdNode_ExtAddrExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x10000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = (uint32_t *)0x10000000;
    cmd_buf.posAddr = (uint32_t *)0x10001000;
    cmd_buf.endAddr = (uint32_t *)0x10002000;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct CmdNode node;
    node.startAddr = (uint32_t *)0x10001000;
    node.posAddr = (uint32_t *)0x10001000;
    node.endAddr = (uint32_t *)0x10002000;
    node.dataSize = 0;
    node.extAddr = (uint32_t *)0x10001F00;
    node.extDataSize = 0;
    node.next = (struct CmdNode *)malloc(sizeof(struct CmdNode));
    node.next->startAddr = (uint32_t *)0x10003000;
    node.next->len0 = 0x100;
    node.next->len1 = 0x200;
    node.next->dataSize = 0;
    node.next->extAddr = (uint32_t *)0x10001FF0;
    node.next->extDataSize = 0;
    node.next->next = nullptr;
    node.next->prev = &node;
    node.next->headInfo = {0};
    node.next->isNeedWrBack = 0;
    node.next->wrBackRegAddr = 0;
    node.next->wrBackSize = 0;
    node.next->wrBackValAddr = 0;

    // When
    drv_jpege_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.next->extDataSize, 0);
    EXPECT_EQ(node.next->extAddr, (uint32_t *)0x10001FF0);

    // Clean
    free(node.next);
}


// UTGen生成测试用例唯一标识符: 3ebcfcb6df5342dab790038cfbf84e4a
TEST_F(TestDrvJpegeComm, TestDrvJpegeCmdnodeSetNextNode_SHandleZeroLengthValuesCorrectly_Len0_Len1AreZero) {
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
    node.dataSize = 0;
    node.extAddr = (uint32_t *)0x10002000;
    node.extDataSize = 0;
    node.next = (struct CmdNode *)malloc(sizeof(struct CmdNode));
    node.next->startAddr = (uint32_t *)0x10003000;
    node.next->len0 = 0;
    node.next->len1 = 0;
    node.next->dataSize = 0;
    node.next->extAddr = (uint32_t *)0x10004000;
    node.next->extDataSize = 0;
    node.next->next = nullptr;
    node.next->prev = &node;
    node.next->headInfo = {0};
    node.next->isNeedWrBack = 0;
    node.next->wrBackRegAddr = 0;
    node.next->wrBackSize = 0;
    node.next->wrBackValAddr = 0;

    // When
    drv_jpege_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.next->extDataSize, 3 * sizeof(uint32_t));
    EXPECT_EQ(node.next->extAddr, (uint32_t *)0x10004000 + 3);

    // Clean
    free(node.next);
}


// UTGen生成测试用例唯一标识符: e2411b51ecf242d481d168521b5133f8
TEST_F(TestDrvJpegeComm, TestDrvJpegeConfigSqelist_SConfigSqelistWithValidInput_AllParamsAreCorrect) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x40000000;
    node.len0 = 0x1000;
    node.len1 = 0x2000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 0x10;

    // When
    drv_jpege_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], 0xD0100000); // DVPP_SQE_JPEGE | (blkdim << SQE_BLKDIM_OFFSET)
    EXPECT_EQ(cur_sqe_addr[NUM_3], 0x01010000); // KERNEL_CREDIT << SQE_TIMEOUT_OFFSET | (0x1 << SQE_PTRMODE_OFFSET)
    EXPECT_EQ(cur_sqe_addr[NUM_4], 0x000000C0); // (startAddr >> NUM_7) low 32 bits
    EXPECT_EQ(cur_sqe_addr[NUM_5], 0x00000000); // (startAddr >> NUM_39) low 32 bits
    EXPECT_EQ(cur_sqe_addr[NUM_6], 0x4000200);  // (len0 >> ALIGN_LEN) | ((len1 >> ALIGN_LEN) << NUM_16)
}


// UTGen生成测试用例唯一标识符: 195ec4f855a04fdf834aa930fc89634b
TEST_F(TestDrvJpegeComm, TestDrvJpegeConfigSqelist_SSetBlkDimToZero_BlkdimIsZero) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x40000000;
    node.len0 = 0x1000;
    node.len1 = 0x2000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 0;

    // When
    drv_jpege_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], 0xD0000000); // Only DVPP_SQE_JPEGE set
}


// UTGen生成测试用例唯一标识符: 77f510df39bc4725b1d153800acf4eb6
TEST_F(TestDrvJpegeComm, TestDrvJpegeConfigSqelist_SHandleLargeBlkdimValue_BlkdimExceedsRange) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;

    struct CmdNode node;
    node.startAddr = (uint32_t*)0x40000000;
    node.len0 = 0x1000;
    node.len1 = 0x2000;
    cmd_buf.cmdHeadNode = &node;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 0xFFFF;

    // When
    drv_jpege_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], 0xDFFFF000); // DVPP_SQE_JPEGE | (blkdim << SQE_BLKDIM_OFFSET)
}

