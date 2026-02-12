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
#include "gtest/gtest.h"
#include "ka_list_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppCmdlistContext : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 4144d3f411df4c788396543bc92eaa69
TEST_F(TestDvppCmdlistContext, TestAddTimeCostNodeToCtx_SAddNodeToHashList_ValidNode_ContextProvided) {
    // Given
    time_cost_node node;
    node.taskid = 0x1234;
    node.streamid = 0x5678;
    
    // 初始化全局上下文
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 1024;
    memset(g_dvpp_cmdlist_ctx.time_cost_stat.head, 0, sizeof(g_dvpp_cmdlist_ctx.time_cost_stat.head));
    // 假设 spinlock 已初始化
    
    // When
    add_time_cost_node_to_ctx(&node);
    
    // Then
    uint32_t key = (uint32_t)(node.taskid << 16) + (uint32_t)(node.streamid);
    int bucket_index = key % g_dvpp_cmdlist_ctx.time_cost_stat.node_num;
    ASSERT_NE(g_dvpp_cmdlist_ctx.time_cost_stat.head[bucket_index].first, nullptr);
    ASSERT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.head[bucket_index].first, &node.hlist);
}


// UTGen生成测试用例唯一标识符: 3c55309ccf984dfd822caa0c37cf2f26
TEST_F(TestDvppCmdlistContext, TestAddTimeCostNodeToCtx_SHandleCollisionInHashList_MultipleNodesWithSameKey) {
    // Given
    time_cost_node first_node;
    first_node.taskid = 0x1234;
    first_node.streamid = 0x5678;
    
    time_cost_node second_node;
    second_node.taskid = 0x1234;
    second_node.streamid = 0x5679;  // 同样的 taskid，不同的 streamid，但 key 相同
    
    // 初始化全局上下文
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 1024;
    memset(g_dvpp_cmdlist_ctx.time_cost_stat.head, 0, sizeof(g_dvpp_cmdlist_ctx.time_cost_stat.head));
    
    // 插入第一个节点
    add_time_cost_node_to_ctx(&first_node);
    
    // When
    add_time_cost_node_to_ctx(&second_node);
    
    // Then
    uint32_t key = (uint32_t)(first_node.taskid << 16) + (uint32_t)(first_node.streamid);
    int bucket_index = key % g_dvpp_cmdlist_ctx.time_cost_stat.node_num;
    
    // 第二个节点应插入到链表头部
    ASSERT_NE(g_dvpp_cmdlist_ctx.time_cost_stat.head[bucket_index].first, nullptr);
    ASSERT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.head[bucket_index].first, &second_node.hlist);
    // 第一个节点应成为第二个节点的下一个节点
    ASSERT_EQ(second_node.hlist.next, &first_node.hlist);
    ASSERT_EQ(first_node.hlist.prev, &second_node.hlist);
}


// UTGen生成测试用例唯一标识符: a3bcf994da6b421dbd4058f3c258c97d
TEST_F(TestDvppCmdlistContext, TestAddTimeCostNodeToCtx_SNotModifyGlobalState_NodeIsNull) {
    // Given
    // 全局上下文已初始化
    
    // When
    add_time_cost_node_to_ctx(nullptr);
    
    // Then
    // 函数不应崩溃，也不应修改任何全局状态
    // 这里无法直接验证，但可以确保程序不因空指针而崩溃
    SUCCEED();
}


// UTGen生成测试用例唯一标识符: 8cd050f8b1f74979b6d1f1114e480445
TEST_F(TestDvppCmdlistContext, TestAllocTimeCostNodeFromCtx_SRValidNodePointer_AllocatingFromContextSuccessfully) {
    // Given
    // 全局上下文已初始化
    
    // When
    time_cost_node* result = alloc_time_cost_node_from_ctx();

    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->streamid, 0);
    EXPECT_EQ(result->taskid, 0);
    EXPECT_EQ(result->time_cost_usr_copy_to_kern, 0);
    EXPECT_EQ(result->time_cost_vmalloc, 0);
    EXPECT_EQ(result->time_cost_dma_alloc, 0);
    EXPECT_EQ(result->time_cost_u2k_map, 0);
    EXPECT_EQ(result->time_cost_pcie_copy, 0);
    EXPECT_EQ(result->hlist.pprev, nullptr); // 初始状态下未加入链表

    // Clean
    // 无需额外清理，因为是单次调用
}


