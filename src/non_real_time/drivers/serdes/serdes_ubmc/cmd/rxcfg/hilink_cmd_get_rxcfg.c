// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the get rxcfg subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

static u32 cmd_get_rxcfg_ctle(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    hilink_rx_para_s rx_params = {0};

    ret = chip_serdes_get_rx_ctle(chip_id, macro_id, ds_id, &rx_params);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, (void *)&rx_params, sizeof(hilink_rx_para_s)),
        HILINK_ERR_CODE_01);

    return ret;
}

static u32 cmd_get_rxcfg_dfe(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    hilink_serdes_rx_tap_s dfe_params = {0};

    ret = chip_serdes_get_rx_dfe(chip_id, macro_id, ds_id, &dfe_params);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, (void *)&dfe_params,
        sizeof(hilink_serdes_rx_tap_s)), HILINK_ERR_CODE_01);

    return ret;
}

u32 cmd_get_rxcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    switch (data_in->sub_cmd) {
        case 0:
            return cmd_get_rxcfg_ctle(data_in, data_out);
        case 1:
            return cmd_get_rxcfg_dfe(data_in, data_out);
        default:
            return HILINK_ERR_CODE_01;
    }
}
