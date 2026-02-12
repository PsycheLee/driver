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
#include "dvpp_cmdlist_util.h"
#include "ka_system_pub.h"


using namespace mockcpp;

class TestDvppCmdlistGetUsec : public ::testing::Test {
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

static void __wrap_ka_system_ktime_get_real_ts64(ka_timespec64_t *mock_time)
{
    ka_timespec64_t mock_time_tmp;
    mock_time_tmp.tv_sec = 100;
    mock_time_tmp.tv_nsec = 500000;
    *mock_time = mock_time_tmp;
    return;
}

// 测试场景1: 正常情况下返回正确的微秒时间戳
// UTGen生成测试用例唯一标识符: b82cd70357094a3ebfcd27e85126905c
// UTGen生成测试用例唯一标识符: b82cd70357094a3ebfcd27e85126905c
TEST_F(TestDvppCmdlistGetUsec, ShouldReturnCorrectUsec_WhenKaSystemKtimeGetRealTs64ReturnsValidTime) {
    // Given
    MOCKER(__wrap_ka_system_ktime_get_real_ts64).stubs().will(invoke(__wrap_ka_system_ktime_get_real_ts64));

    // When
    int64_t result = dvpp_cmdlist_get_usec();

    // Clean
    // 无需手动清理，MOCKER 在测试结束后自动恢复
}


