// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description   : this file is the common external head of API functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef HILINK_API_H
#define HILINK_API_H

#include <linux/types.h>
#include "hilink_api_ext.h"

int hilink_cmd_process(hilink_cmd_in_s *data_in, hilink_out_s *data_out);

#ifdef SDK_ENABLE_HILINK_INIT
/* Initialize hilink macro by macro, init_info_len can be specified as one or more
 *  macro. Clock routing must be configred before calling this function
 */
u32 chip_serdes_macro_init(u32 chip_id, const hilink_api_serdes_init_s *init_info, u32 init_info_len);

/* Initialize hilink by mode. Only supports the initialization of one macro. */
u32 chip_serdes_macro_init_by_mode(u32 chip_id, u32 macro_id,
    hilink_use_mode_e usemode);

hilink_api_serdes_init_s *chip_serdes_get_init_data_by_mode(u32 chip_id, u32 macro_id,
    hilink_use_mode_e use_mode, u32 *init_info_len);
#endif


#ifdef SDK_ENABLE_DATA_RATE_SWITCH
/*
* 1.Parameter speed is the enum of supported rates.
* 2.Support multi-lane parallel speed switching.
* 3.dstx_mask and dsrx_mask Indicates the lanes to be switched.
*   For example, to switch lane 0 and 1, set dstx_mask and dsrx_mask to 0x3.
* Note: if tx rx are not distinguished, the values of dstx_mask and dsrx_mask must be the same.
*/
u32 chip_serdes_datarate_switch(u32 chip_id, u32 macro_id,
    u32 dstx_mask, u32 dsrx_mask, u32 speed);
#endif

#ifdef SDK_ENABLE_GET_DS_POWER_STATE
/* get lane/lane TX/lane RX power state */
u32 chip_serdes_get_ds_power(u32 chip_id, u32 macro_id,
    u32 lane_id, serdes_module_e module, serdes_power_type_e *power_type);
#endif

#ifdef SDK_ENABLE_SET_DS_POWER_DOWN
/* set lane/lane TX/lane RX power down */
u32 chip_serdes_set_ds_powerdown(u32 chip_id, u32 macro_id,
    u32 lane_mask, serdes_module_e module);
#endif

#ifdef SDK_ENABLE_SET_MACRO_POWER_DOWN
u32 chip_serdes_set_macro_powerdown(u32 chip_id, u32 macro_id);
#endif

#ifdef SDK_ENABLE_LANE_RESET
u32 chip_serdes_lane_reset(u32 chip_id, u32 macro_id, u32 lane_mask);
#endif

#ifdef SDK_ENABLE_MCU_RESET
u32 chip_serdes_set_mcu_reset(u32 chip_id, u32 macro_id, serdes_reset_type_e reset_type);
#endif

#ifdef SDK_ENABLE_GET_TX_CFG
/* This interface provides the function of getting tx fir and swing. */
u32 chip_serdes_get_tx_cfg(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_tx_para_s *tx_cfg);
#endif

#ifdef SDK_ENABLE_SET_TX_CFG
/*
 * This interface only provides the function of setting tx fir,
 * to set tx swing, please use the chip_serdes_set_tx_swing API.
 */
u32 chip_serdes_set_tx_cfg(u32 chip_id, u32 macro_id,\
    u32 lane_id, hilink_tx_para_s *tx_cfg);
#endif

#ifdef SDK_ENABLE_SET_TX_SWING
u32 chip_serdes_set_tx_swing(u32 chip_id, u32 macro_id,
    u32 lane_id, u32 swing);
#endif

#ifdef SDK_ENABLE_GET_RX_CFG
/*
 * hilink_rx_para_s : RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
u32 chip_serdes_get_rx_ctle(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_rx_para_s *rx_cfg);
u32 chip_serdes_get_rx_dfe(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_serdes_rx_tap_s *rx_cfg);
#endif

#ifdef SDK_ENABLE_SET_RX_CFG
/*
 * hilink_rx_para_s : RX CTLE parameters
 * The parameter type and length can be flexibly specified for different hilinks.
 */
u32 chip_serdes_set_rx_ctle(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_rx_para_s *rx_cfg);
u32 chip_serdes_set_rx_dfe(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_serdes_rx_tap_s *rx_cfg);
#endif

