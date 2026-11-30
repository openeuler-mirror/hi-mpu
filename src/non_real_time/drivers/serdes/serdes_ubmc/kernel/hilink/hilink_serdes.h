// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is define hilink serdes virtual architecture.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_SERDES_H
#define HILINK_SERDES_H


#include "hilink_ubmc_api.h"
#include "hilink_common_type.h"

/* init */
typedef u32 (*phisds_macro_step_init)(chip_info_s *chip_info, hilink_macro_init_s *macro_init_info);
typedef u32 (*phisds_macro_reset)(const chip_info_s *chip_info);

/* lane reset */
typedef u32 (*phisds_lane_reset)(chip_info_s *chip_info, u32 ds_mask);

/* maininfo */
typedef u32 (*phisds_get_maininfo)(const chip_info_s *chip_info, hilink_brief_info_s *brief_info);
typedef u32 (*phisds_get_dscfg)(const chip_info_s *chip_info, hilink_out_s *result);
typedef u32 (*phisds_get_adapt_log)(const chip_info_s *chip_info, u32 sds_num, u32 grab_time);
typedef u32 (*phisds_set_pn)(const chip_info_s *chip_info, serdes_direction_e direction, u32 pn_en);
typedef u32 (*phisds_get_pn)(const chip_info_s *chip_info, serdes_direction_e direction, u32 *pn_en);
typedef u32 (*phisds_set_bitorder)(const chip_info_s *chip_info, serdes_direction_e direction, u32 bitordes);
typedef u32 (*phisds_get_bitorder)(const chip_info_s *chip_info, serdes_direction_e direction, u32 *bitordes);
typedef u32 (*phisds_get_alos_status)(const chip_info_s *chip_info, u32 *alos_status);
typedef u32 (*phisds_get_snr)(const chip_info_s *chip_info, s32 *snr_para);
typedef u32 (*phisds_get_spine_sel)(const chip_info_s *chip_info, serdes_module_e module, u32 *spine_sel);

/* prbs */
typedef u32 (*phisds_set_prbs)(const chip_info_s *chip_info, serdes_prbs_set_s *prbs_set_info);
typedef u32 (*phisds_get_prbs)(const chip_info_s *chip_info, serdes_direction_e direction,
    serdes_prbs_type_e *prbs_type);
typedef u32 (*phisds_get_prbs_status)(const chip_info_s *chip_info, serdes_prbs_status_s *status);

/* loopback */
typedef u32 (*phisds_set_loopback)(chip_info_s *chip_info, serdes_loopback_type_e loopback_type);
typedef u32 (*phisds_get_loopback)(chip_info_s *chip_info, serdes_loopback_type_e *loopback_type);

/* dump */
typedef u32 (*phisds_dump_reg)(const chip_info_s *chip_info, hilink_dump_type_e type, hilink_out_s *result);
typedef u32 (*phisds_get_log)(const chip_info_s *chip_info, hilink_out_s *result);

/* tx_cfg */
typedef u32 (*phisds_tx_cfg)(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg);
typedef u32 (*phisds_set_tx_swing)(const chip_info_s *chip_info, u32 swing);
typedef u32 (*phisds_get_tx_swing)(const chip_info_s *chip_info, u32 *swing);

/* rx_cfg */
typedef u32 (*phisds_rx_ctle_cfg)(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg);
typedef u32 (*phisds_rx_dfe_cfg)(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
typedef u32 (*phisds_pressure_eye_cfg)(const chip_info_s *chip_info, serdes_enable_e enable);

/* cdr_cfg */
typedef u32 (*phisds_cdr_cfg)(const chip_info_s *chip_info, hilink_cdr_param_s *cdr_cfg);

/* ctrlmodeswitch */
typedef u32 (*phisds_ctrl_mode_switch)(const chip_info_s *chip_info, u32 ds_mask, u32 ctrl_mode);

/* coupled_mode */
typedef u32 (*phisds_set_coupled_mode)(const chip_info_s *chip_info, u32 coupled_mode);
typedef u32 (*phisds_get_coupled_mode)(const chip_info_s *chip_info, u32 *coupled_mode);

/* impedance */
typedef u32 (*phisds_impedance_get)(const chip_info_s *chip_info, serdes_direction_e direction,
    hilink_out_s *result);
typedef u32 (*phisds_impedance_set)(const chip_info_s *chip_info, u32 impedance_val, hilink_out_s *result);

/* power */
typedef u32 (*phisds_get_ds_power)(const chip_info_s *chip_info, serdes_module_e module,
    serdes_power_type_e *power_type);
typedef u32 (*phisds_set_ds_power)(const chip_info_s *chip_info, u32 ds_mask, serdes_module_e module);
typedef u32 (*phisds_set_macro_power)(const chip_info_s *chip_info);
typedef u32 (*phisds_set_pll_powerdown)(const chip_info_s *chip_info, u32 pll_id);

/* data rate switch */
typedef u32 (*phisds_data_rate_switch)(chip_info_s *chip_info, u32 ds_mask, u32 speed);

/* mcu_reset */
typedef u32 (*phisds_set_mcu_reset)(const chip_info_s *chip_info, u32 reset_type);

/* adapt */
typedef u32 (*phisds_common_adapt)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_adapt_by_step)(chip_info_s *chip_info, u32 ds_mask, serdes_adapt_step_e step, serdes_enable_e en);
typedef u32 (*phisds_tune)(chip_info_s *chip_info, u32 ds_mask, serdes_tune_type_e tune_type);
typedef u32 (*phisds_adapt_done_check)(chip_info_s *chip_info, u32 ds_mask, serdes_adapt_step_e step, u32 *status_mask);

