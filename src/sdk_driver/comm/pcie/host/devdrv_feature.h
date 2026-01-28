#ifndef __DEVDRV_FEATURE_H__
#define __DEVDRV_FEATURE_H__

#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/pci.h>

enum pcie_feature {
    DEVDRV_FEATURE_PCIE_PROTO_DIP,
    DEVDRV_FEATURE_S2S,
    DEVDRV_FEATURE_PCIE_SENTRY,
    DEVDRV_FEATURE_SRIOV,
    DEVDRV_FEATURE_AGENT_SMMU,
    DEVDRV_FEATURE_BYPASS_SMMU,
    DEVDRV_FEATURE_DUMP_PCIE_DFX,
    DEVDRV_FEATURE_TIME_COST_DFX,
    DEVDRV_FEATURE_SEC_COMM_L3,
    DEVDRV_FEATURE_DMA_COPY_SVA,
    DEVDRV_FEATURE_PCIE_LINK_INFO,
    DEVDRV_FEATURE_DMI,
    DEVDRV_FEATURE_LOAD_TEE_IMAGE,
    DEVDRV_FEATURE_MAX,     // Feature数量上限，用于数组边界检查
};

// Feature位图类型（u64支持64个Feature）
typedef u64 devdrv_feature_bitmap_t;

// Feature元数据（名称/描述，用于日志/调试）
struct devdrv_feature_meta {
    enum devdrv_feature feat;   // Feature枚举值
    const char *name;           // 简短名称
    const char *desc;           // 详细描述
};

// Feature管理上下文（全局单例，通用层管理）
struct devdrv_feature_mgr {
    struct mutex lock;                   // 并发保护锁
    const struct pcie_feature_meta *meta;// 全局元数据指针
    bool inited;                         // 初始化标记
};

/**
 * devdrv_feature_mgr_init - 初始化devdrv feature管理模块
 * 返回：0成功，负数错误码
 * 调用时机：驱动init阶段（probe前，如module_init）
 * 说明：初始化全局锁和元数据，标记模块为已初始化
 */
int devdrv_feature_mgr_init(void);

/**
 * devdrv_feature_mgr_fini - 销毁devdrv feature管理模块
 * 调用时机：驱动exit阶段（所有设备remove后，如module_exit）
 * 说明：释放锁资源，清除初始化标记，防止野指针
 */
void devdrv_feature_mgr_fini(void);

/**
 * devdrv_feature_check - 检查某Feature是否在bitmap中生效
 * @bitmap: Feature位图（存储硬件实际支持/使能的Feature）
 * @feat: 要检查的Feature枚举值
 * 返回：true=生效，false=未生效/枚举无效
 */
bool devdrv_feature_check(pcie_feature_bitmap_t bitmap, enum pcie_feature feat);

/**
 * devdrv_feature_set - 在bitmap中启用某Feature
 * @bitmap: 要修改的Feature位图（指针，需保证非空）
 * @feat: 要启用的Feature枚举值
 */
void devdrv_feature_set(pcie_feature_bitmap_t *bitmap, enum pcie_feature feat);

/**
 * devdrv_feature_clear - 在bitmap中禁用某Feature
 * @bitmap: 要修改的Feature位图（指针，需保证非空）
 * @feat: 要禁用的Feature枚举值
 */
void devdrv_feature_clear(pcie_feature_bitmap_t *bitmap, enum pcie_feature feat);

/**
 * devdrv_feature_bitmap_to_str - 将Feature位图转为可读字符串
 * @bitmap: Feature位图
 * @buf: 输出缓冲区（需保证非空，由调用者分配）
 * @buf_len: 缓冲区长度
 * 返回：指向buf的指针（方便链式调用），缓冲区不足返回空
 * 示例：bitmap包含DEVDRV_FEATURE_DMI/DEVDRV_FEATURE_SRIOV → buf输出"dmi, sriov"
 */
char *devdrv_feature_bitmap_to_str(pcie_feature_bitmap_t bitmap, char *buf, size_t buf_len);

/**
 * devdrv_feature_detect - 动态检测硬件实际支持的Feature（适配层接口）
 * @pdev: PCI设备实例（非空，硬件唯一标识）
 * @bitmap: 输出参数（指针，非空），填充动态检测后的Feature位图
 * 返回：0成功，负数错误码
 * 作用：检测硬件真实支持的Feature，修正Feature位图（静态→实际）
 */
int devdrv_feature_detect(struct pci_dev *pdev, devdrv_feature_bitmap_t *bitmap);

// 全局变量声明（单例）
extern struct pcie_feature_mgr g_pcie_feature_mgr;

#endif /* __DEVDRV_FEATURE_H__ */

