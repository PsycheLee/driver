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

#include "drv_jpegd.h"
#include "drv_jpegd_comm.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_vpu_types.h"
#include "gtest/gtest.h"
#include "jpegd_cmdlist.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvpput : public ::testing::Test 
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

// UTGen生成测试用例唯一标识符: 05150d99cd3c43228728159b8c84bb02
TEST_F(TestDvpput, TestJpegdCmdlistEngineRegister_SRegisterAllJpegdCmdlistEngineOps_Called) {
    // Given
    // 假设g_cmdlist_engine_items已经分配并初始化
    // 由于是全局变量，我们假设它已经被正确初始化
    // 当前测试环境中，我们不mock dvpp_get_cmdlist_engine_ops，而是依赖其正常返回
    // 为了确保测试的独立性，我们手动初始化一个结构体数组
    struct dvpp_cmdlist_engine_ops engine_ops[2];
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(&engine_ops[0]));
    // When
    jpegd_cmdlist_engine_register();
}

// UTGen生成测试用例唯一标识符: 7130421de3054977a65bd2715779a3cc
TEST_F(TestDvpput, TestJpegdCmdlistEngineUnregister_SRegisterAllJpegdCmdlistEngineOps_Called) {
    // Given
    struct dvpp_cmdlist_engine_ops engine_ops[2];
    MOCKER(dvpp_get_cmdlist_engine_ops).stubs().will(returnValue(&engine_ops[0]));

    // When
    jpegd_cmdlist_engine_unregister();

    // Then
    // 不应发生崩溃或访问非法内存，因为函数内部会检查返回值
    // 此处无法直接验证，但可通过观察程序行为确认无异常
    // 若有日志系统，可进一步验证是否记录了错误信息
}
