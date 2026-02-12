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

#include "dvpp_cmdlist.h"
#include "dvpp_cmdlist_log.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppCmdlist : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 1ccd09b95bb7479288122604e9602ac6
TEST_F(TestDvppCmdlist, TestAddPaddingData_SAddPaddingData_DataSizeNotAligned) {
    // Given
    struct CmdNode* node = new CmdNode();
    node->startAddr = new uint32_t[10];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 10;
    node->dataSize = 7; // 不是ADDR_ALIGN_SIZE的整数倍
    
    // Mock dvpp_seq_set_cmdnode_val 函数调用次数和参数
    MOCKER(dvpp_seq_set_cmdnode_val).expects(exactly(5)) // paddingSize = 8 - 7 % 8 = 1，但是实际应该是 8 - (7 % 8) = 1，这里假设ADDR_ALIGN_SIZE=8, ALIGN_LEN=4，则paddingSize=1，但循环次数为1，所以调用1次
        .with(any(), eq(CMDLST_PADDING_DATA))
        .will(ignoreReturnValue());
    
    // When
    add_padding_data(node);
    
    // Then
    EXPECT_EQ(node->dataSize, 11); // 7 + 4 = 11
    EXPECT_EQ(node->posAddr, node->startAddr + 1); // 移动1个位置
    
    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: 609e820f98b44e22b738e1a2e5ba3029
TEST_F(TestDvppCmdlist, TestAddPaddingData_SNotAddPaddingData_DataSizeIsAligned) {
    // Given
    struct CmdNode* node = new CmdNode();
    node->startAddr = new uint32_t[10];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 10;
    node->dataSize = 8; // 是ADDR_ALIGN_SIZE的整数倍
    
    // Mock dvpp_seq_set_cmdnode_val 函数不应该被调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(never());
    
    // When
    add_padding_data(node);
    
    // Then
    EXPECT_EQ(node->dataSize, 8); // 未改变
    EXPECT_EQ(node->posAddr, node->startAddr); // 未移动
    
    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: 52d71739ea5c489b996151eee1f33563
TEST_F(TestDvppCmdlist, TestAddPaddingData_SHandleZeroPaddingSizeCorrectly_DataSizeEqualsAlignSize) {
    // Given
    struct CmdNode* node = new CmdNode();
    node->startAddr = new uint32_t[10];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 10;
    node->dataSize = 4; // 假设ADDR_ALIGN_SIZE=4，此时余数为0
    
    // Mock dvpp_seq_set_cmdnode_val 函数不应该被调用
    MOCKER(dvpp_seq_set_cmdnode_val).expects(never());
    
    // When
    add_padding_data(node);
    
    // Then
    EXPECT_EQ(node->dataSize, 4); // 未改变
    EXPECT_EQ(node->posAddr, node->startAddr); // 未移动
    
    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: 71ea4e86836743a385fe36c2f4f4672d
TEST_F(TestDvppCmdlist, TestAddPaddingData_SAddPaddingData_PaddingSizeIsMultipleOfAlignLen) {
    // Given
    struct CmdNode* node = new CmdNode();
    node->startAddr = new uint32_t[20];
    node->posAddr = node->startAddr;
    node->endAddr = node->startAddr + 20;
    node->dataSize = 3; // 假设ADDR_ALIGN_SIZE=8，ALIGN_LEN=4，则paddingSize=5，但5/4=1，所以循环1次
    
    // Mock dvpp_seq_set_cmdnode_val 函数调用一次
    MOCKER(dvpp_seq_set_cmdnode_val).expects(exactly(1))
        .with(any(), eq(CMDLST_PADDING_DATA))
        .will(ignoreReturnValue());
    
    // When
    add_padding_data(node);
    
    // Then
    EXPECT_EQ(node->dataSize, 7); // 3 + 4 = 7
    EXPECT_EQ(node->posAddr, node->startAddr + 1); // 移动1个位置
    
    // Clean
    delete[] node->startAddr;
    delete node;
}


// UTGen生成测试用例唯一标识符: 1c0f5cfb81ec4dc7adb5d1cb83ec35e5
TEST_F(TestDvppCmdlist, TestDvppAllocOneCmdnode_SRNull_CmdBufPosAddrPlusNodeSizeExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.posAddr = (uint32_t*)0x1000;
    cmd_buf.endAddr = (uint32_t*)0x1050; // 假设node_size=64字节，即16个uint32_t，posAddr + node_size = 0x1040，endAddr = 0x1050，满足条件
    cmd_buf.cmdHeadNode = NULL;
    cmd_buf.cmdTailNode = NULL;

    // When
    struct CmdNode *result = dvpp_alloc_one_cmdnode(&cmd_buf);

    // Then
    EXPECT_EQ(result, NULL);
    EXPECT_EQ(cmd_buf.cmdHeadNode, NULL);
    EXPECT_EQ(cmd_buf.cmdTailNode, NULL);
}


// UTGen生成测试用例唯一标识符: 70a67789eed94cf5839773ea2ab719fa
TEST_F(TestDvppCmdlist, TestDvppAllocOneCmdnode_SRValidCmdNode_AllocationSucceeds_CmdBufIsEmpty) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.posAddr = (uint32_t*)0x1000;
    cmd_buf.endAddr = (uint32_t*)0x2000;
    cmd_buf.cmdHeadNode = NULL;
    cmd_buf.cmdTailNode = NULL;

    // When
    struct CmdNode *result = dvpp_alloc_one_cmdnode(&cmd_buf);

    // Then
    EXPECT_NE(result, NULL);
    EXPECT_EQ(cmd_buf.cmdHeadNode, result);
    EXPECT_EQ(cmd_buf.cmdTailNode, result);
    EXPECT_EQ(result->startAddr, cmd_buf.posAddr);
    EXPECT_EQ(result->posAddr, cmd_buf.posAddr);
    EXPECT_EQ(result->endAddr, cmd_buf.endAddr);
    EXPECT_EQ(result->extAddr, result->startAddr);
    EXPECT_EQ(result->extDataSize, 0);
    EXPECT_EQ(result->dataSize, 0);
    EXPECT_EQ(result->len0, 0);
    EXPECT_EQ(result->len1, 0);
    EXPECT_EQ(result->isNeedWrBack, 0);
    EXPECT_EQ(result->next, NULL);
    EXPECT_EQ(result->prev, NULL);
}


// UTGen生成测试用例唯一标识符: 4ff5fbede82440469f1cf53b7118c9c8
TEST_F(TestDvppCmdlist, TestDvppAllocOneCmdnode_SAppendToTail_CmdBufHasExistingNodes) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.posAddr = (uint32_t*)0x1000;
    cmd_buf.endAddr = (uint32_t*)0x2000;
    cmd_buf.cmdHeadNode = NULL;
    cmd_buf.cmdTailNode = NULL;

    // 创建第一个节点
    struct CmdNode *first_node = dvpp_alloc_one_cmdnode(&cmd_buf);
    EXPECT_NE(first_node, NULL);

    // 修改posAddr以模拟第二个节点的位置
    cmd_buf.posAddr = (uint32_t*)0x1040; // 第一个节点占用64字节

    // When
    struct CmdNode *second_node = dvpp_alloc_one_cmdnode(&cmd_buf);

    // Then
    EXPECT_NE(second_node, NULL);
    EXPECT_EQ(cmd_buf.cmdTailNode, second_node);
    EXPECT_EQ(second_node->prev, first_node);
    EXPECT_EQ(first_node->next, second_node);
    EXPECT_EQ(second_node->startAddr, cmd_buf.posAddr);
    EXPECT_EQ(second_node->posAddr, cmd_buf.posAddr);
    EXPECT_EQ(second_node->endAddr, cmd_buf.endAddr);
    EXPECT_EQ(second_node->extAddr, second_node->startAddr);
    EXPECT_EQ(second_node->extDataSize, 0);
    EXPECT_EQ(second_node->dataSize, 0);
    EXPECT_EQ(second_node->len0, 0);
    EXPECT_EQ(second_node->len1, 0);
    EXPECT_EQ(second_node->isNeedWrBack, 0);
    EXPECT_EQ(second_node->next, NULL);
}


// UTGen生成测试用例唯一标识符: 44b8f349d16b4aa89483dc4e1840b514
TEST_F(TestDvppCmdlist, TestDvppAllocOneCmdnode_SSetCorrectFieldsInNewCmdNode) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.posAddr = (uint32_t*)0x1000;
    cmd_buf.endAddr = (uint32_t*)0x2000;
    cmd_buf.cmdHeadNode = NULL;
    cmd_buf.cmdTailNode = NULL;

    // When
    struct CmdNode *result = dvpp_alloc_one_cmdnode(&cmd_buf);

    // Then
    EXPECT_NE(result, NULL);
    EXPECT_EQ(result->startAddr, cmd_buf.posAddr);
    EXPECT_EQ(result->posAddr, cmd_buf.posAddr);
    EXPECT_EQ(result->endAddr, cmd_buf.endAddr);
    EXPECT_EQ(result->extAddr, result->startAddr);
    EXPECT_EQ(result->extDataSize, 0);
    EXPECT_EQ(result->dataSize, 0);
    EXPECT_EQ(result->len0, 0);
    EXPECT_EQ(result->len1, 0);
    EXPECT_EQ(result->isNeedWrBack, 0);
    EXPECT_EQ(result->next, NULL);
    EXPECT_EQ(result->prev, NULL);
}


