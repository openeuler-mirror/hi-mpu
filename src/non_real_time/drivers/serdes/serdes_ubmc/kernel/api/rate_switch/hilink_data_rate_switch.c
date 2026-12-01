// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is data rate switch api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "chip.h"
#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

u32 chip_serdes_datarate_switch(u32 chip_id, u32 macro_id, u32 dstx_mask, u32 dsrx_mask, u32 speed)
{
    u32 ret = 0;
    u32 ds_mask = (dsrx_mask << 16) | dstx_mask; /* high 16bit: rx, low 16bit: tx */
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};
    phisds_data_rate_switch hisds_data_rate_switch;

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA((ds_mask == 0), HILINK_ERR_CODE_02);
    hisds_data_rate_switch = (phisds_data_rate_switch)hilink_api_get_function(&chip_info, FUNC_ID_DATA_RATE_SWITCH);
    if (hisds_data_rate_switch == NULL) {
        osal_printf("chip%u macro%u switch data rate fail because of no function\n", chip_id, macro_id);
        return HILINK_ERR_CODE_03;
    }

    ret |= hisds_data_rate_switch(&chip_info, ds_mask, speed);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_04);

    return SERDES_OK;
}
