// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure r52 files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <crypto/hash.h>
#include <linux/crypto.h>
#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "msg_scmi.h"
#include "crc16.h"

#ifdef UBMC_FLAGS
#include "dfx_module_api.h"
#endif

#include "msg_mailbox.h"

scmi_mailbox_msg_device_info_s g_mailbox_msg_dev_info = {
    .scmi_base = NULL,
    .msg_dev = NULL,
    .msg_dev_name = SEC_MODULE_SCMI_MAILBOX_DEVNAME,
    .msg_mailbox_intercore_virq = 0,
    .rcv_len = 0,
};

static msg_work_queue_s g_msg_wq = {
    .msg_wq = NULL,
};

scmi_command_s g_scmi_cmd = { 0 };
u32 *g_rsp_data = NULL;
u32 g_mailbox_probe_status = 0;

static s32 msg_check_ioctl_user_data(SEC_MODULE_CMD_S *user_cmd)
{
    if (user_cmd->s_len > SCMI_MAX_DATA_LEN * MAILBOX_MAX_ROUND - CRYPTO_SHA256_SIZE) {
        LOG(LOG_ERROR, "tx_len overflow 0x%x!", user_cmd->s_len);
        return -MSG_MAILBOX_TX_LEN_OVERFLOW_ERROR;
    } else if (user_cmd->s_len < MSG_MAILBOX_TX_MIN_SIZE) {
        LOG(LOG_ERROR, "tx_len underflow 0x%x!", user_cmd->s_len);
        return -MSG_MAILBOX_TX_LEN_UNDERFLOW_ERROR;
    } else if (user_cmd->r_len < MSG_MAILBOX_RX_MIN_SIZE) {
        LOG(LOG_ERROR, "rx_len underflow 0x%x!", user_cmd->r_len);
        return -MSG_MAILBOX_RX_LEN_UNDERFLOW_ERROR;
    } else if (user_cmd->r_buff == NULL) {
        LOG(LOG_ERROR, "rx_buffer NULL error");
        return -MSG_MAILBOX_RX_BUFFER_NULL_ERROR;
    } else if (user_cmd->s_buff == NULL) {
        LOG(LOG_ERROR, "tx_buffer NULL error");
        return -MSG_MAILBOX_TX_BUFFER_NULL_ERROR;
    }

    return 0;
}

static s32 cal_sha256_digest(u8 *data, u32 data_len, u8 *digest, u32 digest_len)
{
    struct crypto_shash *sha256;
    struct shash_desc *shash;
    s32 ret;

    if (!data || !digest || digest_len != CRYPTO_SHA256_SIZE) {
        LOG(LOG_ERROR, "cal sha256 digest data or digest null or size(%u) error!", digest_len);
        return -EINVAL;
    }

    /* 获取sha256句柄 */
    sha256 = crypto_alloc_shash("sha256", 0, 0);
    if (IS_ERR(sha256)) {
        LOG(LOG_ERROR, "crypto_alloc_shash err");
        return PTR_ERR(sha256);
    }

    /* 分配描述符 */
    shash = kzalloc(sizeof(struct shash_desc) + crypto_shash_descsize(sha256), GFP_KERNEL);
    if (!shash) {
        ret = -ENOMEM;
        goto err_free_tfm;
    }
    shash->tfm = sha256;

    ret = crypto_shash_init(shash);
    if (ret) {
        LOG(LOG_ERROR, "Failed to init sha256: %d", ret);
        goto err_free_desc;
    }

    ret = crypto_shash_update(shash, data, data_len);
    if (ret) {
        LOG(LOG_ERROR, "Failed to update sha256: %d", ret);
        goto err_free_desc;
    }

    ret = crypto_shash_final(shash, digest);
    if (ret) {
        LOG(LOG_ERROR, "Failed to finalize sha256: %d", ret);
        goto err_free_desc;
    }

err_free_desc:
    kfree(shash);
err_free_tfm:
    crypto_free_shash(sha256);

    return ret;
}

