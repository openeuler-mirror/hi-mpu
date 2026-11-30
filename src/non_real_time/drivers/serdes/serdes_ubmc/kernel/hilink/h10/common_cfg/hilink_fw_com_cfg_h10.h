// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of firmware common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_FW_COM_CFG_H10_H
#define HILINK_FW_COM_CFG_H10_H

#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

u32 hisds_adapt_ds_api_config_h10(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_stop_ds_fw_task_h10(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_init_adapt_h10(chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en);
u32 hisds_load_firmware_h10(const chip_info_s *chip_info);
u32 hisds_check_ds_fsm_done_h10(const chip_info_s *chip_info);
u32 hisds_continous_adapt_h10(chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en);
u32 hisds_set_fw_stop_api_h10(chip_info_s *chip_info, u32 ds_mask);

#endif
