// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink init func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h10.h"
#include "hilink_com_cfg_h10.h"
#include "hilink_fw_com_cfg_h10.h"
#include "hilink_log.h"
#include "reg_common_handle.h"
#include "chip_data.h"
#include "chip.h"

static u32 hisds_pma_comm_api_config_h10(const chip_info_s *chip_info, u32 usemode, u32 ssc_type)
{
    u32 ret = 0, i;
    u32 *cfg_reg = NULL;
    u32 dsapi_cfg_val[][2] = { /* 2: macroapi 0~1 */
    /* MACROAPI_CSR0          1 */
        {0x300F024, 0x010A1EE0}, /* sata */
        {0x300F024, 0x010A1EE1}, /* eth */
        {0x300F024, 0x020A2CC0}, /* dp */
        {0x8300F024, 0x010A1EE0}, /* usb */
    };

    u32 macroapi_cfg_reg[][2] = { /* 2: reg name + field name */
        {H10_MACROAPI_CSR0r, H10_MACROAPI_CSR0_ALLf},
        {H10_MACROAPI_CSR1r, H10_MACROAPI_CSR1_ALLf},
    };

    for (i = 0; i < HILINK_ARRAY_CNT(macroapi_cfg_reg); i++) {
        cfg_reg = macroapi_cfg_reg[i];
        ret |= hisds_write_reg(chip_info, cfg_reg[0], cfg_reg[1], dsapi_cfg_val[usemode - 2][i]); /* 2: index */
    }

    if (chip_info->macro_id == MACRO5) {
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR0r, H10_MACROAPI_CSR0_ALLf, 0x300F824);
        if (usemode == HILINK_USE_MODE_ETH) {
            ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR1r, H10_MACROAPI_CSR1_ALLf, 0x020A2CC1);
        }
    }

    if ((ssc_type != 0) && (usemode != HILINK_USE_MODE_ETH)) {
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR1r, H10_API_PLLB_SSC_ENf, 0x1);
    }

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

static u32 hisds_pma_protocol_api_config_h10(const chip_info_s *chip_info, u32 usemode)
{
    u32 ret = 0;

    if (usemode == HILINK_USE_MODE_ETH) {
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR10r, H10_API_ETH_TX_CFGf, 0xCB);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR11r, H10_API_ETH_RX_CFG1f, 0x801F09);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR12r, H10_API_ETH_RX_CFG2f, 0x4C202007);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR13r, H10_API_ETH_RX_CFG3f, 0x2082104);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR14r, H10_API_ETH_PLL_CFG1f, 0xC811586);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR15r, H10_API_ETH_PLL_CFG2f, 0x32000000);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR16r, H10_API_ETH_PLL_CFG3f, 0x46185186);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR17r, H10_API_ETH_PLL_CFG4f, 0x5000186);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR18r, H10_API_ETH_PLL_CFG5f, 0xC640147);
        ret |= hisds_write_reg(chip_info, H10_MACROAPI_CSR19r, H10_API_ETH_PLL_CFG6f, 0xA54);
    }

    return ret;
}

static u32 hisds_pma_api_config_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info)
{
    u32 usemode = macro_info->cs_info[0].use_mode;
    u32 ssc_type = macro_info->cs_info[0].ssc_type;

    HILINK_CHK_RET(chip_apb_interface_mode_h10(chip_info, SERDES_ASYNC), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_pma_comm_api_config_h10(chip_info, usemode, ssc_type), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_pma_protocol_api_config_h10(chip_info, usemode), HILINK_ERR_CODE_03);
    HILINK_INFO("h10 pma api config success");

    return SERDES_OK;
}

