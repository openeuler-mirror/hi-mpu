// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef  LVDS_HAL_H
#define  LVDS_HAL_H

#include <linux/types.h>
#include "comm_knl_api.h"

void hal_lvds_init(void *addr);
void hal_lvds_enable(void *addr);
void hal_lvds_disable(void *addr);
void hal_lvds_get_status(void *addr, bool *status);

#endif // ! LVDS_HAL_H
