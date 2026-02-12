# ------------------------------------------------------------------------------------------------------------
# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# ------------------------------------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.14)

set(UT_CODE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(DRIVER_KERNEL_DIR "/srv/workspace/br_hisi_trunk_ai_5111507156121690113/work_code/driver/driver/src/sdk_driver")
set(DRIVER_KERNEL_TEST_DIR "/srv/workspace/br_hisi_trunk_ai_5111507156121690113/work_code/driver/driver/test")
set(LOCAL_PATH "${DRIVER_KERNEL_DIR}/dvpp/cmdlist")

add_definitions(-D_GLIBCXX_USE_CXX11_ABI=0)

message("UT_CODE_ROOT:" ${UT_CODE_ROOT})

include(${UT_CODE_ROOT}/third_party/gtest.cmake)
include(${UT_CODE_ROOT}/third_party/boost.cmake)
include(${UT_CODE_ROOT}/third_party/mockcpp.cmake)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -g -O0")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage -g -O0")

set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")

file(GLOB drv_dvpp_cmdlist_srcs 
    "${LOCAL_PATH}/base/*.c"
    "${LOCAL_PATH}/cmdlist/jpegd/*.c"
)

file(GLOB drv_dvpp_cmdlist_ut_files "${UT_CODE_ROOT}/*.cpp")
file(GLOB drv_dvpp_cmdlist_ut_stub_files "${UT_CODE_ROOT}/stub/*.c")

set(drv_dvpp_cmdlist_srcs
    ${LOCAL_PATH}/base/dvpp_cmdlist_util.c
    ${LOCAL_PATH}/cmdlist/jpegd/jpegd_cmdlist.c
    ${LOCAL_PATH}/cmdlist/dvpp_cmdlist.c
    ${LOCAL_PATH}/dvpp_cmdlist_init.c
    ${LOCAL_PATH}/decoder/dvpp_decoder.c
    ${LOCAL_PATH}/decoder/tlv/dvpp_tlv_decoder.c
    ${LOCAL_PATH}/decoder/vpu/dvpp_vpu_decoder.c
    ${LOCAL_PATH}/cmdlist/vpc/init/init_mod.c
    ${LOCAL_PATH}/cmdlist/vpc/register/vpc_cmdlist.c
    ${LOCAL_PATH}/cmdlist/vpc/architecture/arch_v1xx/drv_arch_comm.c
    ${LOCAL_PATH}/reg/vpc/arch_v1xx/vpc_reg.c
    ${LOCAL_PATH}/cmdlist/jpegd/drv/milan/drv_jpegd_comm.c
    ${LOCAL_PATH}/cmdlist/jpegd/jpegd_cmdlist.c
    ${LOCAL_PATH}/cmdlist/jpegd/drv/drv_jpegd.c
    ${LOCAL_PATH}/proc/dvpp_cmdlist_proc.c
    ${LOCAL_PATH}/context/dvpp_cmdlist_context.c
    ${LOCAL_PATH}/base/dvpp_cmdlist_util.c
    ${LOCAL_PATH}/cmdlist/jpege/drv/drv_jpege_comm.c
    ${LOCAL_PATH}/cmdlist/jpege/jpege_cmdlist.c
    ${LOCAL_PATH}/cmdlist/jpege/drv/milan/drv_jpege.c
    ${LOCAL_PATH}/main/comm/dvpp_sqe_update_comm.c
    ${LOCAL_PATH}/main/comm/dvpp_sqe_para_check.c
    ${LOCAL_PATH}/memory/args_mem_pool.c
    ${LOCAL_PATH}/memory/mem_allocater.c
    ${LOCAL_PATH}/memory/dvpp_mem_allocater_comm.c
    ${LOCAL_PATH}/memory/dvpp_mem_allocater_args.c
    ${LOCAL_PATH}/fops/dvpp_cmdlist_ioctl.c
    ${LOCAL_PATH}/cmdlist/vpc/init/init.c
    ${LOCAL_PATH}/main/host/dvpp_sqe_update_host.c
    ${LOCAL_PATH}/main/host/dvpp_sqe_update_phy.c
    ${LOCAL_PATH}/main/host/mem_ctrl/dvpp_dma_mem_ctrl.c
    ${LOCAL_PATH}/main/host/mem_ctrl/dvpp_svm_mem_ctrl.c
    ${LOCAL_PATH}/dvpp_pcie_init.c
    ${LOCAL_PATH}/memory/dvpp_mem_allocater_comm_host.c
    ${LOCAL_PATH}/memory/dvpp_mem_allocater_dma.c
    ${LOCAL_PATH}/memory/dma_mem_pool.c
    ${LOCAL_PATH}/cmdlist/vpc/architecture/arch_v1xx/v100/drv_vpc_mlv1r1.c
    ${LOCAL_PATH}/vmng/dvpp_vcm_host.c
    ${LOCAL_PATH}/vmng/dvpp_vmng.c
    ${LOCAL_PATH}/main/host/dvpp_sqe_update_vir.c
    ${LOCAL_PATH}/main/host/mem_ctrl/dvpp_share_mem_ctrl.c
)

