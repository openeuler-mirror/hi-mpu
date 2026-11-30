// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_COMM_H_
#define _SCENE_MGMT_COMM_H_

#include <linux/bitfield.h>
#include <linux/miscdevice.h>
#include "comm_knl_api.h"
#include "sysctrl_csr_addr_define.h"
#include "host_sub_csr_addr_define.h"
#include "sysctrl.h"
#include "host_subsys.h"
#include "io_cfg_api.h"

#define DEV_SCENE_MGMT_KER_NAME               "scene_mgmt"
struct scene_mgmt_priv;

enum scene_mgmt_irq_name {
    HOST_IRQ_GMAC_ECC = 0,
    HOST_IRQ_MDIO_0,
    HOST_IRQ_MDIO_1,
    HOST_IRQ_GMAC2_TX,
    HOST_IRQ_GMAC2_RX,
    HOST_IRQ_GMAC2_ERR,
    HOST_IRQ_GMAC3_TX,
    HOST_IRQ_GMAC3_RX,
    HOST_IRQ_GMAC3_ERR,
    HOST_IRQ_SATA,
    HOST_IRQ_SERDES,
    HOST_IRQ_MAX,
};

struct scene_mgmt_irq_map_tag {
    enum scene_mgmt_irq_name name;
    u32 bypass_bit;
    irqreturn_t (*irq_proc)(s32 irq, void *priv); /* 中断处理函数 */
    u32 num; /* 中断号 */
};

struct host_irq_priv {
    struct scene_mgmt_irq_map_tag *irq_map;
    s32 irq_count;
};

struct host_gmac_priv {
    void __iomem *ge_virt_base;
    struct scene_mgmt_priv *priv;
};

struct host_sata_priv {
    u8 reserved;
};

struct host_usb_priv {
    u8 reserved;
};

struct host_gpu_priv {
    u32 gpu_num;
    spinlock_t gpu_lock;
    void __iomem *dp_base;
};

struct host_misc_priv {
    struct miscdevice miscdev;
    bool misc_registered;
    struct scene_mgmt_priv *priv;
};

struct host_wq_priv {
    struct workqueue_struct *workqueue;
    struct delayed_work service_task;
    struct scene_mgmt_priv *priv;
};

/* PCIE 场景配置 */
struct scene_mgmt_scene_tag {
    u32 host_type; /* 单主机 0, 双主机 1 */
    u32 scene_mode; /* BMC场景 0, 工控 1 */
    u32 h25_link_mode; /* X2: 0, X1: 1 */
};

struct module_init_map_tag {
    /* 若子模块初始化失败， 模块内部需要释放资源， 卸载时框架不会再调用exit函数
     * 框架仅在子模块初始化成功后，卸载时才会调用exit函数
     */
    s32 (*module_init_fun)(struct scene_mgmt_priv *priv);
    void (*module_exit_fun)(struct scene_mgmt_priv *priv);
    /* 当前定时任务中不允许实现IO等耗时操作
     * 避免阻塞定时任务主线程调度， 导致定时任务调度周期变长
     */
    void (*service_task_func)(struct scene_mgmt_priv *priv);
    void (*dfx_dump_func)(struct scene_mgmt_priv *priv);
    u32 bypass_bit;
    bool init_succ;
    char *module_name;
};

struct scene_mgmt_params {
    unsigned long irq_enable_bitmap;
    unsigned long bypass_bitmap;
    u32 scene_mode;
    u32 host_type;
    struct module_init_map_tag *module_map_list;
    u32 module_num;
    u32 h10_usage;
    u32 h25_usage;

    u32 h10_ssc;
    u32 h25_ssc;
};

struct scene_mgmt_priv {
    struct host_gmac_priv gmac_priv;
    struct host_sata_priv sata_priv;
    struct host_usb_priv usb_priv;
    struct host_gpu_priv gpu_priv;
    struct host_irq_priv irq_priv;
    struct host_misc_priv misc_priv;
    struct host_wq_priv wq_priv;

    struct platform_device *pdev;
    struct scene_mgmt_params params;
    const struct scene_mgmt_scene_tag *scene_map;
};

#define SCENE_MGMT_BYPASS_IRQ        BIT(0)
#define SCENE_MGMT_BYPASS_GMAC       BIT(1)
#define SCENE_MGMT_BYPASS_SATA       BIT(2)
#define SCENE_MGMT_BYPASS_USB        BIT(3)
#define SCENE_MGMT_BYPASS_GPU        BIT(4)
#define SCENE_MGMT_BYPASS_MISC       (BIT(5) | SCENE_MGMT_BYPASS_GPU) /* GPU 对 MISC 有依赖 */
#define SCENE_MGMT_BYPASS_WQ         (BIT(6) | SCENE_MGMT_BYPASS_GMAC) /* GMAC 对定时任务有依赖 */
#define SCENE_MGMT_BYPASS_SERDES     BIT(7)
#define SCENE_MGMT_BYPASS_SGPIO      (BIT(8) | SCENE_MGMT_BYPASS_SATA) /* SATA点灯对SGPIO有依赖 */

static inline bool scene_mgmt_is_bypass(struct scene_mgmt_priv *priv, u32 bypass_bit)
{
    return (priv->params.bypass_bitmap & bypass_bit) == bypass_bit;
}

bool scene_mgmt_irq_is_disabled(struct scene_mgmt_priv *priv, enum scene_mgmt_irq_name name);

#endif
