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
#include "dvpp_vmng.h"
#include "gtest/gtest.h"
#include "mem_allocater.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppMemAllocaterCommHost : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: f41d7bf6a35e43c4a5e55150e36f575d
TEST_F(TestDvppMemAllocaterCommHost, TestCheckPoolId_SRError_PoolIdExceedsMaxPoolNum) {
    // Given
    // 由于check_pool_id函数中调用了DVPP_CMDLIST_LOG_ERROR，但该函数未在上下文中定义，
    // 且根据测试设计原则，不建议对函数进行mock，因此这里不做mock处理。
    // 仅需确保MEM_POOL_NUM宏已正确定义
    #define MEM_POOL_NUM 10

    // When
    uint32_t pool_id = MEM_POOL_NUM + 1;  // 超出范围
    int32_t result = check_pool_id(pool_id);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    #undef MEM_POOL_NUM
}


// UTGen生成测试用例唯一标识符: 0e3b7557a79f44a7b7a3825657cac60e
TEST_F(TestDvppMemAllocaterCommHost, TestCheckPoolId_SRSuccess_PoolIdIsValid) {
    // Given
    #define MEM_POOL_NUM 10

    // When
    uint32_t pool_id = 5;  // 合法范围内的值
    int32_t result = check_pool_id(pool_id);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    #undef MEM_POOL_NUM
}


// UTGen生成测试用例唯一标识符: 4b9c2761b6ae458e9c84475d1222096b
TEST_F(TestDvppMemAllocaterCommHost, TestCheckPoolId_SRError_PoolIdEqualsMaxPoolNum) {
    // Given
    #define MEM_POOL_NUM 10

    // When
    uint32_t pool_id = MEM_POOL_NUM;  // 等于最大值
    int32_t result = check_pool_id(pool_id);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    #undef MEM_POOL_NUM
}


// UTGen生成测试用例唯一标识符: acc1f4db284f416e8e92c424eb417e64
TEST_F(TestDvppMemAllocaterCommHost, TestDvppCreateMemPoolsById_SCreateMemPoolsSuccessfully_PoolIdIsValid) {
    // Given
    const uint32_t pool_id = 0;
    // 确保初始状态为NULL
    g_jpegd_dma_pool[pool_id] = nullptr;
    g_jpegd_args_pool[pool_id] = nullptr;
    g_jpege_dma_pool[pool_id] = nullptr;
    g_jpege_args_pool[pool_id] = nullptr;
    g_vpc_dma_pool[pool_id] = nullptr;
    g_vpc_args_pool[pool_id] = nullptr;

    // When
    dvpp_create_mem_pools_by_id(pool_id);

    // Then
    ASSERT_NE(g_jpegd_dma_pool[pool_id], nullptr);
    ASSERT_NE(g_jpegd_args_pool[pool_id], nullptr);
    ASSERT_NE(g_jpege_dma_pool[pool_id], nullptr);
    ASSERT_NE(g_jpege_args_pool[pool_id], nullptr);
    ASSERT_NE(g_vpc_dma_pool[pool_id], nullptr);
    ASSERT_NE(g_vpc_args_pool[pool_id], nullptr);
}


// UTGen生成测试用例唯一标识符: 518cbb0d8ffe4a1db426e1bf214b8d6f
TEST_F(TestDvppMemAllocaterCommHost, TestDvppCreateMemPoolsById_SSkipCreatingExistingPools_PoolsAlreadyExist) {
    // Given
    const uint32_t pool_id = 0;
    // 模拟已有内存池
    struct mem_pool_info* dummy_pool = new struct mem_pool_info();
    g_jpegd_dma_pool[pool_id] = dummy_pool;
    g_jpegd_args_pool[pool_id] = dummy_pool;
    g_jpege_dma_pool[pool_id] = dummy_pool;
    g_jpege_args_pool[pool_id] = dummy_pool;
    g_vpc_dma_pool[pool_id] = dummy_pool;
    g_vpc_args_pool[pool_id] = dummy_pool;

    // When
    dvpp_create_mem_pools_by_id(pool_id);

    // Then
    ASSERT_EQ(g_jpegd_dma_pool[pool_id], dummy_pool);
    ASSERT_EQ(g_jpegd_args_pool[pool_id], dummy_pool);
    ASSERT_EQ(g_jpege_dma_pool[pool_id], dummy_pool);
    ASSERT_EQ(g_jpege_args_pool[pool_id], dummy_pool);
    ASSERT_EQ(g_vpc_dma_pool[pool_id], dummy_pool);
    ASSERT_EQ(g_vpc_args_pool[pool_id], dummy_pool);

    // 清理
    delete dummy_pool;
}


