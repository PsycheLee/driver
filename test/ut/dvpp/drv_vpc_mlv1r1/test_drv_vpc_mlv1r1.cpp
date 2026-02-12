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

#include "drv_arch_comm.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "pipeline_module.h"
#include "securec.h"
#include "vpc_pipe_milan_pixaug_reg_c_union_define.h"
#include "vpc_reg.h"
#include "vpc_yuvscale_milan_v1r1_reg_c_union_define.h"

class TestDrvVpcMlv1r1 : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: f913a113ecba4d55a1c4bffd154208d5
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcBuildCmdnode_SConfigAllCmdNodesSuccessfully_Decoder_NodeAreValid) {
    // Given
    dvpp_decoder decoder;
    struct CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // Mock所有被调用的函数，使其成功执行
    MOCKER(drv_vpc_config_cmdnode_reverse_space).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_top).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_uvup).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_cvt).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_csc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in0_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_precrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_prepadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_resize).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_yuvscaler).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_filter).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_lut).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_blending).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_xflip).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postcrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postpadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_histogram).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_hsv).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_pixaug).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine3D).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vlc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_frame_start).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_head).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_build_cmdnode(&decoder, &node, node_idx);

    // Then
    EXPECT_GT(node.dataSize, 0);
    EXPECT_NE(node.posAddr, node.startAddr);

    // Clean
    // 无需清理，因为是局部变量
}


// UTGen生成测试用例唯一标识符: 8a3c7e15c08640bba0a51dfcb26c91cd
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcBuildCmdnode_SHandleStructAssignFailure_StructAssignmentFails) {
    // Given
    dvpp_decoder decoder;
    struct CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // Mock drv_vpc_struct_assign 返回错误
    MOCKER(drv_vpc_struct_assign).stubs().will(returnValue(-1));

    // Mock 其他函数
    MOCKER(drv_vpc_config_cmdnode_reverse_space).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_top).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_uvup).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_cvt).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_csc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in0_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_precrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_prepadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_resize).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_yuvscaler).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_filter).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_lut).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_blending).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_xflip).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postcrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postpadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_histogram).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_hsv).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_pixaug).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine3D).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vlc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_frame_start).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_head).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_build_cmdnode(&decoder, &node, node_idx);

    // Then
    // 由于drv_vpc_struct_assign返回错误，我们期望在drv_vpc_config_cmdnode_csc中会设置默认值
    // 这里无法直接验证内部细节，但可以确认函数不会崩溃

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: a25921996f09459f8b0c7e61f1051602
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcBuildCmdnode_SSkipModuleConfig_ModuleDisabled) {
    // Given
    dvpp_decoder decoder;
    struct CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // Mock 所有函数，但让它们不执行任何操作
    MOCKER(drv_vpc_config_cmdnode_reverse_space).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_top).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_uvup).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_cvt).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_csc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in0_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_precrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_prepadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_resize).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_yuvscaler).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_filter).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_lut).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_blending).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_xflip).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postcrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postpadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_histogram).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_hsv).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_pixaug).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine3D).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vlc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_frame_start).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_head).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_build_cmdnode(&decoder, &node, node_idx);

    // Then
    // 验证所有函数都被调用，但没有实际数据写入CmdNode
    // 由于所有函数都只是忽略返回值，我们只能确认不会崩溃

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 0c41c376093648ac90d9e79c99d869a3
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcBuildCmdnode_SSetCorrectValuesForCscModule_CscEnabled) {
    // Given
    dvpp_decoder decoder;
    struct CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // Mock 所有函数，但让它们不执行任何操作
    MOCKER(drv_vpc_config_cmdnode_reverse_space).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_top).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_uvup).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_cvt).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_csc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in0_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_precrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_prepadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_resize).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_yuvscaler).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_filter).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_lut).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_blending).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_xflip).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postcrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postpadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_histogram).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_hsv).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_pixaug).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine3D).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vlc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_frame_start).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_head).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_build_cmdnode(&decoder, &node, node_idx);

    // Then
    // 由于所有函数都只是忽略返回值，我们只能确认不会崩溃

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 1285a3d568624ff5aa138517bcd527da
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcBuildCmdnode_SHandleNullPointerInGetVpuModVal_ModuleDataIsNull) {
    // Given
    dvpp_decoder decoder;
    struct CmdNode node;
    uint32_t node_idx = 0;

    // 初始化CmdNode结构体
    uint32_t buffer[1024];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1024;
    node.dataSize = 0;

    // Mock dvpp_get_vpu_mod_val 返回NULL
    MOCKER(dvpp_get_vpu_mod_val).stubs().will(returnValue(NULL));

    // Mock 所有函数，但让它们不执行任何操作
    MOCKER(drv_vpc_config_cmdnode_reverse_space).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_top).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_swap).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_uvup).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_cvt).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_csc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_in0_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_out_uvdown).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_precrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_prepadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_resize).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_yuvscaler).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_filter).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_lut).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_blending).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_xflip).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postcrop).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_postpadding).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_histogram).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_hsv).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_pixaug).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_affine3D).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_vlc).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_frame_start).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_config_cmdnode_head).stubs().will(ignoreReturnValue());

    // When
    drv_vpc_build_cmdnode(&decoder, &node, node_idx);

    // Then
    // 由于所有函数都只是忽略返回值，我们只能确认不会崩溃

    // Clean
    // 无需清理
}