static s32 msg_check_digest(u8 *data, u32 *data_len)
{
    u8 digest_calculated[CRYPTO_SHA256_SIZE] = { 0 };
    u32 msg_len;
    s32 ret;

    if (*data_len > MAILBOX_MAX_RSP_DATA_NUM * SCMI_MAILBOX_REG_LENGTH) {
        LOG(LOG_ERROR, "send data_len overflow %u!", *data_len);
        return -EINVAL;
    }

    if (*data_len <= CRYPTO_SHA256_SIZE) {
        LOG(LOG_ERROR, "send data_len underflow %u!", *data_len);
        return -EINVAL;
    }

    msg_len = *data_len - CRYPTO_SHA256_SIZE;
    ret = cal_sha256_digest(data, msg_len, digest_calculated, sizeof(digest_calculated));
    if (ret) {
        LOG(LOG_ERROR, "cal sha256 digest err:%d", ret);
        return ret;
    }

    ret = memcmp(digest_calculated, data + msg_len, CRYPTO_SHA256_SIZE);
    if (ret) {
        LOG(LOG_ERROR, "digest cmp check err(%d)", ret);
        return ret;
    }
    /* 核间通信传递过来的是带digest的数据，所以实际传给上层的数据需要减去digest长度 */
    *data_len -= CRYPTO_SHA256_SIZE;

    return 0;
}

static s32 msg_set_digest(u8 *data, u32 *data_len)
{
    s32 ret;
    /* 前面均已校验过data_len < SCMI_MAX_DATA_LEN - CRYPTO_SHA256_SIZE，所以这里不会溢出 |msg|digest| */
    ret = cal_sha256_digest(data, *data_len, data + *data_len, CRYPTO_SHA256_SIZE);
    if (ret) {
        LOG(LOG_ERROR, "cal sha256 digest err:%d", ret);
        return ret;
    }
    /* 核间通信传递下去需要带digest的数据，所以这里需要加上digest长度 */
    *data_len += CRYPTO_SHA256_SIZE;

    return 0;
}

s32 msg_sec_module_cmd_cpy_to_user(void *user_buf, SEC_MODULE_CMD_S *user_cmd, const void *data, u32 data_len)
{
    s32 ret;

    if ((user_cmd->r_len == 0) || (g_mailbox_msg_dev_info.rcv_len > data_len) ||
        (g_mailbox_msg_dev_info.rcv_len > user_cmd->r_len)) {
        LOG(LOG_ERROR, "user_cmd r_len is invalid: r_len: %u, data_len: %u, rcv_len: %u",
            user_cmd->r_len, data_len, g_mailbox_msg_dev_info.rcv_len);
        return -MSG_MAILBOX_CP_TO_USER_CMD_ERROR;
    }

    user_cmd->r_len = g_mailbox_msg_dev_info.rcv_len;
    ret = (s32)copy_to_user((void *)(user_cmd->r_buff), data, user_cmd->r_len);
    if (ret != 0) {
        LOG(LOG_ERROR, "msg copy_to_user user_data error %d", ret);
        return -MSG_MAILBOX_CP_TO_USER_CMD_ERROR;
    }

    ret = (s32)copy_to_user(user_buf, (void *)user_cmd, sizeof(SEC_MODULE_CMD_S));
    if (ret != 0) {
        LOG(LOG_ERROR, "msg copy_to_user user_data structure error %d", ret);
        return -MSG_MAILBOX_CP_TO_USER_DATA_ERROR;
    }

    return 0;
}

static s32 mailbox_data_copy(void *dst, size_t dst_size, const void *src, size_t src_size)
{
    u32 i;

    if (dst_size < src_size) {
        return -EINVAL;
    }

    for (i = 0; i < src_size / SCMI_MAILBOX_REG_LENGTH; i++) {
        ((u32 *)dst)[i] = ((u32 *)src)[i];
    }

    return 0;
}

static u64 mailbox_get_header_val(void)
{
    return readq((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG));
}

static u64 mailbox_get_msg_sn(void)
{
    return readq((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG + sizeof(scmi_header_s)));
}

static u32 mailbox_get_multi_interaction_status(void)
{
    scmi_header_s scmi_head = { 0 };

    scmi_head.val = mailbox_get_header_val();

    return scmi_head.header.cpl_status;
}

