// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef MCTP_REG_CTRL_H
#define MCTP_REG_CTRL_H

void set_mctp_queue_unit(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_queue_ep_mapping(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_queue_msg_type(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_queue_work_mode(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_en(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_tx_en(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_base_addr_high(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_base_addr_low(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_queue_depth(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_afull_threshold(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 val);
void get_mctp_rx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 *val);
void get_mctp_rx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 *val);
void set_mctp_tx_base_addr_high(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_tx_base_addr_low(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_tx_queue_depth(void __iomem  *base_addr, u32 queue_id, u32 val);
void get_mctp_tx_queue_head(void __iomem  *base_addr, u32 queue_id, u32 *val);
void get_mctp_tx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 *val);
void set_mctp_tx_queue_tail(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_int_type_ctrl(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_int_mode_sel(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_intrpt_mapping(void __iomem  *base_addr, u32 queue_id, u32 val);
void get_mctp_intrpt_sta(void __iomem  *base_addr, u32 queue_id, u32 *val);
void get_mctp_intrpt_set(void __iomem  *base_addr, u32 queue_id, u32 *val);
void set_mctp_intrpt(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_intrpt_msk(void __iomem  *base_addr, u32 queue_id, u32 val);
void get_mctp_intrpt_msk(void __iomem  *base_addr, u32 queue_id, u32 *val);
void clean_mctp_intrpt_source(void __iomem  *base_addr, u32 queue_id, u32 val);
void clean_mctp_intrpt_set(void __iomem  *base_addr, u32 queue_id, u32 val);
u32 get_dfx_mctp_err_pkt_cnt(void __iomem  *base_addr);
u32 get_dfx_tx_all_pkt_cnt(void __iomem  *base_addr);
u32 get_dfx_rx_all_pkt_cnt(void __iomem  *base_addr);
u32 get_dfx_tx_pkt_num(void __iomem  *base_addr, u32 queue_id);
u32 get_dfx_rx_pkt_num(void __iomem  *base_addr, u32 queue_id);
void set_dfx_mctp_err_pkt_cnt(void __iomem  *base_addr, u32 val);
void set_dfx_tx_all_pkt_cnt(void __iomem  *base_addr, u32 val);
void set_dfx_rx_all_pkt_cnt(void __iomem  *base_addr, u32 val);
void set_dfx_tx_pkt_num(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_dfx_rx_pkt_num(void __iomem  *base_addr, u32 queue_id, u32 val);
u32 get_dfx_rx_queue_sta(void __iomem  *base_addr, u32 queue_id);
u32 get_dfx_tx_queue_sta(void __iomem  *base_addr, u32 queue_id);
void set_mctp_tx_reset(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_tx_abort_quit(void __iomem  *base_addr, u32 queue_id, u32 val);
void set_mctp_rx_reset(void __iomem  *base_addr, u32 queue_id, u32 val);
u32 get_pcie_dfx_rbd_ack_cnt2(void __iomem  *base_addr);

#endif