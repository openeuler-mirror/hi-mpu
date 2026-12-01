// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is header file of cmd parse.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CMD_PARSE_H
#define HILINK_CMD_PARSE_H

#include "comm_knl_api.h"
#include "hilink_cmd_type.h"
#include "hilink_ubmc_api.h"

#define MAX_CMD_CNT 64

int hilink_cmd_process(hilink_cmd_in_s *data_in, hilink_out_s *data_out);

u32 cmd_normal_adapt_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_cdr_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_dpm_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_dumpreg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_eye_scan_four_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_eye_scan_full_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_fw_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_impedance_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_hilink_init_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_loopback_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_main_info_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_get_pn_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_set_pn_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_ds_powerdown_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_get_ds_power_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_prbs_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_rate_switch_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_read_reg_by_addr_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_read_reg_by_name_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_write_reg_by_addr_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_write_reg_by_name_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_lane_reset_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_mcu_reset_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_get_rxcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_set_rxcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_get_txcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_version_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_voltage_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_set_txcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_snr_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);
u32 cmd_ctrl_mode_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out);

#endif
