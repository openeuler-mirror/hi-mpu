// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer ucmi Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef UCMI_BT_H
#define UCMI_BT_H

#define UCMI0_BT_MAX 16
#define UCMI1_BT_MAX 2

s32 ucmi_bt_init(bt_dev_s *bt_dev);
void ucmi_bt_deinit(bt_dev_s *bt_dev);

#endif