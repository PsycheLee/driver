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
#include "dvpp_share_mem_ctrl.h"
#include "dvpp_sqe_update_comm.h"
#include "dvpp_sqe_update_vir.h"
#include "dvpp_tlv_decoder.h"
#include "gtest/gtest.h"
#include "hw_vdavinci.h"
#include "ka_memory_pub.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "vmng_kernel_interface.h"

class TestDvppSqeUpdateVir : public ::testing::Test 
{
protected:
    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
        GlobalMockObject::verify();
        // 清理全局变量状态
        g_share_mem_pool = nullptr;
    }

public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }
};


// UTGen生成测试用例唯一标识符: bfdf2b5792b84c7694214bdcaec909ca
TEST_F(TestDvppSqeUpdateVir, TestDvppSqeUpdateVirMach_SRError_GetPfVfIdFail) {
    // Given
    MOCKER(get_pf_vf_id).stubs().will(returnValue(-1));
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 100;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 10;
    void* sqe = &sqe_args;
    uint32_t devid = 1;
    int pid = 100;

    // When
    int32_t ret = dvpp_sqe_update_vir_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 343e74d4f7f7476bae83ec63e9d16044
TEST_F(TestDvppSqeUpdateVir, TestDvppSqeUpdateVirMach_SRError_ShareMemPoolIsNull_InitFail) {
    // Given
    MOCKER(get_pf_vf_id).stubs().will(returnValue(0));
    MOCKER(dvpp_get_share_mem_pool).stubs().will(returnValue(nullptr));
    g_share_mem_pool = nullptr;
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 100;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 10;
    void* sqe = &sqe_args;
    uint32_t devid = 1;
    int pid = 100;

    // When
    int32_t ret = dvpp_sqe_update_vir_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: a2ab595b5d6e43db9e4da2b9b1945574
TEST_F(TestDvppSqeUpdateVir, TestDvppSqeUpdateVirMach_SRError_DvppDrvReadyFail) {
    // Given
    MOCKER(get_pf_vf_id).stubs().will(returnValue(0));
    MOCKER(dvpp_drv_ready).stubs().will(returnValue(-1));
    dvpp_share_mem_pool pool;
    pool.addr = 0x10000;
    pool.size = 0x100000;
    g_share_mem_pool = &pool;
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 100;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 10;
    void* sqe = &sqe_args;
    uint32_t devid = 1;
    int pid = 100;

    // When
    int32_t ret = dvpp_sqe_update_vir_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: b7dca036dc004c0790fe74ae97f8760e
TEST_F(TestDvppSqeUpdateVir, TestDvppSqeUpdateVirMach_SRSuccess_AllConditionsMet) {
    // Given
    MOCKER(get_pf_vf_id).stubs().will(returnValue(0));
    MOCKER(dvpp_drv_ready).stubs().will(returnValue(0));
    dvpp_share_mem_pool pool;
    pool.addr = 0x10000;
    pool.size = 0x100000;
    g_share_mem_pool = &pool;
    dvpp_sqe_args sqe_args;
    sqe_args.args_addr = 0x1000;
    sqe_args.args_size = 100;
    sqe_args.cmdbuf_size = 2048;
    sqe_args.cmdbuf_kva = 0x2000;
    sqe_args.is_use_mem_pool = 1;
    sqe_args.tlv_node_num = 10;
    void* sqe = &sqe_args;
    uint32_t devid = 1;
    int pid = 100;

    // When
    int32_t ret = dvpp_sqe_update_vir_mach(devid, pid, sqe);

    // Then
    EXPECT_EQ(ret, 0);
}

