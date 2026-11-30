// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ddrc2 driver cmd
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/of.h>
#include "comm_knl_api.h"
#include "ddrc2_ker.h"
#include "ddrc2_cmd.h"

static s32 ddrc_get_margin_result(EYE_SCAN_RESULT_S *margin)
{
    msg_user_head_s msg = {0};
    u8 *usr_buf;
    u32 rcv_len;
    s32 ret = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }

    msg.cmd = MSG_CMD_A55_SEC_FW;
    msg.sub_cmd = MSG_SUBCMD_GET_DDR_MARGIN;
    ret = msg_send_to_security_fw(&msg, sizeof(msg_user_head_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        kfree(usr_buf);
        return ret;
    }

    ret = memcpy_s(margin, sizeof(EYE_SCAN_RESULT_S),
        &((ddrc_margin_cmd_s *)(usr_buf))->ddr_margin, sizeof(EYE_SCAN_RESULT_S));
    if (ret) {
        LOG(LOG_ERROR, "[ddr]memcpy_s failed");
        goto error_ret;
    }
    LOG(LOG_PRINT, "get margin result succes");

error_ret:
    kfree(usr_buf);
    return ret;
}

s32 ddrc_cmd_get_margin(u32 cmd, unsigned long arg)
{
    EYE_SCAN_RESULT_S margin = {0};
    s32 ret;

    ret = ddrc_get_margin_result(&margin);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_MARGIN err");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &margin, sizeof(margin))) {
        LOG(LOG_ERROR, "DDRC_GET_MARGIN copy to user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ddrc_get_exmbist_status(ddr_exmbist_result_s* exmbist_status)
{
    msg_user_head_s msg = {0};
    u8 *usr_buf;
    u32 rcv_len;
    s32 ret = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }

    msg.cmd = MSG_CMD_A55_SEC_FW;
    msg.sub_cmd = MSG_SUBCMD_GET_DDR_EXMBIST_RESULT;
    ret = msg_send_to_security_fw(&msg, sizeof(msg_user_head_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        kfree(usr_buf);
        return -EPERM;
    }

    exmbist_status->exmbist_result = ((ddrc_exmbist_cmd_s *)(usr_buf))->exmbist_result;
    exmbist_status->exmbist_bitmap = ((ddrc_exmbist_cmd_s *)(usr_buf))->exmbist_bitmap;

    kfree(usr_buf);
    LOG(LOG_PRINT, "get exmbist status success");
    return 0;
}

s32 ddrc_cmd_get_exmbist_status(u32 cmd, unsigned long arg)
{
    ddr_exmbist_result_s exmbist_status = {0};
    s32 ret;

    ret = ddrc_get_exmbist_status(&exmbist_status);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_EXMBIST_STATUS err");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &exmbist_status, sizeof(exmbist_status))) {
        LOG(LOG_ERROR, "DDRC_GET_EXMBIST_STATUS copy to user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ddrc_get_refresh_param(DDRC_REFRESH_PARAM_S* refresh_param)
{
    u32 timing4;
    u32 timing2;

    timing4 = readl(g_ddrc_dmc_reg + DDRC_CFG_TIMING4_REG);
    timing2 = readl(g_ddrc_dmc_reg + DDRC_CFG_TIMING2_REG);
    refresh_param->trfc_ab = get_trfc_ab(timing4);
    refresh_param->trfc_pb = get_trfc_pb(timing4);
    refresh_param->trp_ab = get_trp_ab(timing2);
    refresh_param->trp_pb = get_trp_pb(timing2);
    LOG(LOG_PRINT, "get refresh param success");

    return 0;
}

s32 ddrc_cmd_get_refresh_param(u32 cmd, unsigned long arg)
{
    DDRC_REFRESH_PARAM_S refresh_param = {0};
    s32 ret;

    ret = ddrc_get_refresh_param(&refresh_param);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_REFRESH_PARAM err");
        return -EINVAL;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &refresh_param, sizeof(refresh_param))) {
        LOG(LOG_ERROR, "DDRC_GET_REFRESH_PARAM copy to user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ddrc_get_eyescan_result(phy_eyescan_result_perbit_s *eye)
{
    msg_user_head_s msg = {0};
    u8 *usr_buf;
    u32 rcv_len;
    s32 ret = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }

    msg.cmd = MSG_CMD_A55_SEC_FW;
    msg.sub_cmd = MSG_SUBCMD_GET_DDR_EYE;
    msg.param1 = eye->param.rank;
    msg.param2 = eye->param.bit;
    ret = msg_send_to_security_fw(&msg, sizeof(msg_user_head_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        kfree(usr_buf);
        return -1;
    }

    (void)memcpy_s(eye->result_perbit, sizeof(eye->result_perbit),
        &((phy_eyescan_cmd_s *)(usr_buf))->result_perbit, sizeof(eye->result_perbit));
    kfree(usr_buf);

    LOG(LOG_PRINT, "get eyescan result success");
    return 0;
}

s32 ddrc_cmd_get_eyescan(u32 cmd, unsigned long arg)
{
    phy_eyescan_result_perbit_s eye = {0};
    s32 ret;

    if (copy_from_user(&eye, (void *)(uintptr_t)arg, sizeof(eye))) {
        LOG(LOG_ERROR, "DDRC_GET_EYESCAN_RESULT copy_from_user err!");
        return -EFAULT;
    }

    ret = ddrc_get_eyescan_result(&eye);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_EYESCAN_RESULT err");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &eye, sizeof(eye))) {
        LOG(LOG_ERROR, "DDRC_GET_EYESCAN_RESULT copy to user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ddrc_get_ca_margin_result(CA_MARGIN_RESULT_S *margin)
{
    msg_user_head_s msg = {0};
    u8 *usr_buf;
    u32 rcv_len = 0;
    s32 ret = 0;
    u16 resp_code = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }

    msg.cmd = MSG_CMD_A55_SEC_FW;
    msg.sub_cmd = MSG_SUBCMD_GET_DDR_CA_MARGIN;
    ret = msg_send_to_security_fw(&msg, sizeof(msg_user_head_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        kfree(usr_buf);
        return -1;
    }

    resp_code = ((ddrc_ca_margin_cmd_s *)(usr_buf))->resp_code;
    if (resp_code == MSG_ERR_TYPE_MATCH_FAILED) {
        LOG(LOG_ERROR, "[ddr]DDR4 doesn't support ca margin, resp_code %u", resp_code);
        ret = -EINVAL;
        goto error_ret;
    }

    if (resp_code == MSG_ERR_SWITCH_OPEN_FAILED) {
        LOG(LOG_ERROR, "[ddr]ca margin switch doesn't open, resp_code %u", resp_code);
        ret = -EINVAL;
        goto error_ret;
    }

    ret = memcpy_s(margin, sizeof(CA_MARGIN_RESULT_S),
        &((ddrc_ca_margin_cmd_s *)(usr_buf))->ddr_ca_margin, sizeof(CA_MARGIN_RESULT_S));
    if (ret) {
        LOG(LOG_ERROR, "[ddr]memcpy_s failed");
        goto error_ret;
    }

    LOG(LOG_PRINT, "get ca_margin result success");
    return ret;
    
error_ret:
    kfree(usr_buf);
    return ret;
}

s32 ddrc_cmd_get_ca_margin(u32 cmd, unsigned long arg)
{
    CA_MARGIN_RESULT_S ca_margin = {0};
    s32 ret;

    ret = ddrc_get_ca_margin_result(&ca_margin);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_CA_MARGIN err");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &ca_margin, sizeof(ca_margin))) {
        LOG(LOG_ERROR, "DDRC_GET_CA_MARGIN copy to user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ddrc_set_ecc_err_inj(ddrc_ecc_err_inj_cmd_s *ecc_err_inj)
{
    u8 *usr_buf;
    u32 rcv_len;
    s32 ret = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }
    LOG(LOG_ERROR, "[ddr] inject ecc err to addr 0x%x!", ecc_err_inj->ecc_err_inj.sys_addr);
    ecc_err_inj->sec_cmd_head.cmd = MSG_CMD_A55_SEC_FW;
    ecc_err_inj->sec_cmd_head.sub_cmd = MSG_SUBCMD_SET_ECC_ERR_INJ;
    ret = msg_send_to_security_fw(ecc_err_inj, sizeof(ddrc_ecc_err_inj_cmd_s) - sizeof(u16), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        kfree(usr_buf);
        return -1;
    }

    kfree(usr_buf);

    LOG(LOG_PRINT, "ecc err inj success");
    return 0;
}

s32 ddrc_cmd_ecc_err_inj(u32 cmd, unsigned long arg)
{
    ddrc_ecc_err_inj_cmd_s ecc_err_inj_cmd = {0};
    s32 ret;
    if (copy_from_user(&ecc_err_inj_cmd.ecc_err_inj, (void *)(uintptr_t)arg, sizeof(ecc_err_inj_cmd.ecc_err_inj))) {
        LOG(LOG_ERROR, "DDRC_ECC_ERR_INJ copy_from_user err!");
        return -EFAULT;
    }

    if (ecc_err_inj_cmd.ecc_err_inj.sys_addr < DDR_START_ADDR || ecc_err_inj_cmd.ecc_err_inj.sys_addr % 0x4 != 0) {
        LOG(LOG_ERROR, "Invalid system address input", ecc_err_inj_cmd.ecc_err_inj.sys_addr);
        return -EFAULT;
    }

    if (ecc_err_inj_cmd.ecc_err_inj.is_multi != 0x0  && ecc_err_inj_cmd.ecc_err_inj.is_multi != 0x1) {
        LOG(LOG_ERROR, "Invalid is_multi input", ecc_err_inj_cmd.ecc_err_inj.is_multi);
        return -EFAULT;
    }

    ret = ddrc_set_ecc_err_inj(&ecc_err_inj_cmd);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_ECC_ERR_INJ err");
        return ret;
    }

    return 0;
}

static void ddrphy_fill_dfx_result(void *ptr)
{
    u32 result_start_addr = (readl(g_ddrc_phy_reg + APP_FW_CTRL_API_CSR21_REG) & 0xFFFFF);
    u32 result_len = (readl(g_ddrc_phy_reg + APP_FW_CTRL_API_CSR20_REG) & 0xFFFFF) / REG_OFFSET;
    u32 *tmp = (u32 *)ptr;
    u32 i;

    for (i = 0; i < result_len; i++) {
        *tmp++ = readl((g_ddrc_phy_reg + result_start_addr + i * REG_OFFSET));
    }
}

static s32 is_retrain_enable(void)
{
    return !get_bit(readl(g_ddrc_phy_reg + APP_FW_CTRL_API_CSR19_REG), RETRAIN_SUCCESS_STATUS_API);
}

static s32 ddrc_get_retrain_log(RET_FLOW_LOG_S* result)
{
    if (!is_retrain_enable()) {
        LOG(LOG_ERROR, "[DDR] retrain is not enabled");
        return -EINVAL;
    }

    ddrphy_fill_dfx_result(result);
    LOG(LOG_PRINT, "get retrain log success");

    return 0;
}

s32 ddrc_cmd_get_retrain_log(u32 cmd, unsigned long arg)
{
    RET_FLOW_LOG_S *result = NULL;
    s32 ret;

    result = (RET_FLOW_LOG_S *)kzalloc(sizeof(RET_FLOW_LOG_S), GFP_KERNEL);
    if (!result) {
        LOG(LOG_ERROR, "[ddr] result kzalloc err");
        return -ENOMEM;
    }

    ret = ddrc_get_retrain_log(result);
    if (ret) {
        LOG(LOG_ERROR, "DDRC_GET_RETRAIN_LOG err");
        kfree(result);
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, result, sizeof(RET_FLOW_LOG_S))) {
        LOG(LOG_ERROR, "DDRC_GET_RETRAIN_LOG copy to user err");
        kfree(result);
        return -EFAULT;
    }
    kfree(result);
    return 0;
}

static s32 ddrc_uce_addr_log(ddr_uce_adddr_log_s *result)
{
    msg_user_head_s msg = {0};
    u8 *usr_buf;
    u32 rcv_len = 0;
    s32 ret = 0;
    u16 resp_code = 0;

    usr_buf = (u8 *)kzalloc(sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, GFP_KERNEL);
    if (!usr_buf) {
        LOG(LOG_ERROR, "[ddr] usr_buf kzalloc err");
        return -ENOMEM;
    }

    msg.cmd = MSG_CMD_A55_SEC_FW;
    msg.sub_cmd = MSG_SUBCMD_GET_UCE_ADDR_LOG;
    ret = msg_send_to_security_fw(&msg, sizeof(msg_user_head_s), usr_buf,
        sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "%d msg_send_to_security_fw fail, rcv_len=%u", __LINE__, rcv_len);
        goto out_free;
    }

    resp_code = ((ddrc_uce_addr_log_cmd_s *)(usr_buf))->resp_code;
    if (resp_code != EOK && resp_code != MSG_DATA_SPEC) {
        LOG(LOG_ERROR, "[ddr]uce_addr_log data check error, resp_code 0x%x", resp_code);
        ret = -EINVAL;
        goto out_free;
    }

    ret = memcpy_s(result, sizeof(ddr_uce_adddr_log_s),
        &((ddrc_uce_addr_log_cmd_s *)(usr_buf))->uce_addr_log, sizeof(ddr_uce_adddr_log_s));
    if (ret) {
        LOG(LOG_ERROR, "[ddr]memcpy_s failed");
        ret = -EFAULT;
        goto out_free;
    }
    
out_free:
    kfree(usr_buf);
    return ret;
}

s32 ddrc_cmd_uce_addr_log(u32 cmd, unsigned long arg)
{
    ddr_uce_adddr_log_s uce_addr_log = {0};
    s32 ret;

    ret = ddrc_uce_addr_log(&uce_addr_log);
    if (ret) {
        LOG(LOG_ERROR, "DDR_UCE_ADDR_LOG err");
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &uce_addr_log, sizeof(ddr_uce_adddr_log_s))) {
        LOG(LOG_ERROR, "DDR_UCE_ADDR_LOG copy to user err");
        return -EFAULT;
    }
    return 0;
}