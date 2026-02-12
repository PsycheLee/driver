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
#include "dvpp_cmdlist.h"
#include "dvpp_cmdlist_context.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_cmdlist_util.h"
#include "dvpp_dma_mem_ctrl.h"
#include "dvpp_mem_allocater_args.h"
#include "dvpp_mem_allocater_dma.h"
#include "dvpp_sqe_update_comm.h"
#include "dvpp_sqe_update_phy.h"
#include "dvpp_tlv_decoder.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "svm_mem_query.h"
#include "vmng_kernel_interface.h"

class TestDvppSqeUpdatePhy : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 0520b2bf3d83436d991c7e248e5df8ce
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaAlloc_SRNull_SizeIsZero) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 0;
    dma_addr_t addr = 0;
    ka_gfp_t gfp = GFP_KERNEL;
    dma_addr_t* dma_addr = &addr;

    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);

    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 03649a66004c443da56b0a43366683ef
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaAlloc_SRNull_DmaAddrIsNull) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t* dma_addr = nullptr;
    ka_gfp_t gfp = GFP_KERNEL;

    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);

    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 97e2000ac796468b8febe5181684efb6
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaAlloc_SRNull_PcieDevIsNull) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t addr = 0;
    ka_gfp_t gfp = GFP_KERNEL;
    dma_addr_t* dma_addr = &addr;

    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(nullptr));

    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);

    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 55291bc76a3c43cbabdb47c4d1de7275
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaAlloc_SRNull_DmaAllocFails) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t addr = 0;
    ka_gfp_t gfp = GFP_KERNEL;
    dma_addr_t* dma_addr = &addr;

    struct device* fake_device = (struct device*)0x12345678;
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(nullptr));

    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);

    // Then
    EXPECT_EQ(result, nullptr);
}


// UTGen生成测试用例唯一标识符: 30f7d6b0ce7d41639b44efa1bf155830
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaAlloc_SRValidPtr_AllInputsAreValid) {
    // Given
    uint32_t dev_id = 0;
    size_t size = 1024;
    dma_addr_t addr = 0;
    ka_gfp_t gfp = GFP_KERNEL;
    dma_addr_t* dma_addr = &addr;

    struct device* fake_device = (struct device*)0x12345678;
    void* expected_vir_addr = (void*)0x87654321;
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(fake_device));
    MOCKER(hal_kernel_devdrv_dma_zalloc_coherent).stubs().will(returnValue(expected_vir_addr));

    // When
    void* result = dvpp_dma_alloc(dev_id, size, dma_addr, gfp);

    // Then
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result, expected_vir_addr);
}


// UTGen生成测试用例唯一标识符: 344655fbb67846d796c82fd6a64e586f
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaFree_SREarly_SizeIsZero) {
    // Given
    // 无mock
    // When
    dvpp_dma_free(0, 0, (void*)0x1000, (dma_addr_t)0x2000);
    // Then
    // 日志检查需通过其他方式验证，此处不直接校验日志
    // Clean
    // 无额外清理
}


// UTGen生成测试用例唯一标识符: 562b28a610e44054a09184e3eccac223
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaFree_SREarly_AddrIsNull) {
    // Given
    // 无mock
    // When
    dvpp_dma_free(0, 1024, NULL, (dma_addr_t)0x2000);
    // Then
    // 日志检查需通过其他方式验证，此处不直接校验日志
    // Clean
    // 无额外清理
}


// UTGen生成测试用例唯一标识符: 5383ca351b394125bd7d4d56d389da49
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaFree_SREarly_DmaAddrIsNull) {
    // Given
    // 无mock
    // When
    dvpp_dma_free(0, 1024, (void*)0x1000, NULL);
    // Then
    // 日志检查需通过其他方式验证，此处不直接校验日志
    // Clean
    // 无额外清理
}


// UTGen生成测试用例唯一标识符: 7063da9699b84d41995642a25ad8451d
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaFree_SREarly_PcieDevIsNull) {
    // Given
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(NULL));
    // When
    dvpp_dma_free(0, 1024, (void*)0x1000, (dma_addr_t)0x2000);
    // Then
    // 日志检查需通过其他方式验证，此处不直接校验日志
    // Clean
    GlobalMockObject::removeMocker(hal_kernel_devdrv_get_pci_dev_by_devid);
}


