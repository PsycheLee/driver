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

#ifndef PBL_KERNEL_INTERFACE_H
#define PBL_KERNEL_INTERFACE_H

#include <linux/device.h>

/*
    UDA: unified device access
    phy_devid: Indicates the device that is added by uda_add_dev, it is a complete device,
               excluding devices split by mdev or sriov.
    udevid: unified device id, include davinci physical device, mia device and kunpeng device,
            phy_devid is equal to udevid
    devid: logical device id from the user view
*/


/* Method of the device prober */

enum uda_dev_hw {
    UDA_DAVINCI,
    UDA_KUNPENG,
    UDA_HW_MAX
};

enum uda_dev_object {
    UDA_ENTITY, /* Entity of the device */
    UDA_AGENT, /* Agent of the entity device */
    UDA_OBJECT_MAX
};

enum uda_dev_location {
    UDA_LOCAL, /* Local device, with all control capabilities of the SOC */
    UDA_NEAR, /* Near devices connected through buses such as PCIe and Ub, with partial control capabilities of SOC. */
    UDA_REMOTE, /* Remote device connected through the network cannot directly control the SOC. */
    UDA_LOCATION_MAX
};

enum uda_dev_prop {
    UDA_REAL, /* Indicates the device that is directly reported by the hardware, include phy device and sriov device */
    UDA_VIRTUAL, /* Indicates the virtual devices split from real device, use methods such as mdev. */
    UDA_REAL_SEC_EH, /* Indicates sriov device which need host do security Hardening */
    UDA_PROP_MAX
};

struct uda_dev_type {
    enum uda_dev_hw hw;
    enum uda_dev_object object;
    enum uda_dev_location location;
    enum uda_dev_prop prop;
};

#define UDA_INVALID_UDEVID 0xffffffff

struct uda_dev_para {
    u32 udevid; /* 0xffffffff, uda distribute devid, else use this devid if not conflict;
                  UDA_AGENT set existing devid; */
    struct device *dev;
};

struct uda_mia_dev_para {
    u32 phy_devid;
    u32 sub_devid;
};

static inline void uda_dev_type_pack(struct uda_dev_type *type,
    enum uda_dev_hw hw, enum uda_dev_object object, enum uda_dev_location location, enum uda_dev_prop prop)
{
    type->hw = hw;
    type->object = object;
    type->location = location;
    type->prop = prop;
}

static inline void uda_davinci_local_real_entity_type_pack(struct uda_dev_type *type)
{
    uda_dev_type_pack(type, UDA_DAVINCI, UDA_ENTITY, UDA_LOCAL, UDA_REAL);
}

static inline void uda_davinci_local_virtual_entity_type_pack(struct uda_dev_type *type)
{
    uda_dev_type_pack(type, UDA_DAVINCI, UDA_ENTITY, UDA_LOCAL, UDA_VIRTUAL);
}

static inline void uda_davinci_near_real_entity_type_pack(struct uda_dev_type *type)
{
    uda_dev_type_pack(type, UDA_DAVINCI, UDA_ENTITY, UDA_NEAR, UDA_REAL);
}

static inline void uda_davinci_local_real_agent_type_pack(struct uda_dev_type *type)
{
    uda_dev_type_pack(type, UDA_DAVINCI, UDA_AGENT, UDA_LOCAL, UDA_REAL);
}

static inline void uda_davinci_remote_real_entity_type_pack(struct uda_dev_type *type)
{
    uda_dev_type_pack(type, UDA_DAVINCI, UDA_ENTITY, UDA_REMOTE, UDA_REAL);
}

static inline void uda_dev_para_pack(struct uda_dev_para *para, u32 udevid, struct device *dev)
{
    para->udevid = udevid;
    para->dev = dev;
}

static inline void uda_mia_dev_para_pack(struct uda_mia_dev_para *mia_para, u32 phy_devid, u32 sub_devid)
{
    mia_para->phy_devid = phy_devid;
    mia_para->sub_devid = sub_devid;
}

int uda_add_dev(struct uda_dev_type *type, struct uda_dev_para *para, u32 *udevid); /* uda_dev_prop must be real */
int uda_add_mia_dev(struct uda_dev_type *type, struct uda_dev_para *para,
    struct uda_mia_dev_para *mia_para, u32 *udevid);
int uda_remove_dev(struct uda_dev_type *type, u32 udevid);

static inline int uda_add_davinci_dev(enum uda_dev_object object, enum uda_dev_location location,
    enum uda_dev_prop prop, u32 *udevid, struct device *dev)
{
    struct uda_dev_type type;
    struct uda_dev_para para;