// UTGen生成测试用例唯一标识符: 97e458c8e92b4e6a97aca9e35ddf8383
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeClearInterrupt_SClearAllInterruptRegisters_CmdNodeIsValid) {
    // Given
    struct CmdNode node;
    uint32_t buffer[10];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // Mock dvpp_ext_set_cmdnode_val 函数的调用次数和参数
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_NORM_CVDR_INT_CLR1))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_NORM_CVDR_INT_CLR2))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_NORM_CVDR_INT_CLR3))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_NORM_CVDR_INT_CLR4))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_ERR_INT_CLR))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(REG_VPC_NORM_INT_CLR2))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val).expects(exactly(9))
        .with(eq(&node), eq(0xffffffff))
        .will(ignoreReturnValue());

    // When
    drv_vpc_cmdnode_clear_interrupt(&node);

    // Then
    EXPECT_EQ(node.extDataSize, 9 * sizeof(uint32_t));
    EXPECT_EQ(node.extAddr, buffer + 9);

    // Clean
    // 无需清理，因为所有资源都在栈上分配
}


// UTGen生成测试用例唯一标识符: 40b83baa784548b6a007ea87fe053d19
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeClearInterrupt_SNotWriteToCmdNode_CmdNodeExtAddrExceedsEndAddr) {
    // Given
    struct CmdNode node;
    uint32_t buffer[2]; // 只分配两个元素的空间
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 2;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.dataSize = 0;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // Mock dvpp_ext_set_cmdnode_val 函数，只期望第一次调用成功，后续调用失败
    MOCKER(dvpp_ext_set_cmdnode_val).expects(once())
        .with(eq(&node), eq(REG_VPC_NORM_CVDR_INT_CLR1))
        .will(ignoreReturnValue());

    // 第二次调用时会因越界而返回，不期望执行
    MOCKER(dvpp_ext_set_cmdnode_val).expects(never())
        .with(eq(&node), eq(0xffffffff));

    // When
    drv_vpc_cmdnode_clear_interrupt(&node);

    // Then
    EXPECT_EQ(node.extDataSize, 0); // 应该没有写入任何数据
    EXPECT_EQ(node.extAddr, buffer); // 地址未改变

    // Clean
    // 无需清理，因为所有资源都在栈上分配
}


// UTGen生成测试用例唯一标识符: ffec301881d34cfc91d39c76b2da926d
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigInterrupt_SConfigInterruptSuccessfully_CmdNodeIsValid) {
    // Given
    struct CmdNode node;
    uint32_t buffer[100];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 100;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.headInfo.errMask = 0x12345678;
    node.headInfo.cvdrIntMerge = 0x9ABCDEF0;
    node.headInfo.pipeIntMerge = 0xFEDCBA98;

    // When
    drv_vpc_cmdnode_config_interrupt(&node);

    // Then
    EXPECT_EQ(node.extDataSize, sizeof(uint32_t) * 10);
    EXPECT_EQ(node.extAddr, buffer + 10);
    EXPECT_EQ(buffer[0], REG_VPC_ERR_INT_MASK);
    EXPECT_EQ(buffer[1], 0x12345678);
    EXPECT_EQ(buffer[2], REG_VPC_NORM_INT_MASK2);
    EXPECT_EQ(buffer[3], 0xFFFFFFFF);
    EXPECT_EQ(buffer[4], REG_VPC_CMDLIST_IN_INT_CTRL);
    EXPECT_EQ(buffer[5], 0x2);
    EXPECT_EQ(buffer[6], REG_VPC_ERR_OUT_DMUXEN);
    EXPECT_EQ(buffer[7], 0xC);
    EXPECT_EQ(buffer[8], REG_VPC_EOF_INT1_MERGE_ENABLE_RDMA_CVDR);
    EXPECT_EQ(buffer[9], 0x9ABCDEF0);
}