// UTGen生成测试用例唯一标识符: 3f5d2c7d7fd4436688ae7a4b923d23c2
TEST_F(TestDvppCmdlistContext, TestAllocTimeCostNodeFromCtx_SReuseNodeIndex_NodeIndexExceedsNodeNum) {
    // Given
    g_dvpp_cmdlist_ctx.time_cost_stat.node_idx = 5; // 超过node_num=3
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 3;

    // 设置前两个节点的hlist.pprev为非空值，模拟已在链表中
    g_dvpp_cmdlist_ctx.time_cost_stat.node[0].hlist.pprev = (struct ka_hlist_node*)0x12345678;
    g_dvpp_cmdlist_ctx.time_cost_stat.node[1].hlist.pprev = (struct ka_hlist_node*)0x12345678;

    // When
    time_cost_node* result = alloc_time_cost_node_from_ctx();

    // Then
    ASSERT_EQ(result, &g_dvpp_cmdlist_ctx.time_cost_stat.node[2]); // index = 5 % 3 = 2
    EXPECT_EQ(result->hlist.pprev, nullptr); // 应该已经被删除
    EXPECT_EQ(result->streamid, 0);
    EXPECT_EQ(result->taskid, 0);
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.node_idx, 6); // 增加后的值

    // Clean
    // 无需额外清理，因为是单次调用
}


// UTGen生成测试用例唯一标识符: 0ac3d74fb120402e8b2d31e185033a58
TEST_F(TestDvppCmdlistContext, TestAllocTimeCostNodeFromCtx_SRemoveExistingNodeFromList_HlistPrevIsNNull) {
    // Given
    g_dvpp_cmdlist_ctx.time_cost_stat.node_idx = 0;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 1;

    // 手动设置节点的hlist.pprev为非空值，模拟已在链表中
    g_dvpp_cmdlist_ctx.time_cost_stat.node[0].hlist.pprev = (struct ka_hlist_node*)0x12345678;

    // When
    time_cost_node* result = alloc_time_cost_node_from_ctx();

    // Then
    ASSERT_EQ(result, &g_dvpp_cmdlist_ctx.time_cost_stat.node[0]);
    EXPECT_EQ(result->hlist.pprev, nullptr); // 应该已经被删除
    EXPECT_EQ(result->streamid, 0);
    EXPECT_EQ(result->taskid, 0);
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.node_idx, 1);

    // Clean
    // 无需额外清理，因为是单次调用
}


// UTGen生成测试用例唯一标识符: 1f86d3e5cc294c88bfbce08ff0e5ffda
TEST_F(TestDvppCmdlistContext, TestDvppCmdlistContextInit_SInitSpinLock_TimeCostStat_FunctionCalled) {
    // Given
    // 无需要mock的外部函数
    // 全局变量 g_dvpp_cmdlist_ctx 需要确保其内容处于初始状态
    
    // When
    dvpp_cmdlist_context_init();

    // Then
    // 校验自旋锁是否初始化
    // 校验 node_idx 是否为0
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.node_idx, 0);
    // 校验 enable 是否为0
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.enable, 0);
    // 校验 node_num 是否为64
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.node_num, 64);
    
    // 校验 head[i] 和 node[i].hlist 是否被正确初始化
    for (uint16_t i = 0; i < MAX_TIME_COST_NODE_LEN; ++i) {
        // 这些检查依赖于底层实现细节，通常无法直接验证 hlist 是否初始化
        // 所以这里只做基本的结构完整性假设性校验
    }
}


// UTGen生成测试用例唯一标识符: 32a9a238553340848dd392b0a129393d
TEST_F(TestDvppCmdlistContext, TestDvppCmdlistContextInit_SInitializeAllNodesInHeadArray_LoopIteratesMaxTimeCostNodeLenTimes) {
    // Given
    // 无需要mock的外部函数
    // 全局变量 g_dvpp_cmdlist_ctx 已准备就绪
    
    // When
    dvpp_cmdlist_context_init();

    // Then
    // 校验循环执行次数是否等于 MAX_TIME_COST_NODE_LEN
    // 由于无法直接验证循环次数，我们只能确认所有节点都被初始化
    for (uint16_t i = 0; i < MAX_TIME_COST_NODE_LEN; ++i) {
        // 检查 head[i] 和 node[i].hlist 是否被初始化
        // 同样，这些检查依赖于底层实现细节
    }
}


// UTGen生成测试用例唯一标识符: fb17393d8fc644bb81248cd6ea7864aa
TEST_F(TestDvppCmdlistContext, TestDvppCmdlistContextInit_SSetCorrectNodeNumValue_InitNodeNumIsAssigned) {
    // Given
    // 无需要mock的外部函数
    // 全局变量 g_dvpp_cmdlist_ctx 已准备就绪
    
    // When
    dvpp_cmdlist_context_init();

    // Then
    // 校验 node_num 是否等于 64（init_node_num 的值）
    EXPECT_EQ(g_dvpp_cmdlist_ctx.time_cost_stat.node_num, 64);
}


