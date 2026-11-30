// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_USB_H_
#define _SCENE_MGMT_USB_H_

#include "scene_mgmt_comm.h"

#define UHUB_REG_BASE           0x21000000
#define UHUB_REG_SIZE           0x10000
#define UHUB_LP1X3_CTRL         0x0034
#define UHUB_HOST32_2X1_CTRL    0x0038
#define UHUB_HOST22_2X1_CTRL    0x003C
#define UHUB_DEVICE32_2X1_CTRL  0x0040
#define UHUB_DEVICE22_2X1_CTRL  0x0044
#define UHUB_TODDR_2X1_CTRL     0x0048

s32 host_uhub_init(struct scene_mgmt_priv *priv);
void host_uhub_exit(struct scene_mgmt_priv *priv);
void host_uhub_dump(struct scene_mgmt_priv *priv);
#endif /* _SCENE_MGMT_USB_H_ */