    uda_dev_type_pack(&type, UDA_DAVINCI, object, location, prop);
    uda_dev_para_pack(&para, *udevid, dev);
    return uda_add_dev(&type, &para, udevid);
}

static inline int uda_remove_davinci_dev(enum uda_dev_object object, enum uda_dev_location location,
    enum uda_dev_prop prop, u32 udevid)
{
    struct uda_dev_type type;

    uda_dev_type_pack(&type, UDA_DAVINCI, object, location, prop);
    return uda_remove_dev(&type, udevid);
}

enum uda_dev_ctrl_cmd {
    UDA_CTRL_SUSPEND,
    UDA_CTRL_RESUME,
    UDA_CTRL_TO_MIA, /* sia dev mode to mia mode */
    UDA_CTRL_TO_SIA, /* mia dev mode to sia mode */
    UDA_CTRL_MIA_CHANGE, /* The computing power changes. */
    UDA_CTRL_MAX
};

int uda_dev_ctrl(u32 udevid, enum uda_dev_ctrl_cmd cmd);
int uda_dev_set_remote_udevid(u32 udevid, u32 remote_udevid);

/* Method of the device notifier */

enum uda_priority { /* high Priority to be notified first */
    UDA_PRI0 = 0, /* hign */
    UDA_PRI1 = 1,
    UDA_PRI2 = 2,
    UDA_PRI3 = 3, /* low */
    UDA_PRI_MAX
};

enum uda_notified_action {
    UDA_INIT, /* phy dev, mia dev */
    UDA_UNINIT, /* phy dev, mia dev */
    UDA_SUSPEND, /* phy dev */
    UDA_RESUME, /* phy dev */
    UDA_TO_MIA, /* phy dev */
    UDA_TO_SIA, /* phy dev */
    UDA_MIA_CHANGE, /* The computing power changes. mia dev */
    UDA_ACTION_MAX
};

typedef int (*uda_notify)(u32 udevid, enum uda_notified_action action);
static inline int uda_notifier_register(const char *notifier, struct uda_dev_type *type, enum uda_priority pri, uda_notify func) {return 0;};
static inline int uda_notifier_unregister(const char *notifier, struct uda_dev_type *type) {return 0;};

static inline struct device *uda_get_device(u32 udevid) {return 0;};
static inline struct device *uda_get_agent_device(u32 udevid) {return 0;};

/* Some modules do not separate the drivers of real devices and virtual devices.
   Therefore, simples methods are provided here. */
static inline int uda_real_virtual_notifier_register(const char *notifier, struct uda_dev_type *type,
    enum uda_priority pri, uda_notify func)
{
    int ret = uda_notifier_register(notifier, type, pri, func);
    if (ret == 0) {
        type->prop = UDA_VIRTUAL;
        ret = uda_notifier_register(notifier, type, pri, func);
        if (ret != 0) {
            type->prop = UDA_REAL;
            (void)uda_notifier_unregister(notifier, type);
        }
    }

    return ret;
}

static inline int uda_real_virtual_notifier_unregister(const char *notifier, struct uda_dev_type *type)
{
    int ret = uda_notifier_unregister(notifier, type);
    if (ret == 0) {
        type->prop = UDA_VIRTUAL;
        ret = uda_notifier_unregister(notifier, type);
    }

    return ret;
}

/* Method of the device probe or notifier */

static inline bool uda_is_phy_dev(u32 udevid) {return 0;}; /* Check whether the device is a physical device, not mia device. */

/* mia dev trans */
static inline int uda_udevid_to_mia_devid(u32 udevid, struct uda_mia_dev_para *mia_para) {return 0;};
static inline int uda_mia_devid_to_udevid(struct uda_mia_dev_para *mia_para, u32 *udevid) {return 0;};

static inline int uda_devid_to_udevid(u32 devid, u32 *udevid) {return 0;};

static inline bool uda_can_access_udevid(u32 udevid) {return 0;};
static inline bool uda_proc_can_access_udevid(int tgid, u32 udevid) {return 0;};

/* detected dev num, it is not related to whether the device is online */
static inline int uda_set_detected_phy_dev_num(u32 dev_num) {return 0;};
static inline u32 uda_get_detected_phy_dev_num(void) {return 0;};

static inline u32 uda_get_dev_num(void) {return 0;}; /* online phy dev num */
static inline u32 uda_get_mia_dev_num(void) {return 0;}; /* online mia dev num */

#endif

