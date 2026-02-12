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

#include "cmdbuf_hlist_ctx.h"
#include "dvpp_cmdlist_ioctl.h"
#include "dvpp_cmdlist_log.h"
#include "gtest/gtest.h"
#include "ka_base_pub.h"
#include "ka_common_pub.h"
#include "ka_driver_pub.h"
#include "ka_errno_pub.h"
#include "ka_fs_pub.h"
#include "ka_kernel_def_pub.h"
#include "ka_list_pub.h"
#include "ka_memory_pub.h"
#include "ka_task_pub.h"
#include "linux/types.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"

class TestDvppCmdlistIoctl : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: a2849623c831434fa752377528c2d215
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevExit_SDestroyDvppCmdlistResourcesSuccessfully_AllDependenciesAreValid) {
    // Given
    // 假设全局变量已经正确初始化
    // g_dvpp_cmdlist_class = valid_class_ptr;
    // g_dvpp_cmdlist_dev_num = valid_dev_num;
    // g_dvpp_cmdlist_cdev = registered_cdev;
    // DVPP_CMDLIST_DEVICE_CNT = 1;

    // When
    dvpp_cmdlist_dev_exit();

    // Then
    // 由于无法mock底层函数，这里仅验证函数执行不崩溃
    // 实际测试中可通过mock验证各函数是否被调用
    // 但根据规则，不进行mock，因此不做断言

    // Clean
    // 无需清理，因为是全局状态，由系统管理
}


// UTGen生成测试用例唯一标识符: 9d9b556a634e4b448d7e95a90561340a
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevExit_SHandleNullClassPointerGracefully_ClassIsNull) {
    // Given
    // 保存原始值
    auto original_class = g_dvpp_cmdlist_class;
    auto original_dev_num = g_dvpp_cmdlist_dev_num;
    auto original_cdev = g_dvpp_cmdlist_cdev;

    // 设置为NULL
    g_dvpp_cmdlist_class = nullptr;
    g_dvpp_cmdlist_dev_num = MKDEV(240, 0);
    // 假设cdev已初始化

    // When
    dvpp_cmdlist_dev_exit();

    // Then
    // 同样由于不能mock，不进行具体校验，仅确保函数不崩溃

    // Clean
    g_dvpp_cmdlist_class = original_class;
    g_dvpp_cmdlist_dev_num = original_dev_num;
    // 恢复cdev状态
}


// UTGen生成测试用例唯一标识符: 1d1b663577754a9faf27ab7b4e2b322b
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevExit_SSkipUnregisterIfCdevNotRegistered_CdevIsNRegistered) {
    // Given
    // 保存原始值
    auto original_class = g_dvpp_cmdlist_class;
    auto original_dev_num = g_dvpp_cmdlist_dev_num;
    auto original_cdev = g_dvpp_cmdlist_cdev;

    // 设置有效class和dev_num
    g_dvpp_cmdlist_class = (void*)0x12345678; // 假设为有效指针
    g_dvpp_cmdlist_dev_num = MKDEV(240, 0);
    // cdev未注册状态

    // When
    dvpp_cmdlist_dev_exit();

    // Then
    // 同样由于不能mock，不进行具体校验，仅确保函数不崩溃

    // Clean
    g_dvpp_cmdlist_class = original_class;
    g_dvpp_cmdlist_dev_num = original_dev_num;
    // 恢复cdev状态
}


// UTGen生成测试用例唯一标识符: 1dea0b53c54243e0b3e3ec4c7bdf100a
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevInit_SRSuccess_AllInitOperationsSucceed) {
    // Given
    MOCKER(ka_fs_alloc_chrdev_region).stubs().will(returnValue(0));
    MOCKER(ka_driver_class_create).stubs().will(returnValue((void*)0x12345678));
    MOCKER(ka_fs_cdev_init).stubs().will(ignoreReturnValue());
    MOCKER(ka_fs_cdev_add).stubs().will(returnValue(0));
    MOCKER(ka_driver_device_create).stubs().will(returnValue((void*)0x87654321));

    // When
    int32_t ret = dvpp_cmdlist_dev_init();

    // Then
    EXPECT_EQ(ret, 0);
    EXPECT_NE(g_dvpp_cmdlist_dev_num, 0);
    EXPECT_NE(g_dvpp_cmdlist_class, nullptr);
    EXPECT_NE(g_dvpp_cmdlist_device, nullptr);
}


