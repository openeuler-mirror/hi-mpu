// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host sgpio
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef SCENE_MGMT_SGPIO_H
#define SCENE_MGMT_SGPIO_H

#include "scene_mgmt_comm.h"

#define SRST_SGPIO_OFF		6
#define SRST_SGPIO_MSK		(0x1 << SRST_SGPIO_OFF)

#define HOST_SGPIO_SRST_WAIT     20

s32 host_sgpio_init(struct scene_mgmt_priv *priv);
void host_sgpio_exit(struct scene_mgmt_priv *priv);

#endif
