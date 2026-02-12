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
#include "dvpp_dma_mem_ctrl.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "svm_mem_query.h"
#include "vmng_kernel_interface.h"

class TestVpcCmdlist : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: f9afd91f01e8462aa616a09729ede5a2
TEST_F(TestVpcCmdlist, TestDvppDmaAlloc_SRNull_SizeIsZero) {
    // Given
    // 无mock需求
    
    // When
    uint32_t dev_id = 0;
    size_t size = 0;
    dma_addr_t dma_addr;
    ka_gfp_t gfp = GFP_KERNEL;
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, gfp);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 30fe892c25014e72a5ab07efc9258bff
TEST_F(TestVpcCmdlist, TestDvppDmaAlloc_SRNull_DmaAddrIsNull) {
    // Given
    // 无mock需求
    
    // When
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t* dma_addr = nullptr;
    ka_gfp_t gfp = GFP_KERNEL;
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 64e3ffa96bcf47a4b056d25072be0141
TEST_F(TestVpcCmdlist, TestDvppDmaAlloc_SRNull_PcieDevIsNull) {
    // Given
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(nullptr));
    
    // When
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t dma_addr;
    ka_gfp_t gfp = GFP_KERNEL;
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, gfp);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: b2f0ad78150a4d54a2190accecccb5cc
TEST_F(TestVpcCmdlist, TestDvppDmaAlloc_SRNull_DmaAllocFails) {
    // Given
    struct device fake_device = {};
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(&fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(nullptr));
    
    // When
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t dma_addr;
    ka_gfp_t gfp = GFP_KERNEL;
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, gfp);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: ff81d1e740e54b43831215a07d155f17
TEST_F(TestVpcCmdlist, TestDvppDmaAlloc_SRValidPtr_SetDmaAddr_AllParamsValid) {
    // Given
    struct device fake_device = {};
    void* expected_virt_addr = (void*)0x12345678;
    dma_addr_t expected_dma_addr = 0x87654321;
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(&fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(expected_virt_addr));
    
    // When
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t dma_addr;
    ka_gfp_t gfp = GFP_KERNEL;
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, gfp);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result, expected_virt_addr);
    EXPECT_EQ(dma_addr, expected_dma_addr);
}


// UTGen生成测试用例唯一标识符: d7d885dcdbd14787ae3ec03a6db6dbd0
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRErr_DmaMemIsNull) {
    // Given
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    uint64_t pa_list[] = {0x1000};
    uint32_t size_list[] = {1024};
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, nullptr, &pa_info);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: dd8ba7b5f5dd42e78cd541071393d4a1
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRErr_PaInfoIsNull) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, nullptr);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 505b3734fb634fe1b787f98db4eb8dd0
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRErr_PaListIsNull) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = nullptr;
    uint32_t size_list[] = {1024};
    pa_info.size_list = size_list;

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 72e14d1968d94dbba2491dd1c1e3fef6
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRErr_SizeListIsNull) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    uint64_t pa_list[] = {0x1000};
    pa_info.pa_list = pa_list;
    pa_info.size_list = nullptr;

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 79f1279862f142e7a738d825ef506f94
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRErr_NumIsZero) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 0;
    uint64_t pa_list[] = {0x1000};
    uint32_t size_list[] = {1024};
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: c7b7114969914a6e9c6517e724893561
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRSuccess_AllParamsValid) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 2;
    uint64_t pa_list[] = {0x2000, 0x3000};
    uint32_t size_list[] = {1024, 2048};
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    MOCKER(hal_kernel_devdrv_dma_sync_link_copy_extend).stubs()
        .will(returnValue(0));

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 2c6a75131ddb48648e1f166e35462e55
TEST_F(TestVpcCmdlist, TestDvppDmaSyncLinkCopy_SRError_HalCallFails) {
    // Given
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x1000;

    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 2;
    uint64_t pa_list[] = {0x2000, 0x3000};
    uint32_t size_list[] = {1024, 2048};
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    MOCKER(hal_kernel_devdrv_dma_sync_link_copy_extend).stubs()
        .will(returnValue(-1));

    // When
    int32_t result = dvpp_dma_sync_link_copy(0, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);
}