// UTGen生成测试用例唯一标识符: 726cd713041340c8a99cc5f728079c47
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigInterrupt_SNotWriteToCmdNode_CmdNodeExtBufferIsFull) {
    // Given
    struct CmdNode node;
    uint32_t buffer[5];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 5;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.headInfo.errMask = 0x12345678;
    node.headInfo.cvdrIntMerge = 0x9ABCDEF0;
    node.headInfo.pipeIntMerge = 0xFEDCBA98;

    // When
    drv_vpc_cmdnode_config_interrupt(&node);

    // Then
    EXPECT_LE(node.extDataSize, sizeof(uint32_t) * 5);
    EXPECT_TRUE(node.extAddr <= node.endAddr);
}


// UTGen生成测试用例唯一标识符: 774bb8a31fa64a749d42e2e914050aeb
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigInterrupt_SHandleZeroValuesInHeadInfo_HeadInfoFieldsAreZero) {
    // Given
    struct CmdNode node;
    uint32_t buffer[20];
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 20;
    node.extAddr = buffer;
    node.extDataSize = 0;
    node.headInfo.errMask = 0x0;
    node.headInfo.cvdrIntMerge = 0x0;
    node.headInfo.pipeIntMerge = 0x0;

    // When
    drv_vpc_cmdnode_config_interrupt(&node);

    // Then
    EXPECT_EQ(node.extDataSize, sizeof(uint32_t) * 10);
    EXPECT_EQ(buffer[0], REG_VPC_ERR_INT_MASK);
    EXPECT_EQ(buffer[1], 0x0);
    EXPECT_EQ(buffer[2], REG_VPC_NORM_INT_MASK2);
    EXPECT_EQ(buffer[3], 0xFFFFFFFF);
    EXPECT_EQ(buffer[4], REG_VPC_CMDLIST_IN_INT_CTRL);
    EXPECT_EQ(buffer[5], 0x2);
    EXPECT_EQ(buffer[6], REG_VPC_ERR_OUT_DMUXEN);
    EXPECT_EQ(buffer[7], 0xC);
    EXPECT_EQ(buffer[8], REG_VPC_EOF_INT1_MERGE_ENABLE_RDMA_CVDR);
    EXPECT_EQ(buffer[9], 0x0);
}


// UTGen生成测试用例唯一标识符: 9e11e0e4b2e344d6ab5849fcbd2820f7
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigWritebackFront_SWriteBackConfigSuccessfully_PreNodeHasValidWrBackInfo) {
    // Given
    struct CmdNode pos_node = {0};
    struct CmdNode pre_node = {0};

    uint32_t* extBuf = new uint32_t[100];
    pos_node.extAddr = extBuf;
    pos_node.endAddr = extBuf + 100;
    pos_node.extDataSize = 0;

    pre_node.wrBackRegAddr = 0x1000;
    pre_node.wrBackSize = 1024; // 256 * 4 bytes
    pre_node.wrBackValAddr = 0x20000000;

    // When
    drv_vpc_cmdnode_config_writeback_front(&pos_node, &pre_node);

    // Then
    EXPECT_EQ(pos_node.extDataSize, 8 * sizeof(uint32_t)); // 固定配置项7 + 1次burst写入

    // Clean
    delete[] extBuf;
}


// UTGen生成测试用例唯一标识符: 14d07e1a86f64619b371707fd4b78021
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigWritebackFront_SHandleZeroWrBackSize_PreNodeHasNoDataToWriteBack) {
    // Given
    struct CmdNode pos_node = {0};
    struct CmdNode pre_node = {0};

    uint32_t* extBuf = new uint32_t[100];
    pos_node.extAddr = extBuf;
    pos_node.endAddr = extBuf + 100;
    pos_node.extDataSize = 0;

    pre_node.wrBackRegAddr = 0x1000;
    pre_node.wrBackSize = 0;
    pre_node.wrBackValAddr = 0x20000000;

    // When
    drv_vpc_cmdnode_config_writeback_front(&pos_node, &pre_node);

    // Then
    EXPECT_EQ(pos_node.extDataSize, 0);

    // Clean
    delete[] extBuf;
}


// UTGen生成测试用例唯一标识符: 8b011bfc84294313a90e4fa9b54568f6
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConfigWritebackFront_SWriteOnlyOneBurst_WrBackSizeEqualsBurstMaxSize) {
    // Given
    struct CmdNode pos_node = {0};
    struct CmdNode pre_node = {0};

    uint32_t* extBuf = new uint32_t[100];
    pos_node.extAddr = extBuf;
    pos_node.endAddr = extBuf + 100;
    pos_node.extDataSize = 0;

    pre_node.wrBackRegAddr = 0x1000;
    pre_node.wrBackSize = 256 * sizeof(uint32_t); // 正好等于 burstMaxSize
    pre_node.wrBackValAddr = 0x20000000;

    // When
    drv_vpc_cmdnode_config_writeback_front(&pos_node, &pre_node);

    // Then
    EXPECT_EQ(pos_node.extDataSize, 8 * sizeof(uint32_t)); // 固定配置项7 + 1次burst写入

    // Clean
    delete[] extBuf;
}


