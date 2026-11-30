// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure r52 files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "msg_mailbox.h"
#include "msg_scmi.h"

u64 g_msg_mailbox_sn = 0;

static s32 scmi_is_busy(const void *base, u32 channel)
{
    ulong timeout = jiffies + msecs_to_jiffies(500); /* 500ms */

    while ((readl((void *)(base + SCMI_CHANNEL_ST0_REG)) & BIT(channel)) != 0) {
        if (time_after(jiffies, timeout)) {
            return -ETIME;
        }
        msleep(10); /* dealy 10ms */
    }

    return 0;
}

void scmi_clear_busy(const void *base, u32 channel)
{
    u32 busy_state = readl((void *)(base + SCMI_CHANNEL_ST0_REG)) & BIT(channel);
    u32 busy_host = readl((void *)(base + SCMI_CHANNEL_ST1_REG)) & BIT(channel);

    if (busy_state) {
        if (busy_host == DOORBELL_HOST) {
            writel(BIT(channel), (void *)(base + SCMI_DOORBELL_CLR_REG));
            writel(BIT(channel), (void *)(base + SCMI_NOTIFYINT_SET_REG));
            writel(BIT(channel), (void *)(base + SCMI_NOTIFYINT_CLR_REG));
        } else {
            writel(BIT(channel), (void *)(base + SCMI_NOTIFYINT_CLR_REG));
            writel(BIT(channel), (void *)(base + SCMI_DOORBELL_SET_REG));
            writel(BIT(channel), (void *)(base + SCMI_DOORBELL_CLR_REG));
        }
    }
}

s32 send_msg_to_r52(const void *base, const msg_buf_info_s *msg_data, u32 channel)
{
    u64 msg_sn = ++g_msg_mailbox_sn;
    scmi_command_s req_cmd = { 0 };
    u32 first_round_flag = 0;
    u32 req_data_index = 0;
    u32 req_data_num;
    u32 round = 0;
    s32 i;

    if (msg_data == NULL) {
        LOG(LOG_ERROR, "invalid params, msg_data is null");
        return -EINVAL;
    }

    if (scmi_is_busy(base, 0)) {
        LOG(LOG_ERROR, "scmi busy now");
        return -ETIME;
    }

    req_data_num = (msg_data->data_len + sizeof(u32) - 1) / sizeof(u32);
    do {
        if (first_round_flag != 0) {
            LOG(LOG_ERROR, "requset waiting...");
            if (mailbox_wait_for_interaction_status()) {
                LOG(LOG_ERROR, "wait HISS response timeout");
                return -ETIME;
            }
        }
        (void)memset_s(&req_cmd, sizeof(scmi_command_s), 0, sizeof(scmi_command_s));
        req_cmd.header.data_len = msg_data->data_len;
        req_cmd.header.status = A55_TO_HISS;
        req_cmd.header.sn = msg_sn;
        for (i = 0; i < MAILBOX_MAX_DATA_IN_ROUND; i++) {
            req_cmd.header.data[i] = msg_data->data[req_data_index++];
            if (req_data_index == req_data_num) {
                break;
            }
        }
        set_scmi_msg_reg(base, &req_cmd);
        mb();
        mailbox_init_multi_interaction_status();
        if (first_round_flag == 0) {
            first_round_flag = 1;
            writel(BIT(channel), (void *)(base + SCMI_DOORBELL_SET_REG));
        }
        round++;
    } while ((round < MAILBOX_MAX_ROUND) && (req_data_index != req_data_num));

    return 0;
}

static void mailbox_init(const void *base)
{
    s32 i;

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        writel(0, (void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_MAILBOX_REG_LENGTH));
    }
}

void scmi_init(const void *base)
{
    mailbox_init(base);

    /* 开启通道使能，最大支持8个通道，全部使能 */
    writel(0x000000FF, (void *)(base + SCMI_CHANNEL_ENABLE_REG));

    /* 关闭Doorbell/ DoorbellAck/NotifyInt中断屏蔽 */
    writel(0xFFFFFF00, (void *)(base + SCMI_DOORBELL_MSK_REG));
    writel(0xFFFFFF00, (void *)(base + SCMI_DOORBELLACK_MSK_REG));
    writel(0xFFFFFF00, (void *)(base + SCMI_NOTIFYINT_MSK_REG));

    /* 清中断 */
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELL_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELLACK_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_NOTIFYINT_CLR_REG));
}

void scmi_exit(const void *base)
{
    /* 关闭通道使能，最大支持8个通道，全部使能 */
    writel(0x0, (void *)(base + SCMI_CHANNEL_ENABLE_REG));

    /* 打开Doorbell/ DoorbellAck/NotifyInt中断屏蔽 */
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELL_MSK_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELLACK_MSK_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_NOTIFYINT_MSK_REG));

    /* 清中断 */
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELL_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELLACK_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_NOTIFYINT_CLR_REG));
}

void get_scmi_msg_reg(const void *base, scmi_command_s *msg_data)
{
    u32 i;

    if (msg_data == NULL) {
        LOG(LOG_ERROR, "get_scmi_msg_reg fail, msg_data is null");
        return;
    }

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        msg_data->reg[i] = readl((void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_MAILBOX_REG_LENGTH));
    }
}

void set_scmi_msg_reg(const void *base, scmi_command_s *msg_data)
{
    u32 i;

    if (msg_data == NULL) {
        LOG(LOG_ERROR, "set_scmi_msg_reg fail, msg_data is null");
        return;
    }

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        writel(msg_data->reg[i], (void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_MAILBOX_REG_LENGTH));
    }
}