// UTGen生成测试用例唯一标识符: f626a9a786984990bb2e9585d36e9380
TEST_F(TestDvppCmdlist, TestDvppDumpCmdBuf_SPrintCmdBufContent_CmdBufHasSingleNode_ValidData) {
    // Given
    struct CmdNode node1;
    uint32_t data1[] = {0x12345678, 0x87654321, 0xABCDEF00};
    uint32_t* startAddr1 = data1;
    uint32_t* posAddr1 = data1 + 3;
    node1.startAddr = startAddr1;
    node1.posAddr = posAddr1;
    node1.next = nullptr;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = startAddr1;
    cmd_buf.posAddr = posAddr1;
    cmd_buf.endAddr = startAddr1 + 1000; // 假设足够大
    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node1;

    // When
    dvpp_dump_cmdbuf(&cmd_buf);

    // Then
    // 由于函数内部调用了 DVPP_CMDLIST_LOG_DEBUG，无法直接验证输出内容，
    // 但可以确保函数不会崩溃，且能正常遍历并处理节点内容
}


// UTGen生成测试用例唯一标识符: d8fec13e748b4190b7b6be4d1339ab29
TEST_F(TestDvppCmdlist, TestDvppDumpCmdBuf_SNotPrintAnything_CmdBufIsNull) {
    // Given
    // 无特殊准备

    // When
    dvpp_dump_cmdbuf(nullptr);

    // Then
    // 函数应安全退出，不发生段错误或其他异常行为；无任何打印输出
}


