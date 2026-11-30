// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_OPS_H
#define I3C_MASTER_OPS_H

#include <linux/bitops.h>
#include <linux/completion.h>
#include <linux/errno.h>
#include <linux/i3c/master.h>
#include <linux/interrupt.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/overflow.h>
#include <linux/printk.h>
#include <linux/bits.h>
#include "i3c_master_core.h"

#define I3C_FRAME_CTRL1_OFFSET 0x0
#define I3C_TRANSFER_CMD1_OFFSET 0x4
#define I3C_TRANSFER_CMD2_OFFSET 0x8
#define I3C_TRANSFER_CMD3_OFFSET 0xC
#define I3C_TRANSFER_CMD4_OFFSET 0x10
#define I3C_TX_DATA_PORT_OFFSET 0x14
#define I3C_RX_DATA_PORT_OFFSET 0x18
#define I3C_FIFO_CTRL_OFFSET 0x1C
#define I3C_FIFO_STATE_OFFSET 0x20
#define I3C_DEVICE_TABLE1_OFFSET 0x24
#define I3C_DEVICE_TABLE2_OFFSET 0x28
#define I3C_DEVICE_TABLE3_OFFSET 0x2C
#define I3C_DEVICE_TABLE4_OFFSET 0x30
#define I3C_DEVICE_TABLE5_OFFSET 0x34
#define I3C_DEVICE_TABLE6_OFFSET 0x38
#define I3C_DEVICE_TABLE7_OFFSET 0x3C
#define I3C_DEVICE_TABLE8_OFFSET 0x40
#define I3C_DEVICE_TABLE9_OFFSET 0x44
#define I3C_DEVICE_TABLE10_OFFSET 0x48
#define I3C_DEVICE_TABLE11_OFFSET 0x4C
#define I3C_RESP_STATE_OFFSET 0x5C
#define I3C_TRANS_STATE_OFFSET 0x60
#define I3C_INT_MASK_STATE_OFFSET 0x68
#define I3C_INT_STATE_OFFSET 0x6C
#define I3C_INT_MASK_OFFSET 0x70
#define I3C_IBI_MASK_OFFSET 0x74
#define I3C_COUNTER_REG1_OFFSET 0x88
#define I3C_COUNTER_REG2_OFFSET 0x8C
#define I3C_COUNTER_REG3_OFFSET 0x90
#define I3C_COUNTER_REG4_OFFSET 0x94
#define I3C_COUNTER_REG5_OFFSET 0x98
#define I3C_COUNTER_REG6_OFFSET 0x9C
#define I3C_COUNTER_REG7_OFFSET 0x100

#define DEV_CTRL_ENABLE BIT(31)
#define DEV_CTRL_RESUME BIT(30)

#define I2C_MODE  0
#define I3C_MODE  1

#define I3C_TX_FIFO_THREAD   0xb
#define I3C_RX_FIFO_THREAD   0x1

/* Frame CTRL1对应bit位宏定义 */
#define DEV_CTRL_IBI_NACK BIT(5)
#define DEV_CTRL_HOT_JOIN_NACK BIT(4)
#define DEV_CTRL_I2C_SLAVE_PRESENT BIT(3)
#define DEV_CTRL_IBI_INCLUDE BIT(2)
#define DEV_CTRL_SW_INIT_EN BIT(0)

/* I3C中断屏蔽寄存器 */
#define FIFO_ERR_INT_EN BIT(4)
#define SLV_RD_TERMN_INT_EN BIT(3)
#define IBI_INT_EN BIT(2)
#define RSP_INT_EN BIT(1)
#define TRANS_ERR_INT_EN BIT(0)

#define I3C_INT_ALL (FIFO_ERR_INT_EN | SLV_RD_TERMN_INT_EN | IBI_INT_EN | RSP_INT_EN | TRANS_ERR_INT_EN)

#define DEV_ADDR_TABLE_LEGACY_I2C_DEV BIT(31)
#define DEV_ADDR_TABLE_DYNAMIC_ADDR(x) (((x) << 16) & __GENMASK(23, 16))
#define DEV_ADDR_TABLE_STATIC_ADDR(x) ((x) & __GENMASK(6, 0))
#define DEV_ADDR_TABLE_LOC(start, idx) ((start) + ((idx) << 2))
#define I3C_IBI_PSM(x) (((x) >> 8) && 0x7)