void mailbox_init_multi_interaction_status(void)
{
    scmi_header_s scmi_head = { 0 };

    scmi_head.val = mailbox_get_header_val();
    scmi_head.header.cpl_status = A55_TO_HISS_FLAG;
    writeq(scmi_head.val, (void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG));
}

s32 mailbox_wait_for_interaction_status(void)
{
    ulong timeout = jiffies + msecs_to_jiffies(WAIT_CPL_STATUS_MAX_CNT);
    while (mailbox_get_multi_interaction_status() != HISS_TO_A55_FLAG) {
        if (time_after(jiffies, timeout)) {
            return -ETIMEDOUT;
        }
        msleep(10); /* dealy 10ms */
    }

    return 0;
}

static void a55_to_hiss_isr(void)
{
    scmi_header_s scmi_head = { 0 };
    u32 src_size, dst_size;
    u32 rsp_num, cycle;
    s32 i;

    (void)memset_s(g_rsp_data, sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM, 0, sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM);

    scmi_head.val = mailbox_get_header_val();
    g_mailbox_msg_dev_info.rcv_len = scmi_head.header.data_len;
    
    g_mailbox_msg_dev_info.msg_sn = mailbox_get_msg_sn();

    rsp_num = ((u32)scmi_head.header.data_len + sizeof(u32) - 1) / sizeof(u32);
    cycle = (rsp_num + MAILBOX_MAX_DATA_IN_ROUND - 1) / MAILBOX_MAX_DATA_IN_ROUND;

    for (i = 0; ((u32)i < cycle) && (i < MAILBOX_MAX_ROUND); i++) {
        if (mailbox_wait_for_interaction_status()) {
            LOG(LOG_ERROR, "wait multi-round interaction timeout");
            break;
        }

        src_size = ((u32)i == cycle - 1) ?
            ((rsp_num - ((u32)i * MAILBOX_MAX_DATA_IN_ROUND)) * SCMI_MAILBOX_REG_LENGTH) :
            (MAILBOX_MAX_DATA_IN_ROUND * SCMI_MAILBOX_REG_LENGTH);
        dst_size = src_size;
        mb();
        get_scmi_msg_reg(g_mailbox_msg_dev_info.scmi_base, &g_scmi_cmd);
        (void)mailbox_data_copy(&g_rsp_data[i * MAILBOX_MAX_DATA_IN_ROUND], dst_size, g_scmi_cmd.header.data, src_size);
        mailbox_init_multi_interaction_status();
        mb();
    }

    complete(&g_mailbox_msg_dev_info.msg_completion);
}

s32 msg_send_and_wait_resp(msg_buf_info_s *msg_data)
{
    s32 ret;

    ret = msg_set_digest((u8 *)msg_data->data, &msg_data->data_len);
    if (ret) {
        LOG(LOG_ERROR, "set sha256 digest error: %d", ret);
        return ret;
    }

    reinit_completion(&g_mailbox_msg_dev_info.msg_completion);
    ret = send_msg_to_r52(g_mailbox_msg_dev_info.scmi_base, msg_data, 0);
    if (ret != 0) {
        return ret;
    }

    /* 60000: wait 60s */
    ret = (s32)wait_for_completion_timeout(&g_mailbox_msg_dev_info.msg_completion, msecs_to_jiffies(60000));
    if (ret <= 0) {
        LOG(LOG_ERROR, "wait for completion timeout!");
        return -MSG_MAILBOX_RX_TIME_OUT_ERROR;
    }

    if (g_mailbox_msg_dev_info.msg_sn != g_msg_mailbox_sn) {
        LOG(LOG_ERROR, "send_msg sn 0x%llx is not equal to rcv_msg sn 0x%llx",
            g_msg_mailbox_sn, g_mailbox_msg_dev_info.msg_sn);
        return -MSG_MAILBOX_SN_CHECK_ERROR;
    }

    /* 返回的data数据为g_rsp_data， 长度为g_mailbox_msg_dev_info.rcv_len，需要校验digest */
    ret = msg_check_digest((u8 *)g_rsp_data, &g_mailbox_msg_dev_info.rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "digest check error: %d", ret);
        return -MSG_MAILBOX_DIGEST_CHECK_ERROR;
    }

    return 0;
}

