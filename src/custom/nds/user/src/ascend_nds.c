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

#include <sys/mman.h>
#include <sys/time.h>
#include <linux/types.h>
#include <pthread.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>


#include "ascend_nds.h"
#include "ascend_nds_log.h"
#include "nds_common.h"


#define HUGE_PAGE_SIZE (64 * 1024)
#define MMAP_LIMIT (1024 * 1024 * 1024)
#define GGML_ASCEND_MAX_DEVICES 16 //max_dev
#define NDS_CDEV_PATH "/dev/" NDS_CHAR_DEV_NAME

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

// nds mmap buffer node struct
struct nds_mbuffer_node {
    void **vaddrs;
    size_t mmap_count;
    uint64_t n_addr;
    size_t length;
    int dev_id;
    bool has_reg;
    struct nds_mbuffer_node *next; // 指向下一个节点的指针
};

struct nds_mmap_buffer {
    int dev_id;
    int bdev_fd;
    int node_cnt;
    bool init_stat;
    struct nds_mbuffer_node *head;
    pthread_mutex_t lock; // 用于保持链表的互斥锁
};

struct x_addr {
    void *target_addr;
    size_t nbyte;
};

struct xfer_addr{
    int nr_xfer_addrs;
    struct x_addr x_addrs[1];
};

struct nds_io_para {
    const void *buf;
    off_t buf_offset;
    size_t nbyte;
};

static bool g_initialized = false;
static int g_device_count = 0;
static int g_running_count = 0;
static pthread_mutex_t g_running_lock = PTHREAD_MUTEX_INITIALIZER;
static struct nds_mmap_buffer *g_mbuffer;

static int nds_count_cdevs(void) {
    struct dirent *entry;
    DIR *dir;
    int count = 0;
    char *p;

    dir = opendir("/dev");
    if (!dir) {
        nds_err("opendir /dev");
        return -ENOENT;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, NDS_CHAR_DEV_NAME, 
                            strlen(NDS_CHAR_DEV_NAME)) != 0) {
            continue;
        }
        p = entry->d_name + strlen(NDS_CHAR_DEV_NAME);
        if (isdigit(*p)) {
            count++;
        }
    }

    closedir(dir);
    return count;
}


void free_nds_mbuffer(struct nds_mmap_buffer *buffer) {
    struct nds_mbuffer_node *current = buffer->head;
    struct nds_mbuffer_node *next;

    pthread_mutex_lock(&buffer->lock);
    while (current) {
        next = current->next;
        // For nodes that are not pinned, manual release is required
        free(current);
        current = next;
    }

    buffer->head = NULL;
    pthread_mutex_unlock(&buffer->lock);
}

int nds_uninit_inner(struct nds_mmap_buffer *mbuffer) {
    if (!mbuffer->init_stat)
        return 0;
    if (mbuffer->bdev_fd > 0)
        close(mbuffer->bdev_fd);

    free_nds_mbuffer(mbuffer);
    pthread_mutex_destroy(&mbuffer->lock);
    return 0;
}

int nds_uninit(int deviceID) {
    if (deviceID < 0 || deviceID >= g_device_count) {
        nds_err("nds_uninit: invalid deviceID %d\n", deviceID);
        return -EINVAL;
    }

    pthread_mutex_lock(&g_running_lock);
    struct nds_mmap_buffer *mbuffer = &g_mbuffer[deviceID];
    nds_uninit_inner(mbuffer);
    g_running_count--;

    if (g_running_count == 0) {
        free(g_mbuffer);
        g_mbuffer = NULL;
        g_initialized = false;
    }

    pthread_mutex_unlock(&g_running_lock);
    return 0;
}

int nds_init_inner(int dev_id, struct nds_mmap_buffer *mbuffer)
{
    /* 打开NDS dev */
    char *dev_path;
    if (mbuffer->init_stat) {
        return 0;
    }

    dev_path = (char *)calloc(1, strlen(NDS_CDEV_PATH) + 4);
    if (!dev_path) {
        nds_err("failed to malloc dev_path\n");
        return -ENOMEM;
    }

    sprintf(dev_path, "%s%d", NDS_CDEV_PATH, dev_id);
    mbuffer->bdev_fd = open(dev_path, O_RDWR);
    if (mbuffer->bdev_fd == -1) {
        free(dev_path);
        return -ENODEV;
    }

    mbuffer->head = NULL;
    pthread_mutex_init(&mbuffer->lock, NULL);
    mbuffer->init_stat = true;

    free(dev_path);

    return 0;
}

