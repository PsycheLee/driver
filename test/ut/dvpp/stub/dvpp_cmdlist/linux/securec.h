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

#ifndef __SECUREC_H__
#define __SECUREC_H__

#include <stdarg.h>
#include "securectype.h"

#define SECUREC_HAVE_ERRNO_H 1

/* EINVAL ERANGE may defined in errno.h */
#if SECUREC_HAVE_ERRNO_H
#include <errno.h>
#endif

#ifndef errno_t
typedef int errno_t;
#endif

/* success */
#ifndef EOK
#define EOK (0)
#endif

#define SECUREC_API extern

#ifdef __cplusplus
extern "C" {
#endif

SECUREC_API errno_t memset_s(void *dest, size_t destMax, int c, size_t count);

SECUREC_API errno_t memmove_s(void *dest, size_t destMax, const void *src, size_t count);

SECUREC_API errno_t memcpy_s(void *dest, size_t destMax, const void *src, size_t count);

SECUREC_API errno_t strcpy_s(char *strDest, size_t destMax, const char *strSrc);

SECUREC_API errno_t strncpy_s(char *strDest, size_t destMax, const char *strSrc, size_t count);

SECUREC_API errno_t strcat_s(char *strDest, size_t destMax, const char *strSrc);

SECUREC_API errno_t strncat_s(char *strDest, size_t destMax, const char *strSrc, size_t count);

SECUREC_API int vsprintf_s(char *strDest, size_t destMax, const char *format,
                            va_list argList) SECUREC_ATTRIBUTE(3, 0);

SECUREC_API int sprintf_s(char *strDest, size_t destMax, const char *format, ...) SECUREC_ATTRIBUTE(3, 4);

SECUREC_API int vsnprintf_s(char *strDest, size_t destMax, size_t count, const char *format,
                            va_list argList) SECUREC_ATTRIBUTE(4, 0);

SECUREC_API int snprintf_s(char *strDest, size_t destMax, size_t count, const char *format,
                            ...) SECUREC_ATTRIBUTE(4, 5);

SECUREC_API int scanf_s(const char *format, ...);

SECUREC_API int vscanf_s(const char *format, va_list argList);

SECUREC_API int sscanf_s(const char *buffer, const char *format, ...);

SECUREC_API int vsscanf_s(const char *buffer, const char *format, va_list argList);

SECUREC_API char *strtok_s(char *strToken, const char *strDelimit, char **context);

#define memset_sp   memset_s

#define memcpy_sp   memcpy_s

#define strncat_sp  strncat_s

#define strcat_sp   strcat_s

#define strncpy_sp  strncpy_s

#define strcpy_sp   strcpy_s

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __SECUREC_H__ */