static s32 msg_transmit_procss(SEC_MODULE_CMD_S *user_cmd_data, msg_buf_info_s *msg_data)
{
    s32 ret;

    ret = msg_send_and_wait_resp(msg_data);
    if (ret) {
        LOG(LOG_ERROR, "msg_send_and_wait_resp error: %d", ret);
        return -EAGAIN;
    }

    if ((user_cmd_data->r_len == 0) || (g_mailbox_msg_dev_info.rcv_len > user_cmd_data->r_len) ||
        (g_mailbox_msg_dev_info.rcv_len > MAILBOX_MAX_RSP_DATA_NUM * SCMI_MAILBOX_REG_LENGTH)) {
        LOG(LOG_ERROR, "msg transmit process len fail: r_len: %u, rcv_len: %u",
            user_cmd_data->r_len, g_mailbox_msg_dev_info.rcv_len);
        return -EAGAIN;
    }
    user_cmd_data->r_len = g_mailbox_msg_dev_info.rcv_len;

    return 0;
}

#ifndef LLT_TEST
static s32 msg_sec_module_cmd_handle_init(unsigned long buf, SEC_MODULE_CMD_S **user_cmd_data,
                                          msg_buf_info_s **msg_data)
{
    s32 ret;

    if (!g_mailbox_probe_status) {
        LOG(LOG_ERROR, "mailbox driver probe fail!");
        return -EIO;
    }

    *user_cmd_data = (SEC_MODULE_CMD_S *)kzalloc(sizeof(SEC_MODULE_CMD_S), GFP_KERNEL);
    if (*user_cmd_data == NULL) {
        LOG(LOG_ERROR, "user_cmd_data kzalloc err!");
        return -ENOMEM;
    }

    if (copy_from_user(*user_cmd_data, (void *)(uintptr_t)buf, sizeof(SEC_MODULE_CMD_S))) {
        LOG(LOG_ERROR, "msg cmd copy_from_user fail!");
        ret = -MSG_MAILBOX_CP_FROM_USER_CMD_ERROR;
        goto cmd_data_free_exit;
    }

    *msg_data = (msg_buf_info_s *)vzalloc(sizeof(msg_buf_info_s));
    if (*msg_data == NULL) {
        LOG(LOG_ERROR, "msg_data vzalloc err!");
        ret = -ENOMEM;
        goto cmd_data_free_exit;
    }

    return 0;

cmd_data_free_exit:
    kfree(*user_cmd_data);
    *user_cmd_data = NULL;

    return ret;
}

s32 msg_sec_module_cmd_handle(unsigned long buf)
{
    SEC_MODULE_CMD_S *user_cmd_data = NULL;
    msg_buf_info_s *msg_data = NULL;
    s32 ret;

    ret = msg_sec_module_cmd_handle_init(buf, &user_cmd_data, &msg_data);
    if (ret != 0) {
        return ret;
    }

    ret = msg_check_ioctl_user_data(user_cmd_data);
    if (ret != 0) {
        goto free_exit;
    }

    mutex_lock(&g_mailbox_msg_dev_info.lock);
    if (copy_from_user(msg_data->data, (void *)(user_cmd_data->s_buff), user_cmd_data->s_len)) {
        LOG(LOG_ERROR, "msg cmd copy_from_user fail!");
        ret = -MSG_MAILBOX_CP_FROM_USER_DATA_ERROR;
        goto unlock_exit;
    }

    msg_data->data_len = user_cmd_data->s_len;
    ret = msg_transmit_procss(user_cmd_data, msg_data);
    if (ret) {
        LOG(LOG_ERROR, "msg_transmit_procss error: %d", ret);
        goto unlock_exit;
    }

    ret = msg_sec_module_cmd_cpy_to_user((void *)(uintptr_t)buf, user_cmd_data,
                                         g_rsp_data, g_mailbox_msg_dev_info.rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "msg_sec_module_cmd_cpy_to_user error: %d", ret);
    }

