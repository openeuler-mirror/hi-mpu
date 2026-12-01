// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_COMMON_CFG_H25_H
#define HILINK_COMMON_CFG_H25_H

#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

typedef struct {
    u8 vga1_gain;
    u8 eq1_lfboost;
    u8 eq2_lfboost;
    u8 eq1_hfboost;
    u8 eq2_hfboost;
    u8 eq1_sqch;
    u8 eq2_sqch;
} h25_serdes_ctle_s;

u32 hisds_set_mcu_reset_h25(const chip_info_s *chip_info, serdes_reset_type_e reset_type);
u32 hisds_get_ds_num_h25(const chip_info_s *chip_info, u32 *ds_num);
u32 hisds_get_rx_dfe_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_rx_dfe_h25(const chip_info_s *chip_info, const hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_get_rx_ctle_h25(const chip_info_s *chip_info, h25_serdes_ctle_s *ctle_cfg);
u32 hisds_set_rx_ctle_h25(const chip_info_s *chip_info, h25_serdes_ctle_s *ctle_cfg);
u32 hisds_power_mode_switch_h25(const chip_info_s *chip_info, u32 target_power_mode);

#endif
