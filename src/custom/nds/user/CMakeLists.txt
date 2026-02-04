# ------------------------------------------------------------------------------------------------------------
# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# ------------------------------------------------------------------------------------------------------------
set(CMAKE_SKIP_RPATH TRUE)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-z,relro,-z,now -s -Wall -Wextra -fPIC -fPIE -fstack-protector-all -D_FORTIFY_SOURCE=2 -O2 -ftrapv")
set(CMAKE_C_STANDARD 11)
get_filename_component(BASE_DIR "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)

add_library(ascend_nds SHARED
    src/ascend_nds.c
)

target_include_directories(ascend_nds PRIVATE
    ${TOP_DIR}/abl/libc_sec/include
    ${C_SEC_INCLUDE}
    ${DRIVER_CUST_DIR}/nds/common
    ${DRIVER_CUST_DIR}/include
)

add_dependencies(ascend_nds c_sec)
target_link_libraries(ascend_nds PRIVATE libc_sec.a)

install(TARGETS ascend_nds LIBRARY DESTINATION ${INSTALL_LIBRARY_DIR} OPTIONAL)
