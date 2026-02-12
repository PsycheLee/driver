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
#ifndef KA_DFX_PUB_H
#define KA_DFX_PUB_H

#include <linux/printk.h>

#define KERN_CRIT	KERN_SOH "2"	/* critical conditions */
#define KERN_ERR	KERN_SOH "3"	/* error conditions */
#define KERN_WARNING	KERN_SOH "4"	/* warning conditions */
#define KERN_NOTICE	KERN_SOH "5"	/* normal but significant condition */
#define KERN_INFO	KERN_SOH "6"	/* informational */
#define KERN_DEBUG	KERN_SOH "7"	/* debug-level messages */

#define LOGLEVEL_CRIT		2	/* critical conditions */
#define LOGLEVEL_ERR		3	/* error conditions */
#define LOGLEVEL_WARNING	4	/* warning conditions */
#define LOGLEVEL_NOTICE		5	/* normal but significant condition */
#define LOGLEVEL_INFO		6	/* informational */
#define LOGLEVEL_DEBUG		7	/* debug-level messages */

#define KA_KERN_CRIT            KERN_CRIT     /* critical conditions */
#define KA_KERN_ERR             KERN_ERR     /* error conditions */
#define KA_KERN_WARNING         KERN_WARNING     /* warning conditions */
#define KA_KERN_NOTICE          KERN_NOTICE     /* normal but significant condition */
#define KA_KERN_INFO            KERN_INFO     /* informational */
#define KA_KERN_DEBUG           KERN_DEBUG     /* debug-level messages */

#define KA_LOGLEVEL_CRIT        LOGLEVEL_CRIT       /* critical conditions */
#define KA_LOGLEVEL_ERR         LOGLEVEL_ERR        /* error conditions */
#define KA_LOGLEVEL_WARNING     LOGLEVEL_WARNING    /* warning conditions */
#define KA_LOGLEVEL_NOTICE      LOGLEVEL_NOTICE     /* normal but significant condition */
#define KA_LOGLEVEL_INFO        LOGLEVEL_INFO       /* informational */
#define KA_LOGLEVEL_DEBUG       LOGLEVEL_DEBUG      /* debug-level messages */

#define ka_dfx_pr_debug  pr_debug
#define ka_dfx_printk printk
int ka_dfx_vprintk_emit(int facility, int level, const char *fmt, va_list args);
#endif
