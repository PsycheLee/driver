#include <linux/string.h>
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/static_assert.h>
#include <linux/mutex.h>

#include "devdrv_feature.h"

struct pcie_feature_mgr g_pcie_feature_mgr; // 全局管理单例

// Feature元数据（通用层统一定义，所有硬件复用，与枚举一一对应）
static const struct devdrv_feature_meta g_devdrv_feature_meta[] = {
    [DEVDRV_FEATURE_PCIE_PROTO_DIP] = {
        .feat = DEVDRV_FEATURE_PCIE_PROTO_DIP,
        .name = "DEVDRV_FEATURE_PCIE_PROTO_DIP",
        .desc = "pcie_proto_dip"
    },
    [DEVDRV_FEATURE_S2S] = {
        .feat = DEVDRV_FEATURE_S2S,
        .name = "DEVDRV_FEATURE_S2S",
        .desc = "s2s"
    },
    [DEVDRV_FEATURE_PCIE_SENTRY] = {
        .feat = DEVDRV_FEATURE_PCIE_SENTRY,
        .name = "DEVDRV_FEATURE_PCIE_SENTRY",
        .desc = "pcie_sentry"
    },
    [DEVDRV_FEATURE_SRIOV] = {
        .feat = DEVDRV_FEATURE_SRIOV,
        .name = "DEVDRV_FEATURE_SRIOV",
        .desc = "sriov"
    },
    [DEVDRV_FEATURE_AGENT_SMMU] = {
        .feat = DEVDRV_FEATURE_AGENT_SMMU,
        .name = "DEVDRV_FEATURE_AGENT_SMMU",
        .desc = "agent_smmu"
    },
    [DEVDRV_FEATURE_BYPASS_SMMU] = {
        .feat = DEVDRV_FEATURE_BYPASS_SMMU,
        .name = "DEVDRV_FEATURE_BYPASS_SMMU",
        .desc = "bypass_smmu"
    },
    [DEVDRV_FEATURE_DUMP_PCIE_DFX] = {
        .feat = DEVDRV_FEATURE_DUMP_PCIE_DFX,
        .name = "DEVDRV_FEATURE_DUMP_PCIE_DFX",
        .desc = "dump_pcie_dfx"
    },
    [DEVDRV_FEATURE_TIME_COST_DFX] = {
        .feat = DEVDRV_FEATURE_TIME_COST_DFX,
        .name = "DEVDRV_FEATURE_TIME_COST_DFX",
        .desc = "time_cost_dfx"
    },
    [DEVDRV_FEATURE_SEC_COMM_L3] = {
        .feat = DEVDRV_FEATURE_SEC_COMM_L3,
        .name = "DEVDRV_FEATURE_SEC_COMM_L3",
        .desc = "sec_comm_l3"
    },
    [DEVDRV_FEATURE_DMA_COPY_SVA] = {
        .feat = DEVDRV_FEATURE_DMA_COPY_SVA,
        .name = "DEVDRV_FEATURE_DMA_COPY_SVA",
        .desc = "dma_copy_sva"
    },
    [DEVDRV_FEATURE_PCIE_LINK_INFO] = {
        .feat = DEVDRV_FEATURE_PCIE_LINK_INFO,
        .name = "DEVDRV_FEATURE_PCIE_LINK_INFO",
        .desc = "pcie_link_info"
    },
    [DEVDRV_FEATURE_DMI] = {
        .feat = DEVDRV_FEATURE_DMI,
        .name = "DEVDRV_FEATURE_DMI",
        .desc = "dmi"
    },
    [DEVDRV_FEATURE_LOAD_TEE_IMAGE] = {
        .feat = DEVDRV_FEATURE_LOAD_TEE_IMAGE,
        .name = "DEVDRV_FEATURE_LOAD_TEE_IMAGE",
        .desc = "load_tee_image"
    },
};

// 编译期断言：校验元数据与枚举长度一致，防止漏加/错加
static_assert(ARRAY_SIZE(g_devdrv_feature_meta) == DEVDRV_FEATURE_MAX,
              "devdrv feature meta table size mismatch with enum devdrv_feature");

