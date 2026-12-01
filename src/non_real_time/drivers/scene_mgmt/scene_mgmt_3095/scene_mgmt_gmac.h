// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_GMAC_H_
#define _SCENE_MGMT_GMAC_H_

#include "scene_mgmt_comm.h"

#define HOST_GE0    2
#define HOST_GE1    3
#define MAX_HOST_GE_ID  3

s32 host_gmac_init(struct scene_mgmt_priv *priv);
void host_gmac_exit(struct scene_mgmt_priv *priv);
void host_gmac_service_task(struct scene_mgmt_priv *priv);
irqreturn_t host_gmac_ecc_irq_handle(s32 irq, void *data);
irqreturn_t host_gmac_mdio_0_irq_handle(s32 irq, void *data);
irqreturn_t host_gmac_mdio_1_irq_handle(s32 irq, void *data);

#endif
