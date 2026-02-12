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

#ifndef KA_BASE_PUB_H
#define KA_BASE_PUB_H

#include "ka_type.h"
#include "ka_common_pub.h"
#include "ka_list_pub.h"
#include "uaccess.h"
#include <linux/fs.h>
#include <linux/types.h>
#include <linux/device.h>

typedef long ka_ssize_t;
typedef struct file ka_file_t;
typedef struct cdev ka_cdev_t;

typedef unsigned long dev_t;

#define ka_gfp_t gfp_t
#define ka_dev_t dev_t

unsigned long long ka_base_simple_strtoull(const char *cp, char **endp, unsigned int base);
static inline unsigned long ka_base_simple_strtoul(const char *cp, char **endp, unsigned int base) {return 0;};
long ka_base_simple_strtol(const char *cp, char **endp, unsigned int base);
long long ka_base_simple_strtoll(const char *cp, char **endp, unsigned int base);
int ka_vsnprintf(char *buf, size_t size, const char *fmt, va_list args);
int ka_vscnprintf(char *buf, size_t size, const char *fmt, va_list args);
int ka_base_snprintf(char *buf, size_t size, const char *fmt, ...);
int ka_base_scnprintf(char *buf, size_t size, const char *fmt, ...);
int ka_base_sprintf(char *buf, const char *fmt, ...);
int ka_base_sscanf(const char *buf, const char *fmt, ...);

long ka_base_strncpy_from_user(char *dst, const char *src, long count);
long ka_base_strnlen_user(const char *str, long count);

#define ka_base_memcmp(cs, ct, count) memcmp(cs, ct, count)
#define ka_base_memset16(s, c, count) memset16(s, c, count)
#define ka_base_memset32(s, c, count) memset32(s, c, count)
#define ka_base_memset64(s, c, count) memset64(s, c, count)
#define ka_base_strchr(s, c) strchr(s, c)
#define ka_base_strchrnul(s, c) strchrnul(s, c)
#define ka_base_strcmp(cs, ct) strcmp(cs, ct)
#define ka_base_strlcat(dest, src, count) strlcat(dest, src, count)
#define ka_base_strlen(s) strlen(s)
#define ka_base_strncmp(cs, ct, count) strncmp(cs, ct, count)
#define ka_base_strnlen(s, count) strnlen(s, count)
#define ka_base_strrchr(s, c) strrchr(s, c)
#define ka_base_strsep(s, ct) strsep(s, ct)
#define ka_base_strstr(s1, s2) strstr(s1, s2)
#define ka_base_copy_from_user(to, from, n) copy_from_user(to, from, n)
#define ka_base_copy_to_user(to, from, n) copy_to_user(to, from, n)
#endif