// must be called under g_running_lock
static inline int nds_global_metadata_init(void) {
    int i;
    if (g_initialized) return 0;

    g_device_count = nds_count_cdevs();
    if (g_device_count == 0) {
        nds_err("No NDS devices found\n");
        return -ENODEV;
    }
    g_mbuffer = (struct nds_mmap_buffer *)calloc((unsigned int)g_device_count, sizeof(struct nds_mmap_buffer));
    if (!g_mbuffer) {
        nds_err("failed to malloc g_mbuffer\n");
        return -ENOMEM;
    }

    for (i = 0; i < g_device_count; i++) {
        g_mbuffer[i].init_stat = false;
        g_mbuffer[i].dev_id = i;
    }

    g_initialized = true;
    return 0;
}

int nds_init(int deviceID) {
    struct nds_mmap_buffer *mbuffer;
    int ret;

    pthread_mutex_lock(&g_running_lock);
    ret = nds_global_metadata_init();
    if (ret) {
        pthread_mutex_unlock(&g_running_lock);
        return ret;
    }

    mbuffer = &g_mbuffer[deviceID];
    ret = nds_init_inner(deviceID, mbuffer);
    if (ret) {
        pthread_mutex_unlock(&g_running_lock);
        return ret;
    }
    g_running_count++;
    pthread_mutex_unlock(&g_running_lock);

    return 0;
}

int insert_nds_mbuffer_node(struct nds_mmap_buffer *mbuffer, struct nds_mbuffer_node *new_node) {
    if (!new_node) {
        nds_err("%s: new_node is NULL\n", __func__);
        return -1;
    }

    pthread_mutex_lock(&mbuffer->lock);
    new_node->next = mbuffer->head;
    mbuffer->head = new_node;
    pthread_mutex_unlock(&mbuffer->lock);
    return 0;
}