unlock_exit:
    scmi_clear_busy(g_mailbox_msg_dev_info.scmi_base, 0);
    mutex_unlock(&g_mailbox_msg_dev_info.lock);
free_exit:
    vfree(msg_data);
    msg_data = NULL;
    kfree(user_cmd_data);
    user_cmd_data = NULL;

    return ret;
}
EXPORT_SYMBOL(msg_sec_module_cmd_handle);
#endif

static s32 msg_send_param_check(void *msg, u32 msg_len, void *usr_buf, u32 usr_buf_len, u32 *rcv_len)
{
    if (!g_mailbox_probe_status) {
        LOG(LOG_ERROR, "mailbox driver probe fail!");
        return -EIO;
    }

    if (!msg || !usr_buf || usr_buf_len < MAILBOX_MAX_RSP_DATA_NUM * SCMI_MAILBOX_REG_LENGTH || !rcv_len) {
        LOG(LOG_ERROR, "msg_send_param_check fail, null pointer or usr_buf_len(%u) underflow", usr_buf_len);
        return -EINVAL;
    }

    if ((msg_len > (MAILBOX_MAX_RSP_DATA_NUM * sizeof(u32) - CRC_DATA_LEN - CRYPTO_SHA256_SIZE)) || (msg_len == 0)) {
        LOG(LOG_ERROR, "msg_send_param_check fail, invalid msg_len: %u", msg_len);
        return -EMSGSIZE;
    }

    return 0;
}

static s32 msg_recv_data_check(u32 usr_buf_len, u32 *rcv_len)
{
    s32 ret;

    if (g_mailbox_msg_dev_info.msg_sn != g_msg_mailbox_sn) {
        LOG(LOG_ERROR, "send_msg sn 0x%llx is not equal to rcv_msg sn 0x%llx",
            g_msg_mailbox_sn, g_mailbox_msg_dev_info.msg_sn);
        return -MSG_MAILBOX_SN_CHECK_ERROR;
    }

    /* 校验digest */
    ret = msg_check_digest((u8 *)g_rsp_data, &g_mailbox_msg_dev_info.rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "sha256 check error(%d)", ret);
        return -MSG_MAILBOX_DIGEST_CHECK_ERROR;
    }

    *rcv_len = g_mailbox_msg_dev_info.rcv_len;
    if (*rcv_len > usr_buf_len) {
        LOG(LOG_ERROR, "rcv_len overflow, usr_buf_len=%u, rcv_len=%u", usr_buf_len, *rcv_len);
        return -MSG_MAILBOX_RX_MSG_OVERFLOW_ERROR;
    }

    /* 校验crc16 */
    if (dal_check_crc16((u8 *)g_rsp_data, (u16)(*rcv_len))) {
        LOG(LOG_ERROR, "crc16 check err");
        return -MSG_MAILBOX_DIGEST_CHECK_ERROR;
    }

    return 0;
}

static s32 msg_send_packet(msg_buf_info_s *msg_data, void *msg, u32 msg_len)
{
    u8 *crc_addr = NULL;
    u16 crc_value;
    s32 ret;

    if (memcpy_s(msg_data->data, sizeof(msg_data->data), msg, msg_len)) {
        LOG(LOG_ERROR, "copy usr msg to msg_buf err");
        return -EINVAL;
    }
    /* 计算crc16 */
    dal_cal_crc16((u8 *)msg, msg_len, &crc_value);
    crc_addr = (u8 *)msg_data->data + msg_len;
    *(u16 *)crc_addr = crc_value;
    msg_data->data_len = msg_len + CRC_DATA_LEN;
    /* 计算sha256 */
    ret = msg_set_digest((u8 *)msg_data->data, &msg_data->data_len);
    if (ret) {
        LOG(LOG_ERROR, "set sha256 digest error(%d)", ret);
    }

    return ret;
}

