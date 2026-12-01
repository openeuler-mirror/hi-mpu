// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 lane reset func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_fw_com_cfg_h10.h"
#include "hilink_com_cfg_h10.h"
#include "chip.h"

u32 hisds_lane_reset_h10(chip_info_s *chip_info, u32 ds_mask)
{
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 power_set_field_id[] = {H10_ITFMG_LANE0_POWERDOWNf, H10_ITFMG_LANE1_POWERDOWNf};
    u32 ds_num = 0;
    u32 ds_index;
    u32 ret = 0;
    u32 use_mode = chip_serdes_get_cur_mode(chip_info->macro_id);

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_03);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_tmp, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, 0x0);

        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR15r, H10_TXREG_DRV_REF_PWRDNBf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR15r, H10_TXREG_CLK_REF_PWRDNBf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR15r, H10_RXREG_CLK_REF_PWRDNBf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR15r, H10_TXBIAS_PWRDNBf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR15r, H10_RXFE_VCMREF_PWRDNBf, 0x1);

        ret |= hisds_write_reg(&chip_info_tmp, H10_CP_CSR15r, power_set_field_id[ds_index & 0x1], 0x0);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
        if (use_mode != HILINK_USE_MODE_USB) { /* 待模拟部确认流程，USB暂时规避，不再等done */
            HILINK_CHK_RET(hisds_check_ds_fsm_done_h10(&chip_info_tmp), HILINK_ERR_CODE_02);
        }
    }

    return SERDES_OK;
}
