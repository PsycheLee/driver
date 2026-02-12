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

class TestDvppDmaMemCtrl : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: c9541ff50cc14fc5a512cd3f084f467c
TEST_F(TestDvppDmaMemCtrl, TestDvppDmaAlloc_SRNull_SizeIsZero) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 0;
    dma_addr_t dma_addr = 0;
    
    // When
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, GFP_KERNEL);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 6e6ab846c3cf40aaa2f44ecfe0d9f9c2
TEST_F(TestDvppDmaMemCtrl, TestDvppDmaAlloc_SRNull_DmaAddrIsNull) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t* dma_addr = nullptr;
    
    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, GFP_KERNEL);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: f8aa381ad14e4817aaa7fec74ce15221
TEST_F(TestDvppDmaMemCtrl, TestDvppDmaAlloc_SRNull_PcieDevIsNull) {
    // Given
    uint32_t dev_id = 1;
    size_t size = 1024;
    dma_addr_t dma_addr = 0;
    
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(nullptr));
    
    // When
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, GFP_KERNEL);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: e9679dba5db4447793e2070ba9138005
TEST_F(TestDvppDmaMemCtrl, TestDvppDmaAlloc_SRNull_DmaAllocFails) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t dma_addr = 0;
    
    struct device fake_device;
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(&fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(nullptr));
    
    // When
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, GFP_KERNEL);
    
    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 841edf228c74471096b2af9d2c87eb70
TEST_F(TestDvppDmaMemCtrl, TestDvppDmaAlloc_SRValidPtr_AllParamsAreValid) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t dma_addr = 0;
    
    struct device fake_device;
    void* expected_virt_addr = reinterpret_cast<void*>(0x12345678);
    
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(&fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(expected_virt_addr));
    
    // When
    void* result = dvpp_dma_alloc(dev_id, size, &dma_addr, GFP_KERNEL);
    
    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result, expected_virt_addr);
}