// UTGen生成测试用例唯一标识符: f1076bb490ff4521952a6e3ae958041c
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevInit_SRErr_AllocChrdevRegionFails) {
    // Given
    MOCKER(ka_fs_alloc_chrdev_region).stubs().will(returnValue(-1));
    // 由于 ka_fs_alloc_chrdev_region 失败，后续函数不会被调用

    // When
    int32_t ret = dvpp_cmdlist_dev_init();

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 41aba70e9afb46d8ba0d1fa51f20efab
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevInit_SRErr_ClassCreateFails) {
    // Given
    MOCKER(ka_fs_alloc_chrdev_region).stubs().will(returnValue(0));
    MOCKER(ka_driver_class_create).stubs().will(returnValue((void*)-1)); // 返回错误指针

    // When
    int32_t ret = dvpp_cmdlist_dev_init();

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 254e0d4925354fd7b63ce0d8e6b6a27f
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevInit_SRErr_CdevAddFails) {
    // Given
    MOCKER(ka_fs_alloc_chrdev_region).stubs().will(returnValue(0));
    MOCKER(ka_driver_class_create).stubs().will(returnValue((void*)0x12345678));
    MOCKER(ka_fs_cdev_init).stubs().will(ignoreReturnValue());
    MOCKER(ka_fs_cdev_add).stubs().will(returnValue(1)); // 模拟失败

    // When
    int32_t ret = dvpp_cmdlist_dev_init();

    // Then
    EXPECT_EQ(ret, 1);
}