/* tx cmd1 传输配置 */
#define CMD_DEV_TOC BIT(27)
#define CMD_DEV_RNW BIT(26)
#define CMD_DEV_SDAP BIT(25)
#define CMD_DEV_INDEX(x) (((x) << 16) & __GENMASK(19, 16))
#define CMD_DEV_CP BIT(15)
#define CMD_DEV_OPCODE(x) (((x) << 7) & __GENMASK(14, 7))
#define CMD_DEV_TID(x) (((x) << 3) & __GENMASK(6, 3))
#define CMD_DEV_SEL(x) ((x) & __GENMASK(1, 0))

/* tx cmd2 传输配置 */
#define CMD_DEV_DATA_LEN(x) (((x) << 12) & __GENMASK(31, 12))
#define CMD_DEV_DMA_EN      BIT(11)
#define CMD_DEV_TX_ARG(x)      ((x) & __GENMASK(1, 0))

/* tx cmd4 传输配置 */
#define CMD_DEV_AAC_TOC BIT(27)
#define CMD_DEV_ACC_CNT(x) (((x) << 20) & __GENMASK(23, 20))
#define CMD_DEV_ACC_INDEX(x) (((x) << 16) & __GENMASK(19, 16))
#define CMD_DEV_ACC_OPCODE(x) (((x) << 7) & __GENMASK(14, 7))
#define CMD_DEV_ACC_TID(x) (((x) << 3) & __GENMASK(6, 3))

/* 传输状态信息 */
#define SLV_RX_TERMN_STATE_LEN(x) ((x)&__GENMASK(27, 8))


/* 中断状态 */
#define FIFO_ERR_INT_STATE BIT(4)
#define SLV_RD_TERMN_INT_STATE BIT(3)
#define IBI_INT_STATE BIT(2)
#define RSP_INT_STATE BIT(1)
#define TRANS_ERR_INT_STATE BIT(0)

#define I3C_TX_REMAIN   3

/* 长数据传输配置 */
#define CMD_DEV_ARG_DATA_LEN(x) (((x) << 12) & __GENMASK(31, 12))
#define CMD_DEV_DMA_EN BIT(11)
#define CMD_DEV_TRANSFER_ARG 0x01


/* FIFO控制配置 */
#define I3C_TX_FIFO_CLR     BIT(13)
#define I3C_RX_FIFO_CLR     BIT(12)
#define I3C_CMD_FFIO_CLR    BIT(11)
#define I3C_TX_FIFO_AE_THLD(x)  (((x) << 24) & __GENMASK(27, 24))
#define I3C_RX_FIFO_AE_THLD(x)  (((x) << 20) & __GENMASK(23, 20))
#define I3C_CMD_FIFO_THLD(x)    (((x) << 14) & __GENMASK(15, 14))

#define COMMAND_QUEUE_PORT 0xc
#define COMMAND_PORT_TOC BIT(27)
#define COMMAND_PORT_ROC BIT(26)
#define COMMAND_PORT_DEV_INDEX(x) (((x) << 16) & __GENMASK(20, 16))
#define COMMAND_PORT_CMD(x) (((x) << 7) & __GENMASK(14, 7))

#define CMD_PORT_SDA_DATA_BYTE_3(x) (((x) << 24) & __GENMASK(31, 24))
#define CMD_PORT_SDA_DATA_BYTE_2(x) (((x) << 16) & __GENMASK(23, 16))
#define CMD_PORT_SDA_DATA_BYTE_1(x) (((x) << 8) & __GENMASK(15, 8))
#define CMD_PORT_SDA_BYTE_STRB(x) BIT(2 + (x))
#define CMD_PORT_SHORT_DATA_ARG 0x02

#define COMMAND_PORT_DEV_COUNT(x) (((x) << 21) & __GENMASK(25, 21))
#define COMMAND_PORT_ADDR_ASSGN_CMD 0x03

#define RESPONSE_PORT_ERR_STATUS(x) ((x) & __GENMASK(2, 0))
#define RESPONSE_NO_ERROR 0
#define RESPONSE_ADDR_HEAD_NACK 1
#define RESPONSE_DEV_ADDR_NACK 2
#define RESPONSE_I2C_W_DATA_NACK 3
#define RESPONSE_ENTDAA_ASSIGN_NACK 4
#define RESPONSE_PORT_TID(x) (((x) & __GENMASK(6, 3)) >> 3)

