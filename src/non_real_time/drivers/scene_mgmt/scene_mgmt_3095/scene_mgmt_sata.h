// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_SATA_H_
#define _SCENE_MGMT_SATA_H_

#include "scene_mgmt_comm.h"

#define SRST_SATA_RX_OFF	9
#define SRST_SATA_RX_MSK	(0x3 << SRST_SATA_RX_OFF)
#define SRST_SATA_TX_OFF	11
#define SRST_SATA_TX_MSK	(0x3 << SRST_SATA_TX_OFF)
#define SRST_SATA_OOB_OFF	13
#define SRST_SATA_OOB_MSK	(0x1 << SRST_SATA_OOB_OFF)
#define SRST_SATA_AXI_OFF	14
#define SRST_SATA_AXI_MSK	(0x1 << SRST_SATA_AXI_OFF)
#define SRST_SATA_PEH_OFF	15
#define SRST_SATA_PEH_MSK	(0x1 << SRST_SATA_PEH_OFF)
#define SRST_SATA_AHB_OFF	16
#define SRST_SATA_AHB_MSK	(0x1 << SRST_SATA_AHB_OFF)

#define HOST_SATA_SRST_MSK      (SRST_SATA_RX_MSK | \
                                 SRST_SATA_TX_MSK | \
                                 SRST_SATA_OOB_MSK | \
                                 SRST_SATA_AXI_MSK | \
                                 SRST_SATA_PEH_MSK | \
                                 SRST_SATA_AHB_MSK)

#define HOST_SATA_SRST_WAIT     20

s32 host_sata_init(struct scene_mgmt_priv *priv);
void host_sata_exit(struct scene_mgmt_priv *priv);

#endif