s32 msg_send_to_security_fw(void *msg, u32 msg_len, void *usr_buf, u32 usr_buf_len, u32 *rcv_len)
{
    msg_buf_info_s *msg_data = NULL;
    s32 ret;

    ret = msg_send_param_check(msg, msg_len, usr_buf, usr_buf_len, rcv_len);
    if (ret) {
        return ret;
    }

    msg_data = (msg_buf_info_s *)vzalloc(sizeof(msg_buf_info_s));
    if (msg_data == NULL) {
        LOG(LOG_ERROR, "msg_data vzalloc err!");
        return -ENOMEM;
    }

    ret = msg_send_packet(msg_data, msg, msg_len);
    if (ret) {
        goto free_exit;
    }

    mutex_lock(&g_mailbox_msg_dev_info.lock);
    reinit_completion(&g_mailbox_msg_dev_info.msg_completion);
    ret = send_msg_to_r52(g_mailbox_msg_dev_info.scmi_base, msg_data, 0);
    if (ret != 0) {
        goto err_exit;
    }

    /* 60000: wait 60s */
    ret = (s32)wait_for_completion_timeout(&g_mailbox_msg_dev_info.msg_completion, msecs_to_jiffies(60000));
    if (ret <= 0) {
        LOG(LOG_ERROR, "wait for completion timeout!");
        ret = -MSG_MAILBOX_RX_TIME_OUT_ERROR;
        goto err_exit;
    }

    ret = msg_recv_data_check(usr_buf_len, rcv_len);
    if (ret) {
        goto err_exit;
    }

    ret = memcpy_s(usr_buf, usr_buf_len, g_rsp_data, *rcv_len);

err_exit:
    scmi_clear_busy(g_mailbox_msg_dev_info.scmi_base, 0);
    mutex_unlock(&g_mailbox_msg_dev_info.lock);
free_exit:
    vfree(msg_data);
    msg_data = NULL;

    return ret;
}
EXPORT_SYMBOL(msg_send_to_security_fw);

#ifndef LLT_TEST
void msg_dfx_dump(void *arg)
{
    u32 doorbell_sta, doorbell_msk;
    u32 notify_sta, notify_msk;
    u32 ch_en, ch_st0, ch_st1;
    u32 data0, data1;
    u32 dfx0, dfx1;

    if (!g_mailbox_probe_status) {
        LOG(LOG_ERROR, "mailbox driver probe fail!");
        return;
    }

    doorbell_sta = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_DOORBELL_REG));
    doorbell_msk = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_DOORBELL_MSK_REG));
    notify_sta = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_REG));
    notify_msk = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_MSK_REG));
    ch_en = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_CHANNEL_ENABLE_REG));
    ch_st0 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_CHANNEL_ST0_REG));
    ch_st1 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_CHANNEL_ST1_REG));
    dfx0 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DFX0_REG));
    dfx1 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DFX1_REG));
    data0 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG));
    data1 = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_MBX_DR_1_REG));

    KBOX_MSG(KBOX_COUNTER, "\n%s\n", "/* msg info */");
    KBOX_MSG(KBOX_COUNTER, "doorbell_sta: 0x%x, doorbell_msk: 0x%x\n", doorbell_sta, doorbell_msk);
    KBOX_MSG(KBOX_COUNTER, "notify_sta: 0x%x, notify_msk: 0x%x\n", notify_sta, notify_msk);
    KBOX_MSG(KBOX_COUNTER, "ch_en: 0x%x, ch_st0: 0x%x, ch_st1: 0x%x\n", ch_en, ch_st0, ch_st1);
    KBOX_MSG(KBOX_COUNTER, "dfx0: 0x%x, dfx1: 0x%x\n", dfx0, dfx1);
    KBOX_MSG(KBOX_COUNTER, "data0: 0x%x, data1: 0x%x\n", data0, data1);
    (void)arg; /* for code check */
}
#endif

static const struct file_operations g_msg_mailbox_fops = {
    .owner = THIS_MODULE,
};

static irqreturn_t scmi_handler(int irq, void *arg)
{
    g_mailbox_msg_dev_info.notify_val = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_REG));
    writel(g_mailbox_msg_dev_info.notify_val, (void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_MSK_REG));
    writel(g_mailbox_msg_dev_info.notify_val, (void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_CLR_REG));

    (void)queue_delayed_work(g_msg_wq.msg_wq, &g_msg_wq.msg_delayed_work, 0);

    return IRQ_HANDLED;
}