/* adc */
typedef u32 (*phisds_get_adc)(const chip_info_s *chip_info, hilink_adc_para_s *pst_adc_para, u32 *adc_value);

/* eye & snr */
typedef u32 (*phisds_4p_eye_scan)(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram);
typedef u32 (*phisds_full_eye_scan)(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram);

/* fw version */
typedef u32 (*phisds_get_fw_version)(const chip_info_s *chip_info, hilink_out_s *result);

/* data rate query */
typedef u32 (*phisds_get_data_rate)(const chip_info_s *chip_info, serdes_module_e module, u32 *data_rate_mhz);

/* ssc */
typedef u32 (*phisds_set_ssc_ppm)(const chip_info_s *chip_info, u32 pll_id, hilink_ssc_para_s *ssc);
typedef u32 (*phisds_set_ssc_en_reg)(const chip_info_s *chip_info);
typedef u32 (*phisds_set_ssc_en)(const chip_info_s *chip_info, u32 ssc_type);

/* AN */
typedef u32 (*phisds_ds_cfg_before_an)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_close_an)(const chip_info_s *chip_info);
/* LT */
typedef u32 (*phisds_ds_cfg_when_lt_not_switch_rate)(chip_info_s *chip_info, u32 ds_mask, u32 pam_mode);
typedef u32 (*phisds_ds_cfg_before_lt)(chip_info_s *chip_info, u32 ds_mask, hilink_rx_para_s *ctle_cfg);
typedef u32 (*phisds_ds_run_lt_adapt)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_set_lt_steady_and_dsp_readapt)(chip_info_s *chip_info,
    u32 ack_ready_mask, u32 *done_mask);
typedef u32 (*phisds_set_lt_done)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_ds_wait_lt_adapt_done)(chip_info_s *chip_info, u32 ds_mask, u32 *done_mask);
typedef u32 (*phisds_ds_cfg_after_lt)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_ds_cfg_after_link_up)(chip_info_s *chip_info, u32 ds_mask);
typedef u32 (*phisds_set_lt_triger)(const chip_info_s *chip_info, u32 lt_triger_en);

