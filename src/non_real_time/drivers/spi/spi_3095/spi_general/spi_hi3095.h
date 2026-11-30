// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi controller driver header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __SPI_H3095_H__
#define __SPI_H3095_H__

#include "comm_knl_api.h"
#include "hispi_usr_api.h"

#define DEV_SPI_NAME "spi"

#define SPI_MAX_SPEED 20000000   // 20MHz
#define SPI_MIN_SPEED 1526       // (100MHz / 65534 + 1)
#define SPI_TRANSFER_TIMEOUT 10000 /* 10000 ms */

#define BYTES_PER_8BIT_FRAME 1
#define BYTES_PER_16BIT_FRAME 2
#define BYTES_PER_24BIT_FRAME 3
#define BYTES_PER_32BIT_FRAME 4

#define BITS_PER_BYTE 8

#define PER_FRAME_8BITS 8
#define PER_FRAME_16BITS 16
#define PER_FRAME_32BITS 32

#define MOVE_8BITS 8
#define MOVE_16BITS 16
#define MOVE_24BITS 24

#define TX_FIFO_SIZE 16
#define RX_FIFO_SIZE 16
#define TX_CMD_SIZE  128
#define RX_DATA_SIZE 128

#define SPI_MIN_DIV         5
#define SPI_MAX_DIV         65534

#define DEFAULT_NUM_CS      2
#define SPI_CTRL_MAX        2

/* SPI寄存器地址定义 */
#define SPI_CTRLR0_REG  0x0000 /* CTRLR0寄存器 */
#define SPI_CTRLR1_REG  0x0004 /* CTRLR1寄存器 */
#define SPI_SSIENR_REG  0x0008 /* SPI使能寄存器 */
#define SPI_SER_REG     0x0010 /* SPI从机使能寄存器 */
#define SPI_BAUDR_REG   0x0014 /* SPI波特率选择寄存器 */
#define SPI_TXFTLR_REG  0x0018 /* SPI发送FIFO阈值寄存器 */
#define SPI_RXFTLR_REG  0x001c /* SPI接收FIFO阈值寄存器 */
#define SPI_TX_NUM_REG  0x0020 /* SPI发送FIFO深度 */
#define SPI_RX_NUM_REG  0x0024 /* SPI接收FIFO深度 */

#define SPI_SR_REG      0x0028 /* SPI状态寄存器 */
#define SPI_IMR_REG     0x002C /* SPI中断屏蔽寄存器 */
#define SPI_ISR_REG     0x0030 /* SPI中断状态寄存器 */
#define SPI_ICR_REG     0x0034 /* SPI中断清除寄存器 */
#define SPI_NINT_M_REG  0x0038 /* SPI传输结束中断屏蔽寄存器 */
#define SPI_NINT_S_REG  0x003C /* SPI传输结束中断状态寄存器 */
#define SPI_NINT_C_REG  0x0040 /* SPI传输结束中断清除寄存器 */
#define SPI_TXE_M_REG   0x0044 /* SPI发送水线空中断屏蔽寄存器 */
#define SPI_TXE_S_REG   0x0048 /* SPI发送水线空中断状态寄存器 */
#define SPI_RXF_M_REG   0x0050 /* SPI接收水线满中断屏蔽寄存器 */
#define SPI_RXF_S_REG   0x0054 /* SPI接收水线满中断状态寄存器 */
#define SPI_DR0_REG     0x0070 /* SPI数据寄存器0 */

#define SPI_DMACR_REG   0x005C /* DMAC配置寄存器 */
#define SPI_DMATDLR_REG 0x0060 /* DMAC发送水线寄存器 */
#define SPI_DMARDLR_REG 0x0064 /* DMAC接收水线寄存器 */

#define SPI_CMDWR_REG   0x00F4 /* CMD模式下控制寄存器 */
#define SPI_DUTY_REG    0x00F8 /* SPI配置时钟占空比寄存器 */

#define SYS_CLOCK_FREQ  SYS_APB_CLOCK_FREQ

#define SPI_MASTER_MODE  0

#define SPI_DEFAULT_FRAME_FORMAT 0 /* Motorola SPI帧格式 */

#define SPI_LP_SYS_CLEAR (BIT(0) | BIT(6))
/* CTRLR0 wmod字段 */
#define CTRLR0_WMODE_BIT 25 /* wmod字段为CTRLR0[25] */

