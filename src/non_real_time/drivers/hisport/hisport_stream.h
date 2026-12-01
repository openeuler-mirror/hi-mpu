// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_STREAM_H
#define HISPORT_STREAM_H

#define STREAM_TYPE_MAX 3
#define STREAM_CHANNEL_NUM 16
#define STREAM_MAX_FIFO_SIZE 32
#define STREAM_MAX_DATA_SIZE 511
#define STREAM_MCTP_MAX_DATA_SIZE 32
#define STREAM_MAX_BUS_SIZE 256
/* frame info except frame header/crc */
#define FRAME_I2C_SPI_SIZE 9
#define FRAME_OEM_SIZE 3
#define I2C_RETRY_MAX 200
#define I2C_OFFSET_WIDTH_MAX 4
#define I2C_OFFSET_WIDTH_SHIFT 5
#define TIMEOUT_MIN 100
#define TIMEOUT_MAX 5000

#define STREAM_READ_DIV 0
#define STREAM_WRITE_DIV 1
#define OEM_RSP_DIV_OFFSET 1
#define OEM_RSP_LEN_OFFSET 2
#define SPI_READ_FLAG 0
#define SPI_WRITE_FLAG 1
#define STREAM_REQ_MIN_SIZE 1
#define MCTP_RSVD_CNT 6

#define ONE_BYTE_SHIFT      8
#define BIT_4_SHIFT         4

typedef enum {
    STREAM_FIFO_IDLE = 0,
    STREAM_FIFO_BUSY,
    STREAM_FIFO_TX_STATE,
    STREAM_FIFO_RX_STATE,
    STREAM_FIFO_STATUS_MAX,
} stream_fifo_st_e;

typedef struct {
    spinlock_t lock;
    u32 state;
    u32 fifo_id;
    u32 comm_int_err;
    u32 read_pending;
    u32 write_pending;
    struct mutex state_lock;
    void __iomem *tx_addr;
    void __iomem *rx_addr;
    void __iomem *rx_cnt_addr;
    void __iomem *cmd1_addr;
    void __iomem *cmd2_addr;
    void __iomem *cmd3_addr;
    wait_queue_head_t rwait_queue;
    wait_queue_head_t wwait_queue;
} hisport_stream_buf_s;

typedef struct {
    struct mutex bus_sem[STREAM_TYPE_MAX][STREAM_MAX_BUS_SIZE];
    hisport_stream_buf_s stream_pool[STREAM_CHANNEL_NUM];
} hisport_stream_s;

typedef struct {
    u8 cmd; /* i2c cmd or SPI cs enable */
    u8 channel;
    u8 frame_type;
    u8 rsvd;
    union {
        struct {
            u32 addr; /* i2c slave_addr or SPI R/W Flag */
            u32 offset; /* i2c offset or SPI  */
        } i2c_cmd2;
        struct {
            u32 spi_rw_flag : 8;
            u32 rsvd24 : 24;
            u32 spi_w_len : 8;
            u32 spi_r_len : 8;
            u32 rsvd16 : 16;
        } spi_cmd2;
    } cmd2;
} his_tx_cmd;

typedef struct {
    u8 channel;
    u8 offset_width; /* 0, 1, 2, 3, 4byte */
    u8 retry_cnt;
    u8 delay_time;
    u32 addr; /* i2c slave_addr */
    u32 offset; /* i2c offset */
    u8 *w_buf;
    u32 w_len;
    u8 *r_buf;
    u32 r_len;
    u32 timeout;
} hisport_i2c_info;

typedef struct {
    u8 mctp;
    u8 sof;
    u8 eof;
} hisport_i2c_adapter;

typedef struct {
    hisport_i2c_info i2c_info;
    u8 sof;
    u8 eof;
    u8 rsvd[MCTP_RSVD_CNT];
} hisport_mctp_info;

typedef struct {
    u8 channel;
    u8 cs;
    u8 *w_buf;
    u8 w_len;
    u8 *r_buf;
    u8 r_len;
    u32 timeout;
} hisport_spi_info;

typedef struct {
    u8 channel;
    u8 rsvd;
    u8 *req;
    u8 req_len;
    u8 *resp;
    u8 resp_len;
    u32 timeout;
} hisport_oem_info;

typedef struct {
    stream_cmd1_u cmd1;
    stream_cmd2_u cmd2;
    stream_cmd3_u cmd3;
} stream_cmd;

s32 hisport_i2c_stream_read(void *dev, unsigned long arg);
s32 hisport_i2c_stream_write(void *dev, unsigned long arg);
s32 hisport_spi_stream_read(void *dev, unsigned long arg);
s32 hisport_spi_stream_write(void *dev, unsigned long arg);
s32 hisport_oem_stream_read(void *dev, unsigned long arg);
s32 hisport_oem_stream_write(void *dev, unsigned long arg);
s32 hisport_mctp_stream_read(void *dev, unsigned long arg);
s32 hisport_mctp_stream_write(void *dev, unsigned long arg);
void his_stream_interrupt_handler(void *hisport_dev, u32 channel);
s32 stream_resource_init(void *dev);

#endif