static void msg_delaywork_handle(struct work_struct *work)
{
    scmi_header_s scmi_head = { 0 };
    u32 state, val;

    scmi_head.val = mailbox_get_header_val();
    state = scmi_head.header.status;
    if (state == A55_TO_HISS) {
        a55_to_hiss_isr();
    } else {
        LOG(LOG_ERROR, "delaywork_handle check msg direction error: %u", state);
    }
    val = readl((void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_MSK_REG));
    val = val & (~g_mailbox_msg_dev_info.notify_val);
    writel(val, (void *)(g_mailbox_msg_dev_info.scmi_base + SCMI_NOTIFYINT_MSK_REG));
}

static s32 msg_delaywork_init(void)
{
    /* 创建workqueue */
    g_msg_wq.msg_wq = create_singlethread_workqueue("msg_queue");
    if (!g_msg_wq.msg_wq) {
        LOG(LOG_ERROR, "failed to create msg workqueue");
        return -ENOMEM;
    }

    /* 创建work */
    INIT_DELAYED_WORK(&g_msg_wq.msg_delayed_work, msg_delaywork_handle);

    return 0;
}

static s32 msg_mailbox_init(void)
{
    s32 ret = 0;

    /* 开启通道使能，关闭中断屏蔽 */
    scmi_init(g_mailbox_msg_dev_info.scmi_base);
    init_completion(&g_mailbox_msg_dev_info.msg_completion);
    ret = msg_delaywork_init();
    if (ret != 0) {
        LOG(LOG_ERROR, "msg_delaywork_init fail");
        return ret;
    }
    mutex_init(&g_mailbox_msg_dev_info.lock);
#ifdef UBMC_FLAGS
    #ifndef LLT_TEST
        ret = dfx_lastword_register("msg", LASTWORD_MODULE_MSG, msg_dfx_dump, NULL);
        if (ret != 0) {
            LOG(LOG_ERROR, "msg dfx_lastword_register fail(%d)", ret);
            destroy_workqueue(g_msg_wq.msg_wq);
            g_msg_wq.msg_wq = NULL;
        }
        return ret;
    #endif
#endif
    return 0;
}

static s32 msg_mailbox_alloc(void)
{
    g_mailbox_msg_dev_info.msg_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_mailbox_msg_dev_info.msg_dev == NULL) {
        LOG(LOG_ERROR, "g_mailbox_msg_dev_info kzalloc err!");
        return -ENOMEM;
    }

    g_rsp_data = (u32 *)vzalloc(MAILBOX_MAX_RSP_DATA_NUM * sizeof(u32));
    if (g_rsp_data == NULL) {
        LOG(LOG_ERROR, "g_rsp_data vzalloc err!");
        kfree(g_mailbox_msg_dev_info.msg_dev);
        g_mailbox_msg_dev_info.msg_dev = NULL;
        return -ENOMEM;
    }

    return 0;
}

