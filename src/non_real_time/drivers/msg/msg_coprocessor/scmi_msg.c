// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * msg coprocessor
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "scmi_msg.h"

static s32 is_scmi_busy(const void *base, u32 channel)
{
    ulong deadline = jiffies + msecs_to_jiffies(500); /* 500ms */

    while ((readl((void *)(base + SCMI_CHANNEL_ST0_REG)) & BIT(channel)) != 0) {
        if (time_after(jiffies, deadline)) {
            return -ETIME;
        }
        msleep(10); /* dealy 10ms */
    }

    return 0;
}

void clear_scmi_busy(const void *base, u32 channel)
{
    u32 busy_status = readl((void *)(base + SCMI_CHANNEL_ST0_REG)) & BIT(channel);
    u32 busy_host = readl((void *)(base + SCMI_CHANNEL_ST1_REG)) & BIT(channel);

    if (busy_status) {
        if (busy_host == 0x1) {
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

s32 send_msg_to_coprocessor(const void *base, const scmi_command_s *cmd, u32 channel)
{
    void *cmd_base = (void *)&cmd->header;
    s32 cmd_total_len;
    s32 reg_num;
    s32 i;

    if (is_scmi_busy(base, 0)) {
        LOG(LOG_ERROR, "scmi busy now");
        return -ETIME;
    }

    cmd_total_len = SCMI_CMD_BASE_LENGTH + cmd->header.data_len;
    reg_num = (cmd_total_len + SCMI_COPROCESSOR_REG_LENGTH - 1) / SCMI_COPROCESSOR_REG_LENGTH;
    for (i = 0; (i < reg_num) && (i < SCMI_CH_MB_REG_NUM); i++) {
        writel(readl((void *)(cmd_base + i * SCMI_COPROCESSOR_REG_LENGTH)),
            (void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_COPROCESSOR_REG_LENGTH));
    }
    mb();

    writel(0x1 << channel, (void *)(base + SCMI_NOTIFYINT_SET_REG));

    return 0;
}

static void coprocessor_init(const void *base)
{
    s32 i;

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        writel(0, (void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_COPROCESSOR_REG_LENGTH));
    }
}

void init_scmi(const void *base)
{
    coprocessor_init(base);

    /* 开启通道使能，最大支持8个通道，全部使能 */
    writel(0x000000FF, (void *)(base + SCMI_CHANNEL_ENABLE_REG));

    /* 关闭Doorbell/ DoorbellAck/NotifyInt中断屏蔽 */
    writel(0xFFFFFF00, (void *)(base + SCMI_DOORBELL_MSK_REG));
    writel(0xFFFFFF00, (void *)(base + SCMI_NOTIFYINT_MSK_REG));
    writel(0xFFFFFF00, (void *)(base + SCMI_DOORBELLACK_MSK_REG));

    /* 清中断 */
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELL_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_DOORBELLACK_CLR_REG));
    writel(0xFFFFFFFF, (void *)(base + SCMI_NOTIFYINT_CLR_REG));
}

void exit_scmi(const void *base)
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

void get_scmi_msg(const void *base, scmi_command_s *msg_data)
{
    u32 i;

    if (msg_data == NULL) {
        LOG(LOG_ERROR, "get msg_data is null");
        return;
    }

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        msg_data->reg[i] = readl((void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_COPROCESSOR_REG_LENGTH));
    }
}

void set_scmi_msg(const void *base, scmi_command_s *msg_data)
{
    u32 i;

    if (msg_data == NULL) {
        LOG(LOG_ERROR, "set msg_data is null");
        return;
    }

    for (i = 0; i < SCMI_CH_MB_REG_NUM; i++) {
        writel(msg_data->reg[i], (void *)(base + SCMI_MBX_DR_0_REG + i * SCMI_COPROCESSOR_REG_LENGTH));
    }
}