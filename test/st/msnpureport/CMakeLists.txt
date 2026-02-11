# -----------------------------------------------------------------------------------------------------------
# Copyright (c) 2025 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# -----------------------------------------------------------------------------------------------------------
set(LOG_SOURCE_PATH ${TOP_DIR}/abl/slog)
set(ADX_SOURCE_PATH ${TOP_DIR}/abl/adump)
set(ST_SOURCE_PATH ${TOP_DIR}/llt/abl/slog/st)

###################################################################
set(msnpureportSrc
    ${LOG_SOURCE_PATH}/syslog/msnpureport/msnpureport.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/utils/msnpureport_print.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/utils/msnpureport_utils.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/config/msnpureport_level.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/config/msn_operate_log_level.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/config/msnpureport_config.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/options/msnpureport_options_old.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/options/msnpureport_options.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/report/msnpureport_report.c
    ${LOG_SOURCE_PATH}/syslog/msnpureport/report/msnpureport_file_mgr.c
    ${LOG_SOURCE_PATH}/utils/log_system_api.c
    ${LOG_SOURCE_PATH}/utils/log_common.c
)

set(msnpureportInc
    ${TOP_DIR}/inc/driver
    ${TOP_DIR}/abl/libc_sec/include
    ${TOP_DIR}/abl/adump/inc/adump
    ${TOP_DIR}/abl/adump/external
    ${LOG_SOURCE_PATH}/syslog/msnpureport
    ${LOG_SOURCE_PATH}/syslog/msnpureport/utils
    ${LOG_SOURCE_PATH}/syslog/msnpureport/config
    ${LOG_SOURCE_PATH}/syslog/msnpureport/options
    ${LOG_SOURCE_PATH}/syslog/msnpureport/report
    ${ADX_SOURCE_PATH}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
    ${LOG_SOURCE_PATH}/shared
    ${LOG_SOURCE_PATH}/utils
    ${LOG_SOURCE_PATH}/inc/msnpureport
)

set(logDaemonSrc
    ${LOG_SOURCE_PATH}/syslog/log_daemon/log_daemon.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/log_daemon_server.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/config_cmd/msn_config.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/config_cmd/log_cmd.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/config_cmd/ts_cmd.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/config_cmd/hdclog_device_init.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/hbm_detect/hbm_detect.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/cpu_detect/cpu_detect.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/lib_load/lib_load.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/event_process/event_process_core.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/file_monitor_core.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/file_monitor_common.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/file_bbox_monitor.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/stackcore_file_monitor.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/file_slogdlog_monitor.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor/file_device_app_monitor.c
    ${LOG_SOURCE_PATH}/syslog/log_daemon/server_mgr/server_mgr.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_monitor.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/start_single_process.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm_sr.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm_sig.c
    ${LOG_SOURCE_PATH}/syslog/common/log_path_mgr.c
    # ${LOG_SOURCE_PATH}/syslog/common/log_print_selflog.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_list.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_block.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_common.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_api.c
    ${LOG_SOURCE_PATH}/syslog/common/driver/log_drv.c
    ${LOG_SOURCE_PATH}/syslog/common/driver/driver_api.c
    ${LOG_SOURCE_PATH}/utils/log_file_util.c
    ${LOG_SOURCE_PATH}/utils/library_load.c
    ${LOG_SOURCE_PATH}/utils/log_system_api.c
    # ${LOG_SOURCE_PATH}/utils/log_print_syslog.c
    ${LOG_SOURCE_PATH}/utils/msg_queue.c
    ${LOG_SOURCE_PATH}/utils/log_time.c
    ${LOG_SOURCE_PATH}/utils/log_common.c
)