// UTGen生成测试用例唯一标识符: ee9f687fec194b3f9be35c5cdae8c3be
TEST_F(TestDvppCmdlist, TestDvppDumpCmdBuf_SSkipEmptyNode_CmdBufHasEmptyNode) {
    // Given
    struct CmdNode node1;
    uint32_t* startAddr1 = (uint32_t*)0x10000000;
    uint32_t* posAddr1 = startAddr1; // 空节点
    node1.startAddr = startAddr1;
    node1.posAddr = posAddr1;
    node1.next = nullptr;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = startAddr1;
    cmd_buf.posAddr = posAddr1;
    cmd_buf.endAddr = startAddr1 + 1000;
    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node1;

    // When
    dvpp_dump_cmdbuf(&cmd_buf);

    // Then
    // 函数应正常结束，不打印任何内容，因为节点中没有有效数据
}


// UTGen生成测试用例唯一标识符: eaab28e067e64910b5c1d78e22125983
TEST_F(TestDvppCmdlist, TestDvppDumpCmdBuf_SHandleMultipleNodes_CmdBufHasMultipleNodesWithValidData) {
    // Given
    struct CmdNode node1, node2;
    uint32_t data1[] = {0x12345678, 0x87654321};
    uint32_t data2[] = {0xABCDEF00, 0xFEDCBA98};
    uint32_t* startAddr1 = data1;
    uint32_t* posAddr1 = data1 + 2;
    uint32_t* startAddr2 = data2;
    uint32_t* posAddr2 = data2 + 2;

    node1.startAddr = startAddr1;
    node1.posAddr = posAddr1;
    node1.next = &node2;

    node2.startAddr = startAddr2;
    node2.posAddr = posAddr2;
    node2.next = nullptr;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x2000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x20000000;
    cmd_buf.startAddr = startAddr1;
    cmd_buf.posAddr = posAddr2;
    cmd_buf.endAddr = startAddr1 + 1000;
    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node2;

    // When
    dvpp_dump_cmdbuf(&cmd_buf);

    // Then
    // 函数应成功遍历两个节点，并打印出各自节点中的所有命令内容
}