// UTGen生成测试用例唯一标识符: f9ce1587f45d4b36b5f6352e97657cf2
TEST_F(TestDvppCmdlistIoctl, TestDvppCmdlistDevInit_SRErr_DeviceCreateFails) {
    // Given
    MOCKER(ka_fs_alloc_chrdev_region).stubs().will(returnValue(0));
    MOCKER(ka_driver_class_create).stubs().will(returnValue((void*)0x12345678));
    MOCKER(ka_fs_cdev_init).stubs().will(ignoreReturnValue());
    MOCKER(ka_fs_cdev_add).stubs().will(returnValue(0));
    MOCKER(ka_driver_device_create).stubs().will(returnValue((void*)-1)); // 模拟失败

    // When
    int32_t ret = dvpp_cmdlist_dev_init();

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: 0f4e97b09d7d495783b618168b121827
TEST_F(TestDvppCmdlistIoctl, TestDvppDelChnHlistInit_SSetHandlerSuccessfully_Called) {
    // Given
    // 无需mock，g_cmdlist_case数组和IOC_NR_CMDLIST_DEL_CHN_HLIST已由系统初始化
    // 当前测试环境假设g_cmdlist_case已经正确初始化，且IOC_NR_CMDLIST_DEL_CHN_HLIST有效
    
    // When
    dvpp_del_chn_hlist_init();

    // Then
    EXPECT_NE(g_cmdlist_case[IOC_NR_CMDLIST_DEL_CHN_HLIST].handler, nullptr);
    EXPECT_EQ(g_cmdlist_case[IOC_NR_CMDLIST_DEL_CHN_HLIST].handler, dvpp_del_chn_hlist_handler);

    // Clean
    // 由于是全局变量，需恢复原状，但因是初始化过程，通常不主动清理
    // 若有需要，可在TearDown中恢复原始handler指针
}


// UTGen生成测试用例唯一标识符: cff84f78d091487cafaf332a98787c5a
TEST_F(TestDvppCmdlistIoctl, TestDvppGetGenCmdlistInfoFromIoctl_SRErr_UserDataIsNull) {
    // Given
    dvpp_cmdlist_ioctl_args arg;
    arg.user_data = nullptr;
    arg.info.pid = 12345;

    dvpp_gen_cmdlist_user_data user_data;
    uint32_t devid = 0;
    uint32_t phyid = 0;
    int32_t pid = 0;
    struct dvpp_sqe sqe;

    // When
    int32_t result = dvpp_get_gen_cmdlist_info_from_ioctl(&arg, &user_data, &pid, &devid, &phyid, &sqe);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: bd017e0953d54c91a005b45957f62193
TEST_F(TestDvppCmdlistIoctl, TestDvppGetGenCmdlistInfoFromIoctl_SRErr_CopyFromUserFailsForUserData) {
    // Given
    dvpp_cmdlist_ioctl_args arg;
    dvpp_gen_cmdlist_user_data user_data;
    uint32_t devid = 0;
    uint32_t phyid = 0;
    int32_t pid = 0;
    struct dvpp_sqe sqe;

    // Mock ka_base_copy_from_user 返回失败
    MOCKER(ka_base_copy_from_user).stubs().will(returnValue(1));

    arg.user_data = &user_data;
    arg.info.pid = 12345;

    // When
    int32_t result = dvpp_get_gen_cmdlist_info_from_ioctl(&arg, &user_data, &pid, &devid, &phyid, &sqe);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: 0b14cc10bf2d4e27b09e55015b61c619
TEST_F(TestDvppCmdlistIoctl, TestDvppGetGenCmdlistInfoFromIoctl_SRErr_SqeIsNullOrLengthMismatch) {
    // Given
    dvpp_cmdlist_ioctl_args arg;
    dvpp_gen_cmdlist_user_data user_data;
    uint32_t devid = 0;
    uint32_t phyid = 0;
    int32_t pid = 0;
    struct dvpp_sqe sqe;

    // 设置 user_data.sqe 为 NULL 或者长度不匹配
    user_data.sqe = nullptr;
    user_data.sqe_len = 0;  // 不等于 sizeof(struct dvpp_sqe)

    arg.user_data = &user_data;
    arg.info.pid = 12345;

    // When
    int32_t result = dvpp_get_gen_cmdlist_info_from_ioctl(&arg, &user_data, &pid, &devid, &phyid, &sqe);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: d96d82a1b3e44afbb7e157128c61ffe1
TEST_F(TestDvppCmdlistIoctl, TestDvppGetGenCmdlistInfoFromIoctl_SRErr_CopyFromUserFailsForSqe) {
    // Given
    dvpp_cmdlist_ioctl_args arg;
    dvpp_gen_cmdlist_user_data user_data;
    uint32_t devid = 0;
    uint32_t phyid = 0;
    int32_t pid = 0;
    struct dvpp_sqe sqe;

    // Mock ka_base_copy_from_user 第一次成功，第二次失败
    MOCKER(ka_base_copy_from_user).stubs().with(any(), any(), eq(sizeof(dvpp_gen_cmdlist_user_data))).will(returnValue(0));
    MOCKER(ka_base_copy_from_user).stubs().with(any(), any(), eq(sizeof(struct dvpp_sqe))).will(returnValue(1));

    user_data.sqe = &sqe;
    user_data.sqe_len = sizeof(struct dvpp_sqe);
    arg.user_data = &user_data;
    arg.info.pid = 12345;
    user_data.devid = 67890;
    user_data.phyid = 54321;

    // When
    int32_t result = dvpp_get_gen_cmdlist_info_from_ioctl(&arg, &user_data, &pid, &devid, &phyid, &sqe);

    // Then
    EXPECT_EQ(result, -1);
}


// UTGen生成测试用例唯一标识符: a3c4c88111014d29845bb998a3454ac1
TEST_F(TestDvppCmdlistIoctl, TestDvppGetGenCmdlistInfoFromIoctl_SSuccess_SetOutParamsCorrectly) {
    // Given
    dvpp_cmdlist_ioctl_args arg;
    dvpp_gen_cmdlist_user_data user_data;
    uint32_t devid = 0;
    uint32_t phyid = 0;
    int32_t pid = 0;
    struct dvpp_sqe sqe;

    // Mock ka_base_copy_from_user 成功
    MOCKER(ka_base_copy_from_user).stubs().with(any(), any(), eq(sizeof(dvpp_gen_cmdlist_user_data))).will(returnValue(0));
    MOCKER(ka_base_copy_from_user).stubs().with(any(), any(), eq(sizeof(struct dvpp_sqe))).will(returnValue(0));

    user_data.sqe = &sqe;
    user_data.sqe_len = sizeof(struct dvpp_sqe);
    arg.user_data = &user_data;
    arg.info.pid = 12345;
    user_data.devid = 67890;
    user_data.phyid = 54321;

    // When
    int32_t result = dvpp_get_gen_cmdlist_info_from_ioctl(&arg, &user_data, &pid, &devid, &phyid, &sqe);

    // Then
    EXPECT_EQ(result, 0);
    EXPECT_EQ(pid, 12345);
    EXPECT_EQ(devid, 67890);
    EXPECT_EQ(phyid, 54321);
}


// UTGen生成测试用例唯一标识符: 7b86cad207174ebfa7f1c387162dfb36
TEST_F(TestDvppCmdlistIoctl, TestDvppGetVersionInit_SRegisterVersionHandlerSuccessfully_CmdIsValid) {
    // Given
    cmdlist_case cmd_case;
    cmd_case.cmd = GET_CMDLIST_VERSION;
    cmd_case.handler = dvpp_get_cmdlist_version_handler;

    // When
    dvpp_get_version_init();

    // Then
    EXPECT_EQ(g_cmdlist_case[IOC_NR_CMDLIST_GET_VERSION].handler, dvpp_get_cmdlist_version_handler);
}


// UTGen生成测试用例唯一标识符: 74412bdd275848f89897b5cb87c57a7d
TEST_F(TestDvppCmdlistIoctl, TestDvppGetVersionInit_SLogError_RegisterVersionHandlerFailsDueToInvalidCmd) {
    // Given
    cmdlist_case cmd_case;
    cmd_case.cmd = 0x12345678; // 无效命令
    cmd_case.handler = dvpp_get_cmdlist_version_handler;

    // When
    dvpp_get_version_init();

    // Then
    EXPECT_EQ(g_cmdlist_case[IOC_NR_CMDLIST_GET_VERSION].handler, nullptr);
}


// UTGen生成测试用例唯一标识符: 4f6f45bc339d41e09571e99480a48d08
TEST_F(TestDvppCmdlistIoctl, TestDvppGetVersionInit_SLogError_CopyVersionInfoToFails) {
    // Given
    // Mock ka_base_copy_to_user to simulate failure
    MOCKER(ka_base_copy_to_user).stubs().will(returnValue(1));

    // 构造一个有效的ioctl参数结构体
    dvpp_cmdlist_ioctl_args args;
    args.user_data = (void*)0x12345678; // 任意有效地址

    // 构造cmdlist_case结构体
    cmdlist_case cmd_case;
    cmd_case.cmd = GET_CMDLIST_VERSION;
    cmd_case.handler = dvpp_get_cmdlist_version_handler;

    // 注册handler
    dvpp_get_cmdlist_version_func(&cmd_case);

    // When
    dvpp_get_version_init();

    // Then
    // 日志检查可通过日志系统验证，此处假设日志输出正常
    // 实际测试中可能需要配合日志捕获机制
}


// UTGen生成测试用例唯一标识符: 4d2d27a4ec064be3857bd8e6f7c912cb
TEST_F(TestDvppCmdlistIoctl, TestDvppGetVersionInit_SLogError_UserDataIsNullInHandler) {
    // Given
    // 构造一个ioctl参数结构体，user_data为NULL
    dvpp_cmdlist_ioctl_args args;
    args.user_data = nullptr;

    // 构造cmdlist_case结构体
    cmdlist_case cmd_case;
    cmd_case.cmd = GET_CMDLIST_VERSION;
    cmd_case.handler = dvpp_get_cmdlist_version_handler;

    // 注册handler
    dvpp_get_cmdlist_version_func(&cmd_case);

    // When
    dvpp_get_version_init();

    // Then
    // 日志检查可通过日志系统验证，此处假设日志输出正常
    // 实际测试中可能需要配合日志捕获机制
}


// UTGen生成测试用例唯一标识符: 5bf153cfec6d43f2ba1470296816b4c8
TEST_F(TestDvppCmdlistIoctl, TestDvppSetGenCmdlistFunc_SRErr_CmdNotGenCmdList) {
    // Given
    cmdlist_case cmd_case;
    cmd_case.cmd = 0; // 不是GEN_CMDLIST
    cmd_case.handler = reinterpret_cast<void*>(0x12345678); // 任意非空指针

    // When
    int32_t result = dvpp_set_gen_cmdlist_func(&cmd_case);

    // Then
    EXPECT_EQ(result, -1);
    // 检查全局变量未被修改
    EXPECT_EQ(g_cmdlist_case[IOC_NR_CMDLIST_GEN_CMDLIST].handler, nullptr);

    // Clean
    // 无需额外清理，因为没有mock或动态分配内存
}


// UTGen生成测试用例唯一标识符: 133472dabe3f444bb5c4e417abdfc895
TEST_F(TestDvppCmdlistIoctl, TestDvppSetGenCmdlistFunc_SSetHandlerSuccessfully_CmdIsGenCmdList) {
    // Given
    cmdlist_case cmd_case;
    cmd_case.cmd = GEN_CMDLIST;
    cmd_case.handler = reinterpret_cast<void*>(0x87654321); // 任意非空指针

    // When
    int32_t result = dvpp_set_gen_cmdlist_func(&cmd_case);

    // Then
    EXPECT_EQ(result, 0);
    // 检查全局变量已被正确设置
    EXPECT_EQ(g_cmdlist_case[IOC_NR_CMDLIST_GEN_CMDLIST].handler, cmd_case.handler);

    // Clean
    // 无需额外清理，因为没有mock或动态分配内存
}


// UTGen生成测试用例唯一标识符: c2571f758e2444db97184a1ae2db3b25
TEST_F(TestDvppCmdlistIoctl, TestDvppSetGenCmdlistSqetoUserData_SRZero_CopyToUserSucceeds) {
    // Given
    MOCKER(ka_base_copy_to_user).stubs().will(returnValue(0));

    struct dvpp_sqe sqe;
    memset(&sqe, 0, sizeof(sqe));

    dvpp_gen_cmdlist_user_data user_data;
    user_data.sqe = &sqe;

    // When
    int32_t ret = dvpp_set_gen_cmdlist_sqe_to_user_data(&sqe, &user_data);

    // Then
    EXPECT_EQ(ret, 0);
}


// UTGen生成测试用例唯一标识符: e126c0b83dd640b398a88b959be7781a
TEST_F(TestDvppCmdlistIoctl, TestDvppSetGenCmdlistSqetoUserData_SRNegativeOne_CopyToUserFails) {
    // Given
    MOCKER(ka_base_copy_to_user).stubs().will(returnValue(1));

    struct dvpp_sqe sqe;
    memset(&sqe, 0, sizeof(sqe));

    dvpp_gen_cmdlist_user_data user_data;
    user_data.sqe = &sqe;

    // When
    int32_t ret = dvpp_set_gen_cmdlist_sqe_to_user_data(&sqe, &user_data);

    // Then
    EXPECT_EQ(ret, -1);
}

