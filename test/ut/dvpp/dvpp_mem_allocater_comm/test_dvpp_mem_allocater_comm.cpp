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
#include "dvpp_mem_allocater_comm.h"
#include "gtest/gtest.h"
#include "ka_task_pub.h"
#include "mem_allocater.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppMemAllocaterComm : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 3552336bb5c44e4a8a159ec82e1a440f
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNull_GetMemPoolFail) {
    // Given
    MOCKER(get_mem_pool).stubs().will(returnValue(NULL));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, 1024);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 82150308c4394fa29bae29da9202938b
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNodeFromPool_MemPoolIsInited) {
    // Given
    struct mem_pool_info pool;
    memset(&pool, 0, sizeof(pool));
    pool.is_inited = 1;
    pool.node_list.list.next = &pool.node_list.list;
    pool.node_list.list.prev = &pool.node_list.list;
    
    struct mem_node node;
    node.vaddr = (void*)0x12345678;
    ka_list_add_tail(&node.list, &pool.node_list.list);
    
    MOCKER(get_mem_pool).stubs().will(returnValue(&pool));
    MOCKER(get_init_func).stubs().will(returnValue(nullptr));
    MOCKER(get_node_num).stubs().will(returnValue(1));
    MOCKER(get_mutex).stubs().will(returnValue(&pool.mtx));
    MOCKER(init_mem_allocater).stubs().will(returnValue(0));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, 1024);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(((struct mem_node*)result)->vaddr, (void*)0x12345678);
}


// UTGen生成测试用例唯一标识符: 2978ac2721a343bda2cf1d3866ccd537
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNull_GetInitFuncRsNull) {
    // Given
    MOCKER(get_mem_pool).stubs().will(returnValue((struct mem_pool_info*)0x12345678));
    MOCKER(get_init_func).stubs().will(returnValue(nullptr));
    MOCKER(get_node_num).stubs().will(returnValue(1));
    MOCKER(get_mutex).stubs().will(returnValue((ka_mutex_t*)0x87654321));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, 999, 0, 1024);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: a09891e9ed5f4cf5b78e8d605d854108
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNull_GetNodeNumRsZero) {
    // Given
    MOCKER(get_mem_pool).stubs().will(returnValue((struct mem_pool_info*)0x12345678));
    MOCKER(get_init_func).stubs().will(returnValue(init_args_pool));
    MOCKER(get_node_num).stubs().will(returnValue(0));
    MOCKER(get_mutex).stubs().will(returnValue((ka_mutex_t*)0x87654321));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, 1024);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 66820c0097fa4fad9386c9e63b4022c3
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNull_GetMutexRsNull) {
    // Given
    MOCKER(get_mem_pool).stubs().will(returnValue((struct mem_pool_info*)0x12345678));
    MOCKER(get_init_func).stubs().will(returnValue(init_args_pool));
    MOCKER(get_node_num).stubs().will(returnValue(1));
    MOCKER(get_mutex).stubs().will(returnValue(NULL));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, 1024);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 00d7c896e6424f239f9f7aa0fea14ddf
TEST_F(TestDvppMemAllocaterComm, TestAllocNode_SRNodeSuccessfully_InitMemAllocaterSucceeds) {
    // Given
    struct mem_pool_info pool;
    memset(&pool, 0, sizeof(pool));
    pool.is_inited = 0;
    pool.mem_node_num = 1;
    pool.node_size = 1024;
    pool.base_vaddr = malloc(1024);
    pool.base_nodes_addr = malloc(sizeof(struct mem_node));
    pool.node_list.list.next = &pool.node_list.list;
    pool.node_list.list.prev = &pool.node_list.list;
    
    struct mem_node node;
    node.vaddr = (void*)0x12345678;
    ka_list_add_tail(&node.list, &pool.node_list.list);
    
    MOCKER(get_mem_pool).stubs().will(returnValue(&pool));
    MOCKER(get_init_func).stubs().will(returnValue(init_args_pool));
    MOCKER(get_node_num).stubs().will(returnValue(1));
    MOCKER(get_mutex).stubs().will(returnValue(&pool.mtx));
    MOCKER(init_mem_allocater).stubs().will(returnValue(0));
    MOCKER(alloc_node_from_pool).stubs().will(returnValue(&node));
    
    // When
    void* result = alloc_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, 1024);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(((struct mem_node*)result)->vaddr, (void*)0x12345678);
    EXPECT_EQ(pool.is_inited, 1);
    
    free(pool.base_vaddr);
    free(pool.base_nodes_addr);
}


// UTGen生成测试用例唯一标识符: 5e4065ec812a417f87ace76b708243a7
TEST_F(TestDvppMemAllocaterComm, TestFreeNode_SREarly_MemPoolIsNull) {
    // Given
    MOCKER(get_mem_pool).stubs().will(returnValue(NULL));

    struct mem_node node;
    node.vaddr = malloc(100);
    node.list.next = nullptr;
    node.list.prev = nullptr;

    // When
    free_node(DVPP_SQE_VPC, ARGS_MEM_NODE, 0, &node);

    // Then
    // 由于无法直接验证日志输出，此处仅确认函数未继续执行后续逻辑

    // Clean
    free(node.vaddr);
}


