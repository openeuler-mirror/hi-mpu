// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer LocalBus Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef LOCALBUS_BT_H
#define LOCALBUS_BT_H

#define LOCALBUS_BTC_MAX 16

#define HISI_BTC_DATA_SIZE     256

#define HISI_BTC_LB_CTRL_OFFSET        0x0
#define HISI_BTC_LB_DATA_BUFFER_OFFSET 0x1
#define HISI_BTC_LB_INTMASK_OFFSET     0x2

#define HISI_LB_BTC_H2B_INT_PIN        74
#define HISI_LB_BTC_H2B_RESET_PIN      75
#define HISI_LB_BTC_H2B_INT_PIN113     113
#define HISI_LB_BTC_H2B_RESET_PIN111   111

#define BTC_LB_INT_STAT_REG0_OFFSET  0x40
#define BTC_LB_INT_STAT_REG1_OFFSET  0x41
#define BTC_LB_RST_REG0_OFFSET       0x45
#define BTC_LB_RST_REG1_OFFSET       0x46

#define BTC_LB_CHAN0_OFFSET          0x50
#define BTC_LB_CHAN1_OFFSET          0x53
#define BTC_LB_CHAN2_OFFSET          0x56
#define BTC_LB_CHAN3_OFFSET          0x59
#define BTC_LB_CHAN4_OFFSET          0x5c
#define BTC_LB_CHAN5_OFFSET          0x5f
#define BTC_LB_CHAN6_OFFSET          0x62
#define BTC_LB_CHAN7_OFFSET          0x65
#define BTC_LB_CHAN8_OFFSET          0x68
#define BTC_LB_CHAN9_OFFSET          0x6b
#define BTC_LB_CHAN10_OFFSET         0x6e
#define BTC_LB_CHAN11_OFFSET         0x71
#define BTC_LB_CHAN12_OFFSET         0x74
#define BTC_LB_CHAN13_OFFSET         0x77
#define BTC_LB_CHAN14_OFFSET         0x7a
#define BTC_LB_CHAN15_OFFSET         0x7d

#define BTC_LB_RST_MASK              BIT(7)

/* bt over localbus场景，使用gpio高电平中断来通信，硬件异常时可能会一直触发中断，增加中断保护 */
#define BTC_MESURE_TIME_DEFAULT      1000  /* 1000ms */
#define BTC_DEFAULT_THRESHOLD        800
#define BTC_DEFAULT_PIN_GROUP        0

#define IO_CONFIG_BASE_ADDR         0x18960000
#define IO_CONFIG_BASE_SIZE         0x1000
#define H2B_RESET_IRQ_PIN_OFFSET    0x92c
#define H2B_RESET_IRQ_PIN111_OFFSET 0x9ac
#define PADMAG_PULLDOWN             0x2
#define PADMAG_PULL_MASK            0x3

#define BT_WRITE 0x0
#define BT_READ  0x1

/* Define the union u_btc_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        u32 clr_wr_ptr : 1;  /* [0] */
        u32 clr_rd_ptr : 1;  /* [1] */
        u32 h2b_ant : 1;     /* [2] */
        u32 b2h_ant : 1;     /* [3] */
        u32 btc_sms_ant : 1; /* [4] */
        u32 oem0 : 1;        /* [5] */
        u32 h_busy : 1;      /* [6] */
        u32 b_busy : 1;      /* [7] */
    } bits;

    /* Define an unsigned member */
    u8 val;
} u_btc_ctrl;

typedef struct {
    u32 btc_id;
    u32 reg_btc_offset;
    u32 reg_rst_offset;
    u32 reg_int_offset;
    u32 int_mask;
    u32 rst_mask;
} btc_reg_info;

typedef struct {
    u32 h2b_irq_pin;
    u32 h2b_reset_irq_pin;
    u32 h2b_reset_padmg_offset;
} btc_lb_pin_info;

enum {
    BTC0,
    BTC1,
    BTC2,
    BTC3,
    BTC4,
    BTC5,
    BTC6,
    BTC7,
    BTC8,
    BTC9,
    BTC10,
    BTC11,
    BTC12,
    BTC13,
    BTC14,
    BTC15,
    BTC_MAX,
};

s32 localbus_bt_init(bt_dev_s *bt_dev);
void localbus_bt_deinit(bt_dev_s *bt_dev);

#endif