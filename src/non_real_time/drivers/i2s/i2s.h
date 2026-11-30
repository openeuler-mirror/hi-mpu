// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * i2s interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __I2S_H__
#define __I2S_H__

#include "comm_knl_api.h"

#define DEV_I2S_NAME "hisi_i2s"

#define AIAO_MCLK_DIV      0x4000000  /* mclk frequency is 12.288MHz */
#define I2S_DDR_SIZE       0x100000   // 1KB
#define I2S_TRANS_SIZE     0x50000
#define I2S_TX_MIN_UNIT    128
#define OUTSTAND_CFG       0x3
#define SWITCH_BCLK_CFG    0x8       /* The 8th RX channel is selected. */
#define AIAO_INT_CFG       BIT(16)
#define I2S_TRANS_INT      BIT(0)
#define I2S_RST_MASK       BIT(15)
#define I2S_122_DIV        0x7A

#define FS_8              8
#define FS_16             16
#define FS_32             32
#define FS_48             48
#define FS_96             96
#define BCLK_DIV_CFG_1    0x0
#define BCLK_DIV_CFG_2    0x2
#define BCLK_DIV_CFG_3    0x1
#define BCLK_DIV_CFG_4    0x3
#define BCLK_DIV_CFG_6    0x4
#define BCLK_DIV_CFG_12   0x6
#define FSCLK_DIV_CFG_32  0x1
#define FSCLK_DIV_CFG_64  0x3
#define PRECIS_16BIT      0x1
#define PRECIS_24BIT      0x2
#define CHANNEL_1         0
#define CHANNEL_2         1
#define FREE_SIZE         0
#define BUSY_SIZE         1
#define DEFAULT_VOLUME  0x79
#define VOLUME_MAX      0x7F
#define I2S_MIN_RSV_SIZE           32

#define AIAO_INT_ENA 0x0
#define AIAO_INT_STATUS 0x4
#define AIAO_INT_RAW 0x8
#define I2S_SWITCH_BCLK 0x2C
#define I2S_VHB_OUTSTANDING_OFFSET 0x34
#define I2S_CRG_CFG0 0x140
#define I2S_CRG_CFG1 0x144
#define I2S_IF_ATTRI_OFFSET 0x2000
#define I2S_DSP_CTRL_OFFSET 0x2004
#define I2S_WS_CNT_OFFSET 0x2020
#define I2S_BLCK_CNT_OFFSET 0x2024
#define I2S_BUFF_SADDR_HI_OFFSET 0x207C
#define I2S_BUFF_SADDR_LOW_OFFSET 0x2080
#define I2S_BUFF_SIZE_OFFSET 0x2084
#define I2S_BUFF_WPTR_OFFSET 0x2088
#define I2S_BUFF_RPTR_OFFSET 0x208C
#define I2S_BUFF_ALEMPTY_TH_OFFSET 0x2090
#define I2S_TRANS_SIZE_OFFSET 0x2094
#define I2S_RPTR_TMP_OFFSET 0x2098
#define I2S_INI_ENA_OFFSET 0x20A0
#define I2S_INT_RAW_OFFSET 0x20A4
#define I2S_INI_STATUS_OFFSET 0x20A8
#define I2S_INT_CLR_OFFSET 0x20AC

typedef union {
    struct {
        u32 mode             : 2;
        u32 precision        : 2;
        u32 ch_num           : 2;
        u32 underflow_ctrl   : 1;
        u32 multislot_en     : 1;
        u32 pcm_delay_cycles : 8;
        u32 trackmode        : 3;
        u32 reserved         : 13;
    } bits;

    u32 val;
} u_if_attri;

typedef union {
    struct {
        u32 bclk_div      : 4;
        u32 fsclk_div     : 3;
        u32 reserved0     : 1;
        u32 clk_en        : 1;
        u32 srst          : 1;
        u32 bclk_io       : 1;
        u32 bclk_sel      : 1;
        u32 bclkin_pctrl  : 1;
        u32 bclkout_pctrl : 1;
        u32 bclk_en       : 1;
        u32 ws_en         : 1;
        u32 reserved1     : 16;
    } bits;

    u32 val;
} u_crg_cfg;

typedef union {
    struct {
        u32 mute_en          : 1;
        u32 mute_fade_en     : 1;
        u32 reserved0        : 6;
        u32 volume           : 7;
        u32 reserved1        : 1;
        u32 fade_in_rate     : 4;
        u32 fade_out_rate    : 4;
        u32 reserved2        : 3;
        u32 bypass_en        : 1;
        u32 tx_enable        : 1;
        u32 tx_disable_done  : 1;
        u32 reserved3        : 2;
    } bits;

    u32 val;
} u_dsp_ctrl;

typedef struct {
    struct miscdevice miscdev;
    void __iomem *i2s_base;
    u32 capability;
    struct semaphore sem;
    u8 *mmz;
    dma_addr_t phys_mmz_addr; /* physical mmz addr */
    u_dsp_ctrl dsp_ctrl;
    u_crg_cfg crg_cfg;
    u_if_attri if_attri;
    wait_queue_head_t wait_queue;
    u8* mmz_tmp;
} i2s_dev_s;

static inline u32 circ_buf_min(u32 x, u32 y)
{
    return (x <= y) ? x : y;
}

static inline u32 saturate_add(u32 x, u32 y, u32 saturation)
{
    /* add x and y, saturate to saturation */
    x += y;

    return (x >= saturation) ? (x - saturation) : x;
}

static inline u32 circ_buffer_write_data(i2s_dev_s *i2s_dev, const u8 *from, u32 len, u32 off)
{
    if ((len == 0) ||
        (memcpy_s(i2s_dev->mmz + off, i2s_dev->capability - off, from, len) != EOK)) {
        return 0;
    }

    return len;
}

static inline u32 circ_buf_write_data(i2s_dev_s *i2s_dev, const u8 *from, u32 len, u32 off)
{
    u32 l = circ_buf_min(len, i2s_dev->capability - off);

    return circ_buffer_write_data(i2s_dev, from, l, off) + circ_buffer_write_data(i2s_dev, from + l, len - l, 0);
}

#endif
