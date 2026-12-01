// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is for h10 set serdes ds power down
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h10.h"
#include "hilink_fw_com_cfg_h10.h"
#include "hilink_comm.h"

u32 hisds_set_ds_powerdown_h10(const chip_info_s *chip_info, u32 ds_mask, serdes_module_e module)
{
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 power_set_field_id[] = {H10_ITFMG_LANE0_POWERDOWNf, H10_ITFMG_LANE1_POWERDOWNf};
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    u32 ds_index;
    u32 ret = 0;

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_temp, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_CP_CSR15r, power_set_field_id[ds_index & 0x1], 0x3);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);

        HILINK_CHK_RET(hisds_check_ds_fsm_done_h10(&chip_info_temp), HILINK_ERR_CODE_02);

        ret |= hisds_write_reg(&chip_info_temp, H10_RX_CSR15r, H10_RXFE_VCMREF_PWRDNBf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR15r, H10_TXREG_DRV_REF_PWRDNBf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR15r, H10_TXREG_CLK_REF_PWRDNBf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR15r, H10_RXREG_CLK_REF_PWRDNBf, 0x0);
        ret |= hisds_write_reg(&chip_info_temp, H10_TX_CSR15r, H10_TXBIAS_PWRDNBf, 0x0);
    }

    return ret;
}
