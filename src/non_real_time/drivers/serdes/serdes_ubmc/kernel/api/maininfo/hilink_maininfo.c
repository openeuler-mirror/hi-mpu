// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink main info api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_api_comm.h"
#include "hilink_serdes.h"
#include "serdes_ker.h"

u32 chip_serdes_get_maininfo(u32 chip_id, u32 macro_id, u32 lane_id, hilink_brief_info_s *brief_info)
{
    phisds_get_maininfo hisds_get_maininfo;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHECK_PARA(g_serdes_probe_status == 0, HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    hisds_get_maininfo = (phisds_get_maininfo)hilink_api_get_function(&chip_info, FUNC_ID_GET_MAININFO);
    if (hisds_get_maininfo == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get dscfg fail: no hisds_get_maininfo operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_02;
    }
    HILINK_CHK_RET(hisds_get_maininfo(&chip_info, brief_info), HILINK_ERR_CODE_03);

    return SERDES_OK;
}
EXPORT_SYMBOL(chip_serdes_get_maininfo);

u32 chip_serdes_get_maininfo_ultra(u32 chip_id, u32 macro_id, u32 csds_id, hilink_out_s *result)
{
    phisds_get_dscfg hisds_get_dscfg;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    hisds_get_dscfg = (phisds_get_dscfg)hilink_api_get_function(&chip_info, FUNC_ID_GET_DS_CFG);
    if (hisds_get_dscfg == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get dscfg fail: no hisds_get_dscfg operation\n", chip_id, macro_id, csds_id);
        return HILINK_ERR_CODE_02;
    }
    HILINK_CHK_RET(hisds_get_dscfg(&chip_info, result), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

u32 chip_serdes_health_detect(u32 chip_id, u32 macro_id, u32 csds_id, hilink_out_s *result)
{
    phisds_get_dscfg hisds_health_detect;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    hisds_health_detect = (phisds_get_dscfg)hilink_api_get_function(&chip_info, FUNC_ID_HEALTH_DETECT);
    if (hisds_health_detect == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get health_detect fail: no hisds_health_detect operation\n",
            chip_id, macro_id, csds_id);
        return HILINK_ERR_CODE_02;
    }
    HILINK_CHK_RET(hisds_health_detect(&chip_info, result), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

u32 chip_serdes_get_maininfo_adapt_log(u32 chip_id, u32 macro_id, u32 csds_id, u32 sds_num, u32 grab_time)
{
    phisds_get_adapt_log hisds_get_adapt_log;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(grab_time == 0, HILINK_ERR_CODE_02);

    hisds_get_adapt_log = (phisds_get_adapt_log)hilink_api_get_function(&chip_info, FUNC_ID_GET_ADAPT_LOG);
    if (hisds_get_adapt_log == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get adapt log fail: no hisds_get_adapt_log operation\n",
            chip_id, macro_id, csds_id);
        return HILINK_ERR_CODE_03;
    }
    HILINK_CHK_RET(hisds_get_adapt_log(&chip_info, sds_num, grab_time), HILINK_ERR_CODE_04);

    return SERDES_OK;
}