#ifdef SDK_ENABLE_CDR_CFG
u32 chip_serdes_set_cdr_cfg(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_cdr_param_s *cdr_cfg);
u32 chip_serdes_get_cdr_cfg(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_cdr_param_s *cdr_cfg);
#endif

#ifdef SDK_ENABLE_GET_VOLTAGE
/*
 * pst_adc_para->adc_type : H32 doesn't support SERDES_ADC_DS_LVCC, adc_value will be returned as 0 when get it.
 */
u32 chip_serdes_get_adc(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_adc_para_s *pst_adc_para, u32 *adc_value);
#endif

#ifdef SDK_ENABLE_RXTERM_FLOATING
/*
 * coupled_mode : only can be set as SERDES_RXTERM_FLOATING_AC_MODE or SERDES_RXTERM_FLOATING_DC_MODE,
 * other values will return fail.
 */
u32 chip_serdes_set_rxterm_floating(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_rxterm_floating_type_e coupled_mode);
u32 chip_serdes_get_rxterm_floating(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_rxterm_floating_type_e *coupled_mode);
#endif

#ifdef SDK_ENABLE_IMPEDANCE
u32 chip_serdes_get_impedance(u32 chip_id, u32 macro_id,
    u32 lane_id, serdes_direction_e direction, hilink_out_s *result);
