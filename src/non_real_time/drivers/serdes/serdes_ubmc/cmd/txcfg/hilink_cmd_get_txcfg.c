// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the get txcfg subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_get_txcfg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    hilink_tx_para_s tx_params = {0};

    ret = chip_serdes_get_tx_cfg(chip_id, macro_id, ds_id, &tx_params);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, (void *)&tx_params, sizeof(hilink_tx_para_s)),
        HILINK_ERR_CODE_01);

    return ret;
}
