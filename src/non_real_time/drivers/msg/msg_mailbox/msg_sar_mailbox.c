// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "msg_scmi.h"
#include "msg_mailbox.h"
#include "crc16.h"
#include "msg_sar_mailbox.h"

/* serial number to keep msg unique, from 1 to u64 max */
static u64 g_sar_msg_sn = 0;

extern u32 g_mailbox_probe_status;
extern scmi_mailbox_msg_device_info_s g_mailbox_msg_dev_info;
extern u32 *g_rsp_data;

static s32 msg_check_sar_ioctl_user_data(SEC_MODULE_CMD_S *user_cmd)
{
    if (user_cmd->s_len != sizeof(sec_common_sar_msg_req_s)) {
        LOG(LOG_ERROR, "sar tx_len mismatch 0x%x!", user_cmd->s_len);
        return -EINVAL;
    } else if (user_cmd->r_len != sizeof(sec_common_sar_msg_resp_s)) {
        LOG(LOG_ERROR, "sar rx_len mismatch 0x%x!", user_cmd->r_len);
        return -EINVAL;
    } else if (user_cmd->r_buff == NULL) {
        LOG(LOG_ERROR, "sar rx_buffer NULL error");
        return -EINVAL;
    } else if (user_cmd->s_buff == NULL) {
        LOG(LOG_ERROR, "sar tx_buffer NULL error");
        return -EINVAL;
    }

    return 0;
}

static void fill_sec_slice_send_req(sec_slice_send_msg_req_s *send_req, sec_common_sar_msg_req_s *sar_msg_req,
                                    u32 slice_num, u32 slice_idx, u32 total_len)
{
    (void)memcpy_s(&send_req->hd, sizeof(msg_user_head_s), &sar_msg_req->hd, sizeof(msg_user_head_s));
    send_req->slice_num = slice_num;
    send_req->slice_idx = slice_idx;
    send_req->data_len = (slice_idx == slice_num) ? total_len % MAILBOX_MAX_SLICE_DATA_SIZE :
                                                    MAILBOX_MAX_SLICE_DATA_SIZE;
    send_req->usr_rsvd = sar_msg_req->rsvd;
    send_req->sn = g_sar_msg_sn;

    return;
}

static s32 process_sec_slice_send_rsp(sec_slice_send_msg_resp_s *send_rsp, u32 tx_slice_num, u32 *rx_slice_num,
                                      u32 slice_idx)
{
    /* send_rsp指针指向2K空间，不会访问越界 */
    if (send_rsp->resp_code != 0) {
        LOG(LOG_ERROR, "slice(%u/%u) send rsp code invalid:%u", slice_idx, tx_slice_num, send_rsp->resp_code);
        return -MSG_MAILBOX_SAR_SLICE_SEND_RSP_CHECK_ERROR;
    }

    if (g_mailbox_msg_dev_info.rcv_len != sizeof(sec_slice_send_msg_resp_s)) {
        LOG(LOG_ERROR, "slice(%u/%u) send rsp len invalid:%u", slice_idx, tx_slice_num, g_mailbox_msg_dev_info.rcv_len);
        return -MSG_MAILBOX_SAR_SLICE_SEND_RSP_CHECK_ERROR;
    }

    if (send_rsp->sn != g_sar_msg_sn) {
        LOG(LOG_ERROR, "slice(%u/%u) send rsp sn invalid:%u", slice_idx, tx_slice_num, send_rsp->sn);
        return -MSG_MAILBOX_SAR_SLICE_SEND_RSP_CHECK_ERROR;
    }

    if (slice_idx < tx_slice_num) {
        return 0;
    }
    /* slice_idx == slice_num, expect receive done and receive slice num from R52 */
    if (send_rsp->receive_status && send_rsp->slice_num <= MAILBOX_MAX_SLICE_NUM) {
        *rx_slice_num = send_rsp->slice_num;
    } else {
        LOG(LOG_ERROR, "slice(%u/%u) not done or invalid slice num(%u)", slice_idx, tx_slice_num, send_rsp->slice_num);
        return -MSG_MAILBOX_SAR_SLICE_SEND_RSP_CHECK_ERROR;
    }

    return 0;
}

