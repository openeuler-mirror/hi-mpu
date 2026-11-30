// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDR_1712_MBT_ALGO_H__
#define __DDR_1712_MBT_ALGO_H__
#include "ddr2.h"

s32 dram2_mbt_algo_rw(void);
s32 dram2_mbt_algo_march_ic(void);
s32 dram2_mbt_algo_mscan(void);
s32 dram2_mbt_algo_addr_prbs(void);
s32 dram2_mbt_algo_data_prbs(void);
s32 dram2_mbt_algo_march_c(void);
s32 dram2_mbt_algo_march_g(void);
s32 dram2_mbt_algo_butterfly(void);
s32 dram2_mbt_algo_surround(void);
s32 dram2_mbt_algo_march_raw(void);
s32 dram2_mbt_algo_march_sl(void);
s32 dram2_mbt_algo_march_ss(void);
s32 dram2_mbt_algo_march_la(void);
s32 dram2_mbt_algo_march_u(void);
s32 dram2_mbt_algo_march_lr(void);
s32 dram2_mbt_algo_march_sr(void);
s32 dram2_mbt_algo_checkboard(void);
s32 dram2_mbt_algo_3step(void);
s32 dram2_mbt_algo_prbs(void);
s32 dram2_mbt_self_chk(void);
s32 dram2_mbist_memclr(void);
s32 dram2_mbist_rd(void);
#endif