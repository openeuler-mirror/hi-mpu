// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the adc api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

/* DPM(dynamic processing monitor). DPM module contains NMOS and PMOS voltage detection sensors,
 and temperature detection sensor. A certain formula can be used to calculate the corner value
 (including voltage and temperature) of the macro
 */
u32 chip_serdes_get_dpm_info(u32 chip_id, u32 macro_id, hilink_out_s *result)
{
    phisds_get_log hisds_get_dpm;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    hisds_get_dpm = (phisds_get_log)hilink_api_get_function(&chip_info, FUNC_ID_GET_DPM);
    if (hisds_get_dpm == NULL) {
        HILINK_DEBUG("chip%u macro%u get_dpm fail: no hisds_get_dpm operation\n",
            chip_id, macro_id);
        return HILINK_ERR_CODE_02;
    }

    HILINK_CHK_RET(hisds_get_dpm(&chip_info, result), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