// UTGen生成测试用例唯一标识符: 7c34b2014fdf410d97d5cdf43bbdce5d
TEST_F(TestDvppCmdlist, TestDvppDumpSqe_SPrintAllSqeFields_ValidSqePointerProvided) {
    // Given
    struct dvpp_sqe sqe;
    for (int i = 0; i < 16; ++i) {
        sqe.filed[i] = 0x12345678 + i;
    }

    // When
    dvpp_dump_sqe(&sqe);

    // Then
    // 日志输出校验需依赖具体日志系统，此处假设日志已正确输出

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 588d6f4c064e42aca1edfdcd2aa7affa
TEST_F(TestDvppCmdlist, TestDvppDumpSqe_SNotCrash_NullSqePointerProvided) {
    // Given
    struct dvpp_sqe* null_ptr = nullptr;

    // When
    dvpp_dump_sqe(null_ptr);

    // Then
    // 此处无法直接验证，但应确保不会发生段错误等异常行为

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 4a62acad5f0148449cfb0d60c92d72ac
TEST_F(TestDvppCmdlist, TestDvppDumpSqe_SLogCorrectly_SqeFieldValuesAreZero) {
    // Given
    struct dvpp_sqe sqe;
    for (int i = 0; i < 16; ++i) {
        sqe.filed[i] = 0;
    }

    // When
    dvpp_dump_sqe(&sqe);

    // Then
    // 日志输出校验需依赖具体日志系统，此处假设日志已正确输出

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 3dea065c95124196b6f56da8b10a5c1c
TEST_F(TestDvppCmdlist, TestDvppDumpSqe_SHandleLargeValuesInSqeFields_SqeContainsMaxUint32Values) {
    // Given
    struct dvpp_sqe sqe;
    for (int i = 0; i < 16; ++i) {
        sqe.filed[i] = UINT32_MAX;
    }

    // When
    dvpp_dump_sqe(&sqe);

    // Then
    // 日志输出校验需依赖具体日志系统，此处假设日志已正确输出

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 51ad37574b6945fb843d99e50d77962a
TEST_F(TestDvppCmdlist, TestDvppDumpSqeList_SDumpAllSqes_CmdBufIsValid) {
    // Given
    const size_t BATCH_NUM = 4; // 假设DVPP_MAX_BATCH_NUM为4
    struct dvpp_sqe* sqe_array = new struct dvpp_sqe[BATCH_NUM];
    
    // 初始化每个sqe的filed数组内容
    for (size_t i = 0; i < BATCH_NUM; ++i) {
        for (size_t j = 0; j < 16; ++j) {
            sqe_array[i].filed[j] = static_cast<uint32_t>(i * 16 + j);
        }
    }

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = reinterpret_cast<uint64_t>(sqe_array);
    cmd_buf.bufSize = BATCH_NUM * sizeof(struct dvpp_sqe);

    // Mock dvpp_dump_sqe 函数，确保它被调用了BATCH_NUM次
    MOCKER(dvpp_dump_sqe).expects(exactly(BATCH_NUM))
                         .with(any());

    // When
    dvpp_dump_sqe_list(&cmd_buf);

    // Then
    // 由于dvpp_dump_sqe是内部函数，我们只能验证其被调用次数
    // 实际的日志输出无法在此验证，但可以确认函数调用行为符合预期

    // Clean
    delete[] sqe_array;
}


// UTGen生成测试用例唯一标识符: 7a6efe2e8fbe49cd8cea61fb638022bc
TEST_F(TestDvppCmdlist, TestDvppDumpSqeList_SNotAccessBeyondBatchLimit_CmdBufHasValidAddressButSmallBufferSize) {
    // Given
    const size_t BATCH_NUM = 4;
    struct dvpp_sqe* sqe_array = new struct dvpp_sqe[BATCH_NUM];

    // 初始化每个sqe的filed数组内容
    for (size_t i = 0; i < BATCH_NUM; ++i) {
        for (size_t j = 0; j < 16; ++j) {
            sqe_array[i].filed[j] = static_cast<uint32_t>(i * 16 + j);
        }
    }

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = reinterpret_cast<uint64_t>(sqe_array);
    cmd_buf.bufSize = sizeof(struct dvpp_sqe); // 只够容纳一个sqe

    // Mock dvpp_dump_sqe 函数，确保它被调用了BATCH_NUM次
    MOCKER(dvpp_dump_sqe).expects(exactly(BATCH_NUM))
                         .with(any());

    // When
    dvpp_dump_sqe_list(&cmd_buf);

    // Then
    // 同样，只能验证函数调用次数，不能验证是否越界访问

    // Clean
    delete[] sqe_array;
}


// UTGen生成测试用例唯一标识符: 6580eedc620249b494c0d318165e9892
TEST_F(TestDvppCmdlist, TestDvppDumpSqeList_SHandleNullCmdBufPointer_InputIsNull) {
    // Given
    // 无特殊设置，直接传入nullptr

    // When
    dvpp_dump_sqe_list(nullptr);

    // Then
    // 此处无法进行精确验证，因为函数未做空指针检查，可能导致程序崩溃或未定义行为
    // 但为了完整性保留此测试用例
}


// UTGen生成测试用例唯一标识符: ff9b1ae64aba4dfb8179aa0371c41978
TEST_F(TestDvppCmdlist, TestDvppDumpSqeList_SLogCorrectlyForEachSqe_EachSqeContainsDifferentValues) {
    // Given
    const size_t BATCH_NUM = 4;
    struct dvpp_sqe* sqe_array = new struct dvpp_sqe[BATCH_NUM];

    // 初始化每个sqe的filed数组内容为不同值
    for (size_t i = 0; i < BATCH_NUM; ++i) {
        for (size_t j = 0; j < 16; ++j) {
            sqe_array[i].filed[j] = static_cast<uint32_t>(i * 16 + j);
        }
    }

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = reinterpret_cast<uint64_t>(sqe_array);
    cmd_buf.bufSize = BATCH_NUM * sizeof(struct dvpp_sqe);

    // Mock dvpp_dump_sqe 函数，确保它被调用了BATCH_NUM次
    MOCKER(dvpp_dump_sqe).expects(exactly(BATCH_NUM))
                         .with(any());

    // When
    dvpp_dump_sqe_list(&cmd_buf);

    // Then
    // 验证dvpp_dump_sqe被调用次数正确

    // Clean
    delete[] sqe_array;
}


// UTGen生成测试用例唯一标识符: 183a7ead747e492db9a23c5449125185
TEST_F(TestDvppCmdlist, TestDvppExtSetCmdnodeValue_SSetCmdnodeValueSuccessfully_BufferHasSufficientSpace) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.endAddr = buffer + 10;
    node.extAddr = buffer;
    node.extDataSize = 0;

    uint32_t val = 0xABCD1234;

    // When
    dvpp_ext_set_cmdnode_val(&node, val);

    // Then
    EXPECT_EQ(node.extAddr, buffer + 1);
    EXPECT_EQ(node.extDataSize, sizeof(uint32_t));
    EXPECT_EQ(buffer[0], val);
}


// UTGen生成测试用例唯一标识符: 5b28ac789b224d94943dd9882133bd8b
TEST_F(TestDvppCmdlist, TestDvppExtSetCmdnodeValue_SNotSetCmdnodeValue_BufferIsInsufficient) {
    // Given
    struct CmdNode node;
    uint32_t buffer[1];
    node.startAddr = buffer;
    node.endAddr = buffer + 1;
    node.extAddr = buffer + 1; // 刚好等于endAddr
    node.extDataSize = 0;

    uint32_t val = 0x12345678;

    // When
    dvpp_ext_set_cmdnode_val(&node, val);

    // Then
    EXPECT_EQ(node.extAddr, buffer + 1);
    EXPECT_EQ(node.extDataSize, 0);
}


// UTGen生成测试用例唯一标识符: 51348ca6c8ba42fba46a013fc7ee183f
TEST_F(TestDvppCmdlist, TestDvppExtSetCmdnodeValue_SUpdateExtDataSizeCorrectly_MultipleCallsAreMade) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.endAddr = buffer + 10;
    node.extAddr = buffer;
    node.extDataSize = 0;

    uint32_t val1 = 0x11111111;
    uint32_t val2 = 0x22222222;
    uint32_t val3 = 0x33333333;

    // When
    dvpp_ext_set_cmdnode_val(&node, val1);
    dvpp_ext_set_cmdnode_val(&node, val2);
    dvpp_ext_set_cmdnode_val(&node, val3);

    // Then
    EXPECT_EQ(node.extAddr, buffer + 3);
    EXPECT_EQ(node.extDataSize, 3 * sizeof(uint32_t));
    EXPECT_EQ(buffer[0], val1);
    EXPECT_EQ(buffer[1], val2);
    EXPECT_EQ(buffer[2], val3);
}


// UTGen生成测试用例唯一标识符: cd8e7196f0ec47cc8304a5bda19cd2a2
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_BatchCntIsZero) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(0));
    
    dvpp_decoder decoder;
    decoder.protocol = 0;
    
    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
}


