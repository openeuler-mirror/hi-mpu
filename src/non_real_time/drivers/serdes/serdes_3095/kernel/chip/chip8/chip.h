// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define the chip basic handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CHIP_H
#define HILINK_CHIP_H


#include "hilink_api.h"
#include "hilink_common_type.h"

#define SOFTWARE_VERSION 20250925
#define CHIP_SUB_VERSION 8.0
/* system clk */
#define CHIP_SYSTEM_CLK_KHZ 600000U
#define GET_CMP_VAL(a, b)  (((a) << 8) | (b))

/* According to the definition of the macro multiplexing relationship table,
   macros will be multiplexed into different protocols in different working modes. */
typedef enum {
    WORK_MODE_0 = 0,
    WORK_MODE_1,
    WORK_MODE_2,
    WORK_MODE_3,
    WORK_MODE_4,
    WORK_MODE_5,
    WORK_MODE_6,
    WORK_MODE_END,
} chip_work_mode_e;

typedef struct {
    u32 ss_refclk_cfg;
    u32 cs_refclk_dirsel_cfg;
} hilink_macro_clock_route_s;
void chip_set_chip_num(u32 chip_num);
u32 chip_get_chip_num(void);
hilink_use_mode_e chip_serdes_get_cur_mode(u32 macro_id);
u32 chip_serdes_macro_init_pre_cfg(const chip_info_s *chip_info, hilink_macro_init_s *macro_init_info);
u32 chip_pma_power_up(chip_info_s *chip_info, hilink_macro_init_s *macro_init_info);
void *chip_get_serdes_info(u32 chip_id);
u32 chip_apb_interface_mode_h10(const chip_info_s *chip_info, serdes_sync_e sync_type);
u32 chip_serdes_mux_mode_check(u32 macro_id, u32 use_mode);
u32 hilink_eth_mode_verify(u32 usemode);
u32 hilink_sata_mode_verify(u32 usemode);
u32 hilink_usb_mode_verify(u32 usemode);

#endif /* HILINK_CHIP_H */
