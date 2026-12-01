// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink init func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_log.h"
#include "reg_common_handle.h"
#include "chip_data.h"
#include "serdes_ker.h"
#include "chip_subctrl_reg_data_comm.h"

static u32 hisds_refclk_scenario_initial_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 cs_id;

    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_RCVLDO_VREF_SOURCE_SEL_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_RCVLDO_VREF_SOURCE_SEL_FROMCPf, 0x0);

    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_REFCLK_SEL_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_REFCLK_SEL_FROMCPf, 0x0);

    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_REFCLK_PWRDNB_FROMCPf, 0x1);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_REFCLK_PWRDNB_FROMCPf, 0x1);

    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_RCD_X2S_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_RCD_X2N_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_RCD_X2S_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_RCD_X2N_FROMCPf, 0x0);

    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS0_RCD_CLK_SOURCE_SEL_FROMCPf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_CS1_RCD_CLK_SOURCE_SEL_FROMCPf, 0x0);

    for (cs_id = 0; cs_id < chip_info->serdes_info->macro_info[chip_info->macro_id].cs_num; cs_id++) {
        chip_info_tmp.csds_id = cs_id;
        ret |= hisds_write_reg(&chip_info_tmp, CS_CSR58r, H25_CS_REFCLK2LCPLL_SELf, 0x0);
    }

    HILINK_INFO("h25 refclk_scenario config success");
    return ret;
}

static u32 hisds_pcs_adapt_config_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, ADAP_CSR1r, H25_TX_MARGIN_MBUS_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, ADAP_CSR1r, H25_TX_DEEMPH_MBUS_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, ADAP_CSR1r, H25_RX_LINK_TRAIN_MBUS_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, ADAP_CSR0r, H25_LANE_MODEf, 0x0);
    ret |= hisds_write_reg(chip_info, ADAP_CSR13r, H25_TX_LFf, 0x8);

    return ret;
}

static u32 hisds_csr_scenrio_lane_config_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        chip_info_tmp.csds_id = (u8)ds_index;
        /* CTLE共模电压选择 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR89r, H25_RXATT_VCM_REF_SHORT_ENf, 0x1);
        /* TX对端检测设置 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR57r, H25_TXDRV_DETRX_DETTYPE_SELf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR57r, H25_TXDRV_DETRX_VREFf, 0x4);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR26r, H25_TX_DETECTRX_WAIT1_TIMEf, 0x3E8);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR27r, H25_TX_DETECTRX_CHARGE_TIMEf, 0x64);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR27r, H25_TX_DETECTRX_DISCHARGE_TIMEf, 0x3E8);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR26r, H25_TX_DETECTRX_WAIT2_TIMEf, 0x3E8);
        /* RX外部时钟需求配置 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR92r, H25_RXCLK2EXTPLL_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR107r, H25_RXCP_DIV_KJ_SELf, 0x0);
        /* RX前端AC/DC couple选择 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR27r, H25_RX_DC_AC_SELf, 0x1);
        /* USB初始化流程CDR的展频配置 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR30r, H25_RX_CDR_F_INTG_SAT_HIGH_THf, 0x1F);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR30r, H25_RX_CDR_F_INTG_SAT_LOW_THf, 0x0);
        /* TX幅值设置 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR28r, H25_TX_MARGINf, 0x0);
        /* 极性翻转配置 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR26r, H25_RX_GRBX_POLARITY_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR26r, H25_RX_GRBX_POLARITYf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR31r, H25_TX_POLARITY_ENf, 0x0);
        /* rx term ctrl */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR107r, H25_RXTERM_SELf, 0x3);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR80r, H25_RX_SPAREf, 0x2);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR27r, H25_RX_TERM_FLOATING_EN_50OHMf, 0x1);
        /* TX/RX状态机请求risc-V中断使能 */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR75r, H25_RX_DIG_SPARE0f, 0x1);
        /* PCS Adapt寄存器配置 */
        ret |= hisds_pcs_adapt_config_h25(&chip_info_tmp);
    }

    return ret;
}

static u32 hisds_csr_scenario_config_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= chip_subctrl_write(g_host_subctrl_base + HILINK_H25_CTRL, BIT6, BIT6, 0x0);
    osal_us_delay(1UL);
    ret |= hisds_write_reg(chip_info, CP_CSR34r, H25_HVCC_VOLTAGE_SEL_FROMCPf, 0x0);

    ret |= hisds_write_reg(chip_info, CP_CSR13r, H25_CORE_FREQf, 0xA);
    ret |= hisds_write_reg(chip_info, CP_CSR19r, H25_CP_SPARE1f, 0x3);

    ret |= hisds_csr_scenrio_lane_config_h25(chip_info);

    ret |= hisds_write_reg(chip_info, CP_CSR18r, H25_CP_SPARE0f, 0x0);

    HILINK_INFO("h25 csr_scenario_config success");
    return ret;
}

static u32 hisds_ds_calibration_api_config_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 pcie_mode = 0, val;

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        /* 1x2场景下DS0&DS1的BIT27均配置0,2X1场景下DS0的BIT27配置为0， DS1的BIT27配置为1 */
        chip_subctrl_read(g_host_subctrl_base + PCIE0_MODE, BIT31, BIT0, &pcie_mode);
        if (ds_index) {
            val = pcie_mode ? 0x8000000 : 0x0;
            ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR1r, H25_DSAPI_CSR1_ALLf, val);
        } else {
            ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR1r, H25_DSAPI_CSR1_ALLf, 0x0);
        }
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR2r, H25_DSAPI_CSR2_ALLf, 0x200E);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR3r, H25_DSAPI_CSR3_ALLf, 0x8);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR4r, H25_DSAPI_CSR4_ALLf, 0x3D0021C0);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR5r, H25_DSAPI_CSR5_ALLf, 0x504EFBE0);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR6r, H25_DSAPI_CSR6_ALLf, 0x400A580);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR7r, H25_DSAPI_CSR7_ALLf, 0x64BDB88C);
    }

    return ret;
}