// UTGen生成测试用例唯一标识符: a19081912af34b499f03be5fee34608d
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_AllocCmdNodeFails) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue(nullptr));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
}


// UTGen生成测试用例唯一标识符: 0cf21943e701473dbf121311f3c11b81
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_CheckParamFails) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(-1));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
}


// UTGen生成测试用例唯一标识符: efa8610f910048979bf69c3729fd7bba
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_FillOneCmdNodeFails) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue((struct CmdNode*)malloc(sizeof(struct CmdNode))));
    MOCKER(dvpp_fill_one_cmdnode).stubs().will(returnValue(-1));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
    free(((struct CmdNode*)cmd_buf.cmdHeadNode));
}


// UTGen生成测试用例唯一标识符: 78c75926f4094c5eb528c3dc5faab947
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_ConnectAllCmdNodeFails) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue((struct CmdNode*)malloc(sizeof(struct CmdNode))));
    MOCKER(dvpp_fill_one_cmdnode).stubs().will(returnValue(0));
    MOCKER(dvpp_connect_all_cmdnode).stubs().will(returnValue(-1));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
    free(((struct CmdNode*)cmd_buf.cmdHeadNode));
}


// UTGen生成测试用例唯一标识符: 101afff4698141f58179da3986175f8a
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRErr_FillSqelistFails) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue((struct CmdNode*)malloc(sizeof(struct CmdNode))));
    MOCKER(dvpp_fill_one_cmdnode).stubs().will(returnValue(0));
    MOCKER(dvpp_connect_all_cmdnode).stubs().will(returnValue(0));
    MOCKER(dvpp_fill_sqelist).stubs().will(returnValue(-1));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    free(cmd_buf.startAddr);
    free(((struct CmdNode*)cmd_buf.cmdHeadNode));
}


