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

#include "dvpp_cmdlist_context.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_mem_allocater_args.h"
#include "dvpp_sqe_update_comm.h"
#include "dvpp_tlv_decoder.h"
#include "gtest/gtest.h"
#include "ka_base_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppSqeUpdateComm : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 27f801c2d9954c8eb50de58375c1e3d9
TEST_F(TestDvppSqeUpdateComm, TestAllocArgsMem_SRZero_ArgsSizeIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.streamid = 0;
    sqe_args.taskid = 0;

    // When
    uint64_t result = alloc_args_mem(0, 0, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: d1548a0c78d94dcbb87b75db878efcac
TEST_F(TestDvppSqeUpdateComm, TestAllocArgsMem_SRAddrFromVmAlloc_IsUseMemPoolIsFalse) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.streamid = 0;
    sqe_args.taskid = 0;

    uint64_t expected_addr = 0x12345678;
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue((void*)expected_addr));

    // When
    uint64_t result = alloc_args_mem(0, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, expected_addr);

    // Clean
    GlobalMockObject::removeMocker(MOCKER(ka_mm_vmalloc));
}


// UTGen生成测试用例唯一标识符: 9fa3f2676c0040a69b6f4ae5ec4a01aa
TEST_F(TestDvppSqeUpdateComm, TestAllocArgsMem_SRZero_CheckPoolIdFails) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.streamid = 0;
    sqe_args.taskid = 0;

    // 设置MEM_POOL_NUM为1，使pool_id=1时触发检查失败
    const int original_mem_pool_num = MEM_POOL_NUM;
    MEM_POOL_NUM = 1;

    // When
    uint64_t result = alloc_args_mem(1, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    MEM_POOL_NUM = original_mem_pool_num;
}


// UTGen生成测试用例唯一标识符: ac2c6cf2d4b3404e8a78737d224dc397
TEST_F(TestDvppSqeUpdateComm, TestAllocArgsMem_SRZero_AllocNodeRsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.streamid = 0;
    sqe_args.taskid = 0;

    MOCKER(alloc_node).stubs().will(returnValue(NULL));

    // When
    uint64_t result = alloc_args_mem(0, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    GlobalMockObject::removeMocker(MOCKER(alloc_node));
}


// UTGen生成测试用例唯一标识符: c944e2cf825047e99489e43b39c36be5
TEST_F(TestDvppSqeUpdateComm, TestAllocArgsMem_SRValidAddr_AllConditionsSucceed) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.streamid = 0;
    sqe_args.taskid = 0;

    struct mem_node mock_node;
    mock_node.vaddr = (void*)0x87654321;
    mock_node.paddr = 0x11111111;
    ka_list_head_t list;
    KA_INIT_LIST_HEAD(&list);
    mock_node.list = list;

    MOCKER(alloc_node).stubs().will(returnValue(&mock_node));

    // When
    uint64_t result = alloc_args_mem(0, 1024, &sqe_args);

    // Then
    EXPECT_NE(result, 0);
    EXPECT_NE(sqe_args.args_node, 0);

    // Clean
    GlobalMockObject::removeMocker(MOCKER(alloc_node));
}


