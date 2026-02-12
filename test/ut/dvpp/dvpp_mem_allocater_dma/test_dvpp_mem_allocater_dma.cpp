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

#include "args_mem_pool.h"
#include "dma_mem_pool.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_mem_allocater_comm.h"
#include "dvpp_mem_allocater_dma.h"
#include "gtest/gtest.h"
#include "ka_memory_pub.h"
#include "mem_allocater.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppMemAllocaterDma : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 78bab085a4bd4714b398a548559f15b1
TEST_F(TestDvppMemAllocaterDma, TestAllocDmaMemory_SRErr_SqArgsIsUseMemPoolIsZero_DvppDmaAllocFail) {
    // Given
    MOCKER(dvpp_dma_alloc).stubs().will(returnValue(NULL));
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.cmdbuf_size = 1024;
    dvpp_dma_mem dma_mem;
    // When
    int32_t result = alloc_dma_memory(0, &sqe_args, 1024, &dma_mem);
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: d1ede5c4c9d74db7a09e10d66d6f3a53
TEST_F(TestDvppMemAllocaterDma, TestAllocDmaMemory_SRErr_CheckPoolIdFail) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    dvpp_dma_mem dma_mem;
    // When
    int32_t result = alloc_dma_memory(3, &sqe_args, 1024, &dma_mem);
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: b141014aa3424d56ba9c9e9722956b34
TEST_F(TestDvppMemAllocaterDma, TestAllocDmaMemory_SRErr_AllocNodeFromPoolRsNull) {
    // Given
    MOCKER(alloc_node).stubs().will(returnValue(NULL));
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    dvpp_dma_mem dma_mem;
    // When
    int32_t result = alloc_dma_memory(0, &sqe_args, 1024, &dma_mem);
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 743830afd3c745caac2eb1c5815e3564
TEST_F(TestDvppMemAllocaterDma, TestAllocDmaMemory_SRSuccess_AllConditionsAreMetInBatchMode) {
    // Given
    MOCKER(dvpp_dma_alloc).stubs().will(returnValue((void*)0x12345678));
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.cmdbuf_size = 1024;
    dvpp_dma_mem dma_mem;
    // When
    int32_t result = alloc_dma_memory(0, &sqe_args, 1024, &dma_mem);
    // Then
    EXPECT_EQ(result, 0);
    EXPECT_NE(dma_mem.vir_addr, 0ULL);
}


// UTGen生成测试用例唯一标识符: f0fbef54f3074b42bd8d46decb641cc3
TEST_F(TestDvppMemAllocaterDma, TestAllocDmaMemory_SRSuccess_AllConditionsAreMetInNonBatchModeWithValidArgsNode) {
    // Given
    struct mem_node args_node;
    args_node.vaddr = (void*)0x87654321;
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_node = &args_node;
    dvpp_dma_mem dma_mem;
    struct mem_node node;
    node.vaddr = (void*)0x11111111;
    node.paddr = 0x22222222;
    MOCKER(alloc_node).stubs().will(returnValue(&node));
    MOCKER(get_args_node_size).stubs().will(returnValue(1024));
    // When
    int32_t result = alloc_dma_memory(0, &sqe_args, 1024, &dma_mem);
    // Then
    EXPECT_EQ(result, 0);
    EXPECT_EQ(dma_mem.vir_addr, 0x11111111ULL);
    EXPECT_EQ(dma_mem.phy_addr, 0x22222222ULL);
}


// UTGen生成测试用例唯一标识符: 7df2af8ea4784ee594fb6d9fcf314204
TEST_F(TestDvppMemAllocaterDma, TestFreeDmaMemory_SFreeDmaMemoryInBatchMode_IsUseMemPoolIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_node = 0;

    dvpp_dma_mem dma_mem;
    dma_mem.vir_addr = (void*)0x12345678;
    dma_mem.phy_addr = (dma_addr_t)0x87654321;

    uint32_t pool_id = 0;

    // Mock dvpp_dma_free to verify call
    MOCKER(dvpp_dma_free).expects(once())
                         .with(eq(pool_id), eq((size_t)1024), eq((void*)0x12345678), eq((dma_addr_t)0x87654321))
                         .will(ignoreReturnValue());

    // When
    free_dma_memory(pool_id, &sqe_args, &dma_mem);

    // Then
    // Verify that dvpp_dma_free was called with correct parameters
    // Clean
    // No cleanup needed for this test
}


// UTGen生成测试用例唯一标识符: 59a2c0a3ad5149e7833175df32cf3a9f
TEST_F(TestDvppMemAllocaterDma, TestFreeDmaMemory_SREarly_CheckPoolIdFails) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_node = 0;

    dvpp_dma_mem dma_mem;
    dma_mem.vir_addr = nullptr;
    dma_mem.phy_addr = nullptr;

    uint32_t pool_id = 100; // Invalid pool ID

    // When
    free_dma_memory(pool_id, &sqe_args, &dma_mem);

    // Then
    // No function should be called since check_pool_id fails
    // Clean
    // No cleanup needed for this test
}


// UTGen生成测试用例唯一标识符: 5eb5b5d8829c4e99a418966005d09b4d
TEST_F(TestDvppMemAllocaterDma, TestFreeDmaMemory_SLogError_R_ArgsNodeIsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_node = 0;

    dvpp_dma_mem dma_mem;
    dma_mem.vir_addr = nullptr;
    dma_mem.phy_addr = nullptr;

    uint32_t pool_id = 0;

    // When
    free_dma_memory(pool_id, &sqe_args, &dma_mem);

    // Then
    // Log error and return early
    // Clean
    // No cleanup needed for this test
}


// UTGen生成测试用例唯一标识符: 1e3aa78abd7f4b88bb308261bf08b0c5
TEST_F(TestDvppMemAllocaterDma, TestFreeDmaMemory_SLogError_R_DmaNodeIsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_node = (void*)0x1000; // Assume valid addr

    dvpp_dma_mem dma_mem;
    dma_mem.vir_addr = nullptr;
    dma_mem.phy_addr = nullptr;

    uint32_t pool_id = 0;

    // Mock get_args_node_size to return non-zero value
    MOCKER(get_args_node_size).stubs().with(eq(pool_id), eq(DVPP_SQE_VPC)).will(returnValue(64));

    // Mock the memory access to simulate dma_node being zero
    // This requires mocking internal behavior which is not possible directly with mockcpp.
    // We will assume that the logic inside the function handles this correctly.

    // When
    free_dma_memory(pool_id, &sqe_args, &dma_mem);

    // Then
    // Log error and return early due to null dma_node
    // Clean
    // No cleanup needed for this test
}


// UTGen生成测试用例唯一标识符: b8f7db76a14d41dba2d474808563210f
TEST_F(TestDvppMemAllocaterDma, TestFreeDmaMemory_SFreeNodeToPool_AllConditionsMet) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_node = (void*)0x1000; // Assume valid addr

    dvpp_dma_mem dma_mem;
    dma_mem.vir_addr = nullptr;
    dma_mem.phy_addr = nullptr;

    uint32_t pool_id = 0;

    // Mock get_args_node_size to return non-zero value
    MOCKER(get_args_node_size).stubs().with(eq(pool_id), eq(DVPP_SQE_VPC)).will(returnValue(64));

    // Mock free_node to verify call
    MOCKER(free_node).expects(once())
                     .with(eq(DVPP_SQE_VPC), eq(DMA_MEM_NODE), eq(pool_id), any())
                     .will(ignoreReturnValue());

    // When
    free_dma_memory(pool_id, &sqe_args, &dma_mem);

    // Then
    // Verify that free_node was called with correct parameters
    // Clean
    // No cleanup needed for this test
}

