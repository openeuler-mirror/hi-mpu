// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of firmware common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_FW_COM_CFG_H25_H
#define HILINK_FW_COM_CFG_H25_H

#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

#define H25_SRAM_START_ADDR 0x10000

extern u32 g_tx_sdpi_event_fsm_en[2]; /* 2: 2 lane at most */
extern u32 g_rx_sdpi_event_fsm_en[2]; /* 2: 2 lane at most */
extern u32 g_save_task_en_api[3]; /* 3: 0-ds0, 1-ds1, 2-cs */

u32 hisds_adapt_ds_api_config_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_load_firmware_h25(const chip_info_s *chip_info);
u32 hisds_adapt_cs_cont_api_config_h25(const chip_info_s *chip_info);
u32 hisds_init_adapt_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en);
u32 hisds_continous_adapt_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en);
u32 hisds_stop_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_dfx_flow_in_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_dfx_flow_out_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_ds_pin_disable_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_ds_stop_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_ds_start_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_ds_pin_enable_h25(const chip_info_s *chip_info, u32 ds_mask);

#endif
