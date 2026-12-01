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
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"

static u32 hisds_reg_mode_switch_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 reg_val = 0;
    u32 ds_num = 0;
    u32 ds_index;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR28r, H25_TX_FFE_ENABLE_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_LFDATA_ENABLE_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_LFDATA_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_ELECIDLE_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_temp, RX_CSR27r, H25_RX_TERM_CTRL_50OHM_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR27r, H25_RX_DC_AC_SEL_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_RESET_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_RESET_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_PHY_MODE_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_PHY_MODE_PIN_ENf, 0x0);

        ret |= hisds_read_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_MODE_PINf, &reg_val);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_MODEf, reg_val);

        ret |= hisds_read_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_MODE_PINf, &reg_val);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_MODEf, reg_val);
    }
    return ret;
}

static u32 hisds_pin_mode_switch_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    u32 ds_index;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        /* h25 phymode 只会为0 PCIe */
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_LFDATA_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_ELECIDLE_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR25r, H25_TX_LFDATA_ENABLE_PIN_ENf, 0x1);

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x1);

        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_PHY_MODE_PIN_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_PHY_MODE_PIN_ENf, 0x1);
    }
    return ret;
}

u32 hisds_ctrl_mode_switch_h25(const chip_info_s *chip_info, u32 ds_mask, u32 ctrl_mode)
{
    if (ctrl_mode == HILINK_CTRL_MODE_REG) { /* 0: 切换到寄存器控制 */
        HILINK_CHK_RET(hisds_reg_mode_switch_h25(chip_info, ds_mask), HILINK_ERR_CODE_01);
    } else { /* 1: 切换为顶层pin控制 */
        HILINK_CHK_RET(hisds_pin_mode_switch_h25(chip_info, ds_mask), HILINK_ERR_CODE_02);
    }
    return SERDES_OK;
}