static s32 sec_slice_send_msg(sec_common_sar_msg_req_s *sar_msg_req, msg_buf_info_s *msg_data, u32 tx_slice_num,
                              u32 *rx_slice_num)
{
    sec_slice_send_msg_req_s *send_req = (sec_slice_send_msg_req_s *)msg_data->data;
    sec_slice_send_msg_resp_s *send_rsp = (sec_slice_send_msg_resp_s *)(uintptr_t)g_rsp_data;
    u32 slice_idx, data_total_len = sar_msg_req->data_len, data_offset = 0;
    u16 crc_msg_len = sizeof(sec_slice_send_msg_req_s) - CRC_DATA_LEN;
    u8 *data_ptr = sar_msg_req->data;
    s32 ret;

    for (slice_idx = 1; slice_idx <= tx_slice_num; slice_idx++) {
        /* prepare req */
        (void)memset_s(msg_data, sizeof(msg_buf_info_s), 0, sizeof(msg_buf_info_s));
        fill_sec_slice_send_req(send_req, sar_msg_req, tx_slice_num, slice_idx, data_total_len);
        if (memcpy_s(send_req->data, sizeof(send_req->data), data_ptr + data_offset, send_req->data_len)) {
            LOG(LOG_ERROR, "slice send(%u/%u): memcpy_s data to send_req fail!", slice_idx, tx_slice_num);
            return -MSG_MAILBOX_SAR_SLICE_SEND_REQ_FILL_ERROR;
        }
        dal_cal_crc16((u8 *)send_req, crc_msg_len, &send_req->crc_16);
        data_offset += send_req->data_len;
        msg_data->data_len = sizeof(sec_slice_send_msg_req_s);
        /* send and wait resp */
        if (msg_send_and_wait_resp(msg_data)) {
            LOG(LOG_ERROR, "slice send(%u/%u): slice send: msg_send_and_wait_resp error.", slice_idx, tx_slice_num);
            return -MSG_MAILBOX_SAR_SLICE_SEND_ERROR;
        }
        /* process resp */
        ret = process_sec_slice_send_rsp(send_rsp, tx_slice_num, rx_slice_num, slice_idx);
        if (ret) {
            LOG(LOG_ERROR, "slice send(%u/%u): process_sec_slice_send_rsp error: %d", slice_idx, tx_slice_num, ret);
            return ret;
        }
    }

    return 0;
}

static s32 process_sec_slice_recv_rsp(sec_slice_receive_msg_resp_s *recv_rsp, sec_common_sar_msg_resp_s *sar_msg_resp,
                                      u32 slice_idx, u32 slice_num)
{
    /* recv_rsp指针指向2K空间，不会访问越界 */
    if (recv_rsp->resp_code != 0) {
        LOG(LOG_ERROR, "slice(%u/%u) recv rsp invalid: resp_code: %u", slice_idx, slice_num, recv_rsp->resp_code);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR;
    }

    if (g_mailbox_msg_dev_info.rcv_len != sizeof(sec_slice_receive_msg_resp_s)) {
        LOG(LOG_ERROR, "slice(%u/%u) recv rsp len invalid: %u", slice_idx, slice_num, g_mailbox_msg_dev_info.rcv_len);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR;
    }

    if (recv_rsp->data_len > MAILBOX_MAX_SLICE_DATA_SIZE) {
        LOG(LOG_ERROR, "slice(%u/%u) recv rsp data len invalid: %u", slice_idx, slice_num, recv_rsp->data_len);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR;
    }

    if (recv_rsp->sn != g_sar_msg_sn) {
        LOG(LOG_ERROR, "slice(%u/%u) recv rsp invalid: sn: %u, g_sar_msg_sn: %u", slice_idx,
            slice_num, recv_rsp->sn, g_sar_msg_sn);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR;
    }

    if (recv_rsp->slice_idx != slice_idx || recv_rsp->slice_num != slice_num) {
        LOG(LOG_ERROR, "slice(%u/%u) recv rsp invalid: slice_idx: %u, slice_num: %u", slice_idx,
            slice_num, recv_rsp->slice_idx, recv_rsp->slice_num);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR;
    }

    if (memcpy_s(sar_msg_resp->data + sar_msg_resp->data_len, MAILBOX_MAX_SAR_BUF_SIZE - sar_msg_resp->data_len,
                 recv_rsp->data, recv_rsp->data_len)) {
        LOG(LOG_ERROR, "memcpy_s data from recv_rsp fail, offset(%d), rsp_len(%d)", sar_msg_resp->data_len,
            recv_rsp->data_len);
        return -MSG_MAILBOX_SAR_SLICE_RECV_RSP_FILL_ERROR;
    }
    sar_msg_resp->data_len += recv_rsp->data_len;
    sar_msg_resp->rsvd = recv_rsp->usr_rsvd;

    return 0;
}