/* CTRLR0 cfs字段 */
#define CTRLR0_CFS_START_BIT 15 /* cfs字段为CTRLR0[15:19] */
#define CTRLR0_CFS_END_BIT   19 /* cfs字段为CTRLR0[15:19] */
#define CTRLR0_CFS_MASK      0xF8000 /* CTRLR0[15:19] */

/* CTRLR0 srl字段 */
#define CTRLR0_SRL_BIT 14 /* srl字段为CTRLR0[14] */

/* SPI Master输出随路时钟方式配置位 */
#define CTRLR0_SPI_DUTY_BIT 28

/* CTRLR0 tmod字段 */
#define CTRLR0_TMOD_START_BIT 11 /* tmod字段为CTRLR0[11:13] */
#define CTRLR0_TMOD_END_BIT   13 /* tmod字段为CTRLR0[11:13] */

/* CTRLR0 scpol字段 */
#define CTRLR0_SCPOL_BIT 9 /* scpol字段为CTRLR0[9] */

/* CTRLR0 scph字段 */
#define CTRLR0_SCPH_BIT 8 /* scph字段为CTRLR0[8] */

/* CTRLR0 frf字段 */
#define CTRLR0_FRF_START_BIT 6 /* frf字段为CTRLR0[6:7] */
#define CTRLR0_FRF_END_BIT   7 /* frf字段为CTRLR0[6:7] */

/* CTRLR0 slv_oe字段 */
#define CTRLR0_SLV_OE_BIT 5 /* slv_oe字段为CTRLR0[5] */

/* CTRLR0 dfs字段 */
#define CTRLR0_DFS_START_BIT 0 /* dfs字段为CTRLR0[0:4] */
#define CTRLR0_DFS_END_BIT   4 /* dfs字段为CTRLR0[0:4] */
#define CTRLR0_DFS_MASK      0x1F

/* CTRLR1 */
#define CTRLR1_NCF_START_BIT 16 /* spi_ncf字段为CTRLR1[16:20] */
#define CTRLR1_NCF_END_BIT   20 /* spi_ncf字段为CTRLR1[16:20] */
#define CTRLR1_NCF_MASK      0x1F
#define CTRLR1_NDF_MASK      0xFFFF

/* SPI_STATUS寄存器 */
#define SPI_BUSY_STATUS_MASK BIT(0)

/* SPIDUTY CLK_Q 字段 */
#define SPIDUTY_CLK_Q_START_BIT  12
#define SPIDUTY_CLK_Q_END_BIT    20
#define SPIDUTY_CLK_Q_VAL_20M    0

/* SPIDUTY CLK_A 字段 */
#define SPIDUTY_CLK_A_START_BIT  8
#define SPIDUTY_CLK_A_END_BIT    11
#define SPIDUTY_CLK_A_VAL_20M    2

/* SPIDUTY CLK_B 字段 */
#define SPIDUTY_CLK_B_START_BIT  4
#define SPIDUTY_CLK_B_END_BIT    7
#define SPIDUTY_CLK_B_VAL_20M    1

/* SPIDUTY CLK_C 字段 */
#define SPIDUTY_CLK_C_START_BIT  0
#define SPIDUTY_CLK_C_END_BIT    3
#define SPIDUTY_CLK_C_VAL_20M    1

/* SPI_IMR_REG, SPI_ISR_REG, SPI_ICR_REG的位定义 */
#define INT_TXO         BIT(0)  /* Tx FIFO Overflow */
#define INT_RXU         BIT(1)  /* Rx FIFO Underflow */
#define INT_RXO         BIT(2)  /* Rx FIFO Overflow */
#define INT_MST         BIT(3)  /* Multi Slave Bus Competition */
#define INT_M_RDY       BIT(4)  /* Master Wait_ready Timeout */
#define INT_TX_ERR      BIT(5)  /* Slave Tx FIFO Empty */
#define INT_RX_PARITY   BIT(6)  /* Rx Parity Check Error */

/* 所有GIC中断 */
#define IMR_MASK (INT_TXO | INT_RXU | INT_RXO | INT_MST | INT_M_RDY | INT_TX_ERR | INT_RX_PARITY)
#define ICR_MASK IMR_MASK

#define SPI_EN    0x1
#define SPI_DISEN 0x0

#define INT_ENABLE  0x0
#define INT_DISABLE 0x1

