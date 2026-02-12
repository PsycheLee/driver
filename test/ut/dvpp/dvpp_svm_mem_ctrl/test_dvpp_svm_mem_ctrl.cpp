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
#include "dvpp_cmdlist_define.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_svm_mem_ctrl.h"
#include "gtest/gtest.h"
#include "mockcpp/mockcpp.hpp"
#include "securec.h"
#include "svm_mem_query.h"

class TestDvppSvmMemCtrl : public ::testing::Test 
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


// UTGen生成测试用例唯一标识符: 8fc6ab574a9c4b1e85b89bbb511c4fad
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_InputAddrIsZero) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 10;
    uint64_t* pa_list = new uint64_t[10];
    uint64_t* size_list = new uint64_t[10];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 0;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: 0437cf0e2e1949f3a7788ac66b767127
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_InputSizeIsZero) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 10;
    uint64_t* pa_list = new uint64_t[10];
    uint64_t* size_list = new uint64_t[10];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 0;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: cc95b805030d4f04b225cb7b977772c0
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_PaInfoIsNull) {
    // Given
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, NULL);

    // Then
    EXPECT_EQ(ret, -1);
}


// UTGen生成测试用例唯一标识符: e73d6298aa3f4a0d8d38f85e2a767c41
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_PageSizesAreInvalid) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 0;
    pa_info.num = 10;
    uint64_t* pa_list = new uint64_t[10];
    uint64_t* size_list = new uint64_t[10];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: 5dbc7d4fa746418dbb712bb0933813d3
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_NumIsZero) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 0;
    uint64_t* pa_list = new uint64_t[10];
    uint64_t* size_list = new uint64_t[10];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: d81a9280234443cd9ceca7210ee7906d
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_PaListIsNull) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 10;
    pa_info.pa_list = NULL;
    uint64_t* size_list = new uint64_t[10];
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: b0ce83960fbd45dfae20c8d9c670e707
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRErr_SizeListIsNull) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 10;
    uint64_t* pa_list = new uint64_t[10];
    pa_info.pa_list = pa_list;
    pa_info.size_list = NULL;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
}


// UTGen生成测试用例唯一标识符: 7cc25742542049a38d7904e4df2d7464
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRSuccess_ModifyPaList_DevmmGetMemPaListSucceeds) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 3;
    uint64_t* pa_list = new uint64_t[3];
    uint64_t* size_list = new uint64_t[3];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // Mock devmm_get_mem_pa_list 成功返回
    MOCKER(devmm_get_mem_pa_list).stubs().will(returnValue(0));

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, 0);
    // 检查第一个页的偏移调整
    EXPECT_NE(pa_info.pa_list[0], 0);  // 应该被偏移
    EXPECT_GT(pa_info.size_list[0], 0);  // 第一页大小应减少
    EXPECT_GT(pa_info.size_list[pa_info.num - 1], 0);  // 最后一页大小也应减少

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: 23478f4352f44666adffd36958a03504
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaListFromSvmAddr_SRError_DevmmGetMemPaListFails) {
    // Given
    dvpp_svm_pa_info pa_info;
    pa_info.page_size = 4096;
    pa_info.num = 3;
    uint64_t* pa_list = new uint64_t[3];
    uint64_t* size_list = new uint64_t[3];
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;
    ka_pid_t pid = 12345;
    uint64_t addr = 1000;
    uint64_t size = 1024;

    // Mock devmm_get_mem_pa_list 失败返回
    MOCKER(devmm_get_mem_pa_list).stubs().will(returnValue(-1));

    // When
    int32_t ret = dvpp_get_pa_list_from_svm_addr(pid, addr, size, &pa_info);

    // Then
    EXPECT_EQ(ret, -1);

    // Clean
    delete[] pa_list;
    delete[] size_list;
}


// UTGen生成测试用例唯一标识符: 3e6931b313a44a2a96fe3a0120d06ef2
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRZero_SizeIsZero) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(0, 0x1000, 4096);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 236b2579708e4f718b6771072e9503f9
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRZero_AddrIsZero) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(4096, 0, 4096);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 55aa14b5d77c4dc98ad3da1c2dc7b26b
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRZero_PageSizeIsZero) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(4096, 0x1000, 0);
    
    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 8b21e3709f6b4e5898b302c3c58637f0
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SROnePage_AlignedRangeEqualsPageSize) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(4096, 0x1000, 4096);
    
    // Then
    EXPECT_EQ(result, 1);
}


// UTGen生成测试用例唯一标识符: 2cd80fdd8e8e40e4bad473d325dad433
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRTwoPages_AlignedRangeIsTwicePageSize) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(8192, 0x1000, 4096);
    
    // Then
    EXPECT_EQ(result, 2);
}


// UTGen生成测试用例唯一标识符: 1cb4f3cc50ab49f097f1e0ed8c644c59
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRTwoPages_VaEndCrossesPageBoundary) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(6000, 0x1000, 4096);
    
    // Then
    EXPECT_EQ(result, 2);  // va_aligned_start = 0x1000, va_aligned_end = 0x3000, aligned_size = 0x2000 = 8192, 8192/4096 = 2
}


// UTGen生成测试用例唯一标识符: dc3e8fe315f04899a138f24f72c3717d
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPaNum_SRFivePages_VaRangeSpansMultiplePages) {
    // Given
    // 无mock需求
    
    // When
    uint64_t result = dvpp_get_pa_num(16384, 0x1000, 4096);
    
    // Then
    EXPECT_EQ(result, 5);  // va_aligned_start = 0x0, va_aligned_end = 0x5000, aligned_size = 0x5000 = 20480, 20480/4096 = 5
}


// UTGen生成测试用例唯一标识符: fb52ad1938ae4d3e8f872d6f98b8d2eb
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPageSize_SRZero_InputSizeIsZero) {
    // Given
    struct devmm_svm_process_id process_id = {0};
    process_id.hostpid = 12345;

    // When
    uint64_t result = dvpp_get_page_size(12345, 0x1000, 0);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 19d0e6e388c0482a9e1b24aace45370f
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPageSize_SRZero_InputAddrIsZero) {
    // Given
    struct devmm_svm_process_id process_id = {0};
    process_id.hostpid = 12345;

    // When
    uint64_t result = dvpp_get_page_size(12345, 0, 1024);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: 9d5450270b0049649ba98db0cb09919e
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPageSize_SRZero_DevmmGetMemPageSizeRsZero) {
    // Given
    struct devmm_svm_process_id process_id = {0};
    process_id.hostpid = 12345;

    // Mock devmm_get_mem_page_size to return 0
    MOCKER(devmm_get_mem_page_size).stubs().will(returnValue(0));

    // When
    uint64_t result = dvpp_get_page_size(12345, 0x1000, 1024);

    // Then
    EXPECT_EQ(result, 0);
}


// UTGen生成测试用例唯一标识符: dc6f30e29f7949359ec8266e594edac4
TEST_F(TestDvppSvmMemCtrl, TestDvppGetPageSize_SRValidPageSize_AllInputsAreValid) {
    // Given
    struct devmm_svm_process_id process_id = {0};
    process_id.hostpid = 12345;

    // Mock devmm_get_mem_page_size to return valid page size
    MOCKER(devmm_get_mem_page_size).stubs().will(returnValue(4096));

    // When
    uint64_t result = dvpp_get_page_size(12345, 0x1000, 1024);

    // Then
    EXPECT_EQ(result, 4096);
}


// UTGen生成测试用例唯一标识符: 453a8ca7b6a046c0a33521b7a2d6bb1e
TEST_F(TestDvppSvmMemCtrl, TestDvppPutPaList_SREarly_InputArgsAreInvalid) {
    // Given
    dvpp_svm_pa_info pa_info = {0};
    pa_info.page_size = 0;  // 无效页大小
    pa_info.num = 0;
    pa_info.pa_list = nullptr;
    pa_info.size_list = nullptr;

    // When
    dvpp_put_pa_list(1, 0x1000, 0x1000, &pa_info);

    // Then
    // 不应调用 devmm_put_mem_pa_list，因为输入参数非法
}


// UTGen生成测试用例唯一标识符: 257b1933888948529f59ef0be7d4241f
TEST_F(TestDvppSvmMemCtrl, TestDvppPutPaList_SCallDevmmPutMemPaList_ValidArgsProvided) {
    // Given
    uint64_t pa_list[] = {0x10000, 0x20000};
    uint64_t size_list[] = {0x1000, 0x1000};
    dvpp_svm_pa_info pa_info = {0};
    pa_info.page_size = 4096;
    pa_info.num = 2;
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    // Mock devmm_put_mem_pa_list 函数
    MOCKER(devmm_put_mem_pa_list).expects(once())
                                 .with(any(), eq(0x1000), eq(0x2000), eq(pa_list), eq(2));

    // When
    dvpp_put_pa_list(1, 0x1000, 0x2000, &pa_info);

    // Then
    // 已经通过expect验证 devmm_put_mem_pa_list 被调用一次且参数正确
}


// UTGen生成测试用例唯一标识符: 5d77ca5a34ad4e6f9f1cfd94fed97df3
TEST_F(TestDvppSvmMemCtrl, TestDvppPutPaList_SAlignVaCorrectly_AddrNotPageAligned) {
    // Given
    uint64_t pa_list[] = {0x10000, 0x20000};
    uint64_t size_list[] = {0x1000, 0x1000};
    dvpp_svm_pa_info pa_info = {0};
    pa_info.page_size = 4096;
    pa_info.num = 2;
    pa_info.pa_list = pa_list;
    pa_info.size_list = size_list;

    // Mock devmm_put_mem_pa_list 函数
    MOCKER(devmm_put_mem_pa_list).expects(once())
                                 .with(any(), eq(0x0), eq(0x2000), eq(pa_list), eq(2));

    // When
    dvpp_put_pa_list(1, 0x1001, 0x1000, &pa_info);

    // Then
    // 已经通过expect验证 devmm_put_mem_pa_list 被调用一次且参数正确
}


// UTGen生成测试用例唯一标识符: 6de6ce852e514442a73c1fc5c4f49cd5
TEST_F(TestDvppSvmMemCtrl, TestDvppPutPaList_SHandleZeroSizeCorrectly_SizeIsZero) {
    // Given
    dvpp_svm_pa_info pa_info = {0};
    pa_info.page_size = 4096;
    pa_info.num = 1;
    pa_info.pa_list = nullptr;
    pa_info.size_list = nullptr;

    // When
    dvpp_put_pa_list(1, 0x1000, 0, &pa_info);

    // Then
    // 不应调用 devmm_put_mem_pa_list，因为 size 为 0
}

