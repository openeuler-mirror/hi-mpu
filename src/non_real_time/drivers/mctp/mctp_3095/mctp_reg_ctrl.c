// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/types.h>
#include <linux/io.h>

#include "mctp_hw.h"
#include "mctp_reg_ctrl.h"

void set_mctp_queue_unit(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_queue_unit = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_queue_ep_mapping(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_queue_ep_mapping = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_queue_msg_type(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_queue_msg_type = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_queue_work_mode(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_queue_work_mode = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_rx_en(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_rx_en = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_tx_en(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_tx_en = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_rx_base_addr_high(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_RX_BASE_ADDR_HIGH(queue_id));
}

void set_mctp_rx_base_addr_low(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_RX_BASE_ADDR_LOW(queue_id));
}

void set_mctp_rx_queue_depth(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_rx_queue_depth_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_RX_QUEUE_DEPTH(queue_id));
    reg_val.bits.mctp_rx_queue_depth = val;
    writel(reg_val.reg32, base_addr + MCTP_RX_QUEUE_DEPTH(queue_id));
}

void set_mctp_rx_afull_threshold(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_rx_afull_threshold_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_RX_AFULL_THRESHOLD(queue_id));
    reg_val.bits.mctp_rx_afull_threshold = val;
    writel(reg_val.reg32, base_addr + MCTP_RX_AFULL_THRESHOLD(queue_id));
}

void set_mctp_rx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_rx_queue_head_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_RX_QUEUE_HEAD(queue_id));
    reg_val.bits.mctp_rx_queue_head = val;
    writel(reg_val.reg32, base_addr + MCTP_RX_QUEUE_HEAD(queue_id));
}

void get_mctp_rx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    mctp_rx_queue_head_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_RX_QUEUE_HEAD(queue_id));
    *val = reg_val.bits.mctp_rx_queue_head;
}

void get_mctp_rx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    mctp_rx_queue_tail_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_RX_QUEUE_TAIL(queue_id));
    *val = reg_val.bits.mctp_rx_queue_tail;
}

void set_mctp_tx_base_addr_high(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_TX_BASE_ADDR_HIGH(queue_id));
}

void set_mctp_tx_base_addr_low(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_TX_BASE_ADDR_LOW(queue_id));
}

void set_mctp_tx_queue_depth(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_tx_queue_depth_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_TX_QUEUE_DEPTH(queue_id));
    reg_val.bits.mctp_tx_queue_depth = val;
    writel(reg_val.reg32, base_addr + MCTP_TX_QUEUE_DEPTH(queue_id));
}

void get_mctp_tx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    mctp_tx_queue_head_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_TX_QUEUE_HEAD(queue_id));
    *val = reg_val.bits.mctp_tx_queue_head;
}

void get_mctp_tx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    mctp_tx_queue_tail_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_TX_QUEUE_TAIL(queue_id));
    *val = reg_val.bits.mctp_tx_queue_tail;
}

void set_mctp_tx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_tx_queue_tail_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_TX_QUEUE_TAIL(queue_id));
    reg_val.bits.mctp_tx_queue_tail = val;
    writel(reg_val.reg32, base_addr + MCTP_TX_QUEUE_TAIL(queue_id));
}

void set_int_type_ctrl(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    U_MCTP_COMMON_CTRL reg_val;
    reg_val.reg32 = readl(base_addr + MCTP_COMMON_CTRL);
    reg_val.bits.int_type_ctrl = val;
    writel(reg_val.reg32, base_addr + MCTP_COMMON_CTRL);
}

void set_int_mode_sel(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    U_MCTP_COMMON_CTRL reg_val;
    reg_val.reg32 = readl(base_addr + MCTP_COMMON_CTRL);
    reg_val.bits.int_mode_sel = val;
    writel(reg_val.reg32, base_addr + MCTP_COMMON_CTRL);
}

void set_mctp_intrpt_mapping(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_INT_MAPPING(queue_id));
}