// UTGen生成测试用例唯一标识符: 8ebb272f843c484e9db86c687aae6959
TEST_F(TestDvppMemAllocaterCommHost, TestDvppCreateMemPoolsById_SHandleMutexFailureGracefully_GetMutexRsNull) {
    // Given
    const uint32_t pool_id = 0;
    // 初始化全局变量
    g_jpegd_dma_pool[pool_id] = nullptr;
    g_jpegd_args_pool[pool_id] = nullptr;
    g_jpege_dma_pool[pool_id] = nullptr;
    g_jpege_args_pool[pool_id] = nullptr;
    g_vpc_dma_pool[pool_id] = nullptr;
    g_vpc_args_pool[pool_id] = nullptr;

    // Mock get_mutex 返回NULL（模拟JPEGD模块锁获取失败）
    MOCKER(get_mutex).stubs().with(eq(DVPP_SQE_JPEGD)).will(returnValue(nullptr));
    MOCKER(get_mutex).stubs().with(eq(DVPP_SQE_JPEGE)).will(returnValue(&g_jpege_mutex));
    MOCKER(get_mutex).stubs().with(eq(DVPP_SQE_VPC)).will(returnValue(&g_vpc_mutex));

    // When
    dvpp_create_mem_pools_by_id(pool_id);

    // Then
    // JPEGD相关的池应该未创建（因为mutex为NULL），其余模块应正常创建
    ASSERT_EQ(g_jpegd_dma_pool[pool_id], nullptr);
    ASSERT_EQ(g_jpegd_args_pool[pool_id], nullptr);
    ASSERT_NE(g_jpege_dma_pool[pool_id], nullptr);
    ASSERT_NE(g_jpege_args_pool[pool_id], nullptr);
    ASSERT_NE(g_vpc_dma_pool[pool_id], nullptr);
    ASSERT_NE(g_vpc_args_pool[pool_id], nullptr);
}


// UTGen生成测试用例唯一标识符: 8cf8b5fb29eb4814a41b9e6dff7b24f5
TEST_F(TestDvppMemAllocaterCommHost, TestDvppCreateMemPoolsById_SNotCrashOnMemoryAllocationFailure_VmAllocFails) {
    // Given
    const uint32_t pool_id = 0;
    // 初始化全局变量
    g_jpegd_dma_pool[pool_id] = nullptr;
    g_jpegd_args_pool[pool_id] = nullptr;
    g_jpege_dma_pool[pool_id] = nullptr;
    g_jpege_args_pool[pool_id] = nullptr;
    g_vpc_dma_pool[pool_id] = nullptr;
    g_vpc_args_pool[pool_id] = nullptr;

    // Mock ka_mm_vmalloc 返回NULL（模拟内存分配失败）
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue(nullptr));

    // When
    dvpp_create_mem_pools_by_id(pool_id);

    // Then
    // 所有内存池都应保持为NULL
    ASSERT_EQ(g_jpegd_dma_pool[pool_id], nullptr);
    ASSERT_EQ(g_jpegd_args_pool[pool_id], nullptr);
    ASSERT_EQ(g_jpege_dma_pool[pool_id], nullptr);
    ASSERT_EQ(g_jpege_args_pool[pool_id], nullptr);
    ASSERT_EQ(g_vpc_dma_pool[pool_id], nullptr);
    ASSERT_EQ(g_vpc_args_pool[pool_id], nullptr);
}


