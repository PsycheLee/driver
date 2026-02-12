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
#ifndef VCAST_VIRTMNG_INTERFACE_H
#define VCAST_VIRTMNG_INTERFACE_H

#include <linux/types.h>
#include <linux/mutex.h>

#include "vpc_kernel_interface.h"


#define VMNG_PDEV_MAX 48
#define VMNG_VDEV_MAX_PER_PDEV 17 /* 0: physical others: virtual */
#define VMNG_VF_MAX_PER_PF 12     /* 0: physical others: virtual */
#define VMNG_VDEV_FIRST_VFID 1
#define VMNG_VM_MAX 128

#define VMNG_AICORE_MAX_NUM 32
#define VMNG_NUMA_MAX_NUM   15

#define VMNGH_VM 1
#define VMNGH_CONTAINER 2

#define VMNG_PCIE_FLOW_H2D 0
#define VMNG_PCIE_FLOW_D2H 1
#define VMNG_NOT_SUPPORT_BW_CTRL (-1)
#define VMNG_BW_BANDWIDTH_RENEW_CNT 10

#define VMNG_BW_BANDWIDTH_CHECK_LEN 0x400   /* 1k */
#define VMNG_BW_BANDWIDTH_CHECK_WAIT_TIME 5 /* 5ms */
#define VMNG_BW_BANDWIDTH_CHECK_MAX_CNT 900 /* total:4.5s */

#define VMNG_BW_BANDWIDTH_CHECK_SLEEPABLE 0
#define VMNG_BW_BANDWIDTH_CHECK_NON_SLEEP 1

#define VMNG_BANDW_DUPLEX_PERCENTAGE 140
#define VMNG_BANDW_PERCENTAGE_BASE 100

/* Public Define */
enum vmng_vdev_status {
    VMNG_VDEV_STATUS_FREE = 0,
    VMNG_VDEV_STATUS_ALLOC,
    VMNG_VDEV_STATUS_CLIENT_INIT,
    VMNG_VDEV_STATUS_CLIENT_UNINIT,
    VMNG_VDEV_STATUS_REFRESH,
    VMNG_VDEV_STATUS_RESET,
    VMNG_VDEV_STATUS_MAX
};

enum vmng_client_type {
    VMNG_CLIENT_TYPE_DEVMNG = 0,
    VMNG_CLIENT_TYPE_HDC,
    VMNG_CLIENT_TYPE_DEVMM,
    VMNG_CLIENT_TYPE_TSDRV,
    VMNG_CLIENT_TYPE_DVPP,
    VMNG_CLIENT_TYPE_MAX
};

enum vmng_startup_flag_type {
    VMNG_STARTUP_UNPROBED = 0,
    VMNG_STARTUP_PROBED,
    VMNG_STARTUP_TOP_HALF_OK,
    VMNG_STARTUP_BOTTOM_HALF_OK
};

/* dtype for cloud v1 */
enum VMNG_TYPE {
    VMNG_TYPE_C1,
    VMNG_TYPE_C2,
    VMNG_TYPE_C4,
    VMNG_TYPE_C8,
    VMNG_TYPE_C16,
    VMNG_TYPE_MAX
};

/* dtype for cloud v2 */
enum VMNG_HW_TYPE {
    VMNG_HW_TYPE_C1,
    VMNG_HW_TYPE_C2,
    VMNG_HW_TYPE_C4,
    VMNG_HW_TYPE_C6,
    VMNG_HW_TYPE_C12,
    VMNG_HW_TYPE_C24,
    VMNG_HW_TYPE_MAX
};

/* dtype for mini v3 */
enum VMNG_HW_TYPE_EXTRA {
    VMNG_HW_TYPE_C1_4 = 10,
    VMNG_HW_TYPE_C2_4,
    VMNG_HW_TYPE_EXTRA_MAX
};


struct vmng_numa_address {
    u64 start;
    u64 end;
};

struct vmng_vdev_res_ele {
    unsigned long bitmap;
    u32 bitnum; /* bitmap vailed bit num */
};

struct vmng_vf_memory_info {
    u32 number;
    u64 size;
    struct vmng_vdev_res_ele numa_id;
    struct vmng_numa_address address[VMNG_NUMA_MAX_NUM];
};