#define INTR_STATUS 0x3c
#define INTR_TRANSFER_ERR_STAT BIT(9)
#define I3C_BUS_I2C_FMP_TLOW_MIN_NS 500
#define XFER_TIMEOUT (msecs_to_jiffies(2000))

#define I3C_COMMAND_QUEUE_PORT 0xC
#define I3C_RX_TX_DATA_PORT 0x14
#define I3C_DATA_BUFFER_STATUS_LEVEL 0x50
#define I3C_PRESENT_STATE 0x54
#define I3C_PIN_STATUS_OK 0x3

#define I3C_V100_MAX_DEVS 32

#define SCL_HCNT_TIMING 0xb4
#define SCL_LCNT_TIMING 0xb8
#define I3C_OD_HCNT_START 8
#define I3C_PP_HCNT_START 16
#define I3C_OD_LCNT_START 16
#define I3C_PP_LCNT_START 24
#define I3C_OD_PP_MAX_VAL 0xFF
#define I3C_OD_LCNT_MAX_VAL 0xFFFF
#define I3C_I2C_OD_HCNT_MASK 0xFFFFFF00
#define I3C_I2C_OD_LCNT_MASK 0xFFFF0000
#define I3C_I2C_SCL_LOW_MAX_CNT 0x1FF
#define I3C_I2C_SCL_HIGH_MAX_CNT 0x1FF
#define I3C_I2C_SCL_HIGH_CNT_OFFSET 9

#define I3C_BUS_I2C_FM_LOW_MIN_NS 1300
#define I3C_BUS_I2C_FM_HIGH_MIN_NS 600
#define I3C_BUS_I2C_FMP_TLOW_MIN_NS 500
#define I3C_BUS_I2C_FMP_THIGH_MIN_NS 260
#define I3C_BUS_I3C_SDR_LOW_MIN_NS 40
#define I3C_BUS_I3C_SDR_HIGH_MIN_NS 41
#define I3C_BUS_I3C_OD_MIN_NS 460
#define I3C_DEV_ADDR_TABLE 0x300
#define I3C_REG_LENGTH 4
#define I3C_MAX_SLAVE_NUM 8
#define I3C_RESUME_INIT 1
#define I3C_USE_PINCTRL 1
#define I3C_NOT_USE_PINCTRL 0

#define I3C_TIMEOUT_VALUE 200000
#define I3C_BYTES_OF_WORD 4
#define I3C_BYTE_MASK 0xFF
#define I3C_WRITE_BUF_STAT_REG_MASK 0x1F
#define I3C_DATA_BUFF_STATUS_RX_START 8
#define I3C_TRANSFER_ONE_WORLD 1
#define I3C_TRANSFER_REMAINDER 3

#define I3C_DATA_BUFFER_THLD_CTRL 0x20
#define I3C_RX_BUF_THLD 0x1
#define I3C_RX_BUF_THLD_START 8
#define I3C_TX_EMPTY_BUF_THLD 0x1

#define I3C_INTR_STATUS 0x3c
#define I3C_INTR_STATUS_EN 0x40
#define I3C_INTR_SIGNAL_EN 0x44
#define I3C_INTR_FORCE 0x48
#define I3C_INTR_BUSOWNER_UPDATE_STAT BIT(13)
#define I3C_INTR_IBI_UPDATED_STAT BIT(12)
#define I3C_INTR_READ_REQ_RECV_STAT BIT(11)
#define I3C_INTR_DEFSLV_STAT BIT(10)
#define I3C_INTR_TRANSFER_ERR_STAT BIT(9)
#define I3C_INTR_DYN_ADDR_ASSGN_STAT BIT(8)
#define I3C_INTR_CCC_UPDATED_STAT BIT(6)
#define I3C_INTR_TRANSFER_ABORT_STAT BIT(5)
#define I3C_INTR_RESP_READY_STAT BIT(4)
#define I3C_INTR_CMD_QUEUE_READY_STAT BIT(3)
#define I3C_INTR_IBI_THLD_STAT BIT(2)
#define I3C_INTR_RX_THLD_STAT BIT(1)
#define I3C_INTR_TX_THLD_STAT BIT(0)
#define I3C_INTR_ALL                                                                                                  \
    (I3C_INTR_BUSOWNER_UPDATE_STAT | I3C_INTR_IBI_UPDATED_STAT | I3C_INTR_READ_REQ_RECV_STAT | I3C_INTR_DEFSLV_STAT | \
        I3C_INTR_TRANSFER_ERR_STAT | I3C_INTR_DYN_ADDR_ASSGN_STAT | I3C_INTR_CCC_UPDATED_STAT |                       \
        I3C_INTR_TRANSFER_ABORT_STAT | I3C_INTR_RESP_READY_STAT | I3C_INTR_CMD_QUEUE_READY_STAT |                     \
        I3C_INTR_IBI_THLD_STAT | I3C_INTR_TX_THLD_STAT | I3C_INTR_RX_THLD_STAT)