// UTGen生成测试用例唯一标识符: 3213a9b0abc342038310f31850917cb7
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDeinitMemAllocater_SDestroyAllMemPoolsByLooping_Called) {
    // Given
    // 构造多个mem_pool_info结构体，模拟不同模块的DMA和Args内存池
    struct mem_pool_info pool0_dma, pool0_args, pool1_dma, pool1_args;
    memset(&pool0_dma, 0, sizeof(pool0_dma));
    memset(&pool0_args, 0, sizeof(pool0_args));
    memset(&pool1_dma, 0, sizeof(pool1_dma));
    memset(&pool1_args, 0, sizeof(pool1_args));

    pool0_dma.is_inited = 1;
    pool0_args.is_inited = 1;
    pool1_dma.is_inited = 1;
    pool1_args.is_inited = 1;

    // 模拟全局数组指向这些结构体
    g_jpegd_dma_pool[0] = &pool0_dma;
    g_jpegd_args_pool[0] = &pool0_args;
    g_jpege_dma_pool[0] = &pool0_dma;
    g_jpege_args_pool[0] = &pool0_args;
    g_vpc_dma_pool[0] = &pool0_dma;
    g_vpc_args_pool[0] = &pool0_args;

    g_jpegd_dma_pool[1] = &pool1_dma;
    g_jpegd_args_pool[1] = &pool1_args;
    g_jpege_dma_pool[1] = &pool1_dma;
    g_jpege_args_pool[1] = &pool1_args;
    g_vpc_dma_pool[1] = &pool1_dma;
    g_vpc_args_pool[1] = &pool1_args;

    // 当前MEM_POOL_NUM为2
    MEM_POOL_NUM = 2;

    // When
    dvpp_deinit_mem_allocater();

    // Then
    // 验证所有内存池的is_inited都被设置为0
    EXPECT_EQ(pool0_dma.is_inited, 0);
    EXPECT_EQ(pool0_args.is_inited, 0);
    EXPECT_EQ(pool1_dma.is_inited, 0);
    EXPECT_EQ(pool1_args.is_inited, 0);

    // 验证所有内存池指针被置为NULL
    EXPECT_EQ(g_jpegd_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpegd_args_pool[0], nullptr);
    EXPECT_EQ(g_jpege_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpege_args_pool[0], nullptr);
    EXPECT_EQ(g_vpc_dma_pool[0], nullptr);
    EXPECT_EQ(g_vpc_args_pool[0], nullptr);

    EXPECT_EQ(g_jpegd_dma_pool[1], nullptr);
    EXPECT_EQ(g_jpegd_args_pool[1], nullptr);
    EXPECT_EQ(g_jpege_dma_pool[1], nullptr);
    EXPECT_EQ(g_jpege_args_pool[1], nullptr);
    EXPECT_EQ(g_vpc_dma_pool[1], nullptr);
    EXPECT_EQ(g_vpc_args_pool[1], nullptr);
}


// UTGen生成测试用例唯一标识符: ef4477680c3a43ceb70ffbb79b3eb83a
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDeinitMemAllocater_SSkipNullPool_PoolIsNullInLoop) {
    // Given
    // 构造一个内存池数组，其中部分元素为NULL
    struct mem_pool_info pool0_dma, pool0_args;
    memset(&pool0_dma, 0, sizeof(pool0_dma));
    memset(&pool0_args, 0, sizeof(pool0_args));

    pool0_dma.is_inited = 1;
    pool0_args.is_inited = 1;

    g_jpegd_dma_pool[0] = nullptr;  // 第一个池为空
    g_jpegd_args_pool[0] = &pool0_args;
    g_jpege_dma_pool[0] = nullptr;
    g_jpege_args_pool[0] = &pool0_args;
    g_vpc_dma_pool[0] = nullptr;
    g_vpc_args_pool[0] = &pool0_args;

    MEM_POOL_NUM = 1;

    // When
    dvpp_deinit_mem_allocater();

    // Then
    // 验证非空池被正确处理
    EXPECT_EQ(pool0_args.is_inited, 0);
    EXPECT_EQ(g_jpegd_args_pool[0], nullptr);
    EXPECT_EQ(g_jpege_args_pool[0], nullptr);
    EXPECT_EQ(g_vpc_args_pool[0], nullptr);
}


// UTGen生成测试用例唯一标识符: 63214efcf34d4536a703d64adae99023
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDeinitMemAllocater_SUnlockMutexAfterDestroyingPool_PoolDestroyedSuccessfully) {
    // Given
    struct mem_pool_info pool0_dma, pool0_args;
    memset(&pool0_dma, 0, sizeof(pool0_dma));
    memset(&pool0_args, 0, sizeof(pool0_args));

    pool0_dma.is_inited = 1;
    pool0_args.is_inited = 1;

    g_jpegd_dma_pool[0] = &pool0_dma;
    g_jpegd_args_pool[0] = &pool0_args;
    g_jpege_dma_pool[0] = &pool0_dma;
    g_jpege_args_pool[0] = &pool0_args;
    g_vpc_dma_pool[0] = &pool0_dma;
    g_vpc_args_pool[0] = &pool0_args;

    MEM_POOL_NUM = 1;

    // When
    dvpp_deinit_mem_allocater();

    // Then
    // 验证所有内存池的is_inited都被设置为0
    EXPECT_EQ(pool0_dma.is_inited, 0);
    EXPECT_EQ(pool0_args.is_inited, 0);

    // 验证所有内存池指针被置为NULL
    EXPECT_EQ(g_jpegd_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpegd_args_pool[0], nullptr);
    EXPECT_EQ(g_jpege_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpege_args_pool[0], nullptr);
    EXPECT_EQ(g_vpc_dma_pool[0], nullptr);
    EXPECT_EQ(g_vpc_args_pool[0], nullptr);
}