// UTGen生成测试用例唯一标识符: ff770522095c4f6c8574a2855831f911
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaFree_SCallHalKernelDevdrvDmaFreeCoherent_AllParamsValid) {
    // Given
    struct device mock_dev;
    MOCKER(hal_kernel_devdrv_get_pci_dev_by_devid).stubs().will(returnValue(&mock_dev));
    MOCKER(hal_kernel_devdrv_dma_free_coherent).expects(once())
                                               .with(eq(&mock_dev), eq((size_t)1024), eq((void*)0x1000), eq((dma_addr_t)0x2000))
                                               .will(ignoreReturnValue());
    // When
    dvpp_dma_free(0, 1024, (void*)0x1000, (dma_addr_t)0x2000);
    // Then
    // 已通过expects校验函数调用
    // Clean
    GlobalMockObject::removeMocker(hal_kernel_devdrv_get_pci_dev_by_devid);
    GlobalMockObject::removeMocker(hal_kernel_devdrv_dma_free_coherent);
}


// UTGen生成测试用例唯一标识符: fb8e27ac73b64ed0a47d6a5b8373f8ae
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_DmaMemIsNull) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem* dma_mem = nullptr;
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = new uint64_t[1];
    pa_info.size_list = new uint32_t[1];
    pa_info.pa_list[0] = 0x1000;
    pa_info.size_list[0] = 1024;

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    delete[] pa_info.pa_list;
    delete[] pa_info.size_list;
}


// UTGen生成测试用例唯一标识符: 65afe3b5dbde470488306d6c159cd852
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_PaInfoIsNull) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dvpp_svm_pa_info* pa_info = nullptr;

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, pa_info);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: b76c579b11f646069c8cc5d903c4a609
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_PaListIsNull) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = nullptr;
    pa_info.size_list = new uint32_t[1];
    pa_info.size_list[0] = 1024;

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    delete[] pa_info.size_list;
}


// UTGen生成测试用例唯一标识符: 3f70139e688c47d3a003cf8eb1d5687b
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_SizeListIsNull) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = new uint64_t[1];
    pa_info.pa_list[0] = 0x1000;
    pa_info.size_list = nullptr;

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    delete[] pa_info.pa_list;
}


// UTGen生成测试用例唯一标识符: 08d0bab9c49f4e9fbfd2070a1c8c23f2
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_NumIsZero) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 0;
    pa_info.pa_list = new uint64_t[1];
    pa_info.pa_list[0] = 0x1000;
    pa_info.size_list = new uint32_t[1];
    pa_info.size_list[0] = 1024;

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    delete[] pa_info.pa_list;
    delete[] pa_info.size_list;
}


// UTGen生成测试用例唯一标识符: 857c17a717a946e2a0cabb3d2b64b70d
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRSuccess_AllParamsValid) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x2000;
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = new uint64_t[1];
    pa_info.pa_list[0] = 0x3000;
    pa_info.size_list = new uint32_t[1];
    pa_info.size_list[0] = 1024;

    MOCKER(hal_kernel_devdrv_dma_sync_link_copy_extend).stubs().will(returnValue(0));

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, 0);

    // Clean
    delete[] pa_info.pa_list;
    delete[] pa_info.size_list;
}


// UTGen生成测试用例唯一标识符: f602a356346c48238a4635d28a0290aa
TEST_F(TestDvppSqeUpdatePhy, TestDvppDmaSyncLinkCopy_SRErr_HalCallFails) {
    // Given
    uint32_t dev_id = 0;
    dvpp_dma_mem dma_mem = {0};
    dma_mem.phy_addr = 0x2000;
    dvpp_svm_pa_info pa_info = {0};
    pa_info.num = 1;
    pa_info.pa_list = new uint64_t[1];
    pa_info.pa_list[0] = 0x3000;
    pa_info.size_list = new uint32_t[1];
    pa_info.size_list[0] = 1024;

    MOCKER(hal_kernel_devdrv_dma_sync_link_copy_extend).stubs().will(returnValue(-1));

    // When
    int32_t result = dvpp_dma_sync_link_copy(dev_id, &dma_mem, &pa_info);

    // Then
    EXPECT_EQ(result, -1);

    // Clean
    delete[] pa_info.pa_list;
    delete[] pa_info.size_list;
}


