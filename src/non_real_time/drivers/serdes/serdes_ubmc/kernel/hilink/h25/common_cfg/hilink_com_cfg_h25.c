// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink init func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_log.h"
#include "hilink_comm.h"
#include "chip_data.h"
#include "hilink_com_cfg_h25.h"

u32 hisds_get_ds_num_h25(const chip_info_s *chip_info, u32 *ds_num)
{
    u32 reg_val = 0;

    HILINK_CHK_RET(hisds_read_reg(chip_info, CP_CSR0r, H25_DDS_NUMf, &reg_val), HILINK_ERR_CODE_01);
    *ds_num = reg_val * 2; /* 2: dds = 2ds */
    HILINK_CHECK_PARA(*ds_num > 2, HILINK_ERR_CODE_02); /* 2: 2lane */

    return SERDES_OK;
}

u32 hisds_set_mcu_reset_h25(const chip_info_s *chip_info, serdes_reset_type_e reset_type)
{
    u32 ret = 0;

    if (reset_type == SERDES_UNDO_RESET) {
        ret |= hisds_write_reg(chip_info, CP_CSR21r, H25_RV_CLK_SOFT_RSTNf, 0x1);
        ret |= hisds_write_reg(chip_info, CP_CSR21r, H25_RV_CLK_ENf, 0x1);
        ret |= hisds_write_reg(chip_info, CP_CSR33r, H25_CORE_WAITf, 0x1);
        ret |= hisds_write_reg(chip_info, CP_CSR28r, H25_POR_RST_PCf, 0x8C00);
        ret |= hisds_write_reg(chip_info, CP_CSR33r, H25_CORE_WAITf, 0x0);
        return ret;
    }

    ret |= hisds_write_reg(chip_info, CP_CSR21r, H25_RV_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR21r, H25_RV_CLK_SOFT_RSTNf, 0x0);
    ret |= hisds_write_reg(chip_info, CP_CSR33r, H25_CORE_WAITf, 0x1);

    return ret;
}

u32 hisds_get_rx_ctle_h25(const chip_info_s *chip_info, h25_serdes_ctle_s *ctle_cfg)
{
    u32 ret = 0;
    u32 reg_val = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RX_CSR92_ALLf, &reg_val);
    ctle_cfg->vga1_gain = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_VGA1_GAIN_GRAYf);

    ret |= hisds_read_reg(chip_info, RX_CSR90r, H25_RX_CSR90_ALLf, &reg_val);
    ctle_cfg->eq1_lfboost = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ1_LFBOOST_GRAYf);
    ctle_cfg->eq1_hfboost = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ1_HFBOOST_GRAYf);
    ctle_cfg->eq1_sqch = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ1_SQUELCH_GRAYf);

    ret |= hisds_read_reg(chip_info, RX_CSR91r, H25_RX_CSR91_ALLf, &reg_val);
    ctle_cfg->eq2_lfboost = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ2_LFBOOST_GRAYf);
    ctle_cfg->eq2_hfboost = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ2_HFBOOST_GRAYf);
    ctle_cfg->eq2_sqch = (u8)hisds_get_field(chip_info, reg_val, H25_RXCTLE_EQ2_SQUELCH_GRAYf);

    return ret;
}