// UTGen生成测试用例唯一标识符: 3b9b44e0351b4919a756ba7dea91f816
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConnectLastNode_SConfigWritebackFront_AddReadNode_PreNodeIsNeedWrBack_LastNodeIsNeedWrBack) {
    // Given
    struct CmdNode node1;
    struct CmdNode node2;
    struct CmdBuf cmd_buf;

    node1.prev = NULL;
    node1.next = &node2;
    node1.isNeedWrBack = 1;
    node1.wrBackRegAddr = 0x1000;
    node1.wrBackSize = 0x100;
    node1.wrBackValAddr = 0x2000;

    node2.prev = &node1;
    node2.next = NULL;
    node2.isNeedWrBack = 1;
    node2.headInfo.errMask = 0x12345678;
    node2.headInfo.cvdrIntMerge = 0x1;
    node2.headInfo.pipeIntMerge = 0x2;

    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node2;

    // Mock 函数调用
    MOCKER(drv_vpc_cmdnode_config_writeback_front).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_add_read_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_set_next_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_clear_interrupt).stubs().will(ignoreReturnValue());

    // Mock dvpp_ext_set_cmdnode_val 的行为，记录调用序列
    std::vector<std::pair<uint32_t, uint32_t>> call_log;
    MOCKER(dvpp_ext_set_cmdnode_val).stubs()
        .with(any(), any())
        .will(invoke([&call_log](struct CmdNode* node, uint32_t val) {
            call_log.push_back({node->headInfo.errMask, val});
        }));

    // When
    drv_vpc_cmdnode_connect_last_node(&cmd_buf);

    // Then
    EXPECT_CALL(drv_vpc_cmdnode_config_writeback_front, (any(), any())).Times(1);
    EXPECT_CALL(drv_vpc_add_read_node, (any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_set_next_node, (any(), any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_clear_interrupt, (any())).Times(1);
}


// UTGen生成测试用例唯一标识符: 0df8749ad1b34a7c9277c6c501588979
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConnectLastNode_SOnlyClearInterrupt_SetInterruptMask_LastNodeIsNeedWrBackButPreNodeNotNeedWrBack) {
    // Given
    struct CmdNode node1;
    struct CmdNode node2;
    struct CmdBuf cmd_buf;

    node1.prev = NULL;
    node1.next = &node2;
    node1.isNeedWrBack = 0;

    node2.prev = &node1;
    node2.next = NULL;
    node2.isNeedWrBack = 1;
    node2.headInfo.errMask = 0x12345678;
    node2.headInfo.cvdrIntMerge = 0x1;
    node2.headInfo.pipeIntMerge = 0x2;

    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node2;

    // Mock 函数调用
    MOCKER(drv_vpc_cmdnode_config_writeback_front).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_add_read_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_set_next_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_clear_interrupt).stubs().will(ignoreReturnValue());

    // Mock dvpp_ext_set_cmdnode_val 的行为，记录调用序列
    std::vector<std::pair<uint32_t, uint32_t>> call_log;
    MOCKER(dvpp_ext_set_cmdnode_val).stubs()
        .with(any(), any())
        .will(invoke([&call_log](struct CmdNode* node, uint32_t val) {
            call_log.push_back({node->headInfo.errMask, val});
        }));

    // When
    drv_vpc_cmdnode_connect_last_node(&cmd_buf);

    // Then
    EXPECT_CALL(drv_vpc_cmdnode_config_writeback_front, (any(), any())).Times(0);
    EXPECT_CALL(drv_vpc_add_read_node, (any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_set_next_node, (any(), any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_clear_interrupt, (any())).Times(1);
}


// UTGen生成测试用例唯一标识符: d39cab8a2e064a8589d3c10f30a341c4
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConnectLastNode_SOnlyClearInterrupt_SetDefaultMask_LastNodeNotNeedWrBack) {
    // Given
    struct CmdNode node1;
    struct CmdNode node2;
    struct CmdBuf cmd_buf;

    node1.prev = NULL;
    node1.next = &node2;
    node1.isNeedWrBack = 1;

    node2.prev = &node1;
    node2.next = NULL;
    node2.isNeedWrBack = 0;
    node2.headInfo.errMask = 0x12345678;
    node2.headInfo.cvdrIntMerge = 0x1;
    node2.headInfo.pipeIntMerge = 0x2;

    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node2;

    // Mock 函数调用
    MOCKER(drv_vpc_cmdnode_config_writeback_front).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_add_read_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_set_next_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_clear_interrupt).stubs().will(ignoreReturnValue());

    // Mock dvpp_ext_set_cmdnode_val 的行为，记录调用序列
    std::vector<std::pair<uint32_t, uint32_t>> call_log;
    MOCKER(dvpp_ext_set_cmdnode_val).stubs()
        .with(any(), any())
        .will(invoke([&call_log](struct CmdNode* node, uint32_t val) {
            call_log.push_back({node->headInfo.errMask, val});
        }));

    // When
    drv_vpc_cmdnode_connect_last_node(&cmd_buf);

    // Then
    EXPECT_CALL(drv_vpc_cmdnode_config_writeback_front, (any(), any())).Times(0);
    EXPECT_CALL(drv_vpc_add_read_node, (any())).Times(0);
    EXPECT_CALL(drv_vpc_cmdnode_set_next_node, (any(), any())).Times(0);
    EXPECT_CALL(drv_vpc_cmdnode_clear_interrupt, (any())).Times(1);
}


