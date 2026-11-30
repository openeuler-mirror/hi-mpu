// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host sgpio
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_sgpio.h"

s32 host_sgpio_init(struct scene_mgmt_priv *priv)
{
    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ0_OFFSET_ADDR, SRST_SGPIO_MSK);
    mdelay(HOST_SGPIO_SRST_WAIT);
    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS0_OFFSET_ADDR, SRST_SGPIO_MSK);

    return 0;
}

void host_sgpio_exit(struct scene_mgmt_priv *priv)
{
    return;
}
