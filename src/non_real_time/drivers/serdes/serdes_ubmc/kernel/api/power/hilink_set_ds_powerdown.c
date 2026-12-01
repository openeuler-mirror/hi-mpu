// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the Implementation of the serdes ds power state set api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_comm.h"

/* Set ds/dstx/dsrx power down */
u32 chip_serdes_set_ds_powerdown(u32 chip_id, u32 macro_id, u32 lane_mask, serdes_module_e module)
{
    phisds_set_ds_power hisds_set_ds_powerdown;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(module >= SERDES_MODULE_END, HILINK_ERR_CODE_02);
    hisds_set_ds_powerdown = (phisds_set_ds_power)hilink_api_get_function(&chip_info, FUNC_ID_SET_DS_POWERDOWN);
    if (hisds_set_ds_powerdown == NULL) {
        HILINK_DEBUG("chip%u macro%u ds0x%x set_ds_powerdown fail: no set_ds_powerdown operation\n",
            chip_id, macro_id, lane_mask);
        return HILINK_ERR_CODE_03;
    }
    HILINK_CHK_RET(hisds_set_ds_powerdown(&chip_info, lane_mask, module), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
