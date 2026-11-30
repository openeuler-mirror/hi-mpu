// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink data rate switch func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"

typedef struct {
    u32 speed;
    u32 lane_width;
    u32 speed_cfg_val;
} hilink_lanewidth_cfg_data_s;

static u32 hisds_data_rate_lane_width_get_h25(u32 speed, u32 *cur_lane_width, u32 *speed_cfg_val)
{
    u32 i;
    /* PCIE 各个速率用的数据位宽 00 = 20bit 2.5Gbps/5Gbps, 01 = 16bit 8Gbps, 11 = 32bit 8Gbps/16Gbps, 10 = 保留 */
    hilink_lanewidth_cfg_data_s cfg_data[] = {
        {2,  0x3, 0},
        {5,  0x3, 1},
        {8,  0x2, 2},
        {16, 0x4, 3},
    };

    for (i = 0; i < HILINK_ARRAY_CNT(cfg_data); i++) {
        if (speed == cfg_data[i].speed) {
            *cur_lane_width = cfg_data[i].lane_width;
            *speed_cfg_val = cfg_data[i].speed_cfg_val;
            return SERDES_OK;
        }
    }

    return SERDES_ERROR;
}

u32 hisds_data_rate_switch_h25(const chip_info_s *chip_info, u32 ds_mask, u32 speed)
{
    u32 ds_index;
    u32 ret = 0;
    u32 reg_val = 0;
    u32 lane_width = 0;
    u32 rate_cmd = 0;
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    u32 speed_val;

    HILINK_CHK_RET(hisds_data_rate_lane_width_get_h25(speed, &lane_width, &speed_val), HILINK_ERR_CODE_01);

    rate_cmd = 0x10000000 + ((lane_width << 6) & (0x1C0)) + speed_val; /* 6: index */

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_02);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        ret |= hisds_read_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, &reg_val);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, reg_val | 0x2);

        ret |= hisds_read_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, &reg_val);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, reg_val | 0x2);
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, rate_cmd);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, rate_cmd);
    }

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_temp, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
        ret |= hisds_write_reg(&chip_info_temp, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
    }

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_temp, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf,
            1, 12, 10), HILINK_ERR_CODE_03); /* wait 12 * 10us : 120us */
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_temp, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf,
            1, 12, 10), HILINK_ERR_CODE_04); /* wait 12 * 10us : 120us */
    }

    return ret;
}