typedef enum {
    FUNC_ID_MACRO_STEP_INIT = 0,
    FUNC_ID_LANE_RESET,
    FUNC_ID_SET_PN,
    FUNC_ID_GET_PN,
    FUNC_ID_SET_LOOPBACK,
    FUNC_ID_GET_LOOPBACK,
    FUNC_ID_SET_BITORDER,
    FUNC_ID_GET_BITORDER,
    FUNC_ID_GET_ALOS_STATUS,
    FUNC_ID_GET_SPINE_SEL,
    FUNC_ID_SET_PRBS,
    FUNC_ID_GET_PRBS,
    FUNC_ID_GET_PRBS_STATUS,
    FUNC_ID_DUMP_SDS_REG,
    FUNC_ID_GET_PCIE_LINK_LOG,
    FUNC_ID_GET_TX_FIR,
    FUNC_ID_SET_TX_FIR,
    FUNC_ID_GET_TX_SWING,
    FUNC_ID_SET_TX_SWING,
    FUNC_ID_GET_RX_CTLE,
    FUNC_ID_SET_RX_CTLE,
    FUNC_ID_GET_RX_DFE,
    FUNC_ID_SET_RX_DFE,
    FUNC_ID_GET_CDR_CFG,
    FUNC_ID_SET_CDR_CFG,
    FUNC_ID_SET_RXTERM_FLOATING,
    FUNC_ID_GET_RXTERM_FLOATING,
    FUNC_ID_GET_IMPEDANCE,
    FUNC_ID_SET_IMPEDANCE,
    FUNC_ID_GET_DS_POWER,
    FUNC_ID_SET_DS_POWERDOWN,
    FUNC_ID_SET_MACRO_POWERDOWN,
    FUNC_ID_SET_PLL_POWERDOWN,
    FUNC_ID_DATA_RATE_SWITCH,
    FUNC_ID_SET_MCU_RESET,
    FUNC_ID_ADAPT_NORMAL,
    FUNC_ID_TUNE,
    FUNC_ID_ADAPT_BY_STEP,
    FUNC_ID_ADAPT_DONE_CHECK,
    FUNC_ID_GET_ADC,
    FUNC_ID_SET_SSC_PPM,
    FUNC_ID_SET_SSC_REG_CLR,
    FUNC_ID_SET_SSC_EN,
    FUNC_ID_SET_SSC_REG_WR,
    FUNC_ID_GET_DPM,
    FUNC_ID_4P_EYE_SCAN,
    FUNC_ID_FULL_EYE_SCAN,
    FUNC_ID_GET_FW_VERSION,
    FUNC_ID_GET_DATA_RATE,
    FUNC_ID_GET_SNR,
    FUNC_ID_BEFORE_AN_CFG,
    FUNC_ID_CLOSE_AN_CFG,
    FUNC_ID_CFG_WHEN_LT_NO_SWITCH_RATE,
    FUNC_ID_BEFORE_LT_CFG,
    FUNC_ID_LT_ADAPTATION,
    FUNC_ID_GET_LT_TX_FIR,
    FUNC_ID_SET_LT_STEADY_AND_READAPT,
    FUNC_ID_SET_LT_DONE,
    FUNC_ID_AFTER_LT_CFG,
    FUNC_ID_CFG_AFTER_LINK_UP,
    FUNC_ID_SET_LT_TRIGER,
    FUNC_ID_GET_DS_CFG,
    FUNC_ID_GET_MAININFO,
    FUNC_ID_HEALTH_DETECT,
    FUNC_ID_GET_ADAPT_LOG,
    FUNC_ID_MACRO_RESET,
    FUNC_ID_CFG_PRESSURE_EYE,
    FUNC_ID_CONTROL_MODE_SWITCH,
    FUNC_ID_NUM
} hilink_func_id_e;

typedef struct {
    u32 model;
    u32 func_id;
    void *pfuc;
} hilink_function_s;

void *get_hilink_function(hilink_serdes_model_e model, u32 func_id);
/* H10 */
u32 hisds_dump_sds_reg_h10(const chip_info_s *chip_info, hilink_dump_type_e type, hilink_out_s *result);
u32 hisds_get_4p_eye_diagram_h10(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram);
u32 hisds_get_full_eye_diagram_h10(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram);
u32 hisds_macro_step_init_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info);
u32 hisds_get_loopback_h10(const chip_info_s *chip_info, serdes_loopback_type_e *loopback_type);
u32 hisds_set_loopback_h10(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type);
u32 hisds_get_ds_power_h10(const chip_info_s *chip_info, serdes_module_e module,
    serdes_power_type_e *power_type);
u32 hisds_set_ds_powerdown_h10(const chip_info_s *chip_info, u32 ds_mask, serdes_module_e module);
u32 hisds_get_prbs_status_h10(const chip_info_s *chip_info, serdes_prbs_status_s *status);
u32 hisds_get_prbs_h10(const chip_info_s *chip_info, serdes_direction_e direction,
    serdes_prbs_type_e *prbs_type);