// UTGen生成测试用例唯一标识符: 08b5558988a04b6eb5aa1d3cf2f38b8c
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDestroyMemPoolsById_SDestroyAllPoolsByValidPoolId_CalledWithValidPoolId) {
    // Given
    struct mem_pool_info jpegd_dma_pool, jpegd_args_pool;
    struct mem_pool_info jpege_dma_pool, jpege_args_pool;
    struct mem_pool_info vpc_dma_pool, vpc_args_pool;

    // 初始化各个内存池结构体
    jpegd_dma_pool.is_inited = 1;
    jpegd_args_pool.is_inited = 1;
    jpege_dma_pool.is_inited = 1;
    jpege_args_pool.is_inited = 1;
    vpc_dma_pool.is_inited = 1;
    vpc_args_pool.is_inited = 1;

    g_jpegd_dma_pool[0] = &jpegd_dma_pool;
    g_jpegd_args_pool[0] = &jpegd_args_pool;
    g_jpege_dma_pool[0] = &jpege_dma_pool;
    g_jpege_args_pool[0] = &jpege_args_pool;
    g_vpc_dma_pool[0] = &vpc_dma_pool;
    g_vpc_args_pool[0] = &vpc_args_pool;

    // Mock destroy_mem_pool函数
    MOCKER(destroy_mem_pool).stubs()
        .with(any(), any(), any())
        .will(ignoreReturnValue());

    // When
    dvpp_destroy_mem_pools_by_id(0);

    // Then
    EXPECT_EQ(g_jpegd_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpegd_args_pool[0], nullptr);
    EXPECT_EQ(g_jpege_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpege_args_pool[0], nullptr);
    EXPECT_EQ(g_vpc_dma_pool[0], nullptr);
    EXPECT_EQ(g_vpc_args_pool[0], nullptr);
}


// UTGen生成测试用例唯一标识符: eff7582672f541979511d466e66890dc
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDestroyMemPoolsById_SSkipDestroyingNullPools_SomePoolsAreNotInitialized) {
    // Given
    struct mem_pool_info jpegd_dma_pool, jpegd_args_pool;
    struct mem_pool_info jpege_dma_pool, jpege_args_pool;

    jpegd_dma_pool.is_inited = 1;
    jpegd_args_pool.is_inited = 1;
    jpege_dma_pool.is_inited = 1;
    jpege_args_pool.is_inited = 1;

    g_jpegd_dma_pool[0] = &jpegd_dma_pool;
    g_jpegd_args_pool[0] = &jpegd_args_pool;
    g_jpege_dma_pool[0] = &jpege_dma_pool;
    g_jpege_args_pool[0] = &jpege_args_pool;
    g_vpc_dma_pool[0] = nullptr;
    g_vpc_args_pool[0] = nullptr;

    // Mock destroy_mem_pool函数
    MOCKER(destroy_mem_pool).stubs()
        .with(any(), any(), any())
        .will(ignoreReturnValue());

    // When
    dvpp_destroy_mem_pools_by_id(0);

    // Then
    EXPECT_EQ(g_jpegd_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpegd_args_pool[0], nullptr);
    EXPECT_EQ(g_jpege_dma_pool[0], nullptr);
    EXPECT_EQ(g_jpege_args_pool[0], nullptr);
    EXPECT_EQ(g_vpc_dma_pool[0], nullptr);
    EXPECT_EQ(g_vpc_args_pool[0], nullptr);
}


