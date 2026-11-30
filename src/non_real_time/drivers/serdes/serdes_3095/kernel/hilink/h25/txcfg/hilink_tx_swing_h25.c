// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 tx_swing func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_log.h"

u32 hisds_set_tx_swing_h25(const chip_info_s *chip_info, u32 swing)
{
    return hisds_write_reg(chip_info, TX_CSR28r, H25_TX_MARGINf, swing);
}

u32 hisds_get_tx_swing_h25(const chip_info_s *chip_info, u32 *swing)
{
    HILINK_CHECK_PARA(swing == NULL, HILINK_ERR_CODE_01);
    return hisds_read_reg(chip_info, TX_CSR28r, H25_TX_MARGINf, swing);
}
