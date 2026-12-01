// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Data structure definition and register address of the I2C driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef HI309X_I2C_H
#define HI309X_I2C_H

#define HI309X_I2C_NUM                  16
#define I2C_HZ_TO_KHZ                   1000
#define HI309X_I2C_DEFAULT_FREQUENCY    100000
#define HI309X_I2C_FAST_FREQUENCY       400000
#define HI309X_I2C_SS_SCL_HCNT_CYCLE    0x1CF
#define HI309X_I2C_SS_SCL_LCNT_CYCLE    0x21B
#define HI309X_I2C_FS_SCL_HCNT_CYCLE    0x50
#define HI309X_I2C_FS_SCL_LCNT_CYCLE    0x9C
#define HI309X_I2C_TIMEOUT              0x400
#define HI309X_I2C_XFER_TIMEOUT         (-10)

#define HI309X_ICR_CONTROL              0x0000
#define HI309X_ICR_TAR                  0x0004
#define HI309X_ICR_DATA_CMD             0x0010
#define HI309X_ICR_SS_SCL_HCNT          0x0014
#define HI309X_ICR_SS_SCL_LCNT          0x0018
#define HI309X_ICR_FS_SCL_HCNT          0x001C
#define HI309X_ICR_FS_SCL_LCNT          0x0020
#define HI309X_ICR_INTR_MASK            0x0030
#define HI309X_ICR_CLR_INTR             0x0040
#define HI309X_ICR_ENABLE               0x006C
#define HI309X_ICR_STATUS               0x0070
#define HI309X_ICR_SDA_HOLD             0x007C
#define HI309X_ICR_TXFLR                0x0074
#define HI309X_ICR_RXFLR                0x0078
#define HI309X_ICR_COMP_PARAM_1         0x00F4

#ifndef BIT
#define BIT(x)                         (1UL << (x))
#endif

#define HI309X_IC_STATUS_ACTIVITY       BIT(0)
#define HI309X_IC_ENA_ENABLE            BIT(0)
#define HI309X_IC_CON_MASTER            BIT(0)
#define HI309X_IC_CON_SPEED_DEFAULT     BIT(1)
#define HI309X_IC_CON_SPEED_FAST        BIT(2)
#define HI309X_IC_STATUS_TFE            BIT(2)
#define HI309X_IC_STATUS_RFNE           BIT(3)
#define HI309X_IC_CON_RESTART_EN        BIT(5)
#define HI309X_IC_CON_SLAVE_DISABLE     BIT(6)
#define HI309X_IC_DATA_CMD_WRITE        BIT(8)
#define HI309X_IC_DATA_CMD_STOP         BIT(9)

struct hi309x_i2c_dev {
    struct device *dev;
    struct i2c_adapter adap;
    resource_size_t phybase;
    void __iomem *base;
    struct clk *clk;
    int irq;

    unsigned int freq;
    struct i2c_msg *msg;
    unsigned int msg_num;
    unsigned int msg_idx;
    unsigned int msg_buf_ptr;
    struct completion msg_complete;

    spinlock_t lock;
    int status;
};

#endif