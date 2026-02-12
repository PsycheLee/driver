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
#include "dvpp_cmdlist_log.h"
#include "dvpp_mem_allocater_args.h"
#include "dvpp_mem_allocater_comm.h"
#include "gtest/gtest.h"
#include "ka_memory_pub.h"
#include "mem_allocater.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppMemAllocaterArgs : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: c686e14df0b5435eb4615f4efe4b2970
TEST_F(TestDvppMemAllocaterArgs, TestAllocArgsMemory_SRZero_ArgsSizeIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    // When
    uint64_t result = alloc_args_memory(0, 0, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 661fa319d0144055b314b898f52f8d9d
TEST_F(TestDvppMemAllocaterArgs, TestAllocArgsMemory_SMallocMemoryDirectly_IsUseMemPoolIsFalse) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    // Mock ka_mm_vmalloc to return a valid addr
    MOCKER(ka_mm_vmalloc).stubs().with(eq(1024)).will(returnValue((void*)0x12345678));

    // When
    uint64_t result = alloc_args_memory(0, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, (uint64_t)(uintptr_t)0x12345678);
}


// UTGen生成测试用例唯一标识符: 1b2cd47943de46f2a744436b3dd8269d
TEST_F(TestDvppMemAllocaterArgs, TestAllocArgsMemory_SRZero_CheckPoolIdFails) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    // Mock check_pool_id to return -1
    MOCKER(check_pool_id).stubs().with(eq(100)).will(returnValue(-1));

    // When
    uint64_t result = alloc_args_memory(100, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: ad5ea3afa3dc4a79a1e977393b985e2e
TEST_F(TestDvppMemAllocaterArgs, TestAllocArgsMemory_SAllocFromPoolSuccessfully_AllConditionsMet) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    // Mock alloc_node to return a valid mem_node pointer
    struct mem_node mock_node;
    mock_node.vaddr = (void*)0x87654321;
    MOCKER(alloc_node).stubs().with(any(), any(), any(), any()).will(returnValue(&mock_node));

    // When
    uint64_t result = alloc_args_memory(0, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, (uint64_t)(uintptr_t)0x87654321);
    EXPECT_EQ(sqe_args.args_node, (uint64_t)(uintptr_t)&mock_node);
}


// UTGen生成测试用例唯一标识符: 30817e473c404740b2991735408c06df
TEST_F(TestDvppMemAllocaterArgs, TestAllocArgsMemory_SRZero_AllocNodeRsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    // Mock alloc_node to return NULL
    MOCKER(alloc_node).stubs().with(any(), any(), any(), any()).will(returnValue(NULL));

    // When
    uint64_t result = alloc_args_memory(0, 1024, &sqe_args);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: a35ce3bf4ef3449997109008a7c1127d
TEST_F(TestDvppMemAllocaterArgs, TestFreeArgsMemory_SFreeArgsMemorySuccessfully_ArgsNodeIsNNull_PoolIdIsValid) {
    // Given
    struct mem_node node;
    node.vaddr = (void*)0x12345678;
    node.paddr = 0x87654321;
    INIT_LIST_HEAD(&node.list);

    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.args_node = &node;
    sqe_args.sqe_type = DVPP_SQE_VPC;

    uint32_t pool_id = 0;
    uint64_t args_addr = 0;

    // Mock global memory pool
    struct mem_pool_info* mock_pool = new struct mem_pool_info;
    mock_pool->is_inited = 1;
    INIT_LIST_HEAD(&mock_pool->node_list.list);
    g_vpc_args_pool[pool_id] = mock_pool;
    ka_mutex_t mock_mutex;
    g_vpc_mutex = mock_mutex;

    // When
    free_args_memory(pool_id, &sqe_args, args_addr);

    // Then
    EXPECT_EQ(sqe_args.args_node, (void*)0);
    // Check that node was added to the pool's list
    EXPECT_FALSE(list_empty(&mock_pool->node_list.list));

    // Clean
    delete mock_pool;
    g_vpc_args_pool[pool_id] = nullptr;
}


// UTGen生成测试用例唯一标识符: cab3167b4092413d833182c343f443f0
TEST_F(TestDvppMemAllocaterArgs, TestFreeArgsMemory_SREarly_ArgsNodeIsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.args_node = nullptr;
    sqe_args.sqe_type = DVPP_SQE_JPEGE;

    uint32_t pool_id = 0;
    uint64_t args_addr = 0;

    // When
    free_args_memory(pool_id, &sqe_args, args_addr);

    // Then
    EXPECT_EQ(sqe_args.args_node, (void*)nullptr);
}


// UTGen生成测试用例唯一标识符: 6092ce28697a45db805415c164e820b2
TEST_F(TestDvppMemAllocaterArgs, TestFreeArgsMemory_SREarly_PoolIdIsInvalid) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.args_node = (void*)0x12345678;
    sqe_args.sqe_type = DVPP_SQE_JPEGD;

    uint32_t pool_id = MEM_POOL_NUM; // Invalid pool ID
    uint64_t args_addr = 0;

    // When
    free_args_memory(pool_id, &sqe_args, args_addr);

    // Then
    EXPECT_NE(sqe_args.args_node, (void*)0);
}


// UTGen生成测试用例唯一标识符: 38bf8bff34744300b4c08da14464464f
TEST_F(TestDvppMemAllocaterArgs, TestFreeArgsMemory_SFreeMemoryDynamically_IsUseMemPoolIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.args_node = nullptr;
    sqe_args.sqe_type = DVPP_SQE_NSC;

    uint32_t pool_id = 0;
    uint64_t args_addr = 0x12345678;

    // Mock ka_mm_vfree to verify it's called
    MOCKER(ka_mm_vfree).expects(once()).with(eq((void*)args_addr));

    // When
    free_args_memory(pool_id, &sqe_args, args_addr);

    // Then
    // Verify ka_mm_vfree was called with correct argument
}

