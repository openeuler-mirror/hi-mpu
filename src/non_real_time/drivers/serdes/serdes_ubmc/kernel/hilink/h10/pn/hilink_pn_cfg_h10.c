// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 pn cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_serdes.h"

u32 hisds_get_pn_h10(const chip_info_s *chip_info,
    serdes_direction_e direction, u32 *pn_en)
{
    if (direction == SERDES_DIRECTION_TX) {
        return hisds_read_reg(chip_info, H10_TX_CSR25r, H10_TX_POLARITY_ENf, pn_en);
    }
    return hisds_read_reg(chip_info, H10_RX_CSR38r, H10_RX_POLARITY_ENf, pn_en);
}

u32 hisds_set_pn_h10(const chip_info_s *chip_info,
    serdes_direction_e direction, u32 pn_en)
{
    if (direction == SERDES_DIRECTION_TX) {
        return hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_POLARITY_ENf, pn_en);
    }
    return hisds_write_reg(chip_info, H10_RX_CSR38r, H10_RX_POLARITY_ENf, pn_en);
}