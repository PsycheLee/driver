# ------------------------------------------------------------------------------------------------------------
# Copyright (c) 2025 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# ------------------------------------------------------------------------------------------------------------

#### CPACK to package run #####

#### built-in package ####
message(STATUS "System processor: ${CMAKE_SYSTEM_PROCESSOR}")
if (CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64")
    message(STATUS "Detected architecture: x86_64")
    set(ARCH x86_64)
elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|arm")
    message(STATUS "Detected architecture: ARM64")
    set(ARCH aarch64)
else ()
    message(WARNING "Unknown architecture: ${CMAKE_SYSTEM_PROCESSOR}")
endif ()

set(lib64_driver_prefix ${CMAKE_BINARY_DIR}/lib)
if((${CPACK_PRODUCT} STREQUAL "ascend910B") OR (${CPACK_PRODUCT} STREQUAL "ascend910_93"))
    set(LIB64_DRIVER_FILES
        ${lib64_driver_prefix}/libc_sec.so
        ${lib64_driver_prefix}/libascend_hal.so
        ${lib64_driver_prefix}/libascend_rdma_lite.so
        ${lib64_driver_prefix}/libhns-rdma-hal.so
        ${lib64_driver_prefix}/libhns-rdmav25.so
        ${lib64_driver_prefix}/libhns-rdmav34.so
        ${lib64_driver_prefix}/librdmacm.so.1
        ${lib64_driver_prefix}/libibumad.so.3
        ${lib64_driver_prefix}/libibverbs.so.1
    )
elseif(${CPACK_PRODUCT} STREQUAL "ascend910_95")
    set(LIB64_DRIVER_FILES
        ${lib64_driver_prefix}/libc_sec.so
        ${lib64_driver_prefix}/libascend_hal.so
    )
else()
    message(FATAL_ERROR "Unknow: soc=${CPACK_PRODUCT}")
endif()

install(FILES ${LIB64_DRIVER_FILES}
    DESTINATION lib64
    COMPONENT driver_compat
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
)

set(COMMON_FILES
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/install_common_parser.sh
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/common_func.inc
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/common_func_v2.inc
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/common_func_v3.inc
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/common_installer.inc
    ${CMAKE_SOURCE_DIR}/scripts/package/common/sh/script_operator.inc
)

install(FILES ${COMMON_FILES}
    DESTINATION script
    COMPONENT driver_compat
    PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
)

set(SCRIPT_FILES ${CMAKE_SOURCE_DIR}/scripts/package/driver_compat/common/scripts)
    install(DIRECTORY ${SCRIPT_FILES}/
    DESTINATION script
    FILE_PERMISSIONS
    OWNER_READ OWNER_WRITE OWNER_EXECUTE  # 文件权限
    GROUP_READ GROUP_EXECUTE
    WORLD_READ WORLD_EXECUTE
    DIRECTORY_PERMISSIONS
    OWNER_READ OWNER_WRITE OWNER_EXECUTE  # 目录权限
    GROUP_READ GROUP_EXECUTE
    WORLD_READ WORLD_EXECUTE
)

# ============= CPack =============
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")

set(CPACK_INSTALL_PREFIX "/")
set(CPACK_CMAKE_SOURCE_DIR "${CMAKE_SOURCE_DIR}")
set(CPACK_CMAKE_BINARY_DIR "${CMAKE_BINARY_DIR}")
set(CPACK_CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")
set(CPACK_CMAKE_CURRENT_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(CPACK_SOC "${CPACK_PRODUCT}")
set(CPACK_OS_VERSION "${HOST_LINUX_DISTRIBUTOR_ID}${HOST_LINUX_DISTRIBUTOR_RELEASE}")
set(CPACK_ARCH "${ARCH}")
set(CPACK_SET_DESTDIR ON)

set(CPACK_GENERATOR External)
set(CPACK_EXTERNAL_PACKAGE_SCRIPT "${CMAKE_SOURCE_DIR}/cmake/driver_compat_makeself_built_in.cmake")
set(CPACK_EXTERNAL_ENABLE_STAGING true)
set(CPACK_PACKAGE_DIRECTORY "${CPACK_PACKAGE_OUTPUT_DIRECTORY}")

if(${CPACK_SOC} STREQUAL "ascend910B")
    set(PACKAGE_PREFIX "Ascend-hdk-910b-driver-compat")
elseif(${CPACK_SOC} STREQUAL "ascend910_93")
    set(PACKAGE_PREFIX "Ascend-hdk-A3-driver-compat")
elseif(${CPACK_SOC} STREQUAL "ascend910_95")
    set(PACKAGE_PREFIX "Ascend-hdk-950-driver-compat")
else()
    message(FATAL_ERROR "Unknow: soc=${CPACK_SOC}")
endif()

message(STATUS "Package output path = ${CPACK_PACKAGE_OUTPUT_DIRECTORY}")
include(CPack)
