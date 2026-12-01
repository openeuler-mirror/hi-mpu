// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the prbs cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

static u32 cmd_prbs_get_type(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    serdes_prbs_type_e prbs_type_tx = SERDES_PRBS_DISABLE;
    serdes_prbs_type_e prbs_type_rx = SERDES_PRBS_DISABLE;
    u32 prbs_type_tx_val, prbs_type_rx_val;

    ret = chip_serdes_get_prbs(chip_id, macro_id, ds_id, SERDES_DIRECTION_TX, &prbs_type_tx);
    ret |= chip_serdes_get_prbs(chip_id, macro_id, ds_id, SERDES_DIRECTION_RX, &prbs_type_rx);
    if (ret != 0) {
        HILINK_ERROR("macro %u lane %u txrx prbs type get failed, ret 0x%x\n",
            macro_id, data_in->cmd_para.start_sds_id, ret);
    }

    prbs_type_tx_val = (u32)prbs_type_tx;
    prbs_type_rx_val = (u32)prbs_type_rx;
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, ret, (void *)&prbs_type_tx_val, sizeof(u32)),
        HILINK_ERR_CODE_01);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, ret, (void *)&prbs_type_rx_val, sizeof(u32)),
        HILINK_ERR_CODE_02);

    return ret;
}

static u32 cmd_prbs_get_status(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 i;
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    serdes_prbs_status_s status = {0};

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_02);

    for (i = start_sds_id; i < end_sds_id; i++) {
        sds_ret = chip_serdes_get_prbs_status(chip_id, macro_id, i, &status);
        if (sds_ret != 0 || (status.check_type >= SERDES_PRBS_END)) {
            HILINK_ERROR("macro %u lane %u read err sds_ret 0x%x, check_type %u\n", macro_id, i, sds_ret,
                status.check_type);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, (sds_ret == 0 ? 0 : 1) << i,
            (void *)&status, sizeof(serdes_prbs_status_s)), HILINK_ERR_CODE_03);
    }

    return ret;
}

static u32 cmd_prbs_set_type(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 i;
    u32 ret = 0;
    u32 sds_ret = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    const char *prbs_direction_str[SERDES_DIRECTION_END] = {"tx", "rx", "txrx"};
    const char *prbs_type_str[SERDES_PRBS_END] = {
        "disable", "prbs7", "prbs9", "prbs10", "prbs11", "prbs15",
        "prbs20", "prbs23", "prbs31", "userdefine",
    };
    serdes_prbs_set_s set_info;
    hilink_prbs_self_define_data_s *self_define_data = (hilink_prbs_self_define_data_s *)data_in->field;

    set_info.direction = (serdes_direction_e)data_in->rsvd;
    HILINK_CHECK_PARA(set_info.direction >= SERDES_DIRECTION_END, HILINK_ERR_CODE_01);
    set_info.prbs_type = (serdes_prbs_type_e)data_in->val;
    HILINK_CHECK_PARA(set_info.prbs_type >= SERDES_PRBS_END, HILINK_ERR_CODE_02);
    set_info.self_define_data = NULL;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_03);
    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, data_in->cmd_para.sds_num, end_sds_id, HILINK_ERR_CODE_04);

    for (i = start_sds_id; i < end_sds_id; i++) {
        if ((data_in->val == SERDES_PRBS_SELF_DEFINE) && (set_info.direction != SERDES_DIRECTION_RX)) {
            set_info.self_define_data = self_define_data;
        }
        sds_ret = chip_serdes_set_prbs(chip_id, macro_id, i, &set_info);
        if (sds_ret != 0) {
            HILINK_ERROR("macro %u lane %u prbs %s set %s fail sds_ret 0x%x\n",
                macro_id, i, prbs_direction_str[set_info.direction], prbs_type_str[set_info.prbs_type], sds_ret);
        }
        ret |= sds_ret;
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, (sds_ret == 0 ? 0 : 1) << i, NULL, 0),
            HILINK_ERR_CODE_05);
    }

    return ret;
}

u32 cmd_prbs_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    /* 0 : sub_cmd HILINK_CMD_TEST_PRBS_SUB_STATUS */
    if (data_in->sub_cmd == 0) {
        return cmd_prbs_get_status(data_in, data_out);
    } else if (data_in->rw == HILINK_RW_TYPE_WRITE) {
        return cmd_prbs_set_type(data_in, data_out);
    } else {
        return cmd_prbs_get_type(data_in, data_out);
    }
}
