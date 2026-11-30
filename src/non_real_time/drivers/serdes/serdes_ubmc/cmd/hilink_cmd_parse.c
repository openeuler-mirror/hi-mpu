// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: the process of hilink driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_cmd_parse.h"
#include "osal.h"
#include "serdes_usr_api.h"
#include "msg_mailbox.h"
#include "hilink_log.h"

const hilink_cmd_fun g_hilink_cmd[MAX_CMD_CNT] = {
    [IOCTL_DATA_RATE_SWITCH] = cmd_rate_switch_process,
    [IOCTL_DUMP_REG] = cmd_dumpreg_process,
    [IOCTL_FOUR_EYE_SCAN] = cmd_eye_scan_four_process,
    [IOCTL_FULL_EYE_SCAN] = cmd_eye_scan_full_process,
    [IOCTL_HILINK_INIT] = cmd_hilink_init_process,
    [IOCTL_LOOPBACK] = cmd_loopback_process,
    [IOCTL_KEY_INFO] = cmd_main_info_process,
    [IOCTL_SET_DS_POWER_DOWN] = cmd_ds_powerdown_process,
    [IOCTL_PRBS] = cmd_prbs_process,
    [IOCTL_REG_READ_BY_ADDR] = cmd_read_reg_by_addr_process,
    [IOCTL_REG_READ_BY_NAME] = cmd_read_reg_by_name_process,
    [IOCTL_REG_WRITE_BY_ADDR] = cmd_write_reg_by_addr_process,
    [IOCTL_REG_WRITE_BY_NAME] = cmd_write_reg_by_name_process,
    [IOCTL_LANE_RESET] = cmd_lane_reset_process,
    [IOCTL_GET_RX_CFG] = cmd_get_rxcfg_process,
    [IOCTL_SET_RX_CFG] = cmd_set_rxcfg_process,
    [IOCTL_GET_TX_CFG] = cmd_get_txcfg_process,
    [IOCTL_SET_TX_CFG] = cmd_set_txcfg_process,
    [IOCTL_GET_PN] = cmd_get_pn_process,
    [IOCTL_SET_PN] = cmd_set_pn_process,
    [IOCTL_GET_FW_VERSION] = cmd_fw_process,
    [IOCTL_NORMAL_ADAPT] = cmd_normal_adapt_process,
    [IOCTL_SET_CTRL_MODE] = cmd_ctrl_mode_process,
    [IOCTL_DPM_INFO] = cmd_dpm_process,
};

static s32 hilink_hiss_cmd_process(hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    hilink_sec_cmd_in_s hilink_sec_cmd = {0};
    s32 ret = 0;
    u8 *usr_buf;
    u32 rcv_len;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "serdes usr_buf kzalloc err");
        return -ENOMEM;
    }

    hilink_sec_cmd.sec_cmd_head.cmd = 0x2; /* 0x2: MSG_CMD_SCM3_SEC_FW */
    hilink_sec_cmd.sec_cmd_head.sub_cmd = 0x26; /* 0x26: FW_MSG_SERDES_DFX_COMMAND */
    HILINK_CHK_RET(memcpy_s(&hilink_sec_cmd.hilink_cmd, sizeof(hilink_cmd_in_s), data_in, sizeof(hilink_cmd_in_s)),
        HILINK_ERR_CODE_01);
    ret = msg_send_to_security_fw(&hilink_sec_cmd, sizeof(hilink_sec_cmd_in_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret || rcv_len < SERDES_OUT_HEADER_SIZE + sizeof(msg_user_head_s)) {
        osal_printf("%d msg_send_to_security_fw fail, rcv_len=%u\n", __LINE__, rcv_len);
        kfree(usr_buf);
        return -1;
    }
    HILINK_CHK_RET(memcpy_s(data_out, SERDES_OUT_HEADER_SIZE, usr_buf + sizeof(msg_user_head_s),
        SERDES_OUT_HEADER_SIZE), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(memcpy_s(data_out->out_str, SERDES_OUT_BUF_SIZE,
        usr_buf + sizeof(msg_user_head_s) + SERDES_OUT_HEADER_SIZE, rcv_len - SERDES_OUT_HEADER_SIZE),
        HILINK_ERR_CODE_03);

    kfree(usr_buf);
    return ret;
}

int hilink_cmd_process(hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 iotype;
    hilink_cmd_fun cmd_fun;

    if (data_in == NULL) {
        osal_printf("[hilink_cmd_process] input ptr is NULL\n");
        return -1;
    }
    iotype = data_in->cmd_type;

    if (iotype == IOCTL_LOOPBACK || iotype == IOCTL_PRBS) {
        return hilink_hiss_cmd_process(data_in, data_out);
    }

    if (iotype >= MAX_CMD_CNT) {
        osal_printf("%d unknown iotype[%u]\n", __LINE__, iotype);
        return -1;
    }
    cmd_fun = g_hilink_cmd[iotype];
    if (cmd_fun == NULL) {
        osal_printf("%d hilink_cmd[%u] is NULL\n", __LINE__, iotype);
        return -1;
    }
    return (int)cmd_fun(data_in, data_out);
}
