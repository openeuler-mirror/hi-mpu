// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Spi controller ops achieve
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2025. All rights reserved.
 */

#include <linux/spi/spi.h>
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "spi_ctrl_ops.h"

void hispi_disable(void __iomem *base_addr)
{
    writel(SPI_DISEN, base_addr + SPI_SSIENR_REG);
    return;
}

void hispi_enable(void __iomem *base_addr)
{
    writel(SPI_EN, base_addr + SPI_SSIENR_REG);
    return;
}

static void hispi_disable_intr(void __iomem *base_addr, u32 mask)
{
    u32 val;

    val = readl(base_addr + SPI_IMR_REG);
    val |= mask;
    writel(val, (base_addr + SPI_IMR_REG));

    return;
}

static void hispi_activate_cs(void __iomem *base_addr, u8 cs)
{
    if (cs == SPI_SLAVE_0_E) {
        writel(SER_REG_VALUE_SLAVE_0, base_addr + SPI_SER_REG);
    } else if (cs == SPI_SLAVE_1_E) {
        writel(SER_REG_VALUE_SLAVE_1, base_addr + SPI_SER_REG);
    }
    return;
}

static void hispi_unactivate_all_cs(void __iomem *base_addr)
{
    writel(SER_REG_VALUE_NON_SLAVE, base_addr + SPI_SER_REG);
    return;
}

void hi3095_spi_set_cs(struct spi_device *spi, bool enable)
{
    struct spi_controller *ctlr = spi->controller;
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);
    void __iomem *base_addr = hispi->virt_base;

    if (spi->chip_select == hispi->cs) {
        return;
    }

    hispi_disable(base_addr);

    if (!enable) {
        hispi_activate_cs(base_addr, spi->chip_select);
    } else {
        hispi_unactivate_all_cs(base_addr);
    }

    hispi_enable(base_addr);

    hispi->cs = spi->chip_select;

    return;
}

static void spi_baudrate_cfg(void __iomem *base_addr, u32 baud_rate, u32 *is_var_duty_cycle)
{
    u32 freq_div;

    freq_div = SYS_CLOCK_FREQ / baud_rate;
    /* 目前最大只支持20M的时钟频率，因为固定占空比时钟配置方式最多只能配置16.66M的频率，所以20M频率的时钟通过占空比可调的方式配置,
        低于16.66M的频率通过固定占空比方式配置 */
    if (freq_div == SPI_MIN_DIV) {
        *is_var_duty_cycle = 1;
        DRV_32BIT_REG_SET_FIELD(base_addr + SPI_DUTY_REG,
            SPIDUTY_CLK_Q_START_BIT, SPIDUTY_CLK_Q_END_BIT, SPIDUTY_CLK_Q_VAL_20M);
        DRV_32BIT_REG_SET_FIELD(base_addr + SPI_DUTY_REG,
            SPIDUTY_CLK_A_START_BIT, SPIDUTY_CLK_A_END_BIT, SPIDUTY_CLK_A_VAL_20M);
        DRV_32BIT_REG_SET_FIELD(base_addr + SPI_DUTY_REG,
            SPIDUTY_CLK_B_START_BIT, SPIDUTY_CLK_B_END_BIT, SPIDUTY_CLK_B_VAL_20M);
        DRV_32BIT_REG_SET_FIELD(base_addr + SPI_DUTY_REG,
            SPIDUTY_CLK_C_START_BIT, SPIDUTY_CLK_C_END_BIT, SPIDUTY_CLK_C_VAL_20M);
        return;
    }
    /* 波特率 = 内部时钟/分频系数, freq_div分频因子必须为偶数 */
    /* 判断是否是偶数，是奇数就减1 */
    if ((freq_div & 0x1) != 0) {
        freq_div--;
    }

    /* 默认使用占空比50%的随路时钟，则配置分频因子到BAUDR寄存器 */
    writel(freq_div, base_addr + SPI_BAUDR_REG);
}

