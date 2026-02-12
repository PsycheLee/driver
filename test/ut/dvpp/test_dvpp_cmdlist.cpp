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
#include "mockcpp/mockcpp.hpp"
#include "gtest/gtest.h"
#include <securec.h>
#include "dvpp_cmdlist.h"
#include "dvpp_cmdlist_log.h"

using namespace mockcpp;

class TestAddPaddingData : public ::testing::Test {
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

// 测试场景1: 当node->dataSize不是ADDR_ALIGN_SIZE的整数倍时，应添加若干个CMDLST_PADDING_DATA命令节点
// UTGen生成测试用例唯一标识符: 88c8669428db4adba6ddd943f7a9fad1
TEST_F(TestAddPaddingData, ShouldAddPaddingData_WhenDataSizeNotAligned) {
    // Given
    struct CmdNode node;
    node.startAddr = (uint32_t *)malloc(1024);
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 256;
    node.dataSize = 100; // 假设 ADDR_ALIGN_SIZE=64, ALIGN_LEN=4
    node.extAddr = NULL;
    node.extDataSize = 0;
    node.next = NULL;
    node.prev = NULL;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    add_padding_data(&node);

    // Then
    EXPECT_EQ(node.dataSize, 128); // 100 + 28 bytes padding (7 * 4 bytes)
    EXPECT_EQ(node.posAddr, node.startAddr + 7); // posAddr 移动了7个单位

    // Clean
    free(node.startAddr);
}

// 测试场景2: 当node->dataSize正好是ADDR_ALIGN_SIZE的整数倍时，不应添加任何填充数据
// UTGen生成测试用例唯一标识符: 2694e3c83f784255b0e910b42f3f7be2
TEST_F(TestAddPaddingData, ShouldNotAddPaddingData_WhenDataSizeIsAligned) {
    // Given
    struct CmdNode node;
    node.startAddr = (uint32_t *)malloc(1024);
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 256;
    node.dataSize = 128; // 正好是64的整数倍
    node.extAddr = NULL;
    node.extDataSize = 0;
    node.next = NULL;
    node.prev = NULL;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    add_padding_data(&node);

    // Then
    EXPECT_EQ(node.dataSize, 128); // 未变
    EXPECT_EQ(node.posAddr, node.startAddr); // 未变

    // Clean
    free(node.startAddr);
}

// 测试场景3: 当node->dataSize等于ADDR_ALIGN_SIZE时，paddingSize为0，不会进入循环
// UTGen生成测试用例唯一标识符: 0709c36709024775921d464027f586fb
TEST_F(TestAddPaddingData, ShouldHandleZeroPaddingSize_WhenDataSizeEqualsAlignSize) {
    // Given
    struct CmdNode node;
    node.startAddr = (uint32_t *)malloc(1024);
    node.posAddr = node.startAddr;
    node.endAddr = node.startAddr + 256;
    node.dataSize = 64; // 恰好等于 ADDR_ALIGN_SIZE
    node.extAddr = NULL;
    node.extDataSize = 0;
    node.next = NULL;
    node.prev = NULL;
    node.len0 = 0;
    node.len1 = 0;
    node.isNeedWrBack = 0;
    node.wrBackRegAddr = 0;
    node.wrBackSize = 0;
    node.wrBackValAddr = 0;

    // When
    add_padding_data(&node);

    // Then
    EXPECT_EQ(node.dataSize, 128); // 未变

    // Clean
    free(node.startAddr);
}