// UTGen生成测试用例唯一标识符: c9ef2033588e49bdbb1df28d1322ec04
TEST_F(TestDvppSqeUpdateComm, TestCopyArgsFromUser_SRSuccess_CopyArgsFromUserSucceeds) {
    // Given
    MOCKER(ka_base_copy_from_user).stubs().will(returnValue(0));

    dvpp_save_para save_para;
    save_para.args_uva = (uintptr_t)malloc(1024);
    save_para.args_size = 1024;

    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = (uintptr_t)malloc(1024);
    sqe_args.streamid = 1;
    sqe_args.taskid = 1;

    // When
    int32_t result = copy_args_from_user(&save_para, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    free((void*)save_para.args_uva);
    free((void*)sqe_args.args_addr);
}


// UTGen生成测试用例唯一标识符: ca7f97c1b3fc4a1d83fd2746ae319860
TEST_F(TestDvppSqeUpdateComm, TestCopyArgsFromUser_SRError_CopyArgsFromUserFails) {
    // Given
    MOCKER(ka_base_copy_from_user).stubs().will(returnValue(100));

    dvpp_save_para save_para;
    save_para.args_uva = (uintptr_t)malloc(1024);
    save_para.args_size = 1024;

    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = (uintptr_t)malloc(1024);
    sqe_args.streamid = 1;
    sqe_args.taskid = 1;

    // When
    int32_t result = copy_args_from_user(&save_para, &sqe_args);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    free((void*)save_para.args_uva);
    free((void*)sqe_args.args_addr);
}


// UTGen生成测试用例唯一标识符: 638b29886cc84beb814a17b1be3b6701
TEST_F(TestDvppSqeUpdateComm, TestCopyArgsFromUser_SRSuccess_TimeCostTrackingWorksCorrectly) {
    // Given
    MOCKER(get_time_cost_node_from_ctx).stubs().will(returnValue((time_cost_node*)0x12345678));
    MOCKER(dvpp_cmdlist_get_usec).stubs().will(returnValue(1000000LL));
    MOCKER(BEGIN_TIME_STAMP).stubs().will(ignoreReturnValue());
    MOCKER(CALC_TIME_COST).stubs().will(ignoreReturnValue());
    MOCKER(ka_base_copy_from_user).stubs().will(returnValue(0));

    dvpp_save_para save_para;
    save_para.args_uva = (uintptr_t)malloc(1024);
    save_para.args_size = 1024;

    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = (uintptr_t)malloc(1024);
    sqe_args.streamid = 1;
    sqe_args.taskid = 1;

    // When
    int32_t result = copy_args_from_user(&save_para, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    free((void*)save_para.args_uva);
    free((void*)sqe_args.args_addr);
}


// UTGen生成测试用例唯一标识符: f252e881e6eb4f969c8fad01bb7bd575
TEST_F(TestDvppSqeUpdateComm, TestDvppCommDrvReady_SRErr_InitDecoderFail_WithInvalidProtocol) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.cmdbuf_uva = 0x3000;
    sqe_args.cmdbuf_size = 4096;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 10;
    uint64_t tlv_stru_addr = 0x4000;
    uint64_t cmdbuf_size_used = 0;

    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_init_decoder).stubs().will(returnValue(-1));

    // When
    int32_t ret = dvpp_comm_drv_ready(&sqe_args, tlv_stru_addr, &cmdbuf_size_used);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: cda5c2b7e725416ebc311590be683b41
TEST_F(TestDvppSqeUpdateComm, TestDvppCommDrvReady_SRErr_DecodeArgsFail_WithInvalidTLVData) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.cmdbuf_uva = 0x3000;
    sqe_args.cmdbuf_size = 4096;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 10;
    uint64_t tlv_stru_addr = 0x4000;
    uint64_t cmdbuf_size_used = 0;

    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_init_decoder).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_decode_args).stubs().will(returnValue(-1));

    // When
    int32_t ret = dvpp_comm_drv_ready(&sqe_args, tlv_stru_addr, &cmdbuf_size_used);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 5f50cb60378c4ef6866bee86c934fa91
TEST_F(TestDvppSqeUpdateComm, TestDvppCommDrvReady_SRErr_GenCmdListFail_WithInvalidBatchCount) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.cmdbuf_uva = 0x3000;
    sqe_args.cmdbuf_size = 4096;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 10;
    uint64_t tlv_stru_addr = 0x4000;
    uint64_t cmdbuf_size_used = 0;

    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_init_decoder).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_decode_args).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_get_batch_cnt).stubs().will(returnValue(2));
    MOCKER(g_cmdlist_engine_items[0].dvpp_check_param).stubs().will(returnValue(-1));

    // When
    int32_t ret = dvpp_comm_drv_ready(&sqe_args, tlv_stru_addr, &cmdbuf_size_used);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 90d61a772faf46e0913ba65e14f0ea4b
TEST_F(TestDvppSqeUpdateComm, TestDvppCommDrvReady_SRSuccess_AllStepsSucceed) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.cmdbuf_uva = 0x3000;
    sqe_args.cmdbuf_size = 4096;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 10;
    uint64_t tlv_stru_addr = 0x4000;
    uint64_t cmdbuf_size_used = 0;

    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_init_decoder).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_decode_args).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(g_cmdlist_engine_items[0].dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(g_cmdlist_engine_items[0].dvpp_fill_one_cmdnode).stubs().will(returnValue(0));
    MOCKER(g_cmdlist_engine_items[0].dvpp_connect_all_cmdnode).stubs().will(returnValue(0));
    MOCKER(g_cmdlist_engine_items[0].dvpp_fill_sqelist).stubs().will(returnValue(0));
    MOCKER(g_cmdlist_engine_items[0].dvpp_gen_sqe).stubs().will(returnValue(0));

    // When
    int32_t ret = dvpp_comm_drv_ready(&sqe_args, tlv_stru_addr, &cmdbuf_size_used);

    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_GT(cmdbuf_size_used, 0);
}