struct nds_mbuffer_node *find_nds_mbuffer_node(struct nds_mmap_buffer *mbuffer, uint64_t n_addr, uint64_t len) {
    struct nds_mbuffer_node *current = mbuffer->head;
    while (current) {
        if (current->n_addr <= n_addr && ((current->n_addr + current->length) >= (n_addr + len))) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int delete_nds_mbuffer_node(struct nds_mmap_buffer *mbuffer, struct nds_mbuffer_node *node) {
    struct nds_mbuffer_node *current = mbuffer->head;
    struct nds_mbuffer_node *previous = NULL;

    pthread_mutex_lock(&mbuffer->lock);
    while (current) {
        if (current->n_addr == node->n_addr) {
            if (previous) {
                previous->next = current->next;
            } else {
                mbuffer->head = current->next;
            }
            pthread_mutex_unlock(&mbuffer->lock);
            return 0;
        }
        previous = current;
        current = current->next;
    }
    pthread_mutex_unlock(&mbuffer->lock);
    return -1;
}

int nds_regmem_inner(struct nds_mmap_buffer *mbuffer, uint64_t n_addr, uint64_t c_addr, size_t len) {
    struct nds_ioctl_map param;
    int ret;

    if (!mbuffer->init_stat) {
        return -1;
    }

    param.n_vaddr = n_addr;
    param.c_vaddr = c_addr;
    param.c_size = len;
    param.n_size = len;
    param.dev_id = mbuffer->dev_id;
    ret = ioctl(mbuffer->bdev_fd, NDS_IOCTL_MAP, &param);

    return ret;
}

int nds_regmem(struct nds_fileid fid, const void *addr, size_t len) {
    struct nds_mmap_buffer *mb = &g_mbuffer[fid.deviceID];
    struct nds_mbuffer_node *node;
    size_t i, ret = 0;
    uint64_t to_mmap, cur_mmap, has_mmaped;

    if (!mb->init_stat) {
        nds_err("%s: mbuffer is not initialized\n", __func__);
        return -1;
    }

    if (len % HUGE_PAGE_SIZE != 0 && len > 0) {
        nds_err("%s: length is not aligned to huge page size\n", __func__);
        return -EINVAL;
    }

    node = (struct nds_mbuffer_node *)calloc(1, sizeof(struct nds_mbuffer_node));
    if (!node) {
        nds_err("%s: malloc node failed\n", __func__);
        return -1;
    }

    node->vaddrs = NULL;
    node->length = len;
    node->dev_id = fid.deviceID;
    node->n_addr = (uint64_t)addr;

    node->mmap_count = (len + MMAP_LIMIT - 1) / MMAP_LIMIT;
    node->vaddrs = (void **)calloc(node->mmap_count, sizeof(void *));
    if (node->vaddrs == NULL) {
        nds_err("%s: malloc node->vaddrs failed\n", __func__);
        free(node);
        return -ENOMEM;
    }

    to_mmap = len;
    has_mmaped = 0;
    i = 0;
    while (to_mmap > 0) {
        cur_mmap = to_mmap > MMAP_LIMIT ? MMAP_LIMIT : to_mmap;
        node->vaddrs[i] = mmap(node->vaddrs[i],
                               cur_mmap,
                               PROT_READ|PROT_WRITE,
                               MAP_SHARED,
                               mb->bdev_fd,
                               0);
        if (node->vaddrs[i] == MAP_FAILED) {
            nds_err("%s: node->vaddrs mmap fail\n", __func__);
            free(node->vaddrs);
            free(node);
            return -ENOMEM;
        }

        ret = nds_regmem_inner(mb, (uint64_t)node->n_addr + has_mmaped, 
                                (uint64_t)node->vaddrs[i], cur_mmap);
        if (ret) {
            nds_err("%s: node->vaddrs nds_regmem_inner fail\n", __func__);
            free(node->vaddrs);
            free(node);
            return ret;
        }

        has_mmaped += cur_mmap;
        to_mmap -= cur_mmap;
        i++;
    }

    node->has_reg = 1;
    insert_nds_mbuffer_node(mb, node);

    return 0;
}

int nds_unregmem_inner(struct nds_mmap_buffer *mbuffer, uint64_t n_addr, uint64_t c_addr, size_t len) {
    struct nds_ioctl_map param;
    int ret;

    if(!mbuffer->init_stat) {
        return -1;
    }

    param.n_vaddr = n_addr;
    param.c_vaddr = c_addr;
    param.c_size = len;
    param.n_size = len;
    param.dev_id = mbuffer->dev_id;

    ret = ioctl(mbuffer->bdev_fd, NDS_IOCTL_UNMAP, &param);

    return ret;
}

int nds_unregmem(struct nds_fileid fid, const void *addr, size_t len) {
    struct nds_mbuffer_node *node;
    struct nds_mmap_buffer *mb = &g_mbuffer[fid.deviceID];
    size_t i, ret = 0;
    uint64_t has_unmapped, to_unmap, cur_unmap;

    node = find_nds_mbuffer_node(mb, (uint64_t)addr, len);
    if (node == NULL) {
        nds_err("%s: node is not found fail\n", __func__);
        return -EINVAL;
    }

    if (node->length != len || !node->has_reg) {
        nds_err("%s: node is not match or has not reg\n", __func__);
        return -EINVAL;
    }

    ret = delete_nds_mbuffer_node(mb, node);
    if (ret) {
        nds_err("%s: delete_nds_mbuffer_node fail! not found the map\n", __func__);
        return -EINVAL;
    }

    has_unmapped = 0;
    to_unmap = len;
    i = 0;
    while (to_unmap > 0) {
        cur_unmap = to_unmap > MMAP_LIMIT ? MMAP_LIMIT : to_unmap;
        ret = nds_unregmem_inner(mb, (uint64_t)node->n_addr + has_unmapped,
                                 (uint64_t)node->vaddrs[i], cur_unmap);
        if (ret) {
            nds_err("%s: node->vaddrs nds_unregmem_inner fail\n", __func__);
            return ret;
        }

        ret = munmap(node->vaddrs[i], cur_unmap);
        if (ret) {
            nds_err("%s: node->vaddrs munmap fail\n", __func__);
            return ret;
        }

        has_unmapped += cur_unmap;
        to_unmap -= cur_unmap;
        i++;
    }

    free(node);
    return ret;
}

int nds_close(struct nds_fileid fid) {
    return close(fid.fd);
}

struct xfer_addr *nds_xfer_addr(struct nds_fileid fid, struct nds_io_para io_param){
    struct nds_mmap_buffer *_local_mbuffer = &g_mbuffer[fid.deviceID];
    struct nds_mbuffer_node *node;
    struct xfer_addr *addr;
    uint32_t start, end, count;
    uint64_t offset_in_page;
    uint64_t nbyte_per_iter;
    uint64_t nbyte_left = io_param.nbyte;
    uint32_t i;

    node = find_nds_mbuffer_node(_local_mbuffer, (uint64_t)io_param.buf, io_param.nbyte);

    if (!node) {
        nds_err("%s: node is not found fail\n", __func__);
        return NULL;
    }

    if (!node->has_reg) {
        nds_err("%s: node is not match or has not reg\n", __func__);
        return NULL;
    }
    
    if ((io_param.nbyte + io_param.buf_offset) > node->length) {
        nds_err("%s: Read/Write out of range 0, nbyte is %lu, buf_offset is %lu, length is %lu\n",
                __func__, io_param.nbyte, io_param.buf_offset, node->length);
        return NULL;
    }

    start = io_param.buf_offset / MMAP_LIMIT;
    end = (io_param.buf_offset + io_param.nbyte - 1) / MMAP_LIMIT;
    count = end - start + 1;

    addr = (struct xfer_addr *)calloc(1, sizeof(struct x_addr) * (count - 1 ) + sizeof(struct xfer_addr));
    addr->nr_xfer_addrs = 0;

    if ((start + count) > node->mmap_count || 
        end > node->mmap_count || count > node->mmap_count) {
        nds_err("%s: Write out of range 1\n", __func__);
        return NULL;
    }

    for (i = start; i <= end; i++) {
        if (i == start) {
            offset_in_page = io_param.buf_offset % MMAP_LIMIT;
            if (count > 1)
                nbyte_per_iter = MMAP_LIMIT - offset_in_page;
            else
                nbyte_per_iter = nbyte_left;
            addr->x_addrs[addr->nr_xfer_addrs++] = (struct x_addr){
                .target_addr = (void*)((uint64_t)node->vaddrs[i] + offset_in_page),
                .nbyte = nbyte_per_iter
            };
        }
        else if (i == end) {
            addr->x_addrs[addr->nr_xfer_addrs++] = (struct x_addr){
                .target_addr = node->vaddrs[i],
                .nbyte = (io_param.buf_offset + io_param.nbyte - 1) % MMAP_LIMIT + 1
            };
            nbyte_per_iter = addr->x_addrs[addr->nr_xfer_addrs - 1].nbyte;
        } else{
            addr->x_addrs[addr->nr_xfer_addrs++] = (struct x_addr){
                .target_addr = node->vaddrs[i],
                .nbyte = MMAP_LIMIT
            };
            nbyte_per_iter = addr->x_addrs[addr->nr_xfer_addrs - 1].nbyte;
        }
        nbyte_left -= nbyte_per_iter;
    }
    if (nbyte_left != 0 || (size_t)addr->nr_xfer_addrs != count) {
        nds_err("%s: nds_write error !\n", __func__);
        return NULL;
    }

    return addr;
}

ssize_t nds_read(struct nds_fileid fid, void *buf, off_t buf_offset, size_t nbyte, off_t f_offset){
    struct xfer_addr *xfer_addr;
    ssize_t nbyte_per_iter;
    ssize_t nbyte_total = 0;
    ssize_t ret, i;
    void *target_addr;
    
    xfer_addr = nds_xfer_addr(fid, (struct nds_io_para){
                                            .buf = buf,
                                            .buf_offset = (uint64_t)buf_offset,
                                            .nbyte = (uint64_t)nbyte
                                        });

    if (xfer_addr == NULL) {
        nds_err("%s: nds_read pread error: xfer_addr is null\n", __func__);
        return -1;
    }

    for (i = 0; i < xfer_addr->nr_xfer_addrs; i++){
        target_addr = xfer_addr->x_addrs[i].target_addr;
        nbyte_per_iter = xfer_addr->x_addrs[i].nbyte;
        ret = pread(fid.fd, target_addr, nbyte_per_iter, f_offset + nbyte_total);

        if (ret <= 0) {
            nds_err("%s: nds_read pread error: ret is %ld, to_read is %ld\n", __func__, ret, nbyte_per_iter);
            return ret;
        }

        nbyte_total += ret;
    }
    return nbyte_total;
}

ssize_t nds_write(struct nds_fileid fid, void *buf, off_t buf_offset, size_t nbyte, off_t f_offset) {
    struct xfer_addr *xfer_addr;
    ssize_t nbyte_per_iter;
    ssize_t nbyte_total = 0;
    void *target_addr;
    ssize_t ret;
    int i;

    xfer_addr = nds_xfer_addr(fid, (struct nds_io_para){
                                            .buf = buf,
                                            .buf_offset = (uint64_t)buf_offset,
                                            .nbyte = (uint64_t)nbyte
                                        });
    if (xfer_addr == NULL) {
        nds_err("%s: nds_read pread error: xfer_addr is null\n", __func__);
        return -1;
    }

    for (i = 0;i < xfer_addr->nr_xfer_addrs; i++){
        target_addr = xfer_addr->x_addrs[i].target_addr;
        nbyte_per_iter = xfer_addr->x_addrs[i].nbyte;
        ret = pwrite(fid.fd, target_addr, nbyte_per_iter, f_offset + nbyte_total);

        if (ret <= 0) {
            nds_err("%s: nds_read pread error: ret is %ld\n", __func__, ret);
            return ret;
        }

        nbyte_total += ret;
    }

    free(xfer_addr);

    return nbyte_total;
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */