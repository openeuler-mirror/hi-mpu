// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of h25 tx_cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_com_cfg_h25.h"
#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"

#define TX_DRV_CTRL_CMD_ID 0x40000000
u32 hisds_set_tx_fir_api_h25(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg)
{
    u32 ret;
    u32 tx_deemph;

    /* 6,12: offset */
    tx_deemph = (u32)tx_cfg->fir_pre1 | ((u32)tx_cfg->fir_main << 6) | ((u32)tx_cfg->fir_post1 << 12);
    ret = hisds_write_reg(chip_info, TX_CSR28r, H25_TX_DEEMPHf, tx_deemph);

    return ret;
}

#define TX_PARAM_WIDTH 6
u32 hisds_get_tx_fir_api_h25(const chip_info_s *chip_info, hilink_tx_para_s *tx_cfg)
{
    u32 ret;
    u32 reg_val = 0;

    ret = hisds_read_reg(chip_info, TX_CSR28r, H25_TX_DEEMPHf, &reg_val);
    tx_cfg->fir_pre1 = SERDES_GET_FIELD(reg_val, 0, TX_PARAM_WIDTH);
    tx_cfg->fir_main = SERDES_GET_FIELD(reg_val, 6, TX_PARAM_WIDTH); /* 6: offset */
    tx_cfg->fir_post1 = SERDES_GET_FIELD(reg_val, 12, TX_PARAM_WIDTH); /* 12: offset */

    return ret;
}
