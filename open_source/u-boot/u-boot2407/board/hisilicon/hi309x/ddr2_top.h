// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC RASC header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DDR_1712_TOP_H__
#define __DDR_1712_TOP_H__

#include "ddr2.h"
#include "ddr/dmc_treg_c_union_define.h"
#include "ddr/dmc_treg_reg_offset.h"

void ddrc_top_init(void);
void ddrc_excep_dfx_init(void);
void ddrc_rmw_init(void);
void ddrc_dmc_mtx_wptr_clr(void);
#endif