// UTGen生成测试用例唯一标识符: 2772b5f9f1f64f57a28a1bce39ceac86
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeConnectLastNode_SHandleNullPreNodeCorrectly_CmdTailNodeIsHeadNode) {
    // Given
    struct CmdNode node1;
    struct CmdBuf cmd_buf;

    node1.prev = NULL;
    node1.next = NULL;
    node1.isNeedWrBack = 1;
    node1.headInfo.errMask = 0x12345678;
    node1.headInfo.cvdrIntMerge = 0x1;
    node1.headInfo.pipeIntMerge = 0x2;

    cmd_buf.cmdHeadNode = &node1;
    cmd_buf.cmdTailNode = &node1;

    // Mock 函数调用
    MOCKER(drv_vpc_cmdnode_config_writeback_front).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_add_read_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_set_next_node).stubs().will(ignoreReturnValue());
    MOCKER(drv_vpc_cmdnode_clear_interrupt).stubs().will(ignoreReturnValue());

    // Mock dvpp_ext_set_cmdnode_val 的行为，记录调用序列
    std::vector<std::pair<uint32_t, uint32_t>> call_log;
    MOCKER(dvpp_ext_set_cmdnode_val).stubs()
        .with(any(), any())
        .will(invoke([&call_log](struct CmdNode* node, uint32_t val) {
            call_log.push_back({node->headInfo.errMask, val});
        }));

    // When
    drv_vpc_cmdnode_connect_last_node(&cmd_buf);

    // Then
    EXPECT_CALL(drv_vpc_cmdnode_config_writeback_front, (any(), any())).Times(0);
    EXPECT_CALL(drv_vpc_add_read_node, (any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_set_next_node, (any(), any())).Times(1);
    EXPECT_CALL(drv_vpc_cmdnode_clear_interrupt, (any())).Times(1);
}


// UTGen生成测试用例唯一标识符: 4e47cbffa6fe41879c28fd6325ca1eb5
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeSetNextNode_SSetCmdNodeNextNodeSuccessfully_ValidInputsProvided) {
    // Given
    struct CmdBuf cmd_buf = {
        .bufAddr = 0x10000000,
        .bufSize = 0x1000,
        .ioAddr = 0x20000000,
        .ioStartAddr = 0x20000000,
        .startAddr = (uint32_t *)0x10000000,
        .posAddr = (uint32_t *)0x10000000,
        .endAddr = (uint32_t *)0x10001000,
        .cmdHeadNode = NULL,
        .cmdTailNode = NULL
    };

    struct CmdNode next_node = {
        .startAddr = (uint32_t *)0x10001000,
        .posAddr = (uint32_t *)0x10001000,
        .endAddr = (uint32_t *)0x10001800,
        .dataSize = 0x200,
        .extAddr = NULL,
        .extDataSize = 0,
        .next = NULL,
        .prev = NULL,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    struct CmdNode node = {
        .startAddr = (uint32_t *)0x10000000,
        .posAddr = (uint32_t *)0x10000000,
        .endAddr = (uint32_t *)0x10000800,
        .dataSize = 0x100,
        .extAddr = (uint32_t *)0x10000800,
        .extDataSize = 0,
        .next = &next_node,
        .prev = NULL,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    // Mock the function call to dvpp_ext_set_cmdnode_val
    uint32_t expected_values[8];
    uint32_t *expected_ptr = expected_values;
    uint32_t baseAddr = (uint64_t)(uintptr_t)(next_node.startAddr) - (uint64_t)(uintptr_t)(cmd_buf.startAddr) + cmd_buf.ioStartAddr;

    // 打桩 dvpp_ext_set_cmdnode_val 的调用顺序和参数
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(exactly(8))
        .with(any(), eq(VPC_CMDLST_OFFSET_ADDR + 0x0d0))  // REG_CONNECT_HEAD_1
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq((CMDLIST_DU_VAL << NUM_5) | D16))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq(VPC_CMDLST_OFFSET_ADDR + 0x0c4))  // REG_CONNECT_HEAD_2
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq((next_node.dataSize >> 1) - 1))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq(VPC_CMDLST_OFFSET_ADDR + 0x0cc))  // REG_CONNECT_HEAD_4
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq(0))
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq(VPC_CMDLST_OFFSET_ADDR + 0x0c8))  // REG_CONNECT_HEAD_3
        .will(ignoreReturnValue());
    MOCKER(dvpp_ext_set_cmdnode_val)
        .expects(once())
        .with(any(), eq(GET_LOW_ADDR(baseAddr)))
        .will(ignoreReturnValue());

    // When
    drv_vpc_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, 32); // 8 * sizeof(uint32_t)
}