struct vmng_stars_res_refresh {
    u32 aiv;
    u32 dsa;
    u32 rtsq;
    u32 cdqm;
    u32 topic_aicpu_slot;
    u32 host_ctrl_cpu;
    u32 device_aicpu;
    u32 host_aicpu;
    u32 jpegd;
    u32 jpege;
    u32 vpc;
    u32 vdec;
    u32 pngd;
    u32 venc;
};

struct vmng_stars_res_static {
    u32 aic;
    u32 c_core;
    u32 ffts;
    u32 sdma;
    u32 pcie_dma;
    u32 acsq;
    u32 event_id;
    u32 notify_id;
    u32 topic_ctrl_cpu_slot;
};

struct vmng_soc_res_base {
    u32 vf;
    u32 vfg_normal;
    u32 vfg_vip;
    u64 memory;
};

struct vmng_vf_group_refresh {
    u32 vfg_mode; /* 0:strick 1:relax */
    u64 token;
    u64 token_max;
    u64 task_timeout;
};

enum vmng_vf_group_type {
    VMNG_VF_GROUP_TYPE_NORMAL = 0, /* Need to apply for new star resources,add to an existing VFG */
    VMNG_VF_GROUP_TYPE_VIP,        /* Need to apply for new star resources,add to an empty VFG */
    VMNG_VF_GROUP_TYPE_SHARE,      /* Not need to apply for new star resources,share existing VFG */
    VMNG_VF_GROUP_TYPE_MAX
};

enum vmng_vf_group_mode {
    VMNG_VF_GROUP_MODE_STRICT = 0,
    VMNG_VF_GROUP_MODE_RELAX,
    VMNG_VF_GROUP_MODE_MAX
};

struct vmng_vf_group_info {
    u32 vfg_id; /* 0~5 */
    u32 vfg_type;
    struct vmng_vf_group_refresh vfg_refresh;
};

#define VMNG_VF_TEMP_NAME_LEN 16
struct vmng_vf_res_info {
    char name[VMNG_VF_TEMP_NAME_LEN];
    u32 status; /* enum vmng_vdev_status */
    u32 dev_id;
    u32 vfid;
    struct vmng_vf_memory_info memory;
    struct vmng_vf_group_info vfg;
    struct vmng_stars_res_refresh stars_refresh;
    struct vmng_stars_res_static stars_static;
};

struct vmng_soc_res_info {
    struct vmng_soc_res_base base;
    struct vmng_stars_res_refresh stars_refresh;
    struct vmng_stars_res_static stars_static;
};

struct vmng_soc_resource_enquire {
    struct vmng_vf_res_info each;
    struct vmng_soc_res_info remain;
    struct vmng_soc_res_info total;
    struct vmng_soc_res_info vfg;
};

struct vmng_soc_resource_refresh {
    u64 memory;
    struct vmng_stars_res_refresh stars_refresh;
};

#pragma pack(push)
#pragma pack (1)

typedef struct vf_id_info {
    u8 vf_id;
    u8 vfg_mode; /* 0:strict, 1:relax */
    u8 vfg_id; /* pool_id and vfg_id are the same */
    u8 vip;
    u32 reserved0;
    u64 token;
    u64 token_max;
    u64 task_timeout;
    u32 reserved[4];
} vf_id_info_t;

typedef struct vf_ac_info {
    u64 aiv_bitmap;
    u32 aic_bitmap;
    u32 c_core_bitmap;
    u32 dsa_bitmap;
    u32 ffts_bitmap;
    u32 sdma_bitmap;
    u32 pcie_dma_bitmap;
    u32 acsq_slice_bitmap; /* 128/16=8 0x1 meas 0-7 */
    u32 rtsq_slice_bitmap;
    u32 event_slice_bitmap;
    u32 notify_slice_bitmap;
    u32 cdq_slice_bitmap;
    u32 cmo_slice_bitmap;
    u32 reserved[3]; /* reserved space */
} vf_ac_info_t;

typedef struct vf_dvpp_info {
    u32 jpegd_bitmap;
    u32 jpege_bitmap;
    u32 vpc_bitmap;
    u32 vdec_bitmap;
    u32 pngd_bitmap;
    u32 venc_bitmap;
    u32 reserved[4];
} vf_dvpp_info_t;

