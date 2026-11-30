// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer ucmi bus Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef UCMI_BUS_H
#define UCMI_BUS_H

#define UCMI0_RDY_LAST
#define UCMI_SLAVE_IO_NUM 7
#define UCMI_IO_SWITCH_AWAY 0
#define UCMI_IO_SWITCH_BACK 1

typedef struct ucmi_iocfg_table {
    u32 offset;
    u32 ucmi_val;
    u32 gpio_val;
} ucmi_iocfg_table_s;

typedef struct {
    u64 mst_mode_err_cnt;
    u64 mst_invalid_rd_cnt;
    u64 mst_invalid_wr_cnt;
    u64 mst_rd_ot_err_cnt;
    u64 mst_rd_crc_err_cnt;
    u64 slv_wr_discard_err_cnt;
    u64 slv_rd_crc_err_cnt;
    u64 slv_wr_crc_err_cnt;
    u64 slv_axi_resp_err_cnt;
    u64 slv_axi_ot_err_cnt;
    u64 slv_pkt_err_cnt;
    u64 slv_rx_fifo_full_cnt;
    u64 slv_fsm_err_cnt;
    u64 mst_rx_fifo_full_cnt;
    u64 ucmi_pare_check_err_cnt;
    u64 axi_m_poison_err_cnt;
    u64 ucmi_soft_rst_cnt;
} ucmi_dfx_info_s;

typedef struct {
    u32 ucmi_id;
    u32 init_flag;
    void __iomem *base;
    spinlock_t reg_lock;
    ucmi_iocfg_table_s iocfg_table[UCMI_SLAVE_IO_NUM];
    u32 bt_irq;
    u32 ucmi_irq;
    ucmi_dfx_info_s dfx_info;
} ucmi_bus_dev_s;

typedef enum {
    UCMI_BUS_LANE_1 = 0x0,
    UCMI_BUS_LANE_2 = 0x1,
    UCMI_BUS_LANE_4 = 0x2,
    UCMI_BUS_LANE_8 = 0x3,
} ucmi_lane_sel_e;

#define UCMI_SOFT_RST(idx) (BIT(20 * (idx)) | BIT(20 * (idx) + 1) | BIT(20 * (idx) + 2) | BIT(20 * (idx) + 3))
#define UCMI_SOFTRST_REQ_OFFSET 0x890
#define UCMI_SOFTRST_DREQ_OFFSET 0x894
#define UCMI_SOFTRST_ST_OFFSET 0x898
#define UCMI_SOFT_RST_TIMEOUT_US 1000

#define UCMI_ABNOR_MASK_ALL 0xffff

s32 ucmi_irq_process(ucmi_bus_dev_s *ucmi_dev, u8 *rst_flag);
s32 ucmi_slave_rst_init(ucmi_bus_dev_s *ucmi_dev);
s32 ucmi_slave_user_init(ucmi_bus_dev_s *ucmi_dev);
s32 ucmi_slave_resource_init(bt_dev_s *bt_dev);
void ucmi_slave_resource_deinit(bt_dev_s *bt_dev);

#endif