u32 hisds_set_prbs_h10(const chip_info_s *chip_info, serdes_prbs_set_s *prbs_set_info);
u32 hisds_lane_reset_h10(chip_info_s *chip_info, u32 ds_mask);
u32 hisds_get_rx_ctle_api_h10(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg);
u32 hisds_set_rx_ctle_api_h10(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg);
u32 hisds_get_rx_dfe_api_h10(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_rx_dfe_api_h10(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_tx_fir_api_h10(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg);
u32 hisds_get_tx_fir_api_h10(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg);
u32 hisds_set_tx_swing_h10(const chip_info_s *chip_info, u32 swing);
u32 hisds_get_tx_swing_h10(const chip_info_s *chip_info, u32 *swing);
u32 hisds_get_pn_h10(const chip_info_s *chip_info, serdes_direction_e direction, u32 *pn_en);
u32 hisds_set_pn_h10(const chip_info_s *chip_info, serdes_direction_e direction, u32 pn_en);
u32 hisds_get_fw_version_h10(const chip_info_s *chip_info, hilink_out_s *result);
u32 hisds_ctrl_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask, u32 ctrl_mode);
u32 hisds_normal_adapt_h10(chip_info_s *chip_info, u32 ds_mask);
u32 hisds_get_maininfo_h10(const chip_info_s *chip_info, hilink_brief_info_s *brief_info);
u32 hisds_get_health_detect_info_h10(const chip_info_s *chip_info, hilink_out_s *result);
u32 hisds_get_dpm_h10(const chip_info_s *chip_info, hilink_out_s *result);
/* H25 */
u32 hisds_dump_sds_reg_h25(const chip_info_s *chip_info, hilink_dump_type_e type, hilink_out_s *result);
u32 hisds_get_4p_eye_diagram_h25(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram);
u32 hisds_get_full_eye_diagram_h25(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram);
u32 hisds_macro_step_init_h25(const chip_info_s *chip_info, const hilink_macro_init_s *macro_info);
u32 hisds_set_loopback_h25(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type);
u32 hisds_get_loopback_h25(const chip_info_s *chip_info, serdes_loopback_type_e *loopback_type);
u32 hisds_get_ds_power_h25(const chip_info_s *chip_info, serdes_module_e module,
    serdes_power_type_e *power_type);
u32 hisds_set_ds_powerdown_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_module_e module);
u32 hisds_get_prbs_status_h25(const chip_info_s *chip_info, serdes_prbs_status_s *status);
u32 hisds_get_prbs_h25(const chip_info_s *chip_info, serdes_direction_e direction,
    serdes_prbs_type_e *prbs_type);
u32 hisds_set_prbs_h25(const chip_info_s *chip_info, serdes_prbs_set_s *prbs_set_info);
u32 hisds_lane_reset_h25(chip_info_s *chip_info, u32 ds_mask);
u32 hisds_get_rx_ctle_api_h25(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg);
u32 hisds_set_rx_ctle_api_h25(const chip_info_s *chip_info, hilink_rx_para_s *ctle_cfg);
u32 hisds_get_rx_dfe_api_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_rx_dfe_api_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg);
u32 hisds_set_tx_fir_api_h25(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg);
u32 hisds_get_tx_fir_api_h25(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg);
u32 hisds_set_tx_swing_h25(const chip_info_s *chip_info, u32 swing);
u32 hisds_get_tx_swing_h25(const chip_info_s *chip_info, u32 *swing);
u32 hisds_get_pn_h25(const chip_info_s *chip_info, serdes_direction_e direction, u32 *pn_en);
u32 hisds_set_pn_h25(const chip_info_s *chip_info, serdes_direction_e direction, u32 pn_en);
u32 hisds_data_rate_switch_h25(const chip_info_s *chip_info, u32 ds_mask, u32 speed);
u32 hisds_set_ssc_en_reg_clear_h25(const chip_info_s *chip_info);
u32 hisds_set_ssc_en_h25(const chip_info_s *chip_info, u32 ssc_type);
u32 hisds_set_ssc_en_reg_write_h25(const chip_info_s *chip_info);
u32 hisds_set_ssc_ppm_api_h25(const chip_info_s *chip_info, u32 pll_id, hilink_ssc_para_s *ssc);
u32 hisds_ctrl_mode_switch_h25(const chip_info_s *chip_info, u32 ds_mask, u32 ctrl_mode);
u32 hisds_get_fw_version_h25(const chip_info_s *chip_info, hilink_out_s *result);
u32 hisds_normal_adapt_h25(const chip_info_s *chip_info, u32 ds_mask);
u32 hisds_get_maininfo_ultra_h25(const chip_info_s *chip_info, hilink_out_s *result);
u32 hisds_get_maininfo_h25(const chip_info_s *chip_info, hilink_brief_info_s *brief_info);
u32 hisds_get_health_detect_info_h25(const chip_info_s *chip_info, hilink_out_s *result);
u32 hisds_get_maininfo_adapt_log_h25(const chip_info_s *chip_info, u32 sds_num, u32 grab_time);
#endif
