// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef HIBMC_LVDS_H
#define HIBMC_LVDS_H
int drv_lvds_init_addr(void);
void drv_lvds_module_init(void);
void drv_lvds_module_exit(void);
#endif