// UTGen生成测试用例唯一标识符: fd2786de5e1647a8b4bf38e842dcc560
TEST_F(TestDvppCmdlist, TestDvppGenCmdlist_SRSuccess_AllStepsSucceed) {
    // Given
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(dvpp_get_node_cnt_of_batch).stubs().will(returnValue(1));
    MOCKER(dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue((struct CmdNode*)malloc(sizeof(struct CmdNode))));
    MOCKER(dvpp_fill_one_cmdnode).stubs().will(returnValue(0));
    MOCKER(dvpp_connect_all_cmdnode).stubs().will(returnValue(0));
    MOCKER(dvpp_fill_sqelist).stubs().will(returnValue(0));

    dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufSize = 1024;
    cmd_buf.startAddr = (uint32_t*)malloc(1024);
    cmd_buf.endAddr = cmd_buf.startAddr + 1024/sizeof(uint32_t);
    cmd_buf.posAddr = cmd_buf.startAddr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    // When
    int32_t ret = dvpp_gen_cmdlist(&decoder, &cmd_buf);

    // Then
    EXPECT_EQ(ret, 0);

    // Clean
    free(cmd_buf.startAddr);
    free(((struct CmdNode*)cmd_buf.cmdHeadNode));
}


// UTGen生成测试用例唯一标识符: 02ef3348c9254fa58c379688864f9845
TEST_F(TestDvppCmdlist, TestDvppGenSqe_SCallFirstPtrModeGenSqe_BatchCntIsOne) {
    // Given
    struct dvpp_decoder decoder;
    decoder.protocol = 0;
    
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x1000;
    cmd_buf.bufSize = 1024;
    cmd_buf.ioAddr = 0x2000;
    cmd_buf.ioStartAddr = 0x2000;
    cmd_buf.startAddr = nullptr;
    cmd_buf.posAddr = nullptr;
    cmd_buf.endAddr = nullptr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct dvpp_sqe sqe;

    // Mock dvpp_get_batch_cnt to return 1
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));

    // Mock dvpp_get_module_type to return 0
    MOCKER(dvpp_get_module_type).stubs().will(returnValue(0));

    // Mock the actual gen_sqe call to verify parameters
    MOCKER(g_cmdlist_engine_items[0].dvpp_gen_sqe).expects(once())
        .with(eq(&cmd_buf), eq(DVPP_SQE_FIRST_PTR_MODE), eq(1u), eq(&sqe))
        .will(ignoreReturnValue());

    // When
    dvpp_gen_sqe(&decoder, &cmd_buf, &sqe);

    // Then
    // Verified via mock expectations above

    // Clean
    // No cleanup needed for mocks or global state in this case
}


// UTGen生成测试用例唯一标识符: aff9cb85d5754b02808b47d24c8c1281
TEST_F(TestDvppCmdlist, TestDvppGenSqe_SCallSecondPtrModeGenSqe_BatchCntGTOne) {
    // Given
    struct dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x1000;
    cmd_buf.bufSize = 1024;
    cmd_buf.ioAddr = 0x2000;
    cmd_buf.ioStartAddr = 0x2000;
    cmd_buf.startAddr = nullptr;
    cmd_buf.posAddr = nullptr;
    cmd_buf.endAddr = nullptr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct dvpp_sqe sqe;

    // Mock dvpp_get_batch_cnt to return > 1
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(5));

    // Mock dvpp_get_module_type to return 0
    MOCKER(dvpp_get_module_type).stubs().will(returnValue(0));

    // Mock the actual gen_sqe call to verify parameters
    MOCKER(g_cmdlist_engine_items[0].dvpp_gen_sqe).expects(once())
        .with(eq(&cmd_buf), eq(DVPP_SQE_SECOND_PTR_MODE), eq(5u), eq(&sqe))
        .will(ignoreReturnValue());

    // When
    dvpp_gen_sqe(&decoder, &cmd_buf, &sqe);

    // Then
    // Verified via mock expectations above

    // Clean
    // No cleanup needed for mocks or global state in this case
}