static void spi_set_ctrlr0_reg(void __iomem *base_addr, struct hi3095_spi *hispi, u32 is_var_duty_cycle)
{
    u32 tmp_value;

    tmp_value = readl(base_addr + SPI_CTRLR0_REG);

    /* 通过占空比可调的方式配置随路时钟 */
    if (is_var_duty_cycle) {
        tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SPI_DUTY_BIT, CTRLR0_SPI_DUTY_BIT, 1);
    } else {
        /* 这个分支不能省略，这是为了防止设置20M频率后，设置更低频率时，不能设置时钟为固定占空比模式 */
        tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SPI_DUTY_BIT, CTRLR0_SPI_DUTY_BIT, 0);
    }
    /* 设置master */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_WMODE_BIT, CTRLR0_WMODE_BIT, SPI_MASTER_MODE);
    /* 设置为全双工模式 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_TMOD_START_BIT, CTRLR0_TMOD_END_BIT,
                                    SPI_TRAS_MODE_DUPLEX);
    /* 还回使能禁用 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SRL_BIT, CTRLR0_SRL_BIT, SPI_NOT_LOOP_BACK);
    /* moto spi 帧格式 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_FRF_START_BIT, CTRLR0_FRF_END_BIT,
                                    SPI_DEFAULT_FRAME_FORMAT);
    /* 数据帧长度 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_DFS_START_BIT, CTRLR0_DFS_END_BIT,
                                    hispi->bits_per_word - 1);
    /* 时钟极性和相位 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SCPOL_BIT, CTRLR0_SCPOL_BIT,
                                    ((hispi->mode & SPI_CPOL) ? 1 : 0));
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SCPH_BIT, CTRLR0_SCPH_BIT,
                                    ((hispi->mode & SPI_CPHA) ? 1 : 0));

    writel(tmp_value, base_addr + SPI_CTRLR0_REG);
}

static void spi_lp_sys_init(u32 ctlr_id)
{
    u_lpsc_spi_ctrl_3095 lpsc_per10;
    u32 lp_spi_val = 0;

    lpsc_per10.val = 0;

    if (ctlr_id == 0) {
        lpsc_per10.bits.spi0_in_n = 1;
        lp_spi_val = BIT(0); // bit 0
    } else {
        lpsc_per10.bits.spi1_in_n = 1;
        lp_spi_val = BIT(6); // bit 6
    }

    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SPI_CTRL_OFFSET_ADDR, lpsc_per10.val, lp_spi_val);

    return;
}

static s32 hi3095_spi_ctlr_config(struct spi_device *spidev, struct hi3095_spi *hispi)
{
    struct spi_controller *ctlr = spidev->controller;
    void __iomem *base_addr = hispi->virt_base;
    u32 ctlr_id = ctlr->bus_num;
    u32 is_var_duty_cycle = 0;

    hispi->bits_per_word = spidev->bits_per_word;
    hispi->speed_hz = spidev->max_speed_hz;
    hispi->cs = spidev->chip_select;
    hispi->mode = spidev->mode;

    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SPI_CTRL_OFFSET_ADDR, SPI_LP_SYS_CLEAR,
                             SPI_LP_SYS_CLEAR);

    hispi_disable(base_addr);

    /* 设置波特率 */
    spi_baudrate_cfg(base_addr, hispi->speed_hz, &is_var_duty_cycle);

    /* 设置SPI CTRLR0控制寄存器 */
    spi_set_ctrlr0_reg(base_addr, hispi, is_var_duty_cycle);

    /* 设置lpsubsys的spi控制 */
    spi_lp_sys_init(ctlr_id);

    /* 配置片选 */
    hispi_activate_cs(base_addr, spidev->chip_select);

    /* 关闭所有异常中断 */
    hispi_disable_intr(base_addr, 0xFFFFFFFF);

    hispi_enable(base_addr);

    /* 延时寄存器SPIWAITR，SPILEADR，SPITRAILR使用默认值4 */
    /* 水线寄存器TXFTLR/RXFTLR的默认值均为2, FIFO深度固定为16, 这里不再做初始配置 */

    return 0;
}

s32 hi3095_spi_setup(struct spi_device *spidev)
{
    struct spi_controller *ctlr = spidev->controller;
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);

    s32 ret = 0;

    ret = down_interruptible(&hispi->spi_bus_sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible sem error!");
        return ret;
    }

    ret = hi3095_spi_ctlr_config(spidev, hispi);

    /* 释放信号量 */
    up(&hispi->spi_bus_sem);

    return ret;
}

