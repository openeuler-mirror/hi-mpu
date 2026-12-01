// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_HW_H
#define HISPORT_HW_H

#define HISPORT_MODIFY_REG(base, clear_mask, set_mask) \
    writel(((readl((base)) & ~(clear_mask)) | (set_mask)), base)

#define HIS_NEGO_TIMEOUT 0x00000
#define HIS_ENABLE 0x0020
typedef union {
    struct {
        u32 hisport_en : 1;
        u32 speed_en : 1;
        u32 i2c_en : 1;
        u32 bt_en : 1;
        u32 sample_en : 1;
        u32 uart_en : 1;
        u32 cpld_init_en : 1;
        u32 cfg_sp_en : 1;
        u32 rsvd24 : 24;
    } bits;
    u32 reg32;
} hisport_en_mode_u;
#define HIS_CHANNEL_WEIGHT(arb_num) (0x0024 + (arb_num) * 0x4)
typedef union {
    struct {
        u32 cfg_arb_weignt : 16;
        u32 cfg_sp_port : 1;
        u32 rsvd15 : 15;
    } bits;
    u32 reg32;
} hisport_channel_weight_u;
#define I2C_SPI_CH_BUSYS 0x0084
#define I2C_SPI_DATA_CHm(ch_m) (0x0088 + (ch_m) * 0x4)
#define I2C_SPI_CMD1_CHm(ch_m) (0x0158 + (ch_m) * 0x4)
#define I2C_RX_CNT_CHm(ch_m) (0x0558 + (ch_m) * 0x4)
typedef union {
    struct {
        u32 frame_type : 8;
        u32 frame_len : 6;
        u32 rsvd : 2;
        u32 channel : 8;
        u32 cmd : 8;
    } standard_cmd;
    u32 reg32;
} stream_cmd1_u;
enum {
    FRAME_I2C_TYPE = 0x1,
    FRAME_SPI_TYPE,
    FRAME_SAMPLE_TYPE,
    FRAME_UART_TYPE,
    FRAME_OEM_TYPE,
    FRAME_RSVD1_TYPE,
    FRAME_RSVD2_TYPE, /* 原BT帧,需求已删除 */
    FRAME_EXTERN_INT_TYPE,
};

#define I2C_SPI_CMD2_CHm(ch_m) (0x0198 + (ch_m) * 0x4)
typedef union {
    struct {
        u32 sladdr : 8;
        u32 offset_byte0 : 8;
        u32 offset_byte1 : 8;
        u32 offset_byte2 : 8;
    } standard_cmd;
    struct {
        u32 rw_flag : 8;
        u32 spi_w_len : 8;
        u32 spi_r_len : 8;
        u32 rsvd : 8;
    } spi_cmd2;
    u32 reg32;
} stream_cmd2_u;

#define I2C_SPI_CMD3_CHm(ch_m) (0x0208 + (ch_m) * 0x4)
typedef union {
    struct {
        u32 num_l : 8;
        u32 ch_end : 1;
        u32 rsvd_23 : 23;
    } standard_cmd;
    u32 reg32;
} stream_cmd3_u;

#define I2C_SPI_RX_DONE_CH 0x0298
typedef union {
    struct {
        u32 rx_ch_done : 16;
        u32 rx_ch_success : 16;
    } bits;
    u32 reg32;
} i2c_spi_rx_done_ch_u;

#define SAMPLE_JTAG1 0x029C
#define SAMPLE_JTAG2 0x02A0
typedef union {
    struct {
        u32 jtag_tx_data : 4;
        u32 jtag_rx_data : 4;
        u32 rsvd24 : 24;
    } bits;
    u32 reg32;
} sample_jtag_u;

#define SAMPLE_GPIO 0x02A4
typedef union {
    struct {
        u32 gpio_tx_data : 8;
        u32 gpio_rx_data : 8;
        u32 rsvd16 : 16;
    } bits;
    u32 reg32;
} sample_gpio_u;

#define SAMPLE_RX 0x02A8
#define SAMPLE_STATE 0x02AC
typedef union {
    struct {
        u32 sample_end : 1;
        u32 sample_remain_num : 6;
        u32 sample_rx_th : 5;
        u32 rsvd20 : 20;
    } bits;
    u32 reg32;
} sample_state_u;

#define SAMPLE_RX_TH_OFFSET 0x7
#define SAMPLE_RX_TH(val) (((val) & 0x1f) << SAMPLE_RX_TH_OFFSET)
#define CPLD_INT_FLAG 0x02B0
#define CPLD_INT_FLAG_TX_OFFSET 8
#define CPLD_INT_INFO_0 0x02B4
#define CPLD_INT_INFO_1 0x02B8
#define CPLD_INT_DATA_0 0x02BC
#define CPLD_INT_DATA_1 0x02C0
#define NEG_SPEED_CTRL 0x02D0
#define NEGO_MAX_SPEED_OFFSET 0x8
#define NEGO_MAX_SPEED(val) (((val) << 0x8) & 0xFF00)
#define NEGO_START BIT(16)
typedef union {
    struct {
        u32 nego_fsm_state : 8;
        u32 nego_max_speed : 8;
        u32 nego_start : 1;
        u32 fix_speed_start : 1;
        u32 rsvd14 : 14;
    } bits;
    u32 reg32;
} hisport_speed_ctrl_u;

