// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: mdio init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_MDIO_H_
#define _SCENE_MGMT_MDIO_H_

#include "scene_mgmt_ubmc_usr_api.h"
#include "scene_mgmt_comm.h"

s32 scene_mgmt_mdio_add_reg(struct host_mdio_priv *settings, scene_mgmt_cmd_mdio_phy_reg *reg);

#endif