static u32 hisds_cs_calibration_api_config_h25(const chip_info_s *chip_info, u32 ssc_type)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, CSAPI_CSR0r, H25_CSAPI_CSR0_ALLf, 0x1C000000);
    ret |= hisds_write_reg(chip_info, CSAPI_CSR1r, H25_CSAPI_CSR1_ALLf, 0x103C0000);
    ret |= hisds_write_reg(chip_info, CSAPI_CSR2r, H25_CSAPI_CSR2_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, CSAPI_CSR3r, H25_CSAPI_CSR3_ALLf, 0x303C0000);
    ret |= hisds_write_reg(chip_info, CSAPI_CSR4r, H25_CSAPI_CSR4_ALLf, 0x0);

    if (ssc_type) {
        ret |= hisds_write_reg(chip_info, CSAPI_CSR1r, H25_CS0_SSC_TYPE_APIf, ssc_type);
        ret |= hisds_write_reg(chip_info, CSAPI_CSR3r, H25_CS1_SSC_TYPE_APIf, ssc_type);
    }

    return ret;
}

static u32 hisds_macro_calibration_api_config_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, MACROAPI_CSR0r, H25_MACROAPI_CSR0_ALLf, 0x1F80);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR1r, H25_MACROAPI_CSR1_ALLf, 0x4000);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR2r, H25_MACROAPI_CSR2_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR3r, H25_MACROAPI_CSR3_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR4r, H25_MACROAPI_CSR4_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR5r, H25_MACROAPI_CSR5_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR6r, H25_MACROAPI_CSR6_ALLf, 0x0);
    ret |= hisds_write_reg(chip_info, MACROAPI_CSR7r, H25_MACROAPI_CSR7_ALLf, 0x0);

    return ret;
}

static u32 hisds_calibration_api_config_h25(const chip_info_s *chip_info, const hilink_macro_init_s *macro_info)
{
    u32 ssc_type = macro_info->cs_info[0].ssc_type;

    HILINK_CHK_RET(hisds_macro_calibration_api_config_h25(chip_info), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_cs_calibration_api_config_h25(chip_info, ssc_type), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_ds_calibration_api_config_h25(chip_info, H25_FULL_LANE_MASK), HILINK_ERR_CODE_03);

    HILINK_INFO("h25 calibration_api_config success");
    return SERDES_OK;
}

static u32 hisds_start_top_fsm_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, CP_CSR3r, H25_TOP_FSM_START_ADDRf, 0x15);
    ret |= hisds_write_reg(chip_info, CP_CSR3r, H25_TOP_FSM_STARTf, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    /* 100, 1000: wait 100 * 1000us */
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, CP_CSR7r, H25_TOP_FSM_DONEf, 0x1, 100, 1000), HILINK_ERR_CODE_02);

    HILINK_INFO("h25 start_top_fsm success");
    return SERDES_OK;
}

static u32 hisds_rx_low_impedance_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 rx_init_val = 0;
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        if (ds_index == 0) {
            ret |= chip_subctrl_write(g_host_subctrl_base + HILINK_H25_CTRL, BIT10, BIT10, 0x0);
        } else {
            ret |= chip_subctrl_write(g_host_subctrl_base + HILINK_H25_CTRL, BIT9, BIT9, 0x0);
        }

        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_read_reg(&chip_info_tmp, RX_CSR80r, H25_RX_SPAREf, &rx_init_val);
        rx_init_val = (rx_init_val & 0xFC) + 0x2;
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR80r, H25_RX_SPAREf, rx_init_val);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR27r, H25_RX_TERM_FLOATING_EN_50OHMf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR107r, H25_RXTERM_CALf, 0xF);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR27r, H25_RX_TERM_CTRLf, 0x2);
    }

    HILINK_INFO("h25 rx_low_impedance config success");
    return ret;
}

static u32 hisds_pin_scenario_initial_h25(void)
{
    u32 ret = 0;

    /* h25_sds_apb_mode, 其他已确认无需配置 */
    ret = chip_subctrl_write(g_host_subctrl_base + HILINK_H25_CTRL, BIT6, BIT6, 0x1);
    osal_us_delay(1UL);

    HILINK_INFO("h25 pin_scenario_initial success");
    return ret;
}

u32 hisds_macro_step_init_h25(const chip_info_s *chip_info, const hilink_macro_init_s *macro_info)
{
    HILINK_CHK_RET(hisds_rx_low_impedance_h25(chip_info, H25_FULL_LANE_MASK), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_pin_scenario_initial_h25(), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_refclk_scenario_initial_h25(chip_info), HILINK_ERR_CODE_03);
    HILINK_CHK_RET(hisds_load_firmware_h25(chip_info), HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hisds_csr_scenario_config_h25(chip_info), HILINK_ERR_CODE_05);
    HILINK_CHK_RET(hisds_calibration_api_config_h25(chip_info, macro_info), HILINK_ERR_CODE_06);
    HILINK_CHK_RET(hisds_start_top_fsm_h25(chip_info), HILINK_ERR_CODE_07);
    HILINK_CHK_RET(hisds_normal_adapt_h25(chip_info, H25_FULL_LANE_MASK), HILINK_ERR_CODE_08);

    return SERDES_OK;
}