#define NEG_SPEED_CHECK 0x02D4
typedef union {
    struct {
        u32 nego_success_speed : 8;
        u32 nego_success : 1;
        u32 rsvd23 : 23;
    } bits;
    u32 reg32;
} nego_speed_check_u;

#define NEGO_SUCCESS_MASK BIT(8)
#define HIS_FIFO_STATE(fifo_num) (0x02D8 + (fifo_num) * 0x4)
#define HIS_COMMON_INT 0x0320
#define INT_NEGO_SPEED_ERR_MASK BIT(18)
#define INT_CPLD_INT BIT(17)
#define INT_SAMPLE_WR_DONE BIT(16)
#define INT_STREAM_RX_MASK 0xFFFF /* BIT0-BIT15 */
#define HIS_FIFO_OF_INT(fifo_num) (0x0324 + (fifo_num) * 0x4)
typedef union {
    struct {
        u32 tx_afull_int : 1;
        u32 tx_uf_int : 1;
        u32 tx_of_int : 1;
        u32 rx_afull_int : 1;
        u32 rx_uf_int : 1;
        u32 rx_of_int : 1;
        u32 rsvd_26 : 26;
    } bits;
    u32 reg32;
} hisport_fifo_of_int_u;

#define HIS_COMMON_INT_MSK 0x0370
#define HIS_COMMON_INT_MSK_ALL 0x7ffff
#define HIS_FIFO_MAX_NUM 17
#define HIS_FIFO_OF_INT_MSK(fifo_num) (0x0374 + (fifo_num) * 0x4)
#define HIS_FIFO_INT_MSK_ALL 0xff
#define HIS_FIFO_RX_AFULL_MSK ((~BIT(3)) & 0xff)
#define HIS_COMMON_INT_SET 0x03C0
#define HIS_FIFO_OF_INT_SET(fifo_num) (0x03C4 + (fifo_num) * 0x4)
#define I2C_TRANS_RX_ERR 0x0408
#define SAMPLE_TRANS_RX_ERR 0x040C
#define CPLD_TRANS_RX_ERR 0x0410
#define HIS_STATE 0x0414
#define SAMPLE_RESERVE 0x0418
#define NEGO_RESERVE0 0x041C
#define NEGO_RESERVE1 0x0420
#define HIS_BT_BASE_ADDR 0x0424
#define HIS_I2C_TYPE_ERR_CNT(ch_m) (0x0428 + (ch_m) * 0x4)
#define HIS_I2C_LEN_ERR_CNT(ch_m) (0x0468 + (ch_m) * 0x4)
#define HIS_I2C_ABNORMAL_RECODRD(ch_m) (0x04A8 + (ch_m) * 0x4)
#define HIS_TX_I2C_TYPE_NUM 0x04E8
#define HIS_TX_SPI_TYPE_NUM 0x04EC
#define HIS_TX_OEM_TYPE_NUM 0x04F0
#define HIS_TX_SAMPLE_TYPE_NUM 0x04F4
#define HIS_TX_CPLD_INT_TYPE_NUM 0x04F8
#define HIS_TX_UART_TYPE_NUM 0x04FC
#define HIS_RX_I2C_TYPE_NUM 0x0500
#define HIS_RX_SPI_TYPE_NUM 0x0504
#define HIS_RX_OEM_TYPE_NUM 0x0508
#define HIS_RX_SAMPLE_TYPE_NUM 0x050C
#define HIS_RX_CPLD_INT_TYPE_NUM 0x0510
#define HIS_RX_UART_TYPE_NUM 0x0514

#define HIS_UART_SEL_CONNECT 0x1
#define HIS_UART_SEL_BMC_UART 0x0
#define HIS_ESPI_SEL_MASK 0x20
#define HIS_ESPI_SEL_HIS 0x20
#define HIS_ESPI_SEL_ESPI 0x20
#define HIS_UART_SEL 0x02C4

/* hisport enable reg */
#define HIS_ENABLE                  0x0020
/* bit[15:8] is speed */
#define HIS_NEG_SPEED               0x02D0
#define HIS_NEG_SPEED_MASK          0xFF00
#define HIS_NEG_SPEED_SHIFT         8
/* tx package */
#define HIS_I2C_TX                  0x04E8
#define HIS_SPI_TX                  0x04EC
#define HIS_OEM_TX                  0x04F0
#define HIS_SAMPLE_TX               0x04F4
#define HIS_EX_INT_TX               0x04F8
#define HIS_UART_TX                 0x04FC
/* rx package */
#define HIS_I2C_RX                  0x0500
#define HIS_SPI_RX                  0x0504
#define HIS_OEM_RX                  0x0508
#define HIS_SAMPLE_RX               0x050C
#define HIS_EX_INT_RX               0x0510
#define HIS_UART_RX                 0x0514
/* err package */
#define HIS_RX_GAP_ERR              0x0518
#define HIS_RX_CRC_ERR              0x051C
#define HIS_RX_LOSS_ERR             0x0550
/* rx data */
#define HIS_TS1_4                   0x0520
#define HIS_TS5_8                   0x0524
#define HIS_TS9_12                  0x0528
#define HIS_TS13_16                 0x052C
#define HIS_TS17_20                 0x0530
#define HIS_TS21_24                 0x0534
#define HIS_TS25_28                 0x0538
#define HIS_TS29_32                 0x053C
#define HIS_TS33_36                 0x0540
#define HIS_TS37_40                 0x0544
#define HIS_TS41                    0x0548

#endif