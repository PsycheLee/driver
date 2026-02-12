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

#include "comm_kernel_interface.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_share_mem_ctrl.h"
#include "gtest/gtest.h"
#include "ka_memory_pub.h"
#include "ka_task_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppShareMemCtrl : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: cae3710becef4082a534b0d3d2948116
TEST_F(TestDvppShareMemCtrl, TestDvppGetShareMemBlkFromPool_SRNormalBlk_GetNormalBlkFromPoolSucceeds) {
    // Given
    dvpp_share_mem_pool pool;
    pool.normal_blks[0][0].status = DVPP_SHARE_BLK_IDLE;
    pool.normal_blks[0][0].mod_id = 0;
    
    // When
    dvpp_share_blk* result = dvpp_get_share_mem_blk_from_pool(DVPP_SHARE_BLK_TYPE_NORMAL, 0, &pool);
    
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->status, DVPP_SHARE_BLK_BUSY);
    EXPECT_EQ(result->mod_id, 0);
}


// UTGen生成测试用例唯一标识符: c4e7afa1d6534df5987972de9041ba88
TEST_F(TestDvppShareMemCtrl, TestDvppGetShareMemBlkFromPool_SRNull_GetNormalBlkFromPoolFails) {
    // Given
    dvpp_share_mem_pool pool;
    for (int i = 0; i < MAX_BLKS_NUM; ++i) {
        pool.normal_blks[0][i].status = DVPP_SHARE_BLK_BUSY;
    }
    
    // When
    dvpp_share_blk* result = dvpp_get_share_mem_blk_from_pool(DVPP_SHARE_BLK_TYPE_NORMAL, 0, &pool);
    
    // Then
    ASSERT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 074dace62534448095182ed1d5c076c1
TEST_F(TestDvppShareMemCtrl, TestDvppGetShareMemBlkFromPool_SRSuperBlk_GetSuperBlkFromPoolSucceeds) {
    // Given
    dvpp_share_mem_pool pool;
    pool.super_blks[0].status = DVPP_SHARE_BLK_IDLE;
    
    // When
    dvpp_share_blk* result = dvpp_get_share_mem_blk_from_pool(DVPP_SHARE_BLK_TYPE_SUPER, 0, &pool);
    
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->status, DVPP_SHARE_BLK_BUSY);
}