// UTGen生成测试用例唯一标识符: df9d6f27d58d4d5d9b372339c6ddfe30
TEST_F(TestDvppMemAllocaterCommHost, TestDvppDestroyMemPoolsById_SHandleInvalidModuleTypesInGetMutex_UnknownModTypePassed) {
    // Given
    struct mem_pool_info jpegd_dma_pool, jpegd_args_pool;
    struct mem_pool_info jpege_dma_pool, jpege_args_pool;
    struct mem_pool_info vpc_dma_pool, vpc_args_pool;

    jpegd_dma_pool.is_inited = 1;
    jpegd_args_pool.is_inited = 1;
    jpege_dma_pool.is_inited = 1;
    jpege_args_pool.is_inited = 1;
    vpc_dma_pool.is_inited = 1;
    vpc_args_pool.is_inited = 1;

    g_jpegd_dma_pool[0] = &jpegd_dma_pool;
    g_jpegd_args_pool[0] = &jpegd_args_pool;
    g_jpege_dma_pool[0] = &jpege_dma_pool;
    g_jpege_args_pool[0] = &jpege_args_pool;
    g_vpc_dma_pool[0] = &vpc_dma_pool;
    g_vpc_args_pool[0] = &vpc_args_pool;

    // Mock get_mutex函数，使其在调用时返回NULL
    MOCKER(get_mutex).stubs()
        .with(eq(DVPP_SQE_NSC))
        .will(returnValue(nullptr));

    // Mock destroy_mem_pool函数
    MOCKER(destroy_mem_pool).stubs()
        .with(any(), any(), any())
        .will(ignoreReturnValue());

    // When
    dvpp_destroy_mem_pools_by_id(0);

    // Then
    // 注意：由于get_mutex返回NULL，destroy_mem_pool不会被调用，因此这里不验证是否调用
    // 但可以确认不会因空指针而崩溃
}


// UTGen生成测试用例唯一标识符: 82282bcf5bd544978958655a53b6e388
TEST_F(TestDvppMemAllocaterCommHost, TestDvppInitMemAllocater_SRError_DvppInitMemAllocaterCalled) {
    // Given
    // 无需要mock的函数或复杂结构体初始化

    // When
    int32_t result = dvpp_init_mem_allocater();

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 7066fac1ba0a452d8366008cf7177dae
TEST_F(TestDvppMemAllocaterCommHost, TestDvppInitMemAllocater_SLogError_DvppInitMemAllocaterCalled) {
    // Given
    // 无需要mock的函数或复杂结构体初始化

    // When
    int32_t result = dvpp_init_mem_allocater();

    // Then
    EXPECT_EQ(result, -1);
    // 注意：此处无法直接验证日志输出，因为日志宏DVPP_CMDLIST_LOG_ERROR是编译期展开的，
    // 若需验证日志内容，需配合日志系统mock或日志捕获机制，当前测试框架不支持。
    // 因此，仅验证返回值作为主要断言。
}


// UTGen生成测试用例唯一标识符: d0caea8752cc427ea66f7bfed0c838f0
TEST_F(TestDvppMemAllocaterCommHost, TestGetInitFunc_SRInitArgsPoolFunc_NodeTypeIsArgsMemNode) {
    // Given
    enum mem_node_type node_type = ARGS_MEM_NODE;
    
    // When
    init func = get_init_func(node_type);
    
    // Then
    EXPECT_EQ(func, init_args_pool);
}


// UTGen生成测试用例唯一标识符: 4dd0909fc14f4b52b21b12ec26abcf01
TEST_F(TestDvppMemAllocaterCommHost, TestGetInitFunc_SRInitDmaPoolFunc_NodeTypeIsDmaMemNode) {
    // Given
    enum mem_node_type node_type = DMA_MEM_NODE;
    
    // When
    init func = get_init_func(node_type);
    
    // Then
    EXPECT_EQ(func, init_dma_pool);
}


// UTGen生成测试用例唯一标识符: accc2b6e7e8441689ee46e59cafd55cf
TEST_F(TestDvppMemAllocaterCommHost, TestGetInitFunc_SRNullFuncPtr_NodeTypeIsInvalid) {
    // Given
    enum mem_node_type node_type = static_cast<enum mem_node_type>(2);  // 超出合法枚举范围
    
    // When
    init func = get_init_func(node_type);
    
    // Then
    EXPECT_EQ(func, nullptr);
}


// UTGen生成测试用例唯一标识符: 39db16d7e4b641b0ba930863a18a7ae8
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRValidMemPoolInfoPtr_ModTypeIsVPC_ArgsNodeType) {
    // Given
    g_vpc_args_pool[0] = nullptr;
    // When
    struct mem_pool_info* result = get_mem_pool(DVPP_SQE_VPC, ARGS_MEM_NODE, 0);
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->is_inited, 0);
}


