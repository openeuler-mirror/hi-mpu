// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer ESPI/LPC Driver interface.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef ESPI_LPC_BT_H
#define ESPI_LPC_BT_H

#define ESPI_LPC_BT_MAX 2

s32 espi_lpc_bt_init(bt_dev_s *bt_dev);
void espi_lpc_bt_deinit(bt_dev_s *bt_dev);

#endif