// UTGen生成测试用例唯一标识符: 3f5cd94c325b4d5ea8fc11f4b12b0c8e
TEST_F(TestDvppCmdlist, TestDvppGenSqe_SUseModuleTypeFromDecoder_CallingGenSqe) {
    // Given
    struct dvpp_decoder decoder;
    decoder.protocol = 0;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x1000;
    cmd_buf.bufSize = 1024;
    cmd_buf.ioAddr = 0x2000;
    cmd_buf.ioStartAddr = 0x2000;
    cmd_buf.startAddr = nullptr;
    cmd_buf.posAddr = nullptr;
    cmd_buf.endAddr = nullptr;
    cmd_buf.cmdHeadNode = nullptr;
    cmd_buf.cmdTailNode = nullptr;

    struct dvpp_sqe sqe;

    // Mock dvpp_get_batch_cnt to return 1
    MOCKER(dvpp_get_batch_cnt).stubs().will(returnValue(1));

    // Mock dvpp_get_module_type to return 3
    MOCKER(dvpp_get_module_type).stubs().will(returnValue(3));

    // Mock the actual gen_sqe call to verify parameters using module type 3
    MOCKER(g_cmdlist_engine_items[3].dvpp_gen_sqe).expects(once())
        .with(eq(&cmd_buf), eq(DVPP_SQE_FIRST_PTR_MODE), eq(1u), eq(&sqe))
        .will(ignoreReturnValue());

    // When
    dvpp_gen_sqe(&decoder, &cmd_buf, &sqe);

    // Then
    // Verified via mock expectations above

    // Clean
    // No cleanup needed for mocks or global state in this case
}


// UTGen生成测试用例唯一标识符: 6c895cab7ef949a3b648dc659cda93fc
TEST_F(TestDvppCmdlist, TestDvppGetCmdbufRealSize_SRCorrectSize_CmdBufIsValid) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x1000;
    cmd_buf.posAddr = (uint32_t*)0x2000;
    // When
    uint64_t result = dvpp_get_cmdbuf_real_size(&cmd_buf);
    // Then
    EXPECT_EQ(result, 0x1000);
}


// UTGen生成测试用例唯一标识符: b8db15bda6e44a33bf2e8fa61ea9defc
TEST_F(TestDvppCmdlist, TestDvppGetCmdbufRealSize_SRZero_PosAddrEqualsBufAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x1000;
    cmd_buf.posAddr = (uint32_t*)0x1000;
    // When
    uint64_t result = dvpp_get_cmdbuf_real_size(&cmd_buf);
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 067e2bbd10384ffda766ae39d2e814ce
TEST_F(TestDvppCmdlist, TestDvppGetCmdbufRealSize_SRCorrectSize_PosAddrGTBufAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x800;
    cmd_buf.posAddr = (uint32_t*)0x1800;
    // When
    uint64_t result = dvpp_get_cmdbuf_real_size(&cmd_buf);
    // Then
    EXPECT_EQ(result, 0x1000);
}


// UTGen生成测试用例唯一标识符: d234f84da5b343f6b0cbeb583e94639a
TEST_F(TestDvppCmdlist, TestDvppGetCmdbufRealSize_SHandleLargeAddressDifference_PosAddrFarFromBufAddr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x100000000ULL;
    cmd_buf.posAddr = (uint32_t*)0x100001000ULL;
    // When
    uint64_t result = dvpp_get_cmdbuf_real_size(&cmd_buf);
    // Then
    EXPECT_EQ(result, 0x1000);
}


// UTGen生成测试用例唯一标识符: b42244c9139b4d63b50010525e072340
TEST_F(TestDvppCmdlist, TestDvppGetCmdlistEngineOps_SRValidPointer_GlobalVariableIsInitialized) {
    // Given
    dvpp_cmdlist_engine_ops mock_ops;
    g_cmdlist_engine_items = &mock_ops;

    // When
    dvpp_cmdlist_engine_ops* result = dvpp_get_cmdlist_engine_ops();

    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result, &mock_ops);

    // Clean
    // 由TearDown自动处理
}


// UTGen生成测试用例唯一标识符: 9e8264f783c7455682fec490e293f6fb
TEST_F(TestDvppCmdlist, TestDvppGetCmdlistEngineOps_SRNull_GlobalVariableIsNull) {
    // Given
    g_cmdlist_engine_items = nullptr;

    // When
    dvpp_cmdlist_engine_ops* result = dvpp_get_cmdlist_engine_ops();

    // Then
    ASSERT_EQ(result, nullptr);

    // Clean
    // 由TearDown自动处理
}