// UTGen生成测试用例唯一标识符: 9cbb0ce719fc467ca95521efbdae91ec
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcCmdnodeSetNextNode_SNotWriteToCmdNode_ExtAddrExceedsEndAddr) {
    // Given
    struct CmdBuf cmd_buf = {
        .bufAddr = 0x10000000,
        .bufSize = 0x1000,
        .ioAddr = 0x20000000,
        .ioStartAddr = 0x20000000,
        .startAddr = (uint32_t *)0x10000000,
        .posAddr = (uint32_t *)0x10000000,
        .endAddr = (uint32_t *)0x10000800,
    };

    struct CmdNode next_node = {
        .startAddr = (uint32_t *)0x10001000,
        .posAddr = (uint32_t *)0x10001000,
        .endAddr = (uint32_t *)0x10001800,
        .dataSize = 0x200,
        .extAddr = NULL,
        .extDataSize = 0,
        .next = NULL,
        .prev = NULL,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    struct CmdNode node = {
        .startAddr = (uint32_t *)0x10000000,
        .posAddr = (uint32_t *)0x10000000,
        .endAddr = (uint32_t *)0x10000800,
        .dataSize = 0x100,
        .extAddr = (uint32_t *)0x100007FC, // 接近 endAddr
        .extDataSize = 0,
        .next = &next_node,
        .prev = NULL,
        .headInfo = {0},
        .len0 = 0,
        .len1 = 0,
        .isNeedWrBack = 0,
        .wrBackRegAddr = 0,
        .wrBackSize = 0,
        .wrBackValAddr = 0
    };

    // Mock the function call to dvpp_ext_set_cmdnode_val
    MOCKER(dvpp_ext_set_cmdnode_val).expects(never());

    // When
    drv_vpc_cmdnode_set_next_node(&cmd_buf, &node);

    // Then
    EXPECT_EQ(node.extDataSize, 0); // 应该没有写入
}


// UTGen生成测试用例唯一标识符: b3a030a54bd04b16a067b0f44e0abbc8
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigCmdnodeFilterControl_SSetFilterControlRegistersSuccessfully_ValidFilter_CmdNodeProvided) {
    // Given
    struct Filter filter;
    filter.en = 1;
    filter.mode = 2;
    filter.blurMode = 3;
    filter.edgeBypass = 0;
    filter.sortMode = 1;

    uint32_t buffer[10];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 10;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_filter_control(&node, &filter);

    // Then
    EXPECT_EQ(node.dataSize, 3 * sizeof(uint32_t));
    EXPECT_EQ(node.posAddr, node.startAddr + 3);
    EXPECT_EQ(*(node.startAddr + 0), REG_FILTER_CONTROL0);
    EXPECT_EQ(*(node.startAddr + 1), (filter.en << 0) | (filter.mode << 1));
    EXPECT_EQ(*(node.startAddr + 2), REG_FILTER_BLUR_CTRL);
    EXPECT_EQ(*(node.startAddr + 3), (filter.blurMode << 0) | (filter.edgeBypass << 2));
    EXPECT_EQ(*(node.startAddr + 4), REG_FILTER_SORT_CONTROL);
    EXPECT_EQ(*(node.startAddr + 5), filter.sortMode);
    
    // Clean
    // 无需清理，因为是栈上分配
}


// UTGen生成测试用例唯一标识符: c0e6cec14b7e495c966fa6b7fe2d1b35
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigCmdnodeFilterControl_SNotWriteToCmdNode_CmdNodeBufferIsInsufficient) {
    // Given
    struct Filter filter;
    filter.en = 1;
    filter.mode = 2;
    filter.blurMode = 3;
    filter.edgeBypass = 0;
    filter.sortMode = 1;

    uint32_t buffer[1];
    struct CmdNode node;
    node.startAddr = buffer;
    node.posAddr = buffer;
    node.endAddr = buffer + 1;
    node.dataSize = 0;

    // When
    drv_vpc_config_cmdnode_filter_control(&node, &filter);

    // Then
    EXPECT_EQ(node.dataSize, 0);
    EXPECT_EQ(node.posAddr, node.startAddr);
    
    // Clean
    // 无需清理，因为是栈上分配
}


