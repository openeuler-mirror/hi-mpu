// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 lane reset func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_com_cfg_h25.h"

static u32 hisds_ds_enable_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    chip_info_s chip_info_tmp0 = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    u32 reg_val = 0;
    u32 ret = 0;
    u32 ds_id;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }

        HILINK_DEBUG("lane%u ds_enable", ds_id);
        chip_info_tmp.csds_id = (u8)ds_id;
        /* 第一步: 恢复CDR */
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR22r, H25_RX_CDR_SOFT_RSTNf, 0x1);
        /* 第二步: 开启DaulDsSq1BiasPowerUp, Bias在lane0配置 */
        ret |= hisds_write_reg(&chip_info_tmp0, TX_CSR3r, H25_TX_FSM_START_ADDRf, 0x4C);
        ret |= hisds_write_reg(&chip_info_tmp0, TX_CSR3r, H25_TX_FSM_STARTf, 0x1);
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x0, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_02);
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, TX_CSR7r, H25_TX_FSM_DONEf, 0x1, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_03);
        /* 第三步: DsSq2ClkPowerUp TXCLK LDO  */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_START_ADDRf, 0x4E);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x1);
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x0, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_04);
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, TX_CSR7r, H25_TX_FSM_DONEf, 0x1, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_05);
        /* 第四步: 恢复ds spine clk选源 */
        ret |= hisds_read_reg(&chip_info_tmp, DSAPI_CSR1r, H25_DS_PCIE_LINK_MAPPING_APIf, &reg_val);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR51r, H25_DSCP_SPINECLK_SELf, reg_val);
        /* 第五步: 恢复EVENT FSM使能&关闭EVENT Pin使能 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, g_tx_sdpi_event_fsm_en[ds_id]);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, g_rx_sdpi_event_fsm_en[ds_id]);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x0);
        /* 第六步: 恢复当前DS FW的任务执行, PCIe&SAS场景，由于DsStopFwTask和DsStartFwTask不一定成对，
                   导致sliceEnApi[dsIndex][0] save成了0 */
        g_save_task_en_api[ds_id] = 0x2000000;
        ret |= hisds_ds_start_fw_task_h25(&chip_info_tmp, BIT(ds_id));
        /* 第七步: DS触发切速事件，切速到指定速率 */
        ret |= hisds_data_rate_switch_h25(&chip_info_tmp, BIT(ds_id), 2); /* 2: 恢复速率到2.5G, todo */
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_06);

        /* 第八步: DS触发切功耗事件，进入P0状态 */
        ret |= hisds_power_mode_switch_h25(&chip_info_tmp, 0x0);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_07);
    }

    return SERDES_OK;
}

u32 hisds_lane_reset_h25(chip_info_s *chip_info, u32 ds_mask)
{
    HILINK_CHK_RET(hisds_ds_enable_h25(chip_info, ds_mask), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_ds_pin_enable_h25(chip_info, ds_mask), HILINK_ERR_CODE_02);

    return SERDES_OK;
}
