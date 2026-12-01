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
#include "scene_mgmt_ubmc_usr_api.h"

#define DEV_SCENE_MGMT_KER_NAME               "scene_mgmt"
struct scene_mgmt_priv;

#define PHY_REG_MAX_NUM 50

struct scene_mgmt_irq_map_tag {
    const char* name;
    irqreturn_t (*irq_proc)(s32 irq, void *priv); /* 中断处理函数 */
    void (*irq_enable)(bool enabled); /* 开关中断 */
    u32 num; /* 中断号 */
};

struct host_irq_priv {
    struct scene_mgmt_irq_map_tag *irq_map;
    u32 irq_count;
    struct scene_mgmt_priv *priv;
};

struct host_misc_priv {
    struct miscdevice miscdev;
    bool misc_registered;
    struct scene_mgmt_priv *priv;
};

struct mdio_phy_reg {
    u16 ext1;
    u16 ext2;
    u16 reg_addr;
    u16 value;
    u16 mask;
    u16 rsv;
};

struct host_mdio_priv {
    s32 status;
    u32 mdio_id;
    u32 phy_addr;
    u32 identifier;
    u32 reg_num;
    struct mdio_phy_reg regs[PHY_REG_MAX_NUM];
};

struct host_wq_priv {
    struct workqueue_struct *workqueue;
    struct delayed_work service_task;
    struct scene_mgmt_priv *priv;
};

struct host_x_reset_priv {
    u32 host_type;
    const char* dev_name;
    bool destroyed;

    struct work_struct rst_work; /* task for pcie rst */
    struct work_struct drst_work; /* task for pcie drst */
    struct host_reset_priv *hrst_priv;
};

struct host_reset_priv {
    struct host_x_reset_priv host0_priv;
    struct host_x_reset_priv host1_priv;

    struct workqueue_struct *reset_wq;
    struct scene_mgmt_priv *priv;
};

struct module_init_map_tag {
    s32 (*module_init_fun)(struct scene_mgmt_priv *priv);
    void (*module_exit_fun)(struct scene_mgmt_priv *priv);
    const char *module_name;
};

struct module_dfx_map_tag {
    void (*dfx_dump)(struct scene_mgmt_priv *priv);
    const char *module_name;
};

struct scene_mgmt_params {
    u32 h10_usage;
    u32 h25_usage;
    u32 scene_mode;
    u32 host_type;

    const struct module_init_map_tag *module_map_list;
    u32 module_num;
};

struct scene_mgmt_priv {
    struct host_irq_priv irq_priv;
    struct host_misc_priv misc_priv;
    struct host_reset_priv host_rst_priv;
    struct host_mdio_priv mdio_priv[2];

    struct scene_mgmt_params params;

    struct platform_device *pdev;
};

static inline void scene_mgmt_show_params(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *params = &priv->params;

    LOG(LOG_PRINT, "host mode: %u, scene mode: %u", scene_mgmt_get_host_type(), scene_mgmt_get_scene_mode());
    LOG(LOG_PRINT, "h10_usage: %u, h25_usage: %u", params->h10_usage, params->h25_usage);

    LOG(LOG_PRINT, "host0 reseted: %u", scene_mgmt_get_host0_reset_done());
    LOG(LOG_PRINT, "host1 reseted: %u", scene_mgmt_get_host1_reset_done());
}


#endif