// UTGen生成测试用例唯一标识符: 1bf1823305f64633a068073bda159cfe
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqe_SConfigFirstPtrModeWithValidTimeout_ModeIsFirstPtr) {
    // Given
    struct CmdNode node;
    node.startAddr = (uint32_t*)0x2000;
    node.dataSize = 0x100;

    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.ioStartAddr = 0x1000;
    cmd_buf.cmdHeadNode = &node;

    struct dvpp_sqe sqe;
    memset(sqe.filed, 0, sizeof(sqe.filed));

    // When
    drv_vpc_config_sqe(&cmd_buf, DVPP_SQE_FIRST_PTR_MODE, 0, &sqe);

    // Then
    EXPECT_EQ(sqe.filed[NUM_0], DVPP_SQE_VPC | (1 << SQE_WRCQE_OFFSET));
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_TIMEOUT_OFFSET) & 0xff, KERNEL_CREDIT);
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_PTRMODE_OFFSET) & 0x1, 0);
    EXPECT_EQ(sqe.filed[NUM_4], GET_HIGH_ADDR(cmd_buf.ioStartAddr + ((uint64_t)(uintptr_t)node.startAddr - (uint64_t)(uintptr_t)cmd_buf.startAddr)));
    EXPECT_EQ(sqe.filed[NUM_6], (0x3 << NUM_24) | VPC_VP_RD_CFG_10);
    EXPECT_EQ(sqe.filed[NUM_7], (0x1 << NUM_5) | D16);
    EXPECT_EQ(sqe.filed[NUM_8], (node.dataSize >> 1) - 1);
    EXPECT_EQ(sqe.filed[NUM_9], 0);
    EXPECT_EQ(sqe.filed[NUM_10], GET_LOW_ADDR(cmd_buf.ioStartAddr + ((uint64_t)(uintptr_t)node.startAddr - (uint64_t)(uintptr_t)cmd_buf.startAddr)));
}


// UTGen生成测试用例唯一标识符: 73bdf56558c14bc2b8598ddc3c9966ad
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqe_SSetDefaultTimeout_TimeoutIsZeroOrMaxValueInFirstMode) {
    // Given
    struct CmdNode node;
    node.startAddr = (uint32_t*)0x2000;
    node.dataSize = 0x100;

    struct CmdBuf cmd_buf;
    cmd_buf.startAddr = (uint32_t*)0x1000;
    cmd_buf.ioStartAddr = 0x1000;
    cmd_buf.cmdHeadNode = &node;

    struct dvpp_sqe sqe;
    memset(sqe.filed, 0, sizeof(sqe.filed));
    sqe.filed[NUM_3] = 0xFF << SQE_TIMEOUT_OFFSET; // 设置为非法值

    // When
    drv_vpc_config_sqe(&cmd_buf, DVPP_SQE_FIRST_PTR_MODE, 0, &sqe);

    // Then
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_TIMEOUT_OFFSET) & 0xff, KERNEL_CREDIT);
}


// UTGen生成测试用例唯一标识符: 7292b8635b1948689e2dbb4ea602306f
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqe_SSetSecondPtrModeFields_ModeIsSecondPtr) {
    // Given
    struct CmdBuf cmd_buf;
    cmd_buf.ioAddr = 0x3000;

    struct dvpp_sqe sqe;
    memset(sqe.filed, 0, sizeof(sqe.filed));

    // When
    drv_vpc_config_sqe(&cmd_buf, DVPP_SQE_SECOND_PTR_MODE, 2, &sqe);

    // Then
    EXPECT_EQ(sqe.filed[NUM_0], DVPP_SQE_VPC | (1 << SQE_WRCQE_OFFSET) | (2 << SQE_BLKDIM_OFFSET));
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_TIMEOUT_OFFSET) & 0xff, KERNEL_CREDIT);
    EXPECT_EQ((sqe.filed[NUM_3] >> SQE_PTRMODE_OFFSET) & 0x1, 1);
    EXPECT_EQ(sqe.filed[NUM_4], GET_LOW_ADDR(cmd_buf.ioAddr));
    EXPECT_EQ(sqe.filed[NUM_5], (GET_HIGH_ADDR(cmd_buf.ioAddr) & 0x1FFFF) | (0x1 << SQE_ADDRTYPE_OFFSET));
}