#define INT_CLEAR 0x1

#define SER_REG_VALUE_NON_SLAVE 0          /* 不选择从设备时,SER寄存器相应的配置值 */
#define SER_REG_VALUE_SLAVE_0   BIT(0) /* 从设备0时,SER寄存器相应的配置值 */
#define SER_REG_VALUE_SLAVE_1   BIT(1) /* 从设备1时,SER寄存器相应的配置值 */

#define INT_MASK_TX_EMPTY       BIT(5)
#define INT_MASK_TX_FULL        BIT(0)
#define INT_MASK_RX_FULL        BIT(2)
#define INT_MASK_RX_UNDERFLOW   BIT(1)

#define DMAC_REQ_SEL_SSP0_TX       30
#define DMAC_REQ_SEL_SSP0_RX       31
#define DMAC_SPI_CTRL_NUM          2
#define DMAC_TDLR_DEFAULT          2

/*
 * 返回一个32bit word.
 * 该32bit数的bit n1~n2 之间的字段上,所有的bit为1;
 * 除bit n1~n2之间字段以外的其它bit，都为0
 * 其中n1, n2的取值范围为0~31，并且 n1 < n2
 * 例如:
 *      当n1 = 0, n2 = 3时，则返回0x0000000f
 */
#define DRV_32BIT_MASK(n1, n2) (BIT((n2) + 1) - BIT(n1))

/*
 * 返回一个32bit word.
 * 往32bit数v1的bit n1~n2 之间的字段, 填入数据v2，得出的结果即为输出的32bit值
 * 其中n1, n2的取值范围为0~31，并且 n1 < n2
 * 例如:
 *      当v1 = 0x12345678, n1 = 4, n2 = 7，v2 = 0xa时，则返回0x123456a8
 */
#define DRV_32BIT_SET_FIELD(v1, n1, n2, v2) \
    (((u32)(v1) & (~DRV_32BIT_MASK((n1), (n2)))) | \
    (((u32)(v2) << (u32)(n1)) & DRV_32BIT_MASK((n1), (n2))))

/* 设置32bit Register 的第n1~n2 bit之间的字段为v */
#ifndef DRV_32BIT_REG_SET_FIELD
#define DRV_32BIT_REG_SET_FIELD(reg, n1, n2, v)            \
    do {                                                   \
        u32 data;                                          \
        data = readl(reg);                                 \
        data = DRV_32BIT_SET_FIELD(data, (n1), (n2), (v)); \
        writel(data, reg);                                 \
    } while (0)
#endif

#define SPI_TRAS_MODE_DUPLEX    0
#define SPI_TRAS_MODE_SEND      1
#define SPI_TRAS_MODE_RECEIVE   2
#define SPI_TRAS_MODE_CMD       3


#define SPI_START_RECEIVE_8BIT 0xff
#define SPI_START_RECEIVE_16BIT 0xffff
#define SPI_START_RECEIVE_32BIT 0xffffff
#define SEND_LINE_VAL 0   /* rx fifo不为空就触发中断 */

typedef enum {
    SPI_SLAVE_0_E = 0,
    SPI_SLAVE_1_E = 1
} spi_slave_sel_e;

typedef enum {
    SPI_MASTER_SEL  = 0,
    SPI_SLAVE_SEL   = 1,
    SPI_MST_SLV_ERR = 2
} spi_mst_slv_e;

typedef enum {
    SPI_NOT_LOOP_BACK = 0,
    SPI_LOOP_BACK = 1
} spi_loop_mode_e;

typedef enum {
    SPI_CMD_REG_RD = 0,
    SPI_CMD_REG_WR = 1
} spi_cmd_reg_wrrd_e;

typedef struct spi_work {
    struct hi3095_spi *hispi;
    struct work_struct work;
} spi_work_s;

s32 spi_process(u32 cmd, unsigned long arg);
irqreturn_t spi_isr(s32 irq, void *dev_id);
void spi_irq_work_handle(struct work_struct *work);

struct hi3095_spi {
    struct device    *dev;
    void __iomem     *virt_base;
    u32              id;
    s32              v_irq;

    /* SPI master config params */
    u32              speed_hz;
    u32              mode;
    u8               bits_per_word;
    u8               cs;

    struct semaphore spi_bus_sem;
    spinlock_t spi_lock;

    /* SPI master */
    struct spi_controller *ctlr;
};

#endif