#define I3C_INTR_MASTER_MASK (I3C_INTR_TRANSFER_ERR_STAT | I3C_INTR_RESP_READY_STAT)

#define I3C_INT_TRANSFER_WRITE (I3C_INTR_RESP_READY_STAT | I3C_INTR_TX_THLD_STAT | I3C_INTR_TRANSFER_ERR_STAT)
#define I3C_INT_TRANSFER_READ (I3C_INTR_TRANSFER_ERR_STAT | I3C_INTR_RESP_READY_STAT | I3C_INTR_RX_THLD_STAT)

#define I3C_TRANSFER_MODE_POLL 0
#define I3C_TRANSFER_MODE_IRQ 1

#define I3C_RESET_REG_CNT 4
#define I3C_WAIT_RESET_STATUS_TIMES 10

#define I3C_PARITY_BIT 7

/* TX/RX传输模式 */
#define I3C_SHORT_DATA_TX_MODE 0
#define I3C_LONG_DATA_TX_MODE 1
#define I3C_SPCICAL_TX_MODE 2
#define I3C_DATA_RX_MODE 3

#define I3C_TX_DIR   0
#define I3C_RX_DIR   1

#define I3C_SHORT_DATA_MAX_LEN  3
#define DATA_LEN_1 1
#define DATA_LEN_2 2
#define DATA_LEN_3 3

/* DMA配置 */
#define DMAC_DATA_WIDTH_32         2
#define DMAC_ROUND_UP(n, d) (((n) + (d) - 1) / (d))

#define I3C_RESET_MASK   0x7ff80000 /* i3c软复位寄存器mask为0x7ff80000 */

#define I3C_OD_HCNT_POS         10
#define I3C_OD_HCNT_MIN         8        /* I3C模式下OD_H最高41ns */
#define I3C_PP_HCNT_POS         8
#define I3C_PP_HCNT_MAX         9        /* I3C模式下PP_H最高45ns */

#define I3C_CMD_SEL_3   0x3
#define I3C_EVEN_PARITY 0x9669
#define I3C_EVEN_SHIFT  4
#define I3C_EVEN_MASK   0xf

#define I3C_DEBUG_LOG(format, arg...) \
    do { \
        if (g_debug_flag == 1) { \
            LOG(LOG_PRINT, format, ##arg); \
        } else { \
            LOG(LOG_INFO, format, ##arg); \
        } \
    } while (0)

struct hs_i3c_i2c_dev_data {
    u8 index;
};

struct hs_i3c_master_caps {
    u8 cmdfifodepth;
    u8 datafifodepth;
};


struct i3c_priv_data {
    u32 reset_enable;
    u32 reset_disable;
    u32 reset_status;
    u32 reset_bit;
};

s32 hs_i3c_ccc_setdaa_lock(struct i3c_master_controller *controller, s32 dyn_addr);
irqreturn_t hs_i3c_master_irq_handler(hibmc_i3c_master *master);

int hs_i3c_master_priv_xfers(hibmc_i3c_master *master, struct i3c_priv_xfer *i3c_xfers, int i3c_nxfers, u16 addr);
int hs_i3c_master_i2c_xfers(hibmc_i3c_master *master, const struct i2c_msg *i2c_xfers, int i2c_nxfers, u16 addr);
bool hs_i3c_master_supports_ccc_cmd(struct i3c_master_controller *controller, const struct i3c_ccc_cmd *cmd);
int hs_i3c_master_send_ccc_cmd(struct i3c_master_controller *controller, struct i3c_ccc_cmd *ccc);
void hs_i3c_master_bus_cleanup(struct i3c_master_controller *controller);
int hs_i3c_master_bus_init(struct i3c_master_controller *controller);

#endif /* I3C_MASTER_OPS_H */