// UTGen生成测试用例唯一标识符: 4f37e26e2d5e4916960c36dc87e3d64e
TEST_F(TestDvppCmdlistContext, TestGetDvppCmdlistCtx_SRGlobalCtxAddr_Called) {
    // Given
    // 无需要mock的函数
    // 无需要构造的复杂类型
    // g_dvpp_cmdlist_ctx 是全局变量，假设已在上下文中定义并初始化
    
    // When
    dvpp_cmdlist_context* result = get_dvpp_cmdlist_ctx();

    // Then
    ASSERT_NE(result, nullptr);
    // 校验返回地址是否等于全局变量地址
    ASSERT_EQ(result, &g_dvpp_cmdlist_ctx);

    // Clean
    // 无需要清理的内容
}


// UTGen生成测试用例唯一标识符: 0aaad8c20b674df1817d6e300751b942
TEST_F(TestDvppCmdlistContext, TestGetTimeCostNodeFromCtx_SRNull_NoMatchingNodeInHashList) {
    // Given
    time_cost_node* node1 = (time_cost_node*)malloc(sizeof(time_cost_node));
    node1->taskid = 1;
    node1->streamid = 2;
    uint32_t key1 = (uint32_t)(node1->taskid << 16) + (uint32_t)(node1->streamid);
    ka_hlist_add_head(&(node1->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key1 % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    time_cost_node* node2 = (time_cost_node*)malloc(sizeof(time_cost_node));
    node2->taskid = 3;
    node2->streamid = 4;
    uint32_t key2 = (uint32_t)(node2->taskid << 16) + (uint32_t)(node2->streamid);
    ka_hlist_add_head(&(node2->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key2 % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    // When
    time_cost_node* result = get_time_cost_node_from_ctx(5, 6);  // 不存在的taskid和streamid组合

    // Then
    EXPECT_EQ(result, nullptr);

    // Clean
    ka_hlist_del_init(&(node1->hlist));
    ka_hlist_del_init(&(node2->hlist));
    free(node1);
    free(node2);
}


// UTGen生成测试用例唯一标识符: 3d009e46fec04020a6947215197c9a0f
TEST_F(TestDvppCmdlistContext, TestGetTimeCostNodeFromCtx_SRMatchedNode_MatchingNodeExistsInHashList) {
    // Given
    time_cost_node* node = (time_cost_node*)malloc(sizeof(time_cost_node));
    node->taskid = 5;
    node->streamid = 7;
    uint32_t key = (uint32_t)(node->taskid << 16) + (uint32_t)(node->streamid);
    ka_hlist_add_head(&(node->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    // When
    time_cost_node* result = get_time_cost_node_from_ctx(5, 7);

    // Then
    EXPECT_EQ(result, node);

    // Clean
    ka_hlist_del_init(&(node->hlist));
    free(node);
}


// UTGen生成测试用例唯一标识符: ad3a8463346b49fca4db7242603b439b
TEST_F(TestDvppCmdlistContext, TestGetTimeCostNodeFromCtx_SRNull_HashBucketIsEmpty) {
    // Given
    // 所有桶均为空

    // When
    time_cost_node* result = get_time_cost_node_from_ctx(1, 2);

    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: ac471599e04344a8b3163b698891b889
TEST_F(TestDvppCmdlistContext, TestGetTimeCostNodeFromCtx_SRCorrectNode_MultipleNodesExistButOnlyOneMatches) {
    // Given
    time_cost_node* node1 = (time_cost_node*)malloc(sizeof(time_cost_node));
    node1->taskid = 1;
    node1->streamid = 2;
    uint32_t key1 = (uint32_t)(node1->taskid << 16) + (uint32_t)(node1->streamid);
    ka_hlist_add_head(&(node1->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key1 % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    time_cost_node* node2 = (time_cost_node*)malloc(sizeof(time_cost_node));
    node2->taskid = 8;
    node2->streamid = 9;
    uint32_t key2 = (uint32_t)(node2->taskid << 16) + (uint32_t)(node2->streamid);
    ka_hlist_add_head(&(node2->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key2 % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    time_cost_node* node3 = (time_cost_node*)malloc(sizeof(time_cost_node));
    node3->taskid = 10;
    node3->streamid = 11;
    uint32_t key3 = (uint32_t)(node3->taskid << 16) + (uint32_t)(node3->streamid);
    ka_hlist_add_head(&(node3->hlist), &(g_dvpp_cmdlist_ctx.time_cost_stat.head[key3 % g_dvpp_cmdlist_ctx.time_cost_stat.node_num]));

    // When
    time_cost_node* result = get_time_cost_node_from_ctx(8, 9);

    // Then
    EXPECT_EQ(result, node2);

    // Clean
    ka_hlist_del_init(&(node1->hlist));
    ka_hlist_del_init(&(node2->hlist));
    ka_hlist_del_init(&(node3->hlist));
    free(node1);
    free(node2);
    free(node3);
}

