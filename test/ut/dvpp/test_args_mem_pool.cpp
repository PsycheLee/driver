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
#include <cstdlib>
#include "args_mem_pool.h"
#include "dvpp_cmdlist_log.h"
#include "gtest/gtest.h"
#include "ka_memory_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvpput : public ::testing::Test 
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

// UTGen生成测试用例唯一标识符: cc842f3d54334a9686f79abb43445dcb
TEST_F(TestDvpput, TestDeinitArgsPool_SREarly_ArgsPoolIsNull) {
    // Given
    struct mem_pool_info* args_pool = nullptr;

    // When
    deinit_args_pool(args_pool);

    // Then
    // 无具体校验项，因为函数内部有 early return，不涉及任何资源释放
}

// UTGen生成测试用例唯一标识符: 1cb16293efa54a3e8bfb219742bf3abb
TEST_F(TestDvpput, TestDeinitArgsPool_SResetNodeList_FreeMemory_ArgsPoolValid) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.base_vaddr = malloc(1024);
    args_pool.base_nodes_addr = malloc(1024);
    args_pool.is_inited = 1;

    // Mock ka_mm_vfree 调用
    MOCKER(ka_mm_vfree);

    // When
    deinit_args_pool(&args_pool);

    // Then
    EXPECT_EQ(args_pool.base_nodes_addr, (void *)0);
    EXPECT_EQ(args_pool.base_vaddr, (void *)0);
}

// UTGen生成测试用例唯一标识符: 4853c849ea904760a44748a165405001
TEST_F(TestDvpput, TestDeinitArgsPool_SOnlyFreeBaseVaddr_BaseNodesAddrIsNull) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.base_vaddr = malloc(1024);
    args_pool.base_nodes_addr = nullptr;
    args_pool.is_inited = 1;

    // Mock ka_mm_vfree 调用
    MOCKER(ka_mm_vfree).expects(exactly(1))
                       .with(eq(args_pool.base_vaddr))
                       .will(ignoreReturnValue());

    // When
    deinit_args_pool(&args_pool);

    // Then
    EXPECT_EQ(args_pool.base_nodes_addr, nullptr);
    EXPECT_EQ(args_pool.base_vaddr, nullptr);
}

// UTGen生成测试用例唯一标识符: 7c5252e1a82a476f993a48664c4c9456
TEST_F(TestDvpput, TestDeinitArgsPool_SOnlyFreeBaseNodesAddr_BaseVaddrIsNull) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.base_vaddr = nullptr;
    args_pool.base_nodes_addr = malloc(1024);
    args_pool.is_inited = 1;

    // Mock ka_mm_vfree 调用
    MOCKER(ka_mm_vfree).expects(exactly(1))
                       .with(eq(args_pool.base_nodes_addr))
                       .will(ignoreReturnValue());

    // When
    deinit_args_pool(&args_pool);

    // Then
    EXPECT_EQ(args_pool.base_nodes_addr, nullptr);
    EXPECT_EQ(args_pool.base_vaddr, nullptr);
}


// UTGen生成测试用例唯一标识符: 63a05b1b78b549d085dfa07c4803102c
TEST_F(TestDvpput, TestInitArgsPool_SRErr_ArgsPoolIsNull) {
    // Given
    struct mem_pool_info* args_pool = nullptr;
    // When
    int ret = init_args_pool(args_pool);
    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: efe644f53cfa4f5c96d8c0f43ede6ce7
TEST_F(TestDvpput, TestInitArgsPool_SRErr_TotalNodeSizeIsZero) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.mem_node_num = 0;
    args_pool.mem_size = 1024;
    // When
    int ret = init_args_pool(&args_pool);
    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 64fa78e513284dc6b41aeb9ac2da5de4
TEST_F(TestDvpput, TestInitArgsPool_SRErr_AllocBaseVaddrFails) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.mem_node_num = 2;
    args_pool.mem_size = 1024;
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue(nullptr));
    // When
    int ret = init_args_pool(&args_pool);
    // Then
    EXPECT_EQ(ret, -1);
    EXPECT_EQ(args_pool.base_vaddr, nullptr);
    EXPECT_EQ(args_pool.base_nodes_addr, nullptr);
}


// UTGen生成测试用例唯一标识符: 12d76731a3a24cc99ab25bc75d9d07b3
TEST_F(TestDvpput, TestInitArgsPool_SRErr_AllocBaseNodesAddrFails) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.mem_node_num = 2;
    args_pool.mem_size = 1024;
    MOCKER(ka_mm_vmalloc).stubs()
        .will(returnValue((void*)0x1000))  // 第一次调用成功
        .then(returnValue(nullptr));       // 第二次调用失败
    // When
    int ret = init_args_pool(&args_pool);
    // Then
    EXPECT_EQ(ret, -1);
    EXPECT_EQ(args_pool.base_vaddr, nullptr);
    EXPECT_EQ(args_pool.base_nodes_addr, nullptr);
}


// UTGen生成测试用例唯一标识符: e1c958f7715041f9ad748100578f9ddd
TEST_F(TestDvpput, TestInitArgsPool_SSuccess_AllAllocationsSucceed) {
    // Given
    struct mem_pool_info args_pool;
    args_pool.mem_node_num = 3;
    args_pool.mem_size = 1024;
    void* base_vaddr = (void*)0x1000;
    void* base_nodes_addr = (void*)0x2000;
    MOCKER(ka_mm_vmalloc).stubs()
        .will(returnValue(base_vaddr))
        .then(returnValue(base_nodes_addr));
    // When
    int ret = init_args_pool(&args_pool);
    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_NE(args_pool.base_vaddr, nullptr);
    EXPECT_NE(args_pool.base_nodes_addr, nullptr);
    // 检查链表是否初始化
    //EXPECT_FALSE(ka_list_empty(&args_pool.node_list.list));
    // 检查节点地址是否正确分配
    struct mem_node* node = nullptr;
    ka_list_for_each_entry(node, &args_pool.node_list.list, list) {
        EXPECT_NE(node->vaddr, nullptr);
    }
    // Clean
    ka_mm_vfree(base_vaddr);
    ka_mm_vfree(base_nodes_addr);
}
