// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __GMAC_TIMER_H__
#define __GMAC_TIMER_H__

#include "gmac.h"

void gmac_rx_timer_close(void);
void gmac_rx_timer_init(void);
s32 gmac_delaywork_init(void);
void gmac_delaywork_remove(void);

#endif
