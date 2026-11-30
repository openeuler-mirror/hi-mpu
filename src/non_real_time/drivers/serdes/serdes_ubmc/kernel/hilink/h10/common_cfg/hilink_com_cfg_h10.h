// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_COMMON_CFG_H10_H
#define HILINK_COMMON_CFG_H10_H

#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

#define MEMORY_CHECK_ERR_VALUE 0xA5A5A5A5

typedef struct {
    u8 boost1;
    u8 boost2;
    u8 gain1;
} h10_serdes_ctle_s;

u32 hisds_get_ds_num_h10(const chip_info_s *chip_info, u32 *ds_num);
u32 hisds_set_mcu_reset_h10(const chip_info_s *chip_info, serdes_reset_type_e reset_type);
u32 hisds_get_rx_ctle_h10(const chip_info_s *chip_info, h10_serdes_ctle_s *ctle_cfg);
u32 hisds_set_rx_ctle_h10(const chip_info_s *chip_info, const h10_serdes_ctle_s *ctle_cfg);
u32 hisds_get_rx_dfe_h10(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_rx_dfe_h10(const chip_info_s *chip_info, const hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_power_mode_switch_h10(const chip_info_s *chip_info, u32 target_power_mode, u32 ds_mask);
u32 hisds_get_adc_result_h10(const chip_info_s *chip_info, hilink_adc_para_s *pst_adc_para, u32 *adc_value);

#endif
