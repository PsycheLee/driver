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
#ifndef _KA_COMPILER_H
#define _KA_COMPILER_H

#include "ka_barrier_pub.h"
#ifndef __has_attribute
# define __has_attribute(x) __GCC4_has_attribute_##x
# define __GCC4_has_attribute___error__           1
#endif

/*
 * Optional: only supported since clang >= 14.0
 *
 *   gcc: https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html#index-error-function-attribute
 */
#if __has_attribute(__error__)
# define __ka_compiletime_error(msg)       __attribute__((__error__(msg)))
#else
# define __ka_compiletime_error(msg)
#endif

#ifdef __OPTIMIZE__
# define __ka_compiletime_assert(condition, msg, prefix, suffix)		\
	do {								\
		extern void prefix ## suffix(void) __ka_compiletime_error(msg); \
		if (!(condition))					\
			prefix ## suffix();				\
	} while (0)
#else
# define __ka_compiletime_assert(condition, msg, prefix, suffix) do { } while (0)
#endif

#define _ka_compiletime_assert(condition, msg, prefix, suffix) \
	__ka_compiletime_assert(condition, msg, prefix, suffix)


#define ka_compiletime_assert(condition, msg) \
	_ka_compiletime_assert(condition, msg, __ka_compiletime_assert_, __COUNTER__)

/**
 * BUILD_BUG_ON_MSG - break compile if a condition is true & emit supplied
 *		      error message.
 * @condition: the condition which the compiler should know is false.
 *
 * See BUILD_BUG_ON for description.
 */
#ifdef __CHECKER__
#define KA_BUILD_BUG_ON_MSG(cond, msg) (0)
#define KA_BUILD_BUG_ON(condition) (0)
#else
#define KA_BUILD_BUG_ON_MSG(cond, msg) ka_compiletime_assert(!(cond), msg)
#define KA_BUILD_BUG_ON(condition) BUILD_BUG_ON_MSG(condition, "BUILD_BUG_ON failed: " #condition)
#endif

/* Optimization barrier */
#ifndef ka_barrier
#ifdef __ECC
/* Intel ECC compiler doesn't support gcc specific asm stmts.
 * It uses intrinsics to do the equivalent things.
 */
#define ka_barrier() __memory_barrier()
#else
/* The "volatile" is due to gcc bugs */
# define ka_barrier() __asm__ __volatile__("": : :"memory")
#endif /* end of __ECC*/
#endif /* end of barrier */

#endif
