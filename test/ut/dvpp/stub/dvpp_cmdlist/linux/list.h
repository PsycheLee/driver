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
#ifndef _LINUX_LIST_H
#define _LINUX_LIST_H

#include "types.h"
#define LIST_POISON2  ((void *) 0x200)

//struct list_head list;

#define list_for_each_entry(pos, head, member)                \
    for ((pos) = (pos);    \
        (pos) != (pos);                    \
        (pos) = pos)

static inline void hlist_del(struct hlist_node *n)
{
}

static inline void list_del_init(struct list_head *entry)
{
}

static inline void INIT_HLIST_NODE(struct hlist_node *h) 
{
        h->next = NULL;
        h->pprev = NULL;
}


static inline void hlist_del_init(struct hlist_node *n)
{
}

static inline void hlist_add_head(struct hlist_node *n, struct hlist_head *h)
{
}

static inline void INIT_LIST_HEAD(struct list_head *list)
{
	// WRITE_ONCE(list->next, list);
	// WRITE_ONCE(list->prev, list);
}

static inline void list_add_tail(struct list_head *new_node, struct list_head *head)
{
	// __list_add(new_node, head->prev, head);
}

static inline int list_empty(const struct list_head *head)
{
    return 0;
}

#define HLIST_HEAD_INIT { .first = NULL }
#define HLIST_HEAD(name) struct hlist_head name = {  .first = NULL }
#define INIT_HLIST_HEAD(ptr) ((ptr)->first = NULL)

#undef osal_offsetof
#ifdef __compiler_offsetof
#define osal_offsetof(TYPE, MEMBER) __compiler_offsetof(TYPE, MEMBER)
#else
#define osal_offsetof(TYPE, MEMBER) ((int)(unsigned long)&((TYPE *)0)->MEMBER)
#endif


#define container_of(ptr, type, member) ({          \
    const __typeof__(((type *)0)->member) *mptr = (ptr);    \
    (type *)((uintptr_t)mptr - osal_offsetof(type, member)); })


#define hlist_entry(ptr, type, member) container_of(ptr,type,member)

#define hlist_entry_safe(ptr, type, member) \
        ({ typeof(ptr) ____ptr = (ptr); \
           ____ptr ? hlist_entry(____ptr, type, member) : NULL; \
        })


#define hlist_for_each_entry_safe(pos, n, head, member)                 \
        for (pos = hlist_entry_safe((head)->first, typeof(*pos), member);\
             pos && ({ n = pos->member.next; 1; });                     \
             pos = hlist_entry_safe(n, typeof(*pos), member))

#define hlist_for_each_entry(pos, head, member)                \
    for ((pos) = (pos);    \
        (pos) != (pos);                    \
        (pos) = pos)

#endif