static bool hispi_config_changed(struct hi3095_spi *hispi, u8 bits_per_word, u32 speed_hz)
{
    if (hispi->bits_per_word == bits_per_word && hispi->speed_hz == speed_hz) {
        return false;
    } else {
        /* 记录当前波特率与帧长度 */
        hispi->bits_per_word = bits_per_word;
        hispi->speed_hz = speed_hz;
        return true;
    }
}

static s32 spi_transfer_config(struct spi_controller *ctlr, struct spi_device *spi, struct spi_transfer *xfer)
{
    u32 is_var_duty_cycle = 0;
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);
    void __iomem *base_addr = hispi->virt_base;

    if (!hispi_config_changed(hispi, xfer->bits_per_word, xfer->speed_hz)) {
        return 0;
    }

    /* Set the SPI transfer config. */
    hispi_disable(base_addr);

    /* 设置波特率 */
    spi_baudrate_cfg(base_addr, hispi->speed_hz, &is_var_duty_cycle);

    /* 设置SPI CTRLR0控制寄存器 */
    spi_set_ctrlr0_reg(base_addr, hispi, is_var_duty_cycle);

    hispi_enable(base_addr);

    return 0;
}

static void spi_read_data(void __iomem *base_addr, u8 *rx_buf, u32 frame_len, u32 *rx_pos)
{
    u32 rx_tmp_value;

    if (frame_len == PER_FRAME_32BITS) {
        rx_tmp_value = readl(base_addr + SPI_DR0_REG);
        rx_buf[*rx_pos] = rx_tmp_value & 0xff;
        rx_buf[*rx_pos + BYTES_PER_8BIT_FRAME] = (rx_tmp_value >> MOVE_8BITS) & 0xff;
        rx_buf[*rx_pos + BYTES_PER_16BIT_FRAME] = (rx_tmp_value >> MOVE_16BITS) & 0xff;
        rx_buf[*rx_pos + BYTES_PER_24BIT_FRAME] = (rx_tmp_value >> MOVE_24BITS) & 0xff;
        *rx_pos += BYTES_PER_32BIT_FRAME;
    } else if (frame_len == PER_FRAME_16BITS) {
        rx_tmp_value = readl(base_addr + SPI_DR0_REG);
        rx_buf[*rx_pos] = rx_tmp_value & 0xff;
        rx_buf[*rx_pos + BYTES_PER_8BIT_FRAME] = (rx_tmp_value >> MOVE_8BITS) & 0xff;
        *rx_pos += BYTES_PER_16BIT_FRAME;
    } else {
        rx_tmp_value = readl(base_addr + SPI_DR0_REG);
        rx_buf[*rx_pos] = rx_tmp_value & 0xff;
        *rx_pos += BYTES_PER_8BIT_FRAME;
    }
}

static void spi_write_data(void __iomem *base_addr, const u8 *tx_buf, u32 frame_len, u32 *tx_pos)
{
    u32 tx_tmp_value;
    const u8 *current_pos;
    if (tx_buf == NULL) {
        current_pos = tx_buf;  /* 避免只读模式，访问空指针 */
    } else {
        current_pos = tx_buf + *tx_pos;
    }

    if (frame_len == PER_FRAME_32BITS) {
        tx_tmp_value = (current_pos == NULL) ? SPI_START_RECEIVE_32BIT : ((*(const u32 *)current_pos) & 0xFFFFFFFF);
        *tx_pos += BYTES_PER_32BIT_FRAME;
    } else if (frame_len == PER_FRAME_16BITS) {
        tx_tmp_value = (current_pos == NULL) ? SPI_START_RECEIVE_16BIT : ((*(const u16 *)current_pos) & 0xFFFF);
        *tx_pos += BYTES_PER_16BIT_FRAME;
    } else {
        tx_tmp_value = (current_pos == NULL) ? SPI_START_RECEIVE_8BIT : ((*current_pos) & 0xFF);
        *tx_pos += BYTES_PER_8BIT_FRAME;
    }

    writel(tx_tmp_value, base_addr + SPI_DR0_REG);
}