typedef struct vf_cpu_info {
    u32 topic_aicpu_slot_bitmap;
    u32 topic_ctrl_cpu_slot_bitmap; /* host/device ctrl cpu/tscpu/dvpp cpu/data cpu */
    u32 host_ctrl_cpu_bitmap;
    u32 device_aicpu_bitmap;
    u64 host_aicpu_bitmap;
    u32 reserved[4];
} vf_cpu_info_t;

typedef struct vmng_vf_cfg {
    u32 capbility;
    vf_id_info_t id;   /* identity */
    vf_ac_info_t accelerator;
    vf_cpu_info_t cpu;
    vf_dvpp_info_t dvpp;
    u32 reserved[4];
} vmng_vf_cfg_t;

#pragma pack(pop)

struct vmng_vdev_ctrl {
    u32 status;
    u32 dev_id;
    u32 vfid;
    u32 vm_devid;
    u32 vm_id;
    u32 dtype;
    u32 core_num;
    u32 total_core_num;
    u64 ddr_size;
    u64 hbm_size;
    u64 mem_size;
    u64 bar0_size;
    u64 bar2_size;
    u64 bar4_size;
    vmng_vf_cfg_t vf_cfg;
};

struct vf_bandwidth_ctrl_remote {
    u64 flow_limit;
    u64 hostcpu_flow_cnt[2]; /* 0-H2D 1-D2H */
    u64 ctrlcpu_flow_cnt[2];
    u64 tscpu_flow_cnt[2];
    u64 pack_limit;
    u64 hostcpu_pack_cnt[2];
    u64 ctrlcpu_pack_cnt[2];
    u64 tscpu_pack_cnt[2];
    u64 reserved[2]; /* TS cache refresh must be 64byte aligned  */
};

struct vf_bandwidth_ctrl_local {
    u64 hostcpu_flow_cnt[2];
    u64 ctrlcpu_flow_cnt[2];
    u64 tscpu_flow_cnt[2];
    u64 hostcpu_pack_cnt[2];
    u64 ctrlcpu_pack_cnt[2];
    u64 tscpu_pack_cnt[2];
    u32 read_cnt;
    u32 write_cnt;
};

/* used for pcie bandwidth limit */
struct vmng_bandwith_ctrl {
    struct vf_bandwidth_ctrl_remote *io_base_bwctrl;
    u64 bandwidth;
    u64 packspeed;
    u64 flow_limit[VMNG_VDEV_MAX_PER_PDEV];
    u64 pack_limit[VMNG_VDEV_MAX_PER_PDEV];
    struct vf_bandwidth_ctrl_local local_data[VMNG_VDEV_MAX_PER_PDEV];
};

struct vmng_bandwidth_check_info {
    u32 dev_id;
    u32 vfid;
    u32 dir;
    u32 data_len;
    u32 node_cnt;
    u32 handle_mode;
};

struct vmngh_client_instance {
    void *priv;
    struct vmng_vdev_ctrl *dev_ctrl;
    struct mutex flag_mutex;
    enum vmng_client_type type;
    u32 flag;
    u32 vdev_type;
};

struct vmngh_bar_map {
    size_t offset;
    u64 paddr;
    size_t size;
};

struct vmngh_map_info {
    u64 num;
    struct vmngh_bar_map *map_info;
};

struct vmngh_client {
    enum vmng_client_type type;
    int (*get_map_info)(struct vmngh_client_instance *instance, struct vmngh_map_info *map_info);
    int (*put_map_info)(struct vmngh_client_instance *instance);
    int (*init_instance)(struct vmngh_client_instance *instance);
    int (*uninit_instance)(struct vmngh_client_instance *instance);
    int (*init_container_instance)(struct vmngh_client_instance *instance);
    int (*uninit_container_instance)(struct vmngh_client_instance *instance);
    int (*suspend)(struct vmngh_client_instance *instance);
};

static inline int vmngh_register_client(struct vmngh_client *client) {return 0;};

static inline int vmngh_unregister_client(struct vmngh_client *client) {return 0;};


static inline void *vmngh_get_vdavinci_by_id(uint32_t dev_id, uint32_t fid) {return 0;};

#endif