add_executable(drv_dvpp_cmdlist_ut
    ${drv_dvpp_cmdlist_ut_files}
    ${drv_dvpp_cmdlist_srcs}
    ${drv_dvpp_cmdlist_ut_stub_files}
)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -I/usr/aarch64-linux-gnu/include")

target_include_directories(drv_dvpp_cmdlist_ut PRIVATE
    ${UT_CODE_ROOT}/stub
    ${UT_CODE_ROOT}/stub/kernel_adapt
    ${UT_CODE_ROOT}/stub/dvpp_cmdlist
    ${UT_CODE_ROOT}/stub/dvpp_cmdlist/asm
    ${UT_CODE_ROOT}/stub/dvpp_cmdlist/linux

    ${LOCAL_PATH}/main/host
    ${LOCAL_PATH}/main/host/mem_ctrl
    ${DRIVER_KERNEL_DIR}/inc
    ${DRIVER_KERNEL_DIR}/svm/v2/common
    ${DRIVER_KERNEL_DIR}/svm/v2/command/ioctl
    ${DRIVER_KERNEL_DIR}/vmng/phy/vascend_drv_stub
    ${DRIVER_KERNEL_DIR}/vmng/phy/host
    #${DRIVER_KERNEL_DIR}/kernel_adapt/include

    ${DRIVER_HAL_INC_DIR}/depends/libc_sec
    ${DRIVER_KERNEL_DIR}/ts_agent/inc
    $(DRIVER_HAL_INC_DIR)
    ${DRIVER_KERNEL_DIR}/dvpp/include/cmdlist
    ${LOCAL_PATH}/reg/vpc/arch_v1xx
    ${LOCAL_PATH}/reg/jpegd/milan
    ${LOCAL_PATH}/reg/jpege/milan
    ${LOCAL_PATH}/cmdlist/vpc/init
    ${LOCAL_PATH}/main/comm
    ${LOCAL_PATH}/main/inc
    ${LOCAL_PATH}/decoder
    ${LOCAL_PATH}/decoder/tlv
    ${LOCAL_PATH}/decoder/vpu
    ${LOCAL_PATH}/decoder/type
    ${LOCAL_PATH}/base
    ${LOCAL_PATH}/cmdlist
    ${LOCAL_PATH}/cmdlist/vpc/register
    ${LOCAL_PATH}/cmdlist/vpc/architecture/arch_v1xx
    ${LOCAL_PATH}/cmdlist/vpc/architecture/arch_v1xx/v100
    ${LOCAL_PATH}/cmdlist/jpegd
    ${LOCAL_PATH}/cmdlist/jpegd/drv
    ${LOCAL_PATH}/cmdlist/jpegd/drv/milan
    ${LOCAL_PATH}/cmdlist/jpege
    ${LOCAL_PATH}/cmdlist/jpege/drv
    ${LOCAL_PATH}/fops
    ${LOCAL_PATH}/proc
    ${LOCAL_PATH}/context
    ${LOCAL_PATH}/memory
    ${LOCAL_PATH}/vmng
)

add_compile_definitions(BUILD_DEBUG)

target_compile_options(drv_dvpp_cmdlist_ut PRIVATE
    -O0
    -g
)

target_link_options(drv_dvpp_cmdlist_ut PRIVATE
    -pthread
    -Wl,-Bsymbolic
)

target_link_libraries(drv_dvpp_cmdlist_ut PRIVATE
    -Wl,--no-as-needed
    -Wl,--as-needed
    pthread
    mockcpp
    gtest
    gtest_main
    gmock
    gmock_main
    boost_headers
)

include(GoogleTest)
gtest_discover_tests(drv_dvpp_cmdlist_ut)