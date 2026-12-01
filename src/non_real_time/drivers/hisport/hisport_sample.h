// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_SAMPLE_H
#define HISPORT_SAMPLE_H

typedef enum {
    SAMPLE_JTAG0_DEV = 0,
    SAMPLE_JTAG1_DEV,
    SAMPLE_DEV_MAX,
} sample_dev_e;

typedef enum {
    SAMPLE_IDLE_STATE = 0,
    SAMPLE_RX_STATE,
    SAMPLE_TX_STATE,
    SAMPLE_UNKNOWN_STATE,
} sample_xfer_state_e;

#define SAMPLE_RX_NUM 4
#define SAMPLE_RX_MAX 64
#define SAMPLE_TX_FRAME_LEN 6
#define JTAG_DATA_NUM 4
#define GPIO_DATA_NUM 8
#define USER_JTAG_DATA_OFFSET 4
#define USER_GPIO_DATA_OFFSET 8
#define RX_JTAG_DATA_OFFSET 4
#define RX_GPIO_DATA_OFFSET 8
#define RX_RSV0_DATA_OFFSET 16
#define RX_RSV1_DATA_OFFSET 24
#define TIMEOUT_MIN 100
#define TIMEOUT_MAX 5000

typedef union {
    struct {
        u32 tdi_sel : 1;
        u32 tms_sel : 1;
        u32 tck_sel : 1;
        u32 tdo_sel : 1;
        u32 tdi_val : 1;
        u32 tms_val : 1;
        u32 tck_val : 1;
        u32 tdo_val : 1;
        u32 rsvd_24 : 24;
    } data;
    u32 reg32;
} sample_jtag_data_u;

typedef union {
    struct {
        u32 gpio0_sel : 1;
        u32 gpio1_sel : 1;
        u32 gpio2_sel : 1;
        u32 gpio3_sel : 1;
        u32 gpio4_sel : 1;
        u32 gpio5_sel : 1;
        u32 gpio6_sel : 1;
        u32 gpio7_sel : 1;
        u32 gpio0_data : 1;
        u32 gpio1_data : 1;
        u32 gpio2_data : 1;
        u32 gpio3_data : 1;
        u32 gpio4_data : 1;
        u32 gpio5_data : 1;
        u32 gpio6_data : 1;
        u32 gpio7_data : 1;
        u32 rsvd_16 : 16; /* 考虑支持剩余两个4bit的rsvd字段 */
    } data;
    u32 reg32;
} sample_gpio_data_u;

typedef struct {
    u32 sel_dev;
    sample_jtag_data_u jtag_data;
    u32 timeout;
} hisport_jtag_w_info;

typedef struct {
    sample_gpio_data_u gpio_data;
    u32 timeout;
} hisport_gpio_w_info;

typedef struct {
    u32 sel_dev : 8;
    union {
        struct {
        u32 tdi_val : 1;
        u32 tms_val : 1;
        u32 tck_val : 1;
        u32 tdo_val : 1;
        } data;
        u32 reg4 : 4;
    } jtag_data;
    u32 rsvd20 : 20;
} hisport_jtag_r_info;

typedef struct {
    union {
        struct {
        u32 gpio0_val : 1;
        u32 gpio1_val : 1;
        u32 gpio2_val : 1;
        u32 gpio3_val : 1;
        u32 gpio4_val : 1;
        u32 gpio5_val : 1;
        u32 gpio6_val : 1;
        u32 gpio7_val : 1;
        } data;
        u32 reg8 : 8;
    } gpio_data;
    u32 rsvd24 : 24;
} hisport_gpio_r_info;

typedef struct {
    u8 buf[SAMPLE_RX_MAX][SAMPLE_RX_NUM];
    volatile u32 head;
    volatile u32 tail;
} rx_queue_s;

typedef struct  {
    sample_xfer_state_e state;
    struct mutex write_lock;
    void __iomem *jtag0_addr;
    void __iomem *jtag1_addr;
    void __iomem *gpio_addr;
    void __iomem *state_addr;
    void __iomem *rsv_addr;
    void __iomem *fifo_int;
    void __iomem *int_status;
} hisport_sample_s;

extern s32 hisport_jtag_sample_write_kernel(u32 hisport_id, hisport_jtag_w_info *w_info);
extern s32 hisport_jtag_sample_read_kernel(u32 hisport_id, hisport_jtag_r_info *r_info);
s32 hisport_jtag_sample_write(void *dev, unsigned long arg);
s32 hisport_gpio_sample_write(void *dev, unsigned long arg);
s32 hisport_jtag_sample_read(void *dev, unsigned long arg);
s32 hisport_gpio_sample_read(void *dev, unsigned long arg);
s32 sample_resource_init(void *dev);

#endif