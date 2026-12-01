// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_IRQ_H_
#define _SCENE_MGMT_IRQ_H_

#include "scene_mgmt_comm.h"

s32 host_irq_init(struct scene_mgmt_priv *priv);
void host_irq_free(struct scene_mgmt_priv *priv);

#endif
