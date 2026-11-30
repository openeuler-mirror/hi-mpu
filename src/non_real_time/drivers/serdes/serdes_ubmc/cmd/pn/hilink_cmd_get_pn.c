// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the get_pn subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_get_pn_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id;
    u32 start_ds_id = data_in->cmd_para.start_sds_id;
    u32 end_ds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    serdes_direction_e direction = (serdes_direction_e)data_in->rsvd;
    u32 pn_result = 0;
    u32 err_code = 0;

    const char *str_dir[SERDES_DIRECTION_END] = {"tx", "rx", "txrx"};
    HILINK_CHECK_PARA(direction >= SERDES_DIRECTION_TX_RX, HILINK_ERR_CODE_01);

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_02);
    for (ds_id = start_ds_id; ds_id < end_ds_id; ds_id++) {
        ret = chip_serdes_get_pn(chip_id, macro_id, ds_id, direction, &pn_result);
        if (ret != 0) {
            HILINK_ERROR("macro %u lane %u direction %s get pn fail, ret= 0x%x\n",
                macro_id, ds_id, str_dir[direction], ret);
        }
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (ret == 0 ? 0 : 1) << ds_id, (void *)&pn_result,
            sizeof(u32)), HILINK_ERR_CODE_03);
        err_code |= ret;
    }

    return err_code;
}
