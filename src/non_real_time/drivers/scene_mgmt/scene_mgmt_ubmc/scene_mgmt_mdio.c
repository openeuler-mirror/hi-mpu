// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: mdio init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_mdio.h"

s32 scene_mgmt_mdio_add_reg(struct host_mdio_priv *settings, scene_mgmt_cmd_mdio_phy_reg *reg)
{
    if (settings->reg_num + 1 >= PHY_REG_MAX_NUM) {
        settings->status = -ENOSPC;
        return settings->status;
    }

    settings->regs[settings->reg_num++] = *(struct mdio_phy_reg *)(uintptr_t)reg;
    return 0;
}
