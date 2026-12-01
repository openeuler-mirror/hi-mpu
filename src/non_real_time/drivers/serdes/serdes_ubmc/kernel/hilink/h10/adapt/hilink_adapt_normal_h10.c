// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 adapt cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_fw_com_cfg_h10.h"
#include "hilink_com_cfg_h10.h"
#include "hilink_log.h"
#include "hilink_reg_data_h10.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "chip_data.h"

u32 hisds_normal_adapt_h10(chip_info_s *chip_info, u32 ds_mask)
{
    HILINK_CHK_RET(hisds_stop_ds_fw_task_h10(chip_info, ds_mask), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_init_adapt_h10(chip_info, ds_mask, SERDES_ENABLE), HILINK_ERR_CODE_02);

    return SERDES_OK;
}
