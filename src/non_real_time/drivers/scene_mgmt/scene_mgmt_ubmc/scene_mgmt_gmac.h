// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_GMAC_H_
#define _SCENE_MGMT_GMAC_H_

#include "scene_mgmt_comm.h"

irqreturn_t host_gmac_ecc_irq_handle(s32 irq, void *data);
void host_gmac_ecc_irq_enable(bool enabled);
void host_gmac_dump(struct scene_mgmt_priv *priv);

#endif
