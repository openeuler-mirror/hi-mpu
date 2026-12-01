// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_sata.h"

s32 host_sata_init(struct scene_mgmt_priv *priv)
{
    LOG(LOG_INFO, "host sata init start!");

    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ0_OFFSET_ADDR, HOST_SATA_SRST_MSK);
    mdelay(HOST_SATA_SRST_WAIT);
    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS0_OFFSET_ADDR, HOST_SATA_SRST_MSK);

    LOG(LOG_INFO, "host sata init complete!");
    return 0;
}

void host_sata_exit(struct scene_mgmt_priv *priv)
{
    /* 无需清除配置 */
    return;
}
