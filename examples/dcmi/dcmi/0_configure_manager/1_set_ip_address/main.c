/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "dcmi_interface_api.h"
#define NPU_OK (0)

void init_address(struct dcmi_ip_addr *ip, struct dcmi_ip_addr *mask)
{
    // ip地址192.168.3.200仅用作示例，以实际配置IP地址为准。
    ip->u_addr.ip4[0] = 0xc8;
    ip->u_addr.ip4[1] = 0x03;
    ip->u_addr.ip4[2] = 0xa8;
    ip->u_addr.ip4[3] = 0xc0;
    ip->ip_type = DCMI_IPADDR_TYPE_V4;

    // 此掩码仅用作示例，以实际配置掩码为准。
    mask->u_addr.ip4[0] = 0;
    mask->u_addr.ip4[1] = 0xff;
    mask->u_addr.ip4[2] = 0xff;
    mask->u_addr.ip4[3] = 0xff;
    mask->ip_type = DCMI_IPADDR_TYPE_V4;
}

int print_address(struct dcmi_ip_addr *ip, struct dcmi_ip_addr *mask)
{
    int ret;
    char ip_str[16] = {0};
    char mask_str[16] = {0};

    ret = snprintf_s(ip_str, sizeof(ip_str), sizeof(ip_str)-1, "%hhu.%hhu.%hhu.%hhu",
        ip->u_addr.ip4[0], ip->u_addr.ip4[1],
        ip->u_addr.ip4[2], ip->u_addr.ip4[3]);
    if (ret < 0) {
        printf("snprintf_s ip_str failed\n");
        return ret;
    }

    ret = snprintf_s(mask_str, sizeof(mask_str), sizeof(mask_str)-1, "%hhu.%hhu.%hhu.%hhu",
        mask->u_addr.ip4[0], mask->u_addr.ip4[1],
        mask->u_addr.ip4[2], mask->u_addr.ip4[3]);
    if (ret < 0) {
        printf("snprintf_s mask_str failed\n");
        return ret;
    }

    printf("ip address:%s, mask address:%s\n", ip_str, mask_str);
}

int main(int argc, char **argv)
{
    int ret;
    int card_count = 0;
    int card_id_list[MAX_CARD_NUM] = {0};
    int device_id = 0;
    int port_id = 0;

    struct dcmi_ip_addr ip_address = {0};
    struct dcmi_ip_addr ip_mask_address = {0};
    struct dcmi_ip_addr new_ip_address = {0};
    struct dcmi_ip_addr new_ip_mask_address = {0};

    init_address(&ip_address, &ip_mask_address);

    ret = dcmi_init();
    if (ret != NPU_OK) {
        printf("Failed to init dcmi.\n");
        return ret;
    }
    ret = dcmi_get_card_num_list(&card_count, card_id_list, MAX_CARD_NUM);
    if (ret != NPU_OK) {
        printf("Failed to get card number.\n");
        return ret;
    }
    printf("card count is %d \n", card_count);
    ret = dcmi_set_device_ip(card_id_list[0], device_id, DCMI_ROCE_PORT, port_id, &ip_address, &ip_mask_address);
    if (ret != NPU_OK) {
        printf("Failed to set device ip. ret=%d\n", ret);
        return ret;
    }

    sleep(2);

    ret = dcmi_get_device_ip(card_id_list[0], device_id, DCMI_ROCE_PORT, port_id, &new_ip_address, &new_ip_mask_address);
    if (ret != NPU_OK) {
        printf("Failed to get device ip. ret=%d\n", ret);
        if(ret == -8255) {
            printf("该设备不支持\n");
        }
        return ret;
    }

    return print_address(&new_ip_address, &new_ip_mask_address);
}