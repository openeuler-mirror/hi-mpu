// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is define hilink serdes virtual architecture.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"

static void *g_hilink_function[HILINK_SERDES_MODEL_END][FUNC_ID_NUM] = {
    {
        [FUNC_ID_DUMP_SDS_REG] = hisds_dump_sds_reg_h10,
        [FUNC_ID_4P_EYE_SCAN] = hisds_get_4p_eye_diagram_h10,
        [FUNC_ID_FULL_EYE_SCAN] = hisds_get_full_eye_diagram_h10,
        [FUNC_ID_MACRO_STEP_INIT] = hisds_macro_step_init_h10,
        [FUNC_ID_GET_LOOPBACK] = hisds_get_loopback_h10,
        [FUNC_ID_SET_LOOPBACK] = hisds_set_loopback_h10,
        [FUNC_ID_SET_DS_POWERDOWN] = hisds_set_ds_powerdown_h10,
        [FUNC_ID_GET_PRBS_STATUS] = hisds_get_prbs_status_h10,
        [FUNC_ID_GET_PRBS] = hisds_get_prbs_h10,
        [FUNC_ID_SET_PRBS] = hisds_set_prbs_h10,
        [FUNC_ID_LANE_RESET] = hisds_lane_reset_h10,
        [FUNC_ID_GET_RX_CTLE] = hisds_get_rx_ctle_api_h10,
        [FUNC_ID_SET_RX_CTLE] = hisds_set_rx_ctle_api_h10,
        [FUNC_ID_GET_RX_DFE] = hisds_get_rx_dfe_api_h10,
        [FUNC_ID_SET_RX_DFE] = hisds_set_rx_dfe_api_h10,
        [FUNC_ID_SET_TX_FIR] = hisds_set_tx_fir_api_h10,
        [FUNC_ID_GET_TX_FIR] = hisds_get_tx_fir_api_h10,
        [FUNC_ID_SET_TX_SWING] = hisds_set_tx_swing_h10,
        [FUNC_ID_GET_TX_SWING] = hisds_get_tx_swing_h10,
        [FUNC_ID_GET_PN] = hisds_get_pn_h10,
        [FUNC_ID_SET_PN] = hisds_set_pn_h10,
        [FUNC_ID_CONTROL_MODE_SWITCH] = hisds_ctrl_mode_switch_h10,
        [FUNC_ID_GET_FW_VERSION] = hisds_get_fw_version_h10,
        [FUNC_ID_ADAPT_NORMAL] = hisds_normal_adapt_h10,
        [FUNC_ID_GET_MAININFO] = hisds_get_maininfo_h10,
        [FUNC_ID_HEALTH_DETECT] = hisds_get_health_detect_info_h10,
        [FUNC_ID_GET_DPM] = hisds_get_dpm_h10,
    },
    {
        [FUNC_ID_DUMP_SDS_REG] = hisds_dump_sds_reg_h25,
        [FUNC_ID_4P_EYE_SCAN] = hisds_get_4p_eye_diagram_h25,
        [FUNC_ID_FULL_EYE_SCAN] = hisds_get_full_eye_diagram_h25,
        [FUNC_ID_MACRO_STEP_INIT] = hisds_macro_step_init_h25,
        [FUNC_ID_GET_LOOPBACK] = hisds_get_loopback_h25,
        [FUNC_ID_SET_LOOPBACK] = hisds_set_loopback_h25,
        [FUNC_ID_SET_DS_POWERDOWN] = hisds_set_ds_powerdown_h25,
        [FUNC_ID_GET_PRBS_STATUS] = hisds_get_prbs_status_h25,
        [FUNC_ID_GET_PRBS] = hisds_get_prbs_h25,
        [FUNC_ID_SET_PRBS] = hisds_set_prbs_h25,
        [FUNC_ID_LANE_RESET] = hisds_lane_reset_h25,
        [FUNC_ID_GET_RX_CTLE] = hisds_get_rx_ctle_api_h25,
        [FUNC_ID_SET_RX_CTLE] = hisds_set_rx_ctle_api_h25,
        [FUNC_ID_GET_RX_DFE] = hisds_get_rx_dfe_api_h25,
        [FUNC_ID_SET_RX_DFE] = hisds_set_rx_dfe_api_h25,
        [FUNC_ID_SET_TX_FIR] = hisds_set_tx_fir_api_h25,
        [FUNC_ID_GET_TX_FIR] = hisds_get_tx_fir_api_h25,
        [FUNC_ID_SET_TX_SWING] = hisds_set_tx_swing_h25,
        [FUNC_ID_GET_TX_SWING] = hisds_get_tx_swing_h25,
        [FUNC_ID_GET_PN] = hisds_get_pn_h25,
        [FUNC_ID_SET_PN] = hisds_set_pn_h25,
        [FUNC_ID_DATA_RATE_SWITCH] = hisds_data_rate_switch_h25,
        [FUNC_ID_CONTROL_MODE_SWITCH] = hisds_ctrl_mode_switch_h25,
        [FUNC_ID_GET_FW_VERSION] = hisds_get_fw_version_h25,
        [FUNC_ID_ADAPT_NORMAL] = hisds_normal_adapt_h25,
        [FUNC_ID_GET_DS_CFG] = hisds_get_maininfo_ultra_h25,
        [FUNC_ID_GET_MAININFO] = hisds_get_maininfo_h25,
        [FUNC_ID_HEALTH_DETECT] = hisds_get_health_detect_info_h25,
        [FUNC_ID_GET_ADAPT_LOG] = hisds_get_maininfo_adapt_log_h25,
    }
};

void *get_hilink_function(hilink_serdes_model_e model, u32 func_id)
{
    if (model >= HILINK_SERDES_MODEL_END || func_id >= FUNC_ID_NUM) {
        return NULL;
    }
    return g_hilink_function[model][func_id];
}