set(logDaemonInc
    ${TOP_DIR}/inc/driver
    ${TOP_DIR}/abl/libc_sec/include
    ${TOP_DIR}/abl/adump/external
    ${TOP_DIR}/ace/csruntime/inc/tsch
    ${LOG_SOURCE_PATH}/utils
    ${LOG_SOURCE_PATH}/shared
    ${LOG_SOURCE_PATH}/syslog/common
    ${LOG_SOURCE_PATH}/syslog/common/pm
    ${LOG_SOURCE_PATH}/syslog/common/driver
    ${LOG_SOURCE_PATH}/syslog/common/config
    ${LOG_SOURCE_PATH}/syslog/log_daemon
    ${LOG_SOURCE_PATH}/syslog/log_daemon/config_cmd
    ${LOG_SOURCE_PATH}/syslog/log_daemon/hbm_detect
    ${LOG_SOURCE_PATH}/syslog/log_daemon/cpu_detect
    ${LOG_SOURCE_PATH}/syslog/log_daemon/lib_load
    ${LOG_SOURCE_PATH}/syslog/log_daemon/include
    ${LOG_SOURCE_PATH}/syslog/log_daemon/sys_monitor
    ${LOG_SOURCE_PATH}/syslog/log_daemon/event_process
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_monitor
    ${LOG_SOURCE_PATH}/syslog/log_daemon/server_mgr
    ${LOG_SOURCE_PATH}/syslog/log_daemon/file_dump
    ${LOG_SOURCE_PATH}/syslog/msnpureport
)

set(slogdSrc
    ${LOG_SOURCE_PATH}/syslog/slog/slogd_main.c
    ${LOG_SOURCE_PATH}/syslog/slog/slogd_argv.c
    ${LOG_SOURCE_PATH}/syslog/slog/trace_server/slogd_trace_server.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/slogd_service.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/slogd_dev_mgr.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/slogd_thread_mgr.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/log_communication/slogd_communication.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/log_communication/slogd_communication_socket.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/slogd_recv_msg.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/slogd_parse_msg.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/slogd_recv_core.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/sys_log/slogd_syslog.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/sys_log/slogd_kernel_log.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/app_log/slogd_applog_core.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/app_log/slogd_applog_flush.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/app_log/slogd_applog_report.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/app_log/slogd_appnum_watch.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/group_log/slogd_group_log.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/event_log/slogd_eventlog.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/firmware_log/log_recv.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/firmware_log/log_recv_interface.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/firmware_log/slogd_firmware_log.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/buffer_mgr/slogd_buffer.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/file_mgr/slogd_compress.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/file_mgr/log_to_file.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/file_mgr/slogd_write_limit.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr/operate_loglevel.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr/slogd_dynamic_level.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr/slogd_firmware_level.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr/log_level_parse.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr/slogd_shm_mgr.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/config_mgr/slogd_config_mgr.c
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process/slogd_flush.c
    ${LOG_SOURCE_PATH}/syslog/common/log_path_mgr.c
    ${LOG_SOURCE_PATH}/syslog/common/log_print_selflog.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_monitor.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/start_single_process.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm_sr.c
    ${LOG_SOURCE_PATH}/syslog/common/pm/log_pm_sig.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_list.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_block.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_common.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_api.c
    ${LOG_SOURCE_PATH}/syslog/common/config/log_config_group.c
    ${LOG_SOURCE_PATH}/syslog/common/driver/log_drv.c
    ${LOG_SOURCE_PATH}/syslog/common/driver/driver_api.c
    ${LOG_SOURCE_PATH}/utils/msg_queue.c
    ${LOG_SOURCE_PATH}/utils/log_queue.c
    ${LOG_SOURCE_PATH}/utils/share_mem.c
    ${LOG_SOURCE_PATH}/utils/log_system_api.c
    ${LOG_SOURCE_PATH}/utils/log_common.c
    ${LOG_SOURCE_PATH}/utils/log_compress/log_compress.c
    ${LOG_SOURCE_PATH}/utils/log_time.c
    ${LOG_SOURCE_PATH}/utils/log_print_syslog.c
    ${LOG_SOURCE_PATH}/utils/log_file_util.c
)