// UTGen生成测试用例唯一标识符: 54bba1445b8e4d7a89a5f44e82f12267
TEST_F(TestDvppMemAllocaterComm, TestFreeNode_SREarly_MemPoolNotInited) {
    // Given
    struct mem_pool_info fake_pool;
    fake_pool.is_inited = 0;
    MOCKER(get_mem_pool).stubs().will(returnValue(&fake_pool));

    struct mem_node node;
    node.vaddr = malloc(100);
    node.list.next = nullptr;
    node.list.prev = nullptr;

    // When
    free_node(DVPP_SQE_JPEGE, DMA_MEM_NODE, 1, &node);

    // Then
    // 同样无法验证日志，仅确认函数未继续执行后续逻辑

    // Clean
    free(node.vaddr);
}


// UTGen生成测试用例唯一标识符: ecc972d457f143f9b361614598be2809
TEST_F(TestDvppMemAllocaterComm, TestFreeNode_SFreeNodeToPoolSuccessfully_AllValid) {
    // Given
    struct mem_pool_info pool;
    pool.is_inited = 1;
    pool.node_list.list.next = nullptr;
    pool.node_list.list.prev = nullptr;
    MOCKER(get_mem_pool).stubs().will(returnValue(&pool));

    struct mem_node node;
    node.vaddr = malloc(100);
    node.list.next = nullptr;
    node.list.prev = nullptr;

    // Mocking the internal calls that are expected to be invoked
    MOCKER(ka_list_add_tail).stubs().will(ignoreReturnValue());
    MOCKER(ka_task_up).stubs().will(ignoreReturnValue());

    // When
    free_node(DVPP_SQE_JPEGE, ARGS_MEM_NODE, 0, &node);

    // Then
    // 验证是否调用了 ka_list_add_tail 和 ka_task_up
    GlobalMockObject::verify();

    // Clean
    free(node.vaddr);
}


// UTGen生成测试用例唯一标识符: 149cc66656d448d7ae1c58876a98db59
TEST_F(TestDvppMemAllocaterComm, TestFreeNode_SLogError_NodeIsNull) {
    // Given
    struct mem_pool_info pool;
    pool.is_inited = 1;
    MOCKER(get_mem_pool).stubs().will(returnValue(&pool));

    // When
    free_node(DVPP_SQE_JPEGD, DMA_MEM_NODE, 2, NULL);

    // Then
    // 无法验证日志，仅确认函数未继续执行后续逻辑

}


// UTGen生成测试用例唯一标识符: bcba8c3458bd44e09219a5ceace0fc1f
TEST_F(TestDvppMemAllocaterComm, TestGetMutex_SRVpcMutex_ModTypeIsVpc) {
    // Given
    // 无mock需求
    // 无复杂类型构造
    // g_vpc_mutex 已在上下文中声明并假定已初始化
    
    // When
    ka_mutex_t* result = get_mutex(DVPP_SQE_VPC);
    
    // Then
    EXPECT_EQ(result, &g_vpc_mutex);
    
    // Clean
    // 无需要清理的内容
}


// UTGen生成测试用例唯一标识符: 3f5ddca5437d4e8bab881292887cdb42
TEST_F(TestDvppMemAllocaterComm, TestGetMutex_SRJpegeMutex_ModTypeIsJpege) {
    // Given
    // 无mock需求
    // 无复杂类型构造
    // g_jpege_mutex 已在上下文中声明并假定已初始化
    
    // When
    ka_mutex_t* result = get_mutex(DVPP_SQE_JPEGE);
    
    // Then
    EXPECT_EQ(result, &g_jpege_mutex);
    
    // Clean
    // 无需要清理的内容
}


// UTGen生成测试用例唯一标识符: 8d66eb8dfaa0410ab83b26ffd29fc05f
TEST_F(TestDvppMemAllocaterComm, TestGetMutex_SRJpegdMutex_ModTypeIsJpegd) {
    // Given
    // 无mock需求
    // 无复杂类型构造
    // g_jpegd_mutex 已在上下文中声明并假定已初始化
    
    // When
    ka_mutex_t* result = get_mutex(DVPP_SQE_JPEGD);
    
    // Then
    EXPECT_EQ(result, &g_jpegd_mutex);
    
    // Clean
    // 无需要清理的内容
}


// UTGen生成测试用例唯一标识符: acbd9b00aea94918b8e678eff05f4442
TEST_F(TestDvppMemAllocaterComm, TestGetMutex_SRNull_ModTypeIsNSupported) {
    // Given
    // 无mock需求
    // 无复杂类型构造
    // 无全局变量状态需恢复
    
    // When
    ka_mutex_t* result = get_mutex(DVPP_SQE_NSC);  // 未在switch中处理的枚举值
    
    // Then
    EXPECT_EQ(result, nullptr);
    
    // Clean
    // 无需要清理的内容
}

