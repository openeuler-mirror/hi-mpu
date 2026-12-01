// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink ctrl mode func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_com_cfg_h10.h"

static u32 hisds_reg_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    u32 ds_index;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_RATE_PIN_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR14r, H10_ITFMG_LANEX_WIDTH_PIN_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR14r, H10_ITFMG_LANEX_PHY_MODE_PIN_ENf, 0x0);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATION_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EYEDIAG_START_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_TRAINING_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_PCS_RCV_EIOS_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_MARGIN_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DEEMPH_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DETECTRX_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_ELECIDLE_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_LFPS_EN_PIN_ENf, 0x0);
    }
    return ret;
}

static u32 hisds_pin_pcie_sata_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    u32 ds_index;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATION_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EYEDIAG_START_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_TRAINING_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_PCS_RCV_EIOS_PIN_ENf, 0x1);

        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_MARGIN_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DEEMPH_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DETECTRX_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_ELECIDLE_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_LFPS_EN_PIN_ENf, 0x0);
    }
    return ret;
}

static u32 hisds_pin_usb_xge_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    u32 ds_index;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_TERMINATION_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_IN_PROGRASS_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EYEDIAG_START_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_EQ_TRAINING_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR42r, H10_ITFMG_RX_PCS_RCV_EIOS_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_MARGIN_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DEEMPH_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_DETECTRX_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_ELECIDLE_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR35r, H10_ITFMG_TX_LFPS_EN_PIN_ENf, 0x1);
    }
    return ret;
}

static u32 hisds_pin_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 phy_mode = 0;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    ret |= hisds_read_reg(&chip_info_temp, H10_RX_CSR43r, H10_RX_PHY_MODE_STATUSf, &phy_mode);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR14r, H10_ITFMG_LANEX_PHY_MODE_PIN_ENf, 0xff);

    if (phy_mode != 8) { /* 8: XGE模式 */
        ret |= hisds_write_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_RATE_PIN_ENf, 0xff);
        if (phy_mode != 2) { /* 2: SAS模式不对外开放powerdown pin控制 */
            ret |= hisds_write_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, 0xff);
        }
        ret |= hisds_write_reg(chip_info, H10_CP_CSR14r, H10_ITFMG_LANEX_WIDTH_PIN_ENf, 0xff);
    }

    if (phy_mode == 0 || phy_mode == 2) { /* 0: PCIE 2：SATA */
        HILINK_CHK_RET(hisds_pin_pcie_sata_mode_switch_h10(chip_info, ds_mask), HILINK_ERR_CODE_01);
    } else {
        HILINK_CHK_RET(hisds_pin_usb_xge_mode_switch_h10(chip_info, ds_mask), HILINK_ERR_CODE_02);
    }
    return ret;
}

u32 hisds_ctrl_mode_switch_h10(const chip_info_s *chip_info, u32 ds_mask, u32 ctrl_mode)
{
    if (ctrl_mode == HILINK_CTRL_MODE_REG) { /* 0: 切换到寄存器控制 */
        HILINK_CHK_RET(hisds_reg_mode_switch_h10(chip_info, ds_mask), HILINK_ERR_CODE_01);
    } else { /* 1: 切换为顶层pin控制 */
        HILINK_CHK_RET(hisds_pin_mode_switch_h10(chip_info, ds_mask), HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}
