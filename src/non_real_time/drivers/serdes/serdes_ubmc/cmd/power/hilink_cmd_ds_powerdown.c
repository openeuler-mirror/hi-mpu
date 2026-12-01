// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the set_ds_power_down subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_comm.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_ds_powerdown_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ds_id;
    u32 ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 ds_num = data_in->cmd_para.sds_num;
    serdes_module_e type = (serdes_module_e)data_in->sub_cmd;
    u32 ds_mask = 0;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);

    for (ds_id = start_sds_id; ds_id < start_sds_id + ds_num; ds_id++) {
        SET_BIT(ds_mask, ds_id);
    }
    ret = chip_serdes_set_ds_powerdown(chip_id, macro_id, ds_mask, type);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, NULL, 0), HILINK_ERR_CODE_02);

    return ret;
}