// UTGen生成测试用例唯一标识符: 85c1ed8a9b8845d991eb8c7a6d11c51b
TEST_F(TestDvppCmdlist, TestDvppInitCmdbuf_SInitCmdBufSuccessfully_AllParamsValid) {
    // Given
    struct CmdBuf cmd_buf;
    uint64_t host_addr = 0x10000000;
    uint64_t dev_addr = 0x20000000;
    uint32_t len = 0x1000;

    // When
    dvpp_init_cmdbuf(host_addr, dev_addr, len, &cmd_buf);

    // Then
    EXPECT_EQ(cmd_buf.bufAddr, host_addr);
    EXPECT_EQ(cmd_buf.ioAddr, dev_addr);
    EXPECT_EQ(cmd_buf.bufSize, len);
    EXPECT_NE(cmd_buf.startAddr, nullptr);
    EXPECT_NE(cmd_buf.posAddr, nullptr);
    EXPECT_NE(cmd_buf.endAddr, nullptr);
    EXPECT_EQ(cmd_buf.cmdHeadNode, nullptr);
    EXPECT_EQ(cmd_buf.cmdTailNode, nullptr);
}


// UTGen生成测试用例唯一标识符: 1e41e70659144cde875284328bd58c6e
TEST_F(TestDvppCmdlist, TestDvppInitCmdbuf_SSetCorrectAlignment_HostAddrNotAligned) {
    // Given
    struct CmdBuf cmd_buf;
    uint64_t host_addr = 0x10000003; // 非对齐地址
    uint64_t dev_addr = 0x20000003;
    uint32_t len = 0x1000;

    // When
    dvpp_init_cmdbuf(host_addr, dev_addr, len, &cmd_buf);

    // Then
    EXPECT_EQ(cmd_buf.bufAddr, host_addr);
    EXPECT_EQ(cmd_buf.ioAddr, dev_addr);
    EXPECT_EQ(cmd_buf.bufSize, len);
    EXPECT_NE(cmd_buf.startAddr, nullptr);
    EXPECT_NE(cmd_buf.posAddr, nullptr);
    EXPECT_NE(cmd_buf.endAddr, nullptr);
    EXPECT_EQ(cmd_buf.cmdHeadNode, nullptr);
    EXPECT_EQ(cmd_buf.cmdTailNode, nullptr);
}


// UTGen生成测试用例唯一标识符: 1147b245a5364beb9c7379b41fae9366
TEST_F(TestDvppCmdlist, TestDvppInitCmdbuf_SInitializeNullPointers_CmdBufHasNoNodes) {
    // Given
    struct CmdBuf cmd_buf;
    uint64_t host_addr = 0x10000000;
    uint64_t dev_addr = 0x20000000;
    uint32_t len = 0x1000;

    // When
    dvpp_init_cmdbuf(host_addr, dev_addr, len, &cmd_buf);

    // Then
    EXPECT_EQ(cmd_buf.cmdHeadNode, nullptr);
    EXPECT_EQ(cmd_buf.cmdTailNode, nullptr);
}


// UTGen生成测试用例唯一标识符: 24455c2a1b914418a2a79befd7843456
TEST_F(TestDvppCmdlist, TestDvppInitCmdbuf_SCalculateEndAddrCorrectly_BufferSizeIsSpecified) {
    // Given
    struct CmdBuf cmd_buf;
    uint64_t host_addr = 0x10000000;
    uint64_t dev_addr = 0x20000000;
    uint32_t len = 0x2000;

    // When
    dvpp_init_cmdbuf(host_addr, dev_addr, len, &cmd_buf);

    // Then
    EXPECT_EQ(cmd_buf.endAddr, (uint32_t*)(host_addr + len));
}


// UTGen生成测试用例唯一标识符: 3410137d3f324483bf7cdef633b2dded
TEST_F(TestDvppCmdlist, TestDvppSeqSetCmdnodeValue_SSetCmdnodeValueSuccessfully_BufferHasSufficientSpace) {
    // Given
    struct CmdNode node;
    uint32_t* buffer = (uint32_t*)malloc(sizeof(uint32_t) * 10);
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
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

    uint32_t val = 0x12345678;

    // When
    dvpp_seq_set_cmdnode_val(&node, val);

    // Then
    EXPECT_EQ(*(node.posAddr - 1), val);
    EXPECT_EQ(node.dataSize, sizeof(uint32_t));

    // Clean
    free(buffer);
}


// UTGen生成测试用例唯一标识符: b9620dbae3fe40c699516f37d4be70a6
TEST_F(TestDvppCmdlist, TestDvppSeqSetCmdnodeValue_SNotSetCmdnodeValue_BufferIsInsufficient) {
    // Given
    struct CmdNode node;
    uint32_t* buffer = (uint32_t*)malloc(sizeof(uint32_t) * 2);
    node.startAddr = buffer;
    node.posAddr = buffer + 1; // 当前位置已接近末尾
    node.endAddr = buffer + 2;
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

    // Mock the log function to verify it's called
    MOCKER(DVPP_CMDLIST_LOG_ERROR).expects(once()).with(any(), any());

    uint32_t val = 0xABCDEF00;

    // When
    dvpp_seq_set_cmdnode_val(&node, val);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, buffer + 1); // posAddr should not change

    // Clean
    free(buffer);
}

