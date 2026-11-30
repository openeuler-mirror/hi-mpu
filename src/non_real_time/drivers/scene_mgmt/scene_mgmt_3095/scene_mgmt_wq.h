// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: scheduled task for scene_mgmt
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_WORKQUEUE_H_
#define _SCENE_MGMT_WORKQUEUE_H_

#include "scene_mgmt_comm.h"

s32 host_wq_init(struct scene_mgmt_priv *priv);
void host_wq_exit(struct scene_mgmt_priv *priv);

#endif
