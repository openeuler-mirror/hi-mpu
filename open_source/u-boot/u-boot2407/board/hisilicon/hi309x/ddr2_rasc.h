// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC RASC header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DDR_1712_RASC_H__
#define __DDR_1712_RASC_H__
#include "ddr2.h"
#include "ddr/rasc_reg_c_union_define.h"
#include "ddr/rasc_reg_reg_offset.h"

void ddrc_rasc_cfg_clr(void);
void ddrc_rasc_init(void);
#endif