static s32 init_interrupt(struct device_node *node)
{
    int ret;

    g_mailbox_msg_dev_info.msg_mailbox_intercore_virq = irq_of_parse_and_map(node, 0);
    if (!g_mailbox_msg_dev_info.msg_mailbox_intercore_virq) {
        LOG(LOG_ERROR, "msg_mailbox_intercore_virq:failed to get irq");
        return -EINVAL;
    }

    ret = request_irq(g_mailbox_msg_dev_info.msg_mailbox_intercore_virq, scmi_handler, 0, "scmi0", NULL);
    if (ret != 0) {
        LOG(LOG_ERROR, "failed to request scmi0 irq(%d)!", ret);
        return ret;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : msg_mailbox_probe
 功能描述  : core_msg设备驱动入口
 输入参数  : struct platform_device *pdev: platform device pointer
 输出参数  : 无
 返 回 值  : static s32

 修改历史      :
  1.日    期   : 2019年4月24日
    作    者   : lijian
    修改内容   : 新生成函数

*****************************************************************************/
static s32 msg_mailbox_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    if (msg_mailbox_alloc() != 0) {
        return -ENOMEM;
    }

    /* scmi基地址 */
    g_mailbox_msg_dev_info.scmi_base = of_iomap(node, 0);
    if (g_mailbox_msg_dev_info.scmi_base == NULL) {
        LOG(LOG_ERROR, "fail to map scmi0 addr");
        ret = -EIO;
        goto err_exit1;
    }

    if (msg_mailbox_init() != 0) {
        ret = -EINVAL;
        goto err_exit2;
    }

    /* register msg secure R52 intercore interrupt */
    ret = init_interrupt(node);
    if (ret != 0) {
        goto err_exit3;
    }

    ret = comm_init_dev(g_mailbox_msg_dev_info.msg_dev, &g_msg_mailbox_fops, g_mailbox_msg_dev_info.msg_dev_name);
    if (ret != 0) {
        LOG(LOG_ERROR, "sec_scmi_mailbox_module comm_init failed(%d)!", ret);
        goto err_exit4;
    }

    g_mailbox_probe_status = 1; /* probe success, export symbol function is valid */

    return 0;

err_exit4:
    free_irq(g_mailbox_msg_dev_info.msg_mailbox_intercore_virq, NULL);

err_exit3:
    destroy_workqueue(g_msg_wq.msg_wq);
    g_msg_wq.msg_wq = NULL;

#ifdef UBMC_FLAGS
    dfx_lastword_unregister(LASTWORD_MODULE_MSG);
#endif

err_exit2:
    iounmap(g_mailbox_msg_dev_info.scmi_base);

err_exit1:
    kfree(g_mailbox_msg_dev_info.msg_dev);
    vfree(g_rsp_data);
    g_mailbox_msg_dev_info.msg_dev = NULL;
    g_rsp_data = NULL;

    return ret;
}

/*****************************************************************************
 函 数 名  : msg_mailbox_remove
 功能描述  : msg_scm3设备驱动卸载
 输入参数  : struct platform_device *pdev: platform device pointer
 输出参数  : 无
 返 回 值  : static int

 修改历史      :
  1.日    期   : 2019年4月24日
    作    者   : lijian
    修改内容   : 新生成函数

*****************************************************************************/
static int msg_mailbox_remove(struct platform_device *pdev)
{
    if (g_mailbox_msg_dev_info.msg_dev != NULL) {
        comm_cleanup_dev(g_mailbox_msg_dev_info.msg_dev);
        kfree(g_mailbox_msg_dev_info.msg_dev);
        g_mailbox_msg_dev_info.msg_dev = NULL;
    }

    if (g_msg_wq.msg_wq != NULL) {
        cancel_delayed_work_sync(&g_msg_wq.msg_delayed_work);
        destroy_workqueue(g_msg_wq.msg_wq);
        g_msg_wq.msg_wq = NULL;
    }

#ifdef UBMC_FLAGS
    dfx_lastword_unregister(LASTWORD_MODULE_MSG);
#endif

    if (g_mailbox_msg_dev_info.scmi_base != NULL) {
        scmi_exit(g_mailbox_msg_dev_info.scmi_base);
        iounmap(g_mailbox_msg_dev_info.scmi_base);
    }

    free_irq(g_mailbox_msg_dev_info.msg_mailbox_intercore_virq, NULL);

    if (g_rsp_data != NULL) {
        vfree(g_rsp_data);
        g_rsp_data = NULL;
    }

    return 0;
}

static const struct of_device_id g_msg_mailbox_match[] = {
    { .compatible = "hisilicon, hisi-msg_mailbox" }, {}
};

static struct platform_driver g_msg_mailbox_driver = {
    .driver = {
        .name = SEC_MODULE_SCMI_MAILBOX_DEVNAME,
        .of_match_table = g_msg_mailbox_match,
    },

    .probe = msg_mailbox_probe,
    .remove = msg_mailbox_remove,
};
module_platform_driver(g_msg_mailbox_driver);

MODULE_AUTHOR("ZC");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("msg mailbox driver");