int devdrv_feature_mgr_init(void) {
    if (g_devdrv_feature_mgr.inited) {
        pr_warn("devdrv Feature manager already inited\n");
        return -EBUSY;
    }

    mutex_init(&g_devdrv_feature_mgr.lock);  // 初始化并发锁
    g_devdrv_feature_mgr.meta = g_devdrv_feature_meta; // 绑定元数据
    g_devdrv_feature_mgr.inited = true;

    pr_info("devdrv Feature manager init success, total: %d\n", DEVDRV_FEATURE_MAX);
    return 0;
}

void devdrv_feature_mgr_fini(void) {
    if (!g_devdrv_feature_mgr.inited)
        return;

    mutex_destroy(&g_devdrv_feature_mgr.lock); // 销毁锁
    g_devdrv_feature_mgr.inited = false;
    g_devdrv_feature_mgr.meta = NULL;

    pr_info("devdrv Feature manager fini success\n");
}

bool devdrv_feature_check(devdrv_feature_bitmap_t bitmap, enum devdrv_feature feat) {
    if (feat >= PCIE_FEATURE_MAX) {
        pr_err("Invalid devdrv Feature: %d (max: %d)\n", feat, DEVDRV_FEATURE_MAX-1);
        return false;
    }
    return (bitmap & (1ULL << feat)) ? true : false;
}

void devdrv_feature_set(devdrv_feature_bitmap_t *bitmap, enum devdrv_feature feat) {
    if (!bitmap || feat >= PCIE_FEATURE_MAX) {
        pr_err("devdrv_feature_set: invalid param (bitmap=%p, feat=%d)\n", bitmap, feat);
        return;
    }

    *bitmap |= (1ULL << feat);
}

void devdrv_feature_clear(devdrv_feature_bitmap_t *bitmap, enum devdrv_feature feat) {
    if (!bitmap || feat >= PCIE_FEATURE_MAX) {
        pr_err("devdrv_feature_clear: invalid param (bitmap=%p, feat=%d)\n", bitmap, feat);
        return;
    }

    *bitmap &= ~(1ULL << feat);
}

char *devdrv_feature_bitmap_to_str(devdrv_feature_bitmap_t bitmap, char *buf, size_t buf_len) {
    if (!buf || buf_len <= 1) { // 至少留1字节存'\0'
        pr_err("devdrv_feature_bitmap_to_str: invalid buffer (buf=%p, len=%zu)\n", buf, buf_len);
        return NULL;
    }

    memset(buf, 0, buf_len);
    buf[0] = '\0';

    for (int i = 0; i < DEVDRV_FEATURE_MAX; i++) {
        if (devdrv_feature_check(bitmap, i)) {
            if (strlcat(buf, g_devdrv_feature_meta[i].name, buf_len) >= buf_len) {
                pr_warn("devdrv_feature_bitmap_to_str: buffer full, truncate\n");
                break;
            }
            if (i < PCIE_FEATURE_MAX - 1)
                strlcat(buf, ", ", buf_len);
        }
    }

    if (buf[0] == '\0')
        strlcat(buf, "none", buf_len); // 空位图友好展示

    return buf;
}

// 通用检测实现（适配层可根据硬件代扩展/重写）
int devdrv_feature_detect(struct pci_dev *pdev, devdrv_feature_bitmap_t *bitmap) {
    if (!pdev || !bitmap || !g_devdrv_feature_mgr.inited) {
        pr_err("devdrv_feature_detect: invalid param (pdev=%p, bitmap=%p, inited=%d)\n",
               pdev, bitmap, g_devdrv_feature_mgr.inited);
        return -EINVAL;
    }

    mutex_lock(&g_devdrv_feature_mgr.lock);
    // todo: detect
    mutex_unlock(&g_pcie_feature_mgr.lock);

    // 打印检测结果（带设备名，便于定位）
    char feat_buf[256];
    devdrv_feature_bitmap_to_str(*bitmap, feat_buf, sizeof(feat_buf));
    pr_info("PCIe Feature detect [GENERIC] for %s: %s\n", pci_name(pdev), feat_buf);
    return 0;
}

