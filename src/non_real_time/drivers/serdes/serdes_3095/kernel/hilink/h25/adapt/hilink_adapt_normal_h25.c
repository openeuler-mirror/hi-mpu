// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 adapt cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_com_cfg_h25.h"
#include "hilink_log.h"
#include "hilink_reg_data_h25.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "chip_data.h"

static u32 hisds_check_dlos_start_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR24r, H25_RX_LOS_DLOS_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_DLOS_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR24r, H25_RX_LOS_DLOS_THRf, 0x4);
    ret |= hisds_write_reg(chip_info, RX_CSR24r, H25_RX_LOS_DLOS_WINf, 0x7);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_DLOS_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR24r, H25_RX_LOS_DLOS_ENf, 0x1);
    osal_us_delay(5UL);

    return ret;
}

static u32 hisds_pplos_start_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR39r, H25_RX_TRP_DET_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR39r, H25_RX_TRP_DET_STATUSf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR39r, H25_RX_TRP_DET_THRf, 0x2);
    ret |= hisds_write_reg(chip_info, RX_CSR39r, H25_RX_TRP_DET_WINf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR39r, H25_RX_TRP_DET_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_DLOS_CLK_ENf, 0x1);
    osal_us_delay(1UL);

    return ret;
}

static u32 hisds_macro_config_after_calib_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    ret |= hisds_write_reg(chip_info, CP_CSR17r, H25_RV_CP_FSM_INTf, 0x0);

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR13r, H25_TX_FSM_INT1f, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR13r, H25_RX_FSM_INT1f, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR75r, H25_RX_DIG_SPARE0f, 0x0);
        ret |= hisds_check_dlos_start_h25(&chip_info_tmp);
        ret |= hisds_pplos_start_h25(&chip_info_tmp);
    }

    return ret;
}

u32 hisds_normal_adapt_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    HILINK_CHK_RET(hisds_macro_config_after_calib_h25(chip_info, H25_FULL_LANE_MASK), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_set_mcu_reset_h25(chip_info, SERDES_UNDO_RESET), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_stop_fw_task_h25(chip_info, ds_mask), HILINK_ERR_CODE_03);
    HILINK_CHK_RET(hisds_adapt_cs_cont_api_config_h25(chip_info), HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hisds_adapt_ds_api_config_h25(chip_info, ds_mask), HILINK_ERR_CODE_05);
    HILINK_CHK_RET(hisds_init_adapt_h25(chip_info, ds_mask, SERDES_DISABLE), HILINK_ERR_CODE_06);
    HILINK_CHK_RET(hisds_continous_adapt_h25(chip_info, ds_mask, SERDES_ENABLE), HILINK_ERR_CODE_07);
    return SERDES_OK;
}