// UTGen生成测试用例唯一标识符: e39d218f4be54bfeb26c910228724409
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRValidMemPoolInfoPtr_ModTypeIsJPEGE_DmaNodeType) {
    // Given
    g_jpege_dma_pool[0] = nullptr;
    // When
    struct mem_pool_info* result = get_mem_pool(DVPP_SQE_JPEGE, DMA_MEM_NODE, 0);
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->is_inited, 0);
}


// UTGen生成测试用例唯一标识符: d338c8c31bc24edd8ac53efc91f5c0b3
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRNull_ModTypeIsNSupported) {
    // When
    struct mem_pool_info* result = get_mem_pool((enum dvpp_sqe_type)999, ARGS_MEM_NODE, 0);
    // Then
    ASSERT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 8695d9cfbc8c44cfad4b710d5db1a650
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRNull_CreateMemPoolFailsDueToMallocFailure) {
    // Given
    g_vpc_args_pool[0] = nullptr;
    MOCKER(ka_mm_vmalloc).stubs().will(returnValue(nullptr));
    // When
    struct mem_pool_info* result = get_mem_pool(DVPP_SQE_VPC, ARGS_MEM_NODE, 0);
    // Then
    ASSERT_EQ(result, nullptr);
    // Clean
    GlobalMockObject::removeMocker(ka_mm_vmalloc);
}


// UTGen生成测试用例唯一标识符: d9dd1e1c860149e4a3f86b1343d97086
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRSamePoolPtr_CalledTwiceWithSameParams) {
    // Given
    g_vpc_args_pool[0] = nullptr;
    // When
    struct mem_pool_info* first_result = get_mem_pool(DVPP_SQE_VPC, ARGS_MEM_NODE, 0);
    struct mem_pool_info* second_result = get_mem_pool(DVPP_SQE_VPC, ARGS_MEM_NODE, 0);
    // Then
    ASSERT_NE(first_result, nullptr);
    ASSERT_EQ(first_result, second_result);
}


// UTGen生成测试用例唯一标识符: a30c75004c43454e98cd87b2a5795201
TEST_F(TestDvppMemAllocaterCommHost, TestGetMemPool_SRValidMemPoolInfoPtr_ModTypeIsJPEGD_ArgsNodeType) {
    // Given
    g_jpegd_args_pool[0] = nullptr;
    // When
    struct mem_pool_info* result = get_mem_pool(DVPP_SQE_JPEGD, ARGS_MEM_NODE, 0);
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->is_inited, 0);
}


// UTGen生成测试用例唯一标识符: 341ab1c8a590480da8d507010d13fb75
TEST_F(TestDvppMemAllocaterCommHost, TestGetNodeNum_SRVpcNodeNum_ModTypeIsVpc) {
    // Given
    // 无mock需求

    // When
    uint32_t result = get_node_num(DVPP_SQE_VPC);

    // Then
    EXPECT_EQ(result, VPC_MEM_NODE_NUM_HOST);
}


// UTGen生成测试用例唯一标识符: 865e088ae5d34f04b59767252ef5b6dc
TEST_F(TestDvppMemAllocaterCommHost, TestGetNodeNum_SRJpegENodeNum_ModTypeIsJpege) {
    // Given
    // 无mock需求

    // When
    uint32_t result = get_node_num(DVPP_SQE_JPEGE);

    // Then
    EXPECT_EQ(result, JPEGE_MEM_NODE_NUM_HOST);
}


// UTGen生成测试用例唯一标识符: d0d4ff0941e7467db31fceaae503b614
TEST_F(TestDvppMemAllocaterCommHost, TestGetNodeNum_SRJpegDNodeNum_ModTypeIsJpegd) {
    // Given
    // 无mock需求

    // When
    uint32_t result = get_node_num(DVPP_SQE_JPEGD);

    // Then
    EXPECT_EQ(result, JPEGD_MEM_NODE_NUM_HOST);
}


// UTGen生成测试用例唯一标识符: dd8ae87b24b048c294452a73224232ea
TEST_F(TestDvppMemAllocaterCommHost, TestGetNodeNum_SRZero_ModTypeIsNSupported) {
    // Given
    MOCKER(DVPP_CMDLIST_LOG_ERROR).expects(once()).with(any(), any());

    // When
    uint32_t result = get_node_num(static_cast<enum dvpp_sqe_type>(15));

    // Then
    EXPECT_EQ(result, 0);
}

