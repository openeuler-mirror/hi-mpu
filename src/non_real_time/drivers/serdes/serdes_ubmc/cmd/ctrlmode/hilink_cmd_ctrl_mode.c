// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the ctrl_mode cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_ctrl_mode_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_lane_id = data_in->cmd_para.start_sds_id;
    u32 lane_num = data_in->cmd_para.sds_num;
    u32 ctrl_mode = data_in->val;
    u32 ret;
    u32 ds_mask = 0;
    u32 i;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID | NEED_VAL),
        HILINK_ERR_CODE_01);

    for (i = start_lane_id; i < start_lane_id + lane_num; i++) {
        SET_BIT(ds_mask, i);
    }

    ret = chip_serdes_ctrl_mode_switch(chip_id, macro_id, ds_mask, ctrl_mode);
    if (ret != 0) {
        HILINK_ERROR("chip %u macro %u ds_mask %u ctrl_mode %u failed\n", chip_id, macro_id, ds_mask, ctrl_mode);
    }

    data_out->ret_val = ret;
    return ret;
}