static inline bool tx_no_full(u32 v)
{
    return SPI_TX_NO_FULL(v);
}

static inline bool rx_no_emply(u32 v)
{
    return SPI_RX_NO_EMPLY(v);
}

static inline bool bus_no_busy(u32 v)
{
    return SPI_NO_BUSY(v);
}

static int spi_transfer_exception(void __iomem *base_addr, u32 reg, bool (*cond)(u32))
{
    u32 timeout = SPI_TRANSFER_TIMEOUT;
    u32 val;

    while (1) {
        val = readl(base_addr + reg);

        if (cond(val)) {
            return 0;
        }

        if (--timeout == 0) {
            LOG(LOG_ERROR, "spi exception\n");
            return -ETIMEDOUT;
        }

        udelay(1);
    }
}

static void spi_clear_rxfifo(void __iomem *base_addr)
{
    u32 i = 0;
    u32 rx_num_tmp;
    u32 rx_tmp_value;

    rx_num_tmp = readl(base_addr + SPI_RX_NUM_REG);
    while (rx_num_tmp && (i < RX_DATA_SIZE)) {
        i++;
        rx_num_tmp = readl(base_addr + SPI_RX_NUM_REG);
        rx_tmp_value = readl(base_addr + SPI_DR0_REG);
        (void)rx_tmp_value;
    }

    return;
}

static s32 spi_wr_sync(struct spi_device *spi, struct spi_transfer *xfer)
{
    s32 ret;
    u32 tx_pos = 0;
    u32 rx_pos = 0;
    u32 bytes_per_frame;
    bool long_frame_flag;

    struct spi_controller *ctlr = spi->controller;
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);
    void __iomem *base_addr = hispi->virt_base;

    bytes_per_frame = xfer->bits_per_word / BITS_PER_BYTE;
    long_frame_flag = (xfer->len > bytes_per_frame * RX_FIFO_SIZE) ? true : false;

    if (!long_frame_flag) {
        while (tx_pos < xfer->len) {
            spi_write_data(base_addr, xfer->tx_buf, xfer->bits_per_word, &tx_pos);
        }
    }

    while (rx_pos < xfer->len) {
        if (long_frame_flag) {
            spi_write_data(base_addr, xfer->tx_buf, xfer->bits_per_word, &tx_pos);
        }

        if (xfer->rx_buf) {
            ret = spi_transfer_exception(base_addr, SPI_RX_NUM_REG, rx_no_emply);
            if (ret) {
                return -ETIMEDOUT;
            }
            spi_read_data(base_addr, xfer->rx_buf, xfer->bits_per_word, &rx_pos);
        } else {
            ret = spi_transfer_exception(base_addr, SPI_TX_NUM_REG, tx_no_full);
            if (ret) {
                return -ETIMEDOUT;
            }
        }

        if (tx_pos >= xfer->len && !xfer->rx_buf) {
            break;   /* 只写模式下，写完退出循环 */
        }
    }

    ret = spi_transfer_exception(base_addr, SPI_SR_REG, bus_no_busy);
    if (ret) {
        return -ETIMEDOUT;
    }
    spi_clear_rxfifo(base_addr);

    return 0;
}

s32 hi3095_spi_transfer_one(struct spi_controller *ctlr, struct spi_device *spi, struct spi_transfer *xfer)
{
    s32 ret;
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);

    ret = down_interruptible(&hispi->spi_bus_sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible sem error (%d)! cs_id = %u, out of range!", ret, hispi->id);
        return ret;
    }

    ret = spi_transfer_config(ctlr, spi, xfer);
    if (ret) {
        up(&hispi->spi_bus_sem);
        return ret;
    }

    if (xfer->tx_buf || xfer->rx_buf) {
        ret = spi_wr_sync(spi, xfer);
    }

    up(&hispi->spi_bus_sem);
    return ret;
}


void hi3095_spi_handle_err(struct spi_controller *ctlr, struct spi_message *msg)
{
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);
    void __iomem *base_addr = hispi->virt_base;

    hispi_disable(base_addr);
    hispi_disable_intr(base_addr, 0xffffffff);   // Disable all interrupts
    hispi_enable(base_addr);

    return;
}