set(slogdInc
    ${LOG_SOURCE_PATH}/syslog/slog/log_server
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_pre_process/log_communication
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/sys_log
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/app_log
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/event_log
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/firmware_log
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_classify/group_log
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/config_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/level_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/buffer_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_mgr/file_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process/app_report
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process/sys_report
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process/sys_get
    ${LOG_SOURCE_PATH}/syslog/slog/log_server/log_post_process/session_mgr
    ${LOG_SOURCE_PATH}/syslog/slog/trace_server
    ${LOG_SOURCE_PATH}/syslog/common
    ${LOG_SOURCE_PATH}/syslog/common/pm
    ${LOG_SOURCE_PATH}/syslog/common/config
    ${LOG_SOURCE_PATH}/syslog/common/driver
    ${LOG_SOURCE_PATH}/utils
    ${LOG_SOURCE_PATH}/inc/stackcore
    ${TOP_DIR}/inc/driver
    ${TOP_DIR}/abl/libc_sec/include
    ${TOP_DIR}/abl/adump/external
    ${TOP_DIR}/abl/atrace/inc/trace_server
    ${TOP_DIR}/abl/atrace/inc/utrace
)

set(testSrc
    ${CMAKE_CURRENT_SOURCE_DIR}/test/main.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/test/msn_excp_stest.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/test/msnpureport_main.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/test/msnpureport_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/test/msn_operate_log_level_stest.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/stub/msnpureport_stub.c
    ${CMAKE_CURRENT_SOURCE_DIR}/stub/adcore_api_stub.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stub/log_daemon_stub.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../stub/ascend_hal_stub.c
    ${ST_SOURCE_PATH}/stub/self_log_stub.c
)

add_executable(msnpureport_stest
    ${msnpureportSrc}
    ${logDaemonSrc}
    # ${slogdSrc}
    ${testSrc}
)

target_include_directories(msnpureport_stest PRIVATE
    ${msnpureportInc}
    ${logDaemonInc}
    # ${slogdInc}
)

target_compile_definitions(msnpureport_stest PRIVATE
    APP_LOG_REPORT
    EP_MODE
    # IAM_MONITOR
    _LOG_UT_
    __IDE_UT
    PERMANENT_EXPORT
    PATH_ROOT="/tmp/msnpureport_st_UHD89ydwhq"
    CONF_PATH="${CMAKE_CURRENT_SOURCE_DIR}/stub/slog.conf"
    SLOG_CONF_FILE_PATH="/tmp/msnpureport_st_UHD89ydwhq/slog.conf"
    BBOX_DIR_MONITOR="/tmp/msnpureport_st_UHD89ydwhq/hisi_logs/"
    CORE_DEFAULT_PATH="/tmp/msnpureport_st_UHD89ydwhq/coredump/"
    SLOG_PATH="/tmp/msnpureport_st_UHD89ydwhq/slog"
    LLT_DEBUG
)

target_link_libraries(msnpureport_stest PRIVATE
    $<BUILD_INTERFACE:intf_llt_pub>
    $<BUILD_INTERFACE:mmpa_headers>
    $<BUILD_INTERFACE:slog_headers>
    $<BUILD_INTERFACE:adump_headers>
    c_sec
    mmpa
    -Wl,-rpath,${TOP_DIR}/output/llt/c_sec/lib
    -Wl,-rpath,${CMAKE_CURRENT_BINARY_DIR}/../../../../../../../../llt_gcc4.9.3-prefix/src/llt_gcc4.9.3-build/abl/mmpa
)

target_compile_options(msnpureport_stest PRIVATE
    -Werror
)

set_target_properties(msnpureport_stest
    PROPERTIES
    OUTPUT_NAME msnpureport_stest
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/
)

run_llt_test(
    TARGET msnpureport_stest
    TASK_NUM 1
)

###################################################################
set(INSTALL_BASE_DIR "")
set(INSTALL_INCLUDE_DIR include)
set(INSTALL_LIBRARY_DIR lib)
set(INSTALL_RUNTIME_DIR bin)
set(INSTALL_CONFIG_DIR  lib/cmake)

include(CMakePackageConfigHelpers)

install(TARGETS msnpureport_stest OPTIONAL
    LIBRARY OPTIONAL DESTINATION ${INSTALL_LIBRARY_DIR}
    ARCHIVE OPTIONAL DESTINATION ${INSTALL_LIBRARY_DIR}
)
