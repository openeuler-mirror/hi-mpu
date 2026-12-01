// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _CAN_DRV_DFX_H__
#define _CAN_DRV_DFX_H__

void mttcan_dump_reg(const struct net_device *ndev);
void mttcan_print_revision(const struct net_device *ndev);
void mttcan_dump_dts_info(const struct mttcan_config *cfg);

#endif