void get_mctp_intrpt_sta(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    U_MCTP_INTRPT_STA reg_val;
    reg_val.reg32 = readl(base_addr + MCTP_INTRPT_STA(queue_id));
    *val = reg_val.reg32;
}

void get_mctp_intrpt_set(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    U_MCTP_INTRPT_SET reg_val;
    reg_val.reg32 = readl(base_addr + MCTP_INTRPT_SET(queue_id));
    *val = reg_val.reg32;
}

void set_mctp_intrpt(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_INTRPT_SET(queue_id));
}

void get_mctp_intrpt_msk(void __iomem  *base_addr, u32 queue_id, u32 *val)
{
    U_MCTP_INTRPT_MASK reg_val;
    reg_val.reg32 = readl(base_addr + MCTP_INTRPT_MASK(queue_id));
    *val = reg_val.reg32;
}

void set_mctp_intrpt_msk(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_INTRPT_MASK(queue_id));
}

void clean_mctp_intrpt_source(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_INTRPT_SOURCE(queue_id));
}

void clean_mctp_intrpt_set(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + MCTP_INTRPT_SET(queue_id));
}

u32 get_dfx_mctp_err_pkt_cnt(void __iomem  *base_addr)
{
    return readl(base_addr + DFX_MCTP_ERR_PKT_CNT);
}
u32 get_dfx_tx_all_pkt_cnt(void __iomem  *base_addr)
{
    return readl(base_addr + DFX_MCTP_TX_ALL_PKT_CNT);
}
u32 get_dfx_rx_all_pkt_cnt(void __iomem  *base_addr)
{
    return readl(base_addr + DFX_MCTP_RX_ALL_PKT_CNT);
}
u32 get_dfx_tx_pkt_num(void __iomem  *base_addr, u32 queue_id)
{
    return readl(base_addr + DFX_MCTP_TX_PKT_NUM(queue_id));
}
u32 get_dfx_rx_pkt_num(void __iomem  *base_addr, u32 queue_id)
{
    return readl(base_addr + DFX_MCTP_RX_PKT_NUM(queue_id));
}

void set_dfx_mctp_err_pkt_cnt(void __iomem  *base_addr, u32 val)
{
    writel(val, base_addr + DFX_MCTP_ERR_PKT_CNT);
}
void set_dfx_tx_all_pkt_cnt(void __iomem  *base_addr, u32 val)
{
    writel(val, base_addr + DFX_MCTP_TX_ALL_PKT_CNT);
}
void set_dfx_rx_all_pkt_cnt(void __iomem  *base_addr, u32 val)
{
    writel(val, base_addr + DFX_MCTP_RX_ALL_PKT_CNT);
}
void set_dfx_tx_pkt_num(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + DFX_MCTP_TX_PKT_NUM(queue_id));
}
void set_dfx_rx_pkt_num(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    writel(val, base_addr + DFX_MCTP_RX_PKT_NUM(queue_id));
}

u32 get_dfx_rx_queue_sta(void __iomem  *base_addr, u32 queue_id)
{
    return readl(base_addr + DFX_MCTP_RX_QUEUE_STA(queue_id));
}
u32 get_dfx_tx_queue_sta(void __iomem  *base_addr, u32 queue_id)
{
    return readl(base_addr + DFX_MCTP_TX_QUEUE_STA(queue_id));
}

void set_mctp_tx_reset(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_tx_reset = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_tx_abort_quit(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.tx_abort_quit = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

void set_mctp_rx_reset(void __iomem  *base_addr, u32 queue_id, u32 val)
{
    mctp_queue_ctrl_u reg_val;

    reg_val.reg32 = readl(base_addr + MCTP_QUEUE_CTRL(queue_id));
    reg_val.bits.mctp_rx_reset = val;
    writel(reg_val.reg32, base_addr + MCTP_QUEUE_CTRL(queue_id));
}

u32 get_pcie_dfx_rbd_ack_cnt2(void __iomem  *base_addr)
{
    return readl(base_addr + DFX_RBD_ACK_CNT2);
}