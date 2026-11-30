// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the set rxcfg subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"
#include "hilink_cmd_common.h"

static u32 cmd_set_rxcfg_ctle(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    hilink_rx_para_s *rx_params = (hilink_rx_para_s*)data_in->field;
    u32 i;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_set_rx_ctle(chip_id, macro_id, i, rx_params);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u set ctle fail sds_ret 0x%x\n", macro_id, i, sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_02);
    }

    return ret;
}

static u32 cmd_set_rxcfg_dfe(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    hilink_serdes_rx_tap_s *dfe_params = (hilink_serdes_rx_tap_s*)data_in->field;
    u32 i;

    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_03);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_set_rx_dfe(chip_id, macro_id, i, dfe_params);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u set dfe fail sds_ret 0x%x\n", macro_id, i, sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_02);
    }

    return ret;
}

u32 cmd_set_rxcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    switch (data_in->sub_cmd) {
        case 0:
            return cmd_set_rxcfg_ctle(data_in, data_out);
        case 1:
            return cmd_set_rxcfg_dfe(data_in, data_out);
        default:
            return HILINK_ERR_CODE_01;
    }
}