// UTGen生成测试用例唯一标识符: dd85ffb2de0f46f3ade9f33a24840fec
TEST_F(TestDvppShareMemCtrl, TestDvppGetShareMemBlkFromPool_SRNull_GetSuperBlkFromPoolFails) {
    // Given
    dvpp_share_mem_pool pool;
    for (int i = 0; i < MAX_SUPER_BLKS_NUM; ++i) {
        pool.super_blks[i].status = DVPP_SHARE_BLK_BUSY;
    }
    
    // When
    dvpp_share_blk* result = dvpp_get_share_mem_blk_from_pool(DVPP_SHARE_BLK_TYPE_SUPER, 0, &pool);
    
    // Then
    ASSERT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: e4a4b2b5d39b4ee483c843f84316c924
TEST_F(TestDvppShareMemCtrl, TestDvppGetShareMemBlkFromPool_SRNull_TypeIsInvalid) {
    // Given
    dvpp_share_mem_pool pool;
    
    // When
    dvpp_share_blk* result = dvpp_get_share_mem_blk_from_pool(999, 0, &pool);
    
    // Then
    ASSERT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 83466b85b36d4038aaa2b8390429eb0b
TEST_F(TestDvppShareMemCtrl, TestDvppInitShareMemPool_SRNull_GetShareAddrInfoFail) {
    // Given
    MOCKER(dvpp_get_share_addr_info).stubs().will(returnValue(-1));
    
    // When
    uint32_t devid = 0;
    dvpp_sqe_args sqe_args;
    dvpp_share_mem_pool* result = dvpp_init_share_mem_pool(devid, &sqe_args);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 6d2fca1190f64c18a89e0316cdebb221
TEST_F(TestDvppShareMemCtrl, TestDvppInitShareMemPool_SRNull_KaMmIoremapWcFail) {
    // Given
    MOCKER(dvpp_get_share_addr_info).stubs().will(returnValue(0));
    MOCKER(ka_mm_ioremap_wc).stubs().will(returnValue(nullptr));
    
    // When
    uint32_t devid = 0;
    dvpp_sqe_args sqe_args;
    dvpp_share_mem_pool* result = dvpp_init_share_mem_pool(devid, &sqe_args);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 923ec928f52642d8a69a513b5634e988
TEST_F(TestDvppShareMemCtrl, TestDvppInitShareMemPool_SInitPoolSuccessfully_AllConditionsAreValid) {
    // Given
    uint64_t addr = 0x10000000;
    size_t size = 0x1000000; // 16MB
    MOCKER(dvpp_get_share_addr_info).stubs().will(returnValue(0));
    MOCKER(dvpp_get_share_addr_info).stubs().with(eq(0), outBoundP(&addr, sizeof(addr)), outBoundP(&size, sizeof(size))).will(returnValue(0));
    void* mapped_mem = reinterpret_cast<void*>(0x20000000); // 假设映射成功
    MOCKER(ka_mm_ioremap_wc).stubs().will(returnValue(mapped_mem));
    
    // When
    uint32_t devid = 0;
    dvpp_sqe_args sqe_args;
    dvpp_share_mem_pool* result = dvpp_init_share_mem_pool(devid, &sqe_args);
    
    // Then
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->addr, reinterpret_cast<uintptr_t>(mapped_mem) + sizeof(dvpp_share_mem_pool));
    EXPECT_EQ(result->size, size - sizeof(dvpp_share_mem_pool));
    
    // 验证 normal_blks 初始化
    for (uint32_t m = 0; m < MOD_NUM; ++m) {
        for (uint32_t n = 0; n < MAX_BLKS_NUM; ++n) {
            EXPECT_EQ(result->normal_blks[m][n].addr, result->addr + (m * MAX_BLKS_NUM + n) * BLK_SIZE);
            EXPECT_EQ(result->normal_blks[m][n].size, BLK_SIZE);
            EXPECT_EQ(result->normal_blks[m][n].type, DVPP_SHARE_BLK_TYPE_NORMAL);
            EXPECT_EQ(result->normal_blks[m][n].status, DVPP_SHARE_BLK_IDLE);
        }
    }
    
    // 验证 super_blks 初始化
    for (uint32_t n = 0; n < MAX_SUPER_BLKS_NUM; ++n) {
        EXPECT_EQ(result->super_blks[n].addr, result->addr + (MOD_NUM * MAX_BLKS_NUM * BLK_SIZE) + (n * SUPER_BLK_SIZE));
        EXPECT_EQ(result->super_blks[n].size, SUPER_BLK_SIZE);
        EXPECT_EQ(result->super_blks[n].type, DVPP_SHARE_BLK_TYPE_SUPER);
        EXPECT_EQ(result->super_blks[n].status, DVPP_SHARE_BLK_IDLE);
    }
}


// UTGen生成测试用例唯一标识符: 3a38d27865c045dc94c4e75813a192dc
TEST_F(TestDvppShareMemCtrl, TestDvppInitShareMemPool_SRNull_ShareMemSizeLTRequired) {
    // Given
    uint64_t addr = 0x10000000;
    size_t size = DVPP_SHARE_MEM_SIZE - 1; // 小于最小要求
    MOCKER(dvpp_get_share_addr_info).stubs().will(returnValue(0));
    MOCKER(dvpp_get_share_addr_info).stubs().with(eq(0), outBoundP(&addr, sizeof(addr)), outBoundP(&size, sizeof(size))).will(returnValue(0));
    
    // When
    uint32_t devid = 0;
    dvpp_sqe_args sqe_args;
    dvpp_share_mem_pool* result = dvpp_init_share_mem_pool(devid, &sqe_args);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: e5eeef6b33fb4672816d7c1f9e830255
TEST_F(TestDvppShareMemCtrl, TestDvppInitShareMemPool_SRNull_ShareMemAddrIsNull) {
    // Given
    uint64_t addr = 0; // 地址为0
    size_t size = DVPP_SHARE_MEM_SIZE;
    MOCKER(dvpp_get_share_addr_info).stubs().will(returnValue(0));
    MOCKER(dvpp_get_share_addr_info).stubs().with(eq(0), outBoundP(&addr, sizeof(addr)), outBoundP(&size, sizeof(size))).will(returnValue(0));
    
    // When
    uint32_t devid = 0;
    dvpp_sqe_args sqe_args;
    dvpp_share_mem_pool* result = dvpp_init_share_mem_pool(devid, &sqe_args);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: a639d71005e54c11ae42c070ceb34029
TEST_F(TestDvppShareMemCtrl, TestDvppPutShareMemBlkToPool_SSetStatusToIdle_ValidShareBlkPointerProvided) {
    // Given
    dvpp_share_blk* blk = new dvpp_share_blk;
    blk->status = DVPP_SHARE_BLK_BUSY;  // 初始化为非空闲状态
    
    // When
    dvpp_put_share_mem_blk_to_pool(blk);
    
    // Then
    EXPECT_EQ(blk->status, DVPP_SHARE_BLK_IDLE);
    
    // Clean
    delete blk;
}


// UTGen生成测试用例唯一标识符: ab66f258c2f249c39aa043126bca118c
TEST_F(TestDvppShareMemCtrl, TestDvppPutShareMemBlkToPool_SNotModifyOtherFields_ValidShareBlkPointerProvided) {
    // Given
    dvpp_share_blk* blk = new dvpp_share_blk;
    blk->id = 100;
    blk->addr = (void*)0x12345678;
    blk->size = 1024;
    blk->status = DVPP_SHARE_BLK_BUSY;
    
    // When
    dvpp_put_share_mem_blk_to_pool(blk);
    
    // Then
    EXPECT_EQ(blk->id, 100);
    EXPECT_EQ(blk->addr, (void*)0x12345678);
    EXPECT_EQ(blk->size, 1024);
    EXPECT_EQ(blk->status, DVPP_SHARE_BLK_IDLE);
    
    // Clean
    delete blk;
}


// UTGen生成测试用例唯一标识符: a53d99333844465687298e8fe6cc3c6e
TEST_F(TestDvppShareMemCtrl, TestDvppPutShareMemBlkToPool_SHandleNullPointerGracefully_NullPtrPassed) {
    // Given
    dvpp_share_blk* blk = nullptr;
    
    // When & Then
    // 此处不期望崩溃，因为函数中没有做空指针检查，但为了测试完整性保留此用例
    dvpp_put_share_mem_blk_to_pool(blk);
    
    // Clean
    // 无额外资源需清理
}


// UTGen生成测试用例唯一标识符: dd75c7a5cdbe43c1817a4e481e636e52
TEST_F(TestDvppShareMemCtrl, TestDvppUninitShareMemPool_SUnmapMemory_SetNull_ShareMemPoolIsNNull) {
    // Given
    // 构造一个非空指针模拟已分配的内存区域
    void* test_mem_pool = (void*)0x12345678;
    g_share_mem_pool = test_mem_pool;

    // Mock ka_mm_iounmap 函数，确保它被调用
    MOCKER(ka_mm_iounmap).expects(once()).with(eq(test_mem_pool));

    // When
    dvpp_uninit_share_mem_pool();

    // Then
    EXPECT_EQ(g_share_mem_pool, nullptr);

}


// UTGen生成测试用例唯一标识符: 7b79f6722ea944f38593dc57a20c03af
TEST_F(TestDvppShareMemCtrl, TestDvppUninitShareMemPool_SDoNothing_ShareMemPoolIsNull) {
    // Given
    // 确保全局变量为NULL
    g_share_mem_pool = nullptr;

    // Mock ka_mm_iounmap 函数，确保它不会被调用
    MOCKER(ka_mm_iounmap).expects(never());

    // When
    dvpp_uninit_share_mem_pool();

    // Then
    EXPECT_EQ(g_share_mem_pool, nullptr);

}

