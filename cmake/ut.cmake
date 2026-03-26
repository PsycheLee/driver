# ------------------------------------------------------------------------------------------------------------
# Copyright (c) 2025 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# ------------------------------------------------------------------------------------------------------------

set(GENERATE_CPP_COV ${PROJECT_SOURCE_DIR}/scripts/ut/generate_cpp_cov.sh)
function(run_llt_test)
    cmake_parse_arguments(LLT "" "TARGET;TASK_NUM;ENV_FILE" "" ${ARGN})

    # run testcase
    add_custom_command(
        TARGET ${LLT_TARGET} POST_BUILD
        COMMAND $<TARGET_FILE:${LLT_TARGET}>
        COMMENT "Run ${LLT_TARGET}"
    )

    if(ENABLE_GCOV)
        get_filename_component(builtin_bin_path ${CMAKE_BINARY_DIR} DIRECTORY)
        set(cov_report ${CMAKE_BINARY_DIR}/cov_report)
        set(cov_html ${cov_report})
        set(cov_data ${cov_report}/coverage.info)
        add_custom_command (
            TARGET ${LLT_TARGET} POST_BUILD
            COMMAND bash ${GENERATE_CPP_COV} ${builtin_bin_path} ${cov_data} ${cov_html}
            COMMENT "Run collect coverage data"
        )
    endif()
endfunction(run_llt_test)