// UTGen生成测试用例唯一标识符: 4d9ed2cb9a104ccc88b777edc288f5a4
TEST_F(TestDvppSqeUpdatePhy, TestDvppSqeUpdatePhyMach_SRZero_TimeCostStatEnable_DvppDrvReadySucceed) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.taskid = 100;
    sqe_args.streamid = 200;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.args_addr = 0x10000000;
    sqe_args.cmdbuf_uva = 0x20000000;
    sqe_args.cmdbuf_kva = 0x30000000;

    dvpp_comm_para comm_para;
    comm_para.devid = 0;
    comm_para.pid = 1234;

    // 初始化全局上下文
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 1;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 10;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_idx = 0;
    // 初始化哈希链表头数组
    for (int i = 0; i < 10; i++) {
        INIT_HLIST_HEAD(&g_dvpp_cmdlist_ctx.time_cost_stat.head[i]);
    }
    // 初始化自旋锁
    ka_task_spin_lock_init(&g_dvpp_cmdlist_ctx.time_cost_stat.splock);

    // 初始化时间成本节点数组
    for (int i = 0; i < 10; i++) {
        memset(&g_dvpp_cmdlist_ctx.time_cost_stat.node[i], 0, sizeof(time_cost_node));
    }

    // Mock函数调用
    MOCKER(add_time_cost_node_to_ctx).stubs().will(ignoreReturnValue());
    MOCKER(dvpp_drv_ready).stubs().will(returnValue(0));

    // When
    int devid = 0;
    int pid = 1234;
    void* sqe = &sqe_args;
    int ret = dvpp_sqe_update_phy_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, 0);
    
    // Clean
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 0;
}


// UTGen生成测试用例唯一标识符: 946535866e77495d934fd6477ce297e8
TEST_F(TestDvppSqeUpdatePhy, TestDvppSqeUpdatePhyMach_SRNegativeOne_TimeCostStatDisable_DvppDrvReadyFails) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.taskid = 100;
    sqe_args.streamid = 200;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.args_addr = 0x10000000;
    sqe_args.cmdbuf_uva = 0x20000000;
    sqe_args.cmdbuf_kva = 0x30000000;

    dvpp_comm_para comm_para;
    comm_para.devid = 0;
    comm_para.pid = 1234;

    // 初始化全局上下文
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 0;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 10;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_idx = 0;
    // 初始化哈希链表头数组
    for (int i = 0; i < 10; i++) {
        INIT_HLIST_HEAD(&g_dvpp_cmdlist_ctx.time_cost_stat.head[i]);
    }
    // 初始化自旋锁
    ka_task_spin_lock_init(&g_dvpp_cmdlist_ctx.time_cost_stat.splock);

    // Mock函数调用
    MOCKER(dvpp_drv_ready).stubs().will(returnValue(-1));

    // When
    int devid = 0;
    int pid = 1234;
    void* sqe = &sqe_args;
    int ret = dvpp_sqe_update_phy_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, -1);
    
    // Clean
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 0;
}


// UTGen生成测试用例唯一标识符: 6aef2da87aeb4f66a30d191fb22fd4d2
TEST_F(TestDvppSqeUpdatePhy, TestDvppSqeUpdatePhyMach_SRZero_TimeCostStatEnableButAllocTimeCostNodeFails) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.taskid = 100;
    sqe_args.streamid = 200;
    sqe_args.is_use_mem_pool = 0;
    sqe_args.sqe_type = DVPP_SQE_VPC;
    sqe_args.args_size = 1024;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.args_addr = 0x10000000;
    sqe_args.cmdbuf_uva = 0x20000000;
    sqe_args.cmdbuf_kva = 0x30000000;

    dvpp_comm_para comm_para;
    comm_para.devid = 0;
    comm_para.pid = 1234;

    // 初始化全局上下文
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 1;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_num = 10;
    g_dvpp_cmdlist_ctx.time_cost_stat.node_idx = 0;
    // 初始化哈希链表头数组
    for (int i = 0; i < 10; i++) {
        INIT_HLIST_HEAD(&g_dvpp_cmdlist_ctx.time_cost_stat.head[i]);
    }
    // 初始化自旋锁
    ka_task_spin_lock_init(&g_dvpp_cmdlist_ctx.time_cost_stat.splock);

    // 初始化时间成本节点数组
    for (int i = 0; i < 10; i++) {
        memset(&g_dvpp_cmdlist_ctx.time_cost_stat.node[i], 0, sizeof(time_cost_node));
    }

    // Mock函数调用
    MOCKER(alloc_time_cost_node_from_ctx).stubs().will(returnValue(NULL));
    MOCKER(dvpp_drv_ready).stubs().will(returnValue(0));

    // When
    int devid = 0;
    int pid = 1234;
    void* sqe = &sqe_args;
    int ret = dvpp_sqe_update_phy_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, 0);
    
    // Clean
    g_dvpp_cmdlist_ctx.time_cost_stat.enable = 0;
}