// UTGen生成测试用例唯一标识符: 8e4ccc38202c4254b878284a89366ec7
TEST_F(TestDvppSqeUpdateComm, TestDvppCommDrvReady_SRErr_AllocCmdNodeFail_WithCMDBufOverflow) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.cmdbuf_uva = 0x3000;
    sqe_args.cmdbuf_size = 4096;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 10;
    uint64_t tlv_stru_addr = 0x4000;
    uint64_t cmdbuf_size_used = 0;

    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_init_decoder).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_decode_args).stubs().will(returnValue(0));
    MOCKER(g_dvpp_decoder_items[DVPP_PROTOCOL_TLV].dvpp_get_batch_cnt).stubs().will(returnValue(1));
    MOCKER(g_cmdlist_engine_items[0].dvpp_check_param).stubs().will(returnValue(0));
    MOCKER(dvpp_alloc_one_cmdnode).stubs().will(returnValue((struct CmdNode*)nullptr));

    // When
    int32_t ret = dvpp_comm_drv_ready(&sqe_args, tlv_stru_addr, &cmdbuf_size_used);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: e6a0f90360be47d793f569d6e9c3ef28
TEST_F(TestDvppSqeUpdateComm, TestGetAllocSize_SRAllocSizeWithMemPool_UseMemPoolIsTrue_SizeWithinLimit) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 5;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.dma_info_size = 512;

    // When
    uint64_t result = get_alloc_size(&sqe_args, sqe_args.dma_info_size);

    // Then
    EXPECT_EQ(result, 1936); // args_size + (tlv_node_num * DVPP_MAX_TLV_TYPE * sizeof(void*)) + dma_info_size
    EXPECT_EQ(sqe_args.is_use_mem_pool, 1);
}


// UTGen生成测试用例唯一标识符: eedda7b0497546c7addd50e312c4e107
TEST_F(TestDvppSqeUpdateComm, TestGetAllocSize_SRecalculateAllocSize_DisableMemPool_UseMemPoolIsTrueButAllocSizeExceedsDefaultLimit) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 100;
    sqe_args.args_size = 3000;
    sqe_args.cmdbuf_size = 5000;
    sqe_args.dma_info_size = 1000;

    // When
    uint64_t result = get_alloc_size(&sqe_args, sqe_args.dma_info_size);

    // Then
    EXPECT_EQ(result, 5600); // args_size + (DVPP_MAX_NODE_NUM * DVPP_MAX_TLV_TYPE * sizeof(void*)) + dma_info_size
    EXPECT_EQ(sqe_args.is_use_mem_pool, 0);
}


// UTGen生成测试用例唯一标识符: 5e578e87c47046f9aabd7b85511c011f
TEST_F(TestDvppSqeUpdateComm, TestGetAllocSize_SRAllocSizeWithoutMemPool_UseMemPoolIsFalse) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.tlv_node_num = 5;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.dma_info_size = 512;

    // When
    uint64_t result = get_alloc_size(&sqe_args, sqe_args.dma_info_size);

    // Then
    EXPECT_EQ(result, 3136); // args_size + (DVPP_MAX_NODE_NUM * DVPP_MAX_TLV_TYPE * sizeof(void*)) + dma_info_size
    EXPECT_EQ(sqe_args.is_use_mem_pool, 0);
}


// UTGen生成测试用例唯一标识符: a7350ff13fdc4c1eb8cc5470f7724920
TEST_F(TestDvppSqeUpdateComm, TestGetAllocSize_SRecalculateAllocSize_DisableMemPool_CmdbufSizeExceedsDefaultDmaMemBlkSize) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 5;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 10000; // exceeds DVPP_DEFAULT_DMA_MEM_BLK_SIZE
    sqe_args.dma_info_size = 512;

    // When
    uint64_t result = get_alloc_size(&sqe_args, sqe_args.dma_info_size);

    // Then
    EXPECT_EQ(result, 3136); // args_size + (DVPP_MAX_NODE_NUM * DVPP_MAX_TLV_TYPE * sizeof(void*)) + dma_info_size
    EXPECT_EQ(sqe_args.is_use_mem_pool, 0);
}