u32 hisds_set_rx_ctle_h25(const chip_info_s *chip_info, h25_serdes_ctle_s *ctle_cfg)
{
    u32 ret = 0;
    u32 ctle_index;
    u8 *ctle_params = (u8 *)ctle_cfg;
    serdes_reg_field_s cfg_reg[] = {
        {RX_CSR92r, H25_RXCTLE_VGA1_GAIN_GRAYf}, {RX_CSR90r, H25_RXCTLE_EQ1_LFBOOST_GRAYf},
        {RX_CSR91r, H25_RXCTLE_EQ2_LFBOOST_GRAYf}, {RX_CSR90r, H25_RXCTLE_EQ1_HFBOOST_GRAYf},
        {RX_CSR91r, H25_RXCTLE_EQ2_HFBOOST_GRAYf}, {RX_CSR90r, H25_RXCTLE_EQ1_SQUELCH_GRAYf},
        {RX_CSR91r, H25_RXCTLE_EQ2_SQUELCH_GRAYf},
    };

    for (ctle_index = 0; ctle_index < HILINK_ARRAY_CNT(cfg_reg); ctle_index++) {
        if (*(ctle_params + ctle_index) != 0xFF) { /* 0xFF: invalid flag */
            ret |= hisds_init_reg_write_ensure(chip_info, cfg_reg[ctle_index].reg_id, cfg_reg[ctle_index].field_id,
                *(ctle_params + ctle_index));
        }
    }

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

static serdes_reg_field_s g_dfe_cfg_reg_h25[] = {
    {RX_CSR43r, H25_RX_CEN_TAP1f},
    {RX_CSR43r, H25_RX_CEN_TAP2f},
};

u32 hisds_get_rx_dfe_h25(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg)
{
    u32 ret = 0;
    u32 i;
    s32 reg_val = 0;

    for (i = 0; i < HILINK_ARRAY_CNT(g_dfe_cfg_reg_h25); i++) {
        ret |= hisds_read_reg_with_sign(chip_info, g_dfe_cfg_reg_h25[i].reg_id, g_dfe_cfg_reg_h25[i].field_id,
            &reg_val);
        dfe_cfg->tap_value[i] = (s16)reg_val;
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

u32 hisds_set_rx_dfe_h25(const chip_info_s *chip_info, const hilink_serdes_rx_tap_s *dfe_cfg)
{
    u32 ret = 0;
    u32 tap1_val, tap2_val;

    HILINK_CHECK_PARA(dfe_cfg->tap_value[0] < -512, HILINK_ERR_CODE_01); /* 512 : -0.5dB */
    HILINK_CHECK_PARA(dfe_cfg->tap_value[1] < -128, HILINK_ERR_CODE_02); /* 128 : -0.25dB */

    tap1_val = (dfe_cfg->tap_value[0] >= 0) ? dfe_cfg->tap_value[0] : (dfe_cfg->tap_value[0] + 512); /* 512 : -0.5dB */
    ret |= hisds_write_reg_with_sign(chip_info, g_dfe_cfg_reg_h25[0].reg_id, g_dfe_cfg_reg_h25[0].field_id, tap1_val);

    tap2_val = (dfe_cfg->tap_value[1] >= 0) ? dfe_cfg->tap_value[1] : (dfe_cfg->tap_value[1] + 128); /* 128 : -0.25dB */
    ret |= hisds_write_reg_with_sign(chip_info, g_dfe_cfg_reg_h25[1].reg_id, g_dfe_cfg_reg_h25[1].field_id, tap2_val);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    return SERDES_OK;
}

u32 hisds_power_mode_switch_h25(const chip_info_s *chip_info, u32 target_power_mode)
{
    u32 cur_power = 0;
    u32 ret = 0;
    u32 reg_val = 0;

    ret |= hisds_read_reg(chip_info, TX_CSR21r, H25_TX_CURR_POWER_STATUSf, &cur_power);
    if (cur_power == target_power_mode) {
        return SERDES_OK;
    }

    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, &reg_val);
    ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, reg_val | 0x1);
    ret |= hisds_read_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, &reg_val);
    ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, reg_val | 0x1);

    if (target_power_mode > cur_power) { /* 进入低功耗 */
        ret |= hisds_write_reg(chip_info, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, target_power_mode);
        ret |= hisds_write_reg(chip_info, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, target_power_mode);
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
    } else { /* 退出低功耗 */
        ret |= hisds_write_reg(chip_info, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, target_power_mode);
        ret |= hisds_write_reg(chip_info, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, target_power_mode);
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
    }

    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x1,
        12, 10), HILINK_ERR_CODE_01); /* wait 12*10us */
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x1,
        12, 10), HILINK_ERR_CODE_02); /* wait 12*10us */

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}