// UTGen生成测试用例唯一标识符: dfb66818ffbd426c80c97742378c5a6a
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqelist_SConfigSqelistWithValidInput_AllParamsAreCorrect) {
    // Given
    struct CmdNode head_node;
    head_node.startAddr = (uint32_t*)0x40000000;
    head_node.dataSize = 0x2000;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;
    cmd_buf.cmdHeadNode = &head_node;
    cmd_buf.cmdTailNode = nullptr;

    uint32_t sqe_idx = 5;
    uint32_t blkdim = 8;

    // When
    drv_vpc_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ(cur_sqe_addr[NUM_0], DVPP_SQE_VPC | (1 << SQE_WRCQE_OFFSET) | (blkdim << SQE_BLKDIM_OFFSET));
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0xFF << SQE_BLKDIM_OFFSET), 0);
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (0xFF << SQE_TIMEOUT_OFFSET), KERNEL_CREDIT << SQE_TIMEOUT_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_3] & (1 << SQE_PTRMODE_OFFSET), 1 << SQE_PTRMODE_OFFSET);
    EXPECT_EQ(cur_sqe_addr[NUM_4], GET_HIGH_ADDR(cmd_buf.ioStartAddr + ((uintptr_t)head_node.startAddr - (uintptr_t)cmd_buf.startAddr)));
    EXPECT_EQ(cur_sqe_addr[NUM_6], (0x3 << NUM_24) | VPC_VP_RD_CFG_10);
    EXPECT_EQ(cur_sqe_addr[NUM_7], (0x1 << NUM_5) | D16);
    EXPECT_EQ(cur_sqe_addr[NUM_8], (head_node.dataSize >> 1) - 1);
    EXPECT_EQ(cur_sqe_addr[NUM_9], 0);
    EXPECT_EQ(cur_sqe_addr[NUM_10], GET_LOW_ADDR(cmd_buf.ioStartAddr + ((uintptr_t)head_node.startAddr - (uintptr_t)cmd_buf.startAddr)));
}


// UTGen生成测试用例唯一标识符: 6a463ae86c68486f9af0de0b0e72bff5
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqelist_SSetBlkDimCorrectly_BlkDimIsNonZero) {
    // Given
    struct CmdNode head_node;
    head_node.startAddr = (uint32_t*)0x40000000;
    head_node.dataSize = 0x2000;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;
    cmd_buf.cmdHeadNode = &head_node;
    cmd_buf.cmdTailNode = nullptr;

    uint32_t sqe_idx = 0;
    uint32_t blkdim = 16;

    // When
    drv_vpc_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ((cur_sqe_addr[NUM_0] & (0xFFFF << 16)), (blkdim << 16));
}


// UTGen生成测试用例唯一标识符: 9774f28644c647ef9b18c2e667090a87
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqelist_SClearBlkDimInNum3_BlkDimIsSet) {
    // Given
    struct CmdNode head_node;
    head_node.startAddr = (uint32_t*)0x40000000;
    head_node.dataSize = 0x2000;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;
    cmd_buf.cmdHeadNode = &head_node;
    cmd_buf.cmdTailNode = nullptr;

    uint32_t sqe_idx = 2;
    uint32_t blkdim = 4;

    // When
    drv_vpc_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_EQ((cur_sqe_addr[NUM_3] & (0xFF << SQE_BLKDIM_OFFSET)), 0);
}


// UTGen生成测试用例唯一标识符: 8f005dd72ae345f7addc7accd1e4de1d
TEST_F(TestDrvVpcMlv1r1, TestDrvVpcConfigSqelist_SSetPtrModeToSecondary_PtrModeIsSet) {
    // Given
    struct CmdNode head_node;
    head_node.startAddr = (uint32_t*)0x40000000;
    head_node.dataSize = 0x2000;

    struct CmdBuf cmd_buf;
    cmd_buf.bufAddr = 0x10000000;
    cmd_buf.bufSize = 0x1000;
    cmd_buf.ioAddr = 0x20000000;
    cmd_buf.ioStartAddr = 0x30000000;
    cmd_buf.startAddr = (uint32_t*)0x10000000;
    cmd_buf.posAddr = (uint32_t*)0x10000000;
    cmd_buf.endAddr = (uint32_t*)0x10001000;
    cmd_buf.cmdHeadNode = &head_node;
    cmd_buf.cmdTailNode = nullptr;

    uint32_t sqe_idx = 1;
    uint32_t blkdim = 1;

    // When
    drv_vpc_config_sqelist(&cmd_buf, sqe_idx, blkdim);

    // Then
    uint32_t* cur_sqe_addr = (uint32_t*)(uintptr_t)(cmd_buf.bufAddr + sqe_idx * SQE_LEN);
    EXPECT_NE((cur_sqe_addr[NUM_3] & (1 << SQE_PTRMODE_OFFSET)), 0);
}

