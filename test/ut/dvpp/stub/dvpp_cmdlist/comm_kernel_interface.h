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
#ifndef __DEVDRV_MSG_INTERFACE_H__
#define __DEVDRV_MSG_INTERFACE_H__

#define DEVDRV_DMA_WAIT_INTR 1
#define DEVDRV_HOST_PHY_MACH_FLAG 0

#include <linux/types.h>

struct devdrv_pci_dev_info {
    u8 bus_no;
    u8 device_no;
    u8 function_no;
};

enum devdrv_dma_direction {
    DEVDRV_DMA_HOST_TO_DEVICE = 0x0,
    DEVDRV_DMA_DEVICE_TO_HOST = 0x1
};
enum devdrv_dma_data_type {
    DEVDRV_DMA_DATA_COMMON = 0, /* used for IDE,vnic,file transfer,hdc low level service, have 1 dma channel */
    DEVDRV_DMA_DATA_PCIE_MSG,   /* used for non trans msg, admin msg, p2p msg, have 1 dma channel */
    DEVDRV_DMA_DATA_TRAFFIC,    /* used for devmm(online), hdc(offline), have the remaining part of dma channel */
    DEVDRV_DMA_DATA_TYPE_MAX
};
struct devdrv_dma_node {
    u64 src_addr;
    u64 dst_addr;
    u32 size;
    enum devdrv_dma_direction direction;
};

enum devdrv_addr_type {
    DEVDRV_ADDR_TS_DOORBELL = 0,
    DEVDRV_ADDR_TS_SRAM,
    DEVDRV_ADDR_TS_SQ_BASE,
    DEVDRV_ADDR_TEST_BASE,
    DEVDRV_ADDR_LOAD_RAM,
    DEVDRV_ADDR_HWTS,
    DEVDRV_ADDR_IMU_LOG_BASE,
    DEVDRV_ADDR_HDR_BASE, /* bbox history data record area */
    DEVDRV_ADDR_BBOX_BASE,
    DEVDRV_ADDR_REG_SRAM_BASE,
    DEVDRV_ADDR_TSDRV_RESV_BASE,
    DEVDRV_ADDR_DEVMNG_RESV_BASE,
    DEVDRV_ADDR_VF_BANDWIDTH_BASE,
    DEVDRV_ADDR_HBM_BASE,

    /* stars addr info */
    DEVDRV_ADDR_STARS_SQCQ_BASE,
    DEVDRV_ADDR_STARS_SQCQ_INTR_BASE,
    DEVDRV_ADDR_STARS_TOPIC_SCHED_BASE,
    DEVDRV_ADDR_STARS_TOPIC_SCHED_RES_MEM_BASE,
    DEVDRV_ADDR_STARS_CDQM_BASE,
    DEVDRV_ADDR_STARS_INTR_BASE,
    DEVDRV_ADDR_TS_SHARE_MEM,

    /* dvpp addr info */
    DEVDRV_ADDR_DVPP_BASE,
    DEVDRV_ADDR_TYPE_MAX
};


struct device_node {
	const char *name;
	const char *type;
	//phandle phandle;
	const char *full_name;
	//struct fwnode_handle fwnode;

	//struct	property *properties;
	//struct	property *deadprops;	/* removed properties */
	struct	device_node *parent;
	struct	device_node *child;
	struct	device_node *sibling;
	//struct	kobject kobj;
	unsigned long _flags;
	void	*data;

};

struct device {
	void		*platform_data;
	void	(*release)(struct device *dev);
};

static inline int devdrv_get_pci_dev_info(u32 devid, struct devdrv_pci_dev_info *dev_info) {return 0;}
static inline void hal_kernel_devdrv_dma_free_coherent(struct device * dev, size_t size, void * addr, dma_addr_t dma_addr) {}
static inline int devdrv_get_host_phy_mach_flag(u32 devid, u32 *host_flag) {return 0;};
#ifdef __cplusplus
extern "C" {
#endif
struct device *hal_kernel_devdrv_get_pci_dev_by_devid(u32 dev_id);
void *hal_kernel_devdrv_dma_zalloc_coherent(struct device * dev, size_t size, dma_addr_t * dma_addr, gfp_t gfp);
int hal_kernel_devdrv_dma_sync_link_copy_extend(u32 dev_id, enum devdrv_dma_data_type type, int wait_type,
    struct devdrv_dma_node * dma_node, u32 node_cnt);
#ifdef __cplusplus
}
#endif
static inline int devdrv_get_addr_info(u32 devid, enum devdrv_addr_type type, u32 index, u64 *addr, size_t *size) {return 0;}
static inline int devdrv_get_pfvf_id_by_devid(u32 dev_id, u32 *pf_id, u32 *vf_id) {return 0;}
#endif /* __DEVDRV_MSG_INT */