static u32 hisds_fsm_enabled_config_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info)
{
    u32 ret = 0;
    u32 usemode = macro_info->cs_info[0].use_mode;

    ret |= hisds_write_reg(chip_info, H10_CP_CSR12r, H10_CORE_FREQf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR5r, H10_REFCLK2PLLA_SELf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR5r, H10_REFCLK2PLLB_SELf, 0x1);

    /* 配置见频点表 */
    if (usemode == HILINK_USE_MODE_DP) {
        ret |= hisds_write_reg(chip_info, H10_CP_CSR23r, H10_CP_CSR23_ALLf, 0x33000000);
        ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE0_RATEf, 0x0);
        ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE1_RATEf, 0x0);
    } else if (usemode == HILINK_USE_MODE_USB) {
        ret |= hisds_write_reg(chip_info, H10_CP_CSR23r, H10_CP_CSR23_ALLf, 0x10000000);
        ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE0_RATEf, 0x0);
    } else if (usemode == HILINK_USE_MODE_SATA) {
        ret |= hisds_write_reg(chip_info, H10_CP_CSR23r, H10_CP_CSR23_ALLf, 0x20000000);
        ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE0_RATEf, 0x0);
    } else if (usemode == HILINK_USE_MODE_ETH) {
        ret |= hisds_write_reg(chip_info, H10_CP_CSR23r, H10_CP_CSR23_ALLf, 0x80000000);
        ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE0_RATEf, 0x0);
        if (chip_info->macro_id == MACRO5) {
            ret |= hisds_write_reg(chip_info, H10_CP_CSR23r, H10_CP_CSR23_ALLf, 0x88000000);
            ret |= hisds_write_reg(chip_info, H10_CP_CSR18r, H10_ITFMG_LANE1_RATEf, 0x0);
        }
    }

    ret |= hisds_write_reg(chip_info, H10_CP_CSR3r, H10_TOP_FSM_START_ADDRf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR3r, H10_TOP_FSM_STARTf, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    /* 500, 20: wait 500 * 20 us */
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_CP_CSR7r, H10_TOP_FSM_DONEf, 0x1, 500, 20), HILINK_ERR_CODE_02);
    HILINK_INFO("h10 top fsm start success");

    return SERDES_OK;
}

static u32 hisds_csr_scenrio_lane_config_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info)
{
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 use_mode = macro_info->ds_info[0].use_mode;
    u32 tx_deemph, reg_val = 0;

    if (use_mode == HILINK_USE_MODE_ETH) {
        tx_deemph = 0x6480;
    } else if (use_mode == HILINK_USE_MODE_DP) {
        tx_deemph = 0x600;
    } else {
        tx_deemph = 0x4500;
    }

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        chip_info_tmp.csds_id = (u8)ds_index;
        /* 当前为pin控制，需要切到寄存器控制，配置完成后再恢复pin控制 */
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR35r, H10_ITFMG_TX_DEEMPH_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATION_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR36r, H10_ITFMG_TX_DEEMPHf, 0x2);
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR36r, H10_ITFMG_TX_DEEMPHf, tx_deemph);
        ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATIONf, 0x1);
        if (use_mode != HILINK_USE_MODE_ETH) {
            ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR35r, H10_ITFMG_TX_DEEMPH_PIN_ENf, 0x1);
            ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATION_PIN_ENf, 0x1);
        }
    }

    if ((use_mode == HILINK_USE_MODE_DP) || (use_mode == HILINK_USE_MODE_ETH)) {
        ret |= hisds_power_mode_switch_h10(chip_info, 0x0, BIT(ds_num) - 1);
    }

    if (use_mode == HILINK_USE_MODE_DP) {
        for (ds_index = 0; ds_index < ds_num; ds_index++) {
            chip_info_tmp.csds_id = (u8)ds_index;
            ret |= hisds_read_reg(&chip_info_tmp, H10_TX_CSR44r, H10_TX_CSR44_ALLf, &reg_val);
            SERDES_SET_FIELD(reg_val, 13, 3, 0x7); /* 13, 3: bit[15:13]配1 */
            SERDES_SET_FIELD(reg_val, 9, 1, 0x1); /* 9, 1: bit[9]配1 */
            if (ds_index == 0) {
                SERDES_SET_FIELD(reg_val, 6, 2, 0x2); /* 6, 2: bit[7:6]配2 */
            }
            ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR44r, H10_TX_CSR44_ALLf, reg_val);
        }
    }

    if (use_mode == HILINK_USE_MODE_ETH) {
        for (ds_index = 0; ds_index < ds_num; ds_index++) {
            chip_info_tmp.csds_id = (u8)ds_index;
            ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR35r, H10_ITFMG_TX_ELECIDLE_PIN_ENf, 0x0);
            ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR36r, H10_ITFMG_TX_ELECIDLEf, 0x0);
        }
    }

    HILINK_INFO("h10 scenario config success");
    return ret;
}

static u32 hisds_pre_adapt_api_cfg_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info)
{
    return hisds_adapt_ds_api_config_h10(chip_info, H10_FULL_LANE_MASK);
}

u32 hisds_macro_step_init_h10(const chip_info_s *chip_info, hilink_macro_init_s *macro_info)
{
    HILINK_CHK_RET(hisds_load_firmware_h10(chip_info), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_pma_api_config_h10(chip_info, macro_info), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_fsm_enabled_config_h10(chip_info, macro_info), HILINK_ERR_CODE_03);
    HILINK_CHK_RET(hisds_csr_scenrio_lane_config_h10(chip_info, macro_info), HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hisds_pre_adapt_api_cfg_h10(chip_info, macro_info), HILINK_ERR_CODE_05);

    return SERDES_OK;
}
