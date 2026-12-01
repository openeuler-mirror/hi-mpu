// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the set txcfg subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

static u32 cmd_set_txcfg_ffe(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    hilink_tx_para_s *tx_params = (hilink_tx_para_s *)data_in->field;
    u32 i;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_02);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_set_tx_cfg(chip_id, macro_id, i, tx_params);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u set ffe fail sds_ret 0x%x\n", macro_id, i, sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_03);
    }

    return ret;
}

static u32 cmd_set_txcfg_swing(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    u32 swing_value = data_in->val;
    u32 i;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_02);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_set_tx_swing(chip_id, macro_id, i, swing_value);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u set swing fail sds_ret 0x%x\n", macro_id, i, sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_03);
    }

    return ret;
}

u32 cmd_set_txcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    switch (data_in->sub_cmd) {
        case 0:
            return cmd_set_txcfg_ffe(data_in, data_out);
        case 1:
            return cmd_set_txcfg_swing(data_in, data_out);
        default:
            return HILINK_ERR_CODE_01;
    }
}
