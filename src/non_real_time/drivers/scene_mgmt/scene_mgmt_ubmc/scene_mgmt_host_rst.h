// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host 复位中断处理
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_HOST_RST_H_
#define _SCENE_MGMT_HOST_RST_H_

#include "scene_mgmt_comm.h"

s32 host_rst_init(struct scene_mgmt_priv *priv);
void host_rst_exit(struct scene_mgmt_priv *priv);

#endif
