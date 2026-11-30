// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init serdes
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_SERDES_H_
#define _SCENE_MGMT_SERDES_H_

#include "scene_mgmt_comm.h"

irqreturn_t serdes_hilink10_ecc_irq_handle(s32 irq, void *data);
void serdes_hilink10_ecc_irq_enable(bool enabled);
void serdes_dump(struct scene_mgmt_priv *priv);

#endif