static s32 sec_slice_receive_msg(sec_common_sar_msg_resp_s *sar_msg_resp, msg_buf_info_s *msg_data, u32 slice_num)
{
    sec_slice_receive_msg_req_s *recv_req = (sec_slice_receive_msg_req_s *)msg_data->data;
    sec_slice_receive_msg_resp_s *recv_rsp = (sec_slice_receive_msg_resp_s *)(uintptr_t)g_rsp_data;
    u16 crc_msg_len = sizeof(sec_slice_receive_msg_req_s) - CRC_DATA_LEN;
    u32 slice_idx;
    s32 ret;

    sar_msg_resp->data_len = 0;
    for (slice_idx = 1; slice_idx <= slice_num; slice_idx++) {
        /* prepare req */
        (void)memset_s(msg_data, sizeof(msg_buf_info_s), 0, sizeof(msg_buf_info_s));
        (void)memcpy_s(&recv_req->hd, sizeof(msg_user_head_s), &sar_msg_resp->hd, sizeof(msg_user_head_s));
        recv_req->sn = g_sar_msg_sn;
        dal_cal_crc16((u8 *)recv_req, crc_msg_len, &recv_req->crc_16);
        /* send and wait resp */
        msg_data->data_len = sizeof(sec_slice_receive_msg_req_s);
        if (msg_send_and_wait_resp(msg_data)) {
            LOG(LOG_ERROR, "slice receive(%u/%u): msg_send_and_wait_resp error.", slice_idx, slice_num);
            return -MSG_MAILBOX_SAR_SLICE_RECV_ERROR;
        }
        /* process resp */
        ret = process_sec_slice_recv_rsp(recv_rsp, sar_msg_resp, slice_idx, slice_num);
        if (ret) {
            LOG(LOG_ERROR, "slice receive(%u/%u): process_sec_slice_recv_rsp error: %d", slice_idx, slice_num, ret);
            return ret;
        }
    }

    return 0;
}