u32 chip_serdes_set_impedance(u32 chip_id, u32 macro_id,
    u32 lane_id, u32 impedance_val, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_LOOPBACK
/*
 * 1. Only one type of loopback can exist.
 * 2. To perform a self-loop on the PRBS, configure serial inloop and then configure the TX PRBS.
 * 3. In addition, the PN reverse configuration is automatically canceled during serial inloop configuration.
 *    In other modes, the PN reverse configuration is configured based on the buffered information.
 */
u32 chip_serdes_set_loopback(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_loopback_type_e loopback_type);
u32 chip_serdes_get_loopback(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_loopback_type_e *loopback_type);
#endif

#ifdef SDK_ENABLE_PRBS
/*
 * direction : only can be set as SERDES_DIRECTION_TX or SERDES_DIRECTION_RX, other values will return fail
 */
u32 chip_serdes_get_prbs(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_direction_e direction, serdes_prbs_type_e *prbs_type);

/*
 * prbs_set_info->direction : can be set as SERDES_DIRECTION_TX/SERDES_DIRECTION_RX/SERDES_DIRECTION_TX_RX
 * prbs_set_info->self_define_data : only used when set TX_PRBS as SELF_DEFINE, otherwise should be set as NULL
 */
u32 chip_serdes_set_prbs(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_prbs_set_s *prbs_set_info);

/*
 * prbs_status : PAM4 mode need to get both error_cnt and error_rate to judge the prbs status,
 *               otherwise error_rate is unused and will be returned as 0
 */
u32 chip_serdes_get_prbs_status(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_prbs_status_s *prbs_status);
#endif

#ifdef SDK_ENABLE_SSC
u32 chip_serdes_set_ssc_enable(u32 chip_id, u32 macro_mask);
#endif

#ifdef SDK_ENABLE_SET_SSC_PPM
u32 chip_serdes_set_ssc_ppm(u32 chip_id, u32 macro_id,
    u32 pll_id, hilink_ssc_para_s *ssc);
#endif

#ifdef SDK_ENABLE_SET_PN
u32 chip_serdes_set_pn(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_direction_e direction, u32 pn_en);
#endif

#ifdef SDK_ENABLE_GET_PN
u32 chip_serdes_get_pn(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_direction_e direction, u32 *pn_en);
#endif

#ifdef SDK_ENABLE_GET_BITORDER
u32 chip_serdes_get_bitorder(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_direction_e direction, serdes_bitorder_e *bitordes);
#endif

#ifdef SDK_ENABLE_SET_BITORDER
u32 chip_serdes_set_bitorder(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_direction_e direction, serdes_bitorder_e bitordes);
#endif

#ifdef SDK_ENABLE_REG_READ_BY_ADDR
u32 chip_serdes_read_reg_by_addr(u32 chip_id, u32 macro_id,
    u32 reg_addr, u32 *reg_value);
#endif

#ifdef SDK_ENABLE_REG_READ_BY_NAME
u32 chip_serdes_read_reg_by_name(u32 chip_id, u32 macro_id, u32 csds_id,
    const char *field_name, u32 *reg_value);
#endif

#ifdef SDK_ENABLE_REG_WRITE_BY_ADDR
u32 chip_serdes_write_reg_by_addr(u32 chip_id, u32 macro_id,
    u32 reg_addr, u32 reg_value);
#endif

#ifdef SDK_ENABLE_REG_WRITE_BY_NAME
u32 chip_serdes_write_reg_by_name(u32 chip_id, u32 macro_id, u32 csds_id,
    const char *field_name, u32 reg_value);
#endif

#ifdef SDK_ENABLE_DUMP_REG
/* dump reg information, including cs\ds\ram\subctrl */
u32 chip_serdes_dump_reg(u32 chip_id, u32 macro_id, u32 csds_id,
    hilink_dump_type_e type, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_ADAPT_NORMAL
u32 chip_serdes_adapt_normal(u32 chip_id, u32 macro_id, u32 ds_mask);
#endif

#ifdef SDK_ENABLE_ADAPT_BY_STEP
u32 chip_serdes_adapt_by_step(u32 chip_id, u32 macro_id, u32 ds_mask,
    serdes_adapt_step_e step, serdes_enable_e en);
/* status_mask : bit x set 1 means lane x adapt has done, 0 for no done */
u32 chip_serdes_adapt_done_check(u32 chip_id, u32 macro_id, u32 ds_mask,
    serdes_adapt_step_e step, u32 *status_mask);
#endif

#ifdef SDK_ENABLE_ADAPT_TUNE
u32 chip_serdes_tune(u32 chip_id, u32 macro_id,
    u32 ds_mask, serdes_tune_type_e tune_type);
#endif

#ifdef SDK_ENABLE_GET_ALOS_STATUS
u32 chip_serdes_get_alos_status(u32 chip_id, u32 macro_id,
    u32 lane_id, u32 *alos_status);
#endif

#ifdef SDK_ENABLE_SNR
u32 chip_serdes_get_snr(u32 chip_id, u32 macro_id,
    u32 lane_id, s32 *snr_para, u32 snr_para_len);
#endif

#ifdef SDK_ENABLE_GET_DS_SPINE_SEL
u32 chip_serdes_get_spine_sel(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_module_e module, u32 *spine_sel);
#endif

#ifdef SDK_ENABLE_GET_MAIN_INFO_CFG
u32 chip_serdes_get_maininfo_other_cfg(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_brief_info_s *brief_info);
u32 chip_serdes_get_maininfo_ultra(u32 chip_id, u32 macro_id, u32 csds_id,
    hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_GET_PCIE_LINK_LOG
/* dump logs during PCIe link, use for debugging PCIe link setup */
u32 chip_serdes_get_pcie_link_log(u32 chip_id, u32 macro_id,
    u32 lane_id, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_DPM_INFO
/* Get the corner value(including voltage and temperature) of the macro by dpm */
u32 chip_serdes_get_dpm_info(u32 chip_id, u32 macro_id, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_FOUR_POINT_EYE_SCAN
/* eye_scan_cfg.mode can only be set HILINK_INNER_EYE_SCAN or HILINK_OUTER_EYE_SCAN */
u32 chip_serdes_eye_scan_four_point(u32 chip_id, u32 macro_id, u32 lane_id,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram);
#endif

#ifdef SDK_ENABLE_FULL_EYE_SCAN
/*
 * Obtains the full-eye pattern data, which is returned as a character string.
 * The size of each point is 2 bytes (sizeof(short)).
 * The lenth of data is 2056 Bytes (257 * 4 * sizeof(short)).
 */
u32 chip_serdes_eye_scan_full(u32 chip_id, u32 macro_id, u32 lane_id,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram);
#endif

#ifdef SDK_ENABLE_GET_FW_VERSION
u32 chip_serdes_get_fw_verison(u32 chip_id, u32 macro_id, hilink_out_s *result);
#endif

#ifdef SDK_ENABLE_GET_DATA_RATE
u32 chip_serdes_get_data_rate(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_module_e module, u32 *data_rate_mhz);
#endif

#ifdef SDK_ENABLE_CLOCK_ROUTE
u32 chip_serdes_clock_route_init(u32 chip_id, u32 macro_id, hilink_clock_route_e mode);
#endif

#endif
