// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the loop cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

static u32 cmd_get_loopback(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    u32 i;
    serdes_loopback_type_e loopback_type = SERDES_LOOPBACK_ALL_DISABLE;
    u32 lpbk_type_val;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_02);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_get_loopback(chip_id, macro_id, i, &loopback_type);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u loopback status get failed sds_ret 0x%x\n", macro_id, i, sds_ret);
        }
        ret |= sds_ret;
        lpbk_type_val = (u32)loopback_type;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, (sds_ret == 0 ? 0 : 1) << i,
            (void *)&lpbk_type_val, sizeof(u32)), HILINK_ERR_CODE_03);
    }

    return ret;
}

static u32 cmd_set_loopback(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    u32 i;
    const char *loopback_type_str[SERDES_LOOPBACK_END] = {
        "disable", "par_tx2rx", "par_rx2tx", "ser_tx2rx", "ser_rx2tx", "ser_special"
    };

    serdes_loopback_type_e loopback_type = (serdes_loopback_type_e)data_in->val;
    HILINK_CHECK_PARA(loopback_type >= SERDES_LOOPBACK_END, HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_02);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_03);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_set_loopback(chip_id, macro_id, i, loopback_type);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u set loopback %s failed sds_ret 0x%x\n",
                macro_id, i, loopback_type_str[loopback_type], sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_04);
    }

    return ret;
}

u32 cmd_loopback_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    if (data_in->rw == HILINK_RW_TYPE_WRITE) {
        return cmd_set_loopback(data_in, data_out);
    } else {
        return cmd_get_loopback(data_in, data_out);
    }
}
