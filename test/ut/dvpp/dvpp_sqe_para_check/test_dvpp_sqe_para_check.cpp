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

#include "dvpp_cmdlist.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_sqe_para_check.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppSqeParaCheck : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 771df0516c614ac5b5b8c8de956237b0
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_CmdbufUvaIsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 0;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_size = 512;
    sqe_args.args_addr = reinterpret_cast<uint64_t>(malloc(512));
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
    
    // Clean
    free(reinterpret_cast<void*>(sqe_args.args_addr));
}


// UTGen生成测试用例唯一标识符: 19d04318dd734f33bd91e4875cd52c38
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_CmdbufSizeIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = 0;
    sqe_args.args_size = 512;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 325dbd4396404a41858bf4275285f90e
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_ArgsSizeIsZero) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_size = 0;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: db18be1f4b5345b1bd71f756538a4c0a
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_ArgsAddrIsNull) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_size = 512;
    sqe_args.args_addr = 0;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: b39c11b7851e40b7a6f6b8c17f937e73
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_CmdbufSizeLTOrEqualToSqeListLen) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = SQE_LIST_LEN; // 假设SQE_LIST_LEN为某个常量
    sqe_args.args_size = 512;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 57eabafcf9c84c0ca2830ec5302b69a2
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_CmdbufSizeOrArgsSizeExceedsFourMB) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = MEM_SIZE_4M + 1; // 假设MEM_SIZE_4M为4MB
    sqe_args.args_size = 512;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: ff92e494824f45b1864c861fcf211687
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRErr_TlvNodeNumExceedsMaxNodeNum) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_size = 512;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = DVPP_MAX_NODE_NUM + 1; // 假设DVPP_MAX_NODE_NUM为最大节点数
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 004f9bd2db6044d4b89d745520a0f8a8
TEST_F(TestDvppSqeParaCheck, TestCheckDvppSqeArgs_SRSuccess_AllParamsAreValid) {
    // Given
    dvpp_sqe_args sqe_args;
    sqe_args.cmdbuf_uva = 1000;
    sqe_args.cmdbuf_size = 1024;
    sqe_args.args_size = 512;
    sqe_args.args_addr = 2000;
    sqe_args.tlv_node_num = 10;
    
    // When
    int32_t result = check_dvpp_sqe_args(&sqe_args);
    
    // Then
    EXPECT_EQ(result, 0);
}

