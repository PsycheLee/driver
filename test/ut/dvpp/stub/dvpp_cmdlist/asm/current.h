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
#ifndef __ASM_CURRENT_H
#define __ASM_CURRENT_H

struct task_struct {
    int tgid;
    int pid;
    void *mm;
    struct task_struct *group_leader;
};
static struct task_struct *get_current(void)
{
        return (void *)0;
}
#define current get_current()

#endif /* __ASM_CURRENT_H */
