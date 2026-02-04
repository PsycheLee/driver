/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026-2026. All rights reserved.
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

#ifndef __ASCEND_NDS_H__
#define __ASCEND_NDS_H__

#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

struct nds_fileid {
    int fd;       // file descriptor, must be open with O_DIRECT flag
    int deviceID; // device ID
};

/**
 * @ingroup AscendNDS
 * @brief Initialize NDS for a specified device
 *
 * This function initializes the NDS runtime environment
 * for the specified device.
 *
 * @param deviceID [IN]  NDS device ID
 *
 * @retval 0            The function is successfully executed.
 * @retval OtherValues  Failure
 */
int nds_init(int deviceID);


/**
 * @ingroup AscendNDS
 * @brief Uninitialize NDS for a specified device
 *
 * This function uninitializes the NDS runtime environment
 * for the specified device.
 *
 * @param deviceID [IN]  NDS device ID
 *
 * @retval 0            The function is successfully executed.
 * @retval OtherValues  Failure
 */
int nds_uninit(int deviceID);

/**
 * @ingroup AscendNDS
 * @brief Register npu memory for NDS
 *
 * This function registers a npu memory region
 * for subsequent NDS operations.
 *
 * @param fid    [IN]  NDS identifier
 * @param addr  [IN]  NPU memory address
 * @param len   [IN]  Length of the memory region
 *
 * @retval 0            The function is successfully executed.
 * @retval OtherValues  Failure
 */

int nds_regmem(struct nds_fileid fid, const void *addr, size_t len);

/**
 * @ingroup AscendNDS
 * @brief Unregister NPU memory for NDS
 *
 * This function unregisters a previously registered
 * npu memory region.
 *
 * @param fid    [IN]  NDS identifier
 * @param addr  [IN]  NPU memory address
 * @param len   [IN]  Length of the memory region
 *
 * @retval 0            The function is successfully executed.
 * @retval OtherValues  Failure
 */
int nds_unregmem(struct nds_fileid fid, const void *addr, size_t len);

/**
 * @ingroup AscendNDS
 * @brief Read data from a file directly
 *
 * This function reads data from the specified file offset
 * into the npu buffer directly.
 *
 * @param fid         [IN]   NDS file identifier
 * @param buf        [IN]   NPU buffer registered by nds_regmem
 * @param buf_offset [IN]   Offset within the gpu buffer
 * @param nbyte      [IN]   Number of bytes to read
 * @param f_offset   [IN]   File offset
 *
 * @retval >=0            Number of bytes read.
 * @retval OtherValues    Failure
 */

ssize_t nds_read(struct nds_fileid fid, void *buf, off_t buf_offset, size_t nbyte, off_t f_offset);

/**
 * @ingroup AscendNDS
 * @brief Write data to a file directly
 *
 * This function writes data from the npu buffer to 
 * the specified file offset directly.
 *
 * @param fid         [IN]   NDS file identifier
 * @param buf        [IN]   NPU buffer registered by nds_regmem
 * @param buf_offset [IN]   Offset within the gpu buffer
 * @param nbyte      [IN]   Number of bytes to write
 * @param f_offset   [IN]   File offset
 *
 * @retval >=0            Number of bytes written.
 * @retval OtherValues    Failure
 */
ssize_t nds_write(struct nds_fileid fid, void *buf, off_t buf_offset, size_t nbyte, off_t f_offset);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
