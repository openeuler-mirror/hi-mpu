// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink ctrl_mode func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"

u32 chip_serdes_ctrl_mode_switch(u32 chip_id, u32 macro_id, u32 ds_mask, u32 ctrl_mode)
{
    phisds_ctrl_mode_switch hisds_ctrl_mode_switch;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(ctrl_mode >= HILINK_CTRL_MODE_END, HILINK_ERR_CODE_01);

    hisds_ctrl_mode_switch = (phisds_ctrl_mode_switch)hilink_api_get_function(&chip_info, FUNC_ID_CONTROL_MODE_SWITCH);
    if (hisds_ctrl_mode_switch == NULL) {
        HILINK_DEBUG("chip%u macro%u ctrl_mode_switch fail: no hisds_ctrl_mode_switch operation\n",
            chip_id, macro_id);
        return HILINK_ERR_CODE_02;
    }

    HILINK_CHK_RET(hisds_ctrl_mode_switch(&chip_info, ds_mask, ctrl_mode), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

