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
#include "securec.h"
#include <string.h>

int memcpy_s(void *dest, size_t dest_size, const void *src, size_t src_size)
{
    if (dest == NULL || src == NULL || src_size > dest_size) {
        return -1;
    }

    memcpy(dest, src, src_size);

    return 0;
}

int memset_s(void *dest, size_t dest_size, int val, size_t n)
{
    if (dest == NULL || n > dest_size) {
        return -1;
    }

    memset(dest, val, n);

    return 0;
}

int snprintf_s(char* strDest, size_t destMax, size_t count, const char* format, ...)
{
    return 0;
}

int memmove_s(void *dest, size_t destMax, const void *src, size_t count)
{
    return 0;
}

int strncpy_s(char *strDest, size_t destMax, const char *strSrc, size_t count)
{
    return 0;
}


int sscanf_s(const char* buffer, const char* format, ...)
{
    return 2;
}