static s32 msg_sar_transmit_procss(sec_common_sar_msg_req_s *sar_msg_req, sec_common_sar_msg_resp_s *sar_msg_rsp)
{
    u32 msg_sar_tx_slice_num, msg_sar_rx_slice_num;
    msg_buf_info_s *msg_data = NULL;
    u16 crc_16;
    s32 ret;

    if (sar_msg_req->data_len > MAILBOX_MAX_SAR_BUF_SIZE) {
        LOG(LOG_ERROR, "sar data_len overflow, data_len=%u", sar_msg_req->data_len);
        return -EINVAL;
    }

    /* use for loop to send/receive slice data */
    msg_data = (msg_buf_info_s *)vzalloc(sizeof(msg_buf_info_s));
    if (msg_data == NULL) {
        LOG(LOG_ERROR, "msg_data vzalloc err!");
        return -ENOMEM;
    }
    /* serial number to keep msg unique */
    g_sar_msg_sn++;
    /* slice num 向上取整 */
    msg_sar_tx_slice_num = (sar_msg_req->data_len + MAILBOX_MAX_SLICE_DATA_SIZE - 1) / MAILBOX_MAX_SLICE_DATA_SIZE;
    ret = sec_slice_send_msg(sar_msg_req, msg_data, msg_sar_tx_slice_num, &msg_sar_rx_slice_num);
    if (ret) {
        LOG(LOG_ERROR, "sec_slice_send_msg error: %d", ret);
        ret = -EAGAIN;
        goto free_exit;
    }

    ret = sec_slice_receive_msg(sar_msg_rsp, msg_data, msg_sar_rx_slice_num);
    if (ret) {
        LOG(LOG_ERROR, "sec_slice_receive_msg error: %d", ret);
        ret = -EAGAIN;
        goto free_exit;
    }

    sar_msg_rsp->resp_code = 0;
    dal_cal_crc16((u8 *)sar_msg_rsp, sizeof(sec_common_sar_msg_resp_s) - sizeof(u16), &crc_16);
    sar_msg_rsp->crc_16 = crc_16;

free_exit:
    vfree(msg_data);
    msg_data = NULL;

    return ret;
}

s32 msg_sec_module_sar_cmd_handle(unsigned long buf)
{
    SEC_MODULE_CMD_S user_sar_cmd_data;
    sec_common_sar_msg_req_s *sar_msg_req = NULL;
    sec_common_sar_msg_resp_s *sar_msg_rsp = NULL;
    s32 ret;

    if (!g_mailbox_probe_status) {
        LOG(LOG_ERROR, "mailbox driver probe fail!");
        return -EIO;
    }

    if (copy_from_user(&user_sar_cmd_data, (void *)(uintptr_t)buf, sizeof(SEC_MODULE_CMD_S))) {
        LOG(LOG_ERROR, "msg cmd copy_from_user fail!");
        return -EFAULT;
    }

    ret = msg_check_sar_ioctl_user_data(&user_sar_cmd_data);
    if (ret != 0) {
        goto exit;
    }

    sar_msg_req = (sec_common_sar_msg_req_s *)vzalloc(sizeof(sec_common_sar_msg_req_s));
    if (sar_msg_req == NULL) {
        LOG(LOG_ERROR, "sar_msg_req vzalloc err!");
        ret = -ENOMEM;
        goto exit;
    }
    /* sar_msg_req and sar_msg_rsp share the same memory */
    sar_msg_rsp = (sec_common_sar_msg_resp_s *)(uintptr_t)sar_msg_req;

    mutex_lock(&g_mailbox_msg_dev_info.lock);
    if (copy_from_user((u8 *)sar_msg_req, (void __user *)(uintptr_t)user_sar_cmd_data.s_buff, user_sar_cmd_data.s_len)) {
        LOG(LOG_ERROR, "msg sar cmd copy_from_user fail!");
        ret = -EFAULT;
        goto unlock_exit;
    }

    ret = msg_sar_transmit_procss(sar_msg_req, sar_msg_rsp);
    if (ret) {
        LOG(LOG_ERROR, "msg_sar_transmit_procss error: %d", ret);
        goto unlock_exit;
    }

    ret = msg_sec_module_cmd_cpy_to_user((void *)(uintptr_t)buf, &user_sar_cmd_data,
                                         sar_msg_rsp, sizeof(sec_common_sar_msg_resp_s));
    if (ret) {
        LOG(LOG_ERROR, "msg_sar_cpy_to_user error: %d", ret);
    }

unlock_exit:
    scmi_clear_busy(g_mailbox_msg_dev_info.scmi_base, 0);
    mutex_unlock(&g_mailbox_msg_dev_info.lock);
    vfree(sar_msg_req);
    sar_msg_req = NULL;
exit:
    return ret;
}
EXPORT_SYMBOL(msg_sec_module_sar_cmd_handle);