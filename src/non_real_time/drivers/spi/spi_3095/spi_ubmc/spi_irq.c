// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi module irq interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys_csr_addr_define.h"
#include "spi_drv.h"

static void spi_disable_intr(void __iomem *base_addr, u32 mask)
{
    u32 reg_val;

    reg_val = readl(base_addr + SPI_IMR_REG);
    reg_val |= mask;
    writel(reg_val, (base_addr + SPI_IMR_REG));

    return;
}

static void spi_tx_rx_handle(spi_dev_s *hispi)
{
    void __iomem *base_addr = hispi->regs;
    u32 rx_tmp_value;
    u32 frame_len;
    u32 i;

    /* 获取帧长度 */
    frame_len = readl(base_addr + SPI_CTRLR0_REG) & CTRLR0_DFS_MASK;

    if (readl(base_addr + SPI_NINT_S_REG)) {
        /* 禁止中断 */
        writel(INT_DISABLE, base_addr + SPI_NINT_M_REG);
        writel(BIT(0), base_addr + SPI_NINT_C_REG);
        hispi->w_wait_flags = 0;
        wake_up_interruptible(&(hispi->w_select_wait));
    } else if (readl(base_addr + SPI_RXF_S_REG)) {
        if (frame_len == FRAME_LENGTH_32_BIT) {
            for (i = 0; i < hispi->rx_text_len; i = i + 4) { /* 每次加4个字节 */
                rx_tmp_value = readl(base_addr + SPI_DR0_REG);
                hispi->rx_text_pos[i] = rx_tmp_value & 0xff;
                hispi->rx_text_pos[i + 1] = (rx_tmp_value >> 8) & 0xff; /* 左移 8 bits, 获取之后的第1个字节 */
                hispi->rx_text_pos[i + 2] = (rx_tmp_value >> 16) & 0xff; /* 左移 16 bits, 获取之后的第2个字节 */
                hispi->rx_text_pos[i + 3] = (rx_tmp_value >> 24) & 0xff; /* 左移 24 bits, 获取之后的第3个字节 */
            }
        } else if (frame_len == FRAME_LENGTH_16_BIT) {
            for (i = 0; i < hispi->rx_text_len; i = i + 2) { /* 2表示每次加2个字节 */
                rx_tmp_value = readl(base_addr + SPI_DR0_REG);
                hispi->rx_text_pos[i] = rx_tmp_value & 0xff;
                hispi->rx_text_pos[i + 1] = (rx_tmp_value >> 8) & 0xff; /* 左移 8 bits，获取第二个字节 */
            }
        } else {
            for (i = 0; i < hispi->rx_text_len; i++) {
                rx_tmp_value = readl(base_addr + SPI_DR0_REG);
                hispi->rx_text_pos[i] = rx_tmp_value & 0xff;
            }
        }

        hispi->rx_text_pos += hispi->rx_text_len;
        hispi->rx_text_len = 0;

        writel(INT_DISABLE, base_addr + SPI_RXF_M_REG);
        hispi->r_wait_flags = 0;
        wake_up_interruptible(&hispi->r_select_wait);
    }

    return;
}

void spi_irq_work_handle(struct work_struct *work)
{
    spi_work_s *irq_work = container_of(work, spi_work_s, work);
    unsigned long timeout = jiffies + msecs_to_jiffies(200); /* 200ms */
    spi_dev_s *hispi = irq_work->hispi;
    void __iomem *base_addr;

    if (hispi == NULL) {
        LOG(LOG_ERROR, "hispi is null");
        kfree(irq_work);
        return;
    }

    base_addr = hispi->regs;
    while (!(readl(base_addr + SPI_NINT_S_REG) || readl(base_addr + SPI_RXF_S_REG))) {
        if (time_after(jiffies, timeout)) {
            kfree(irq_work);
            return; /* 未等到中断, 退出 */
        }
        usleep_range(1, 2); /* usleep 1~2 us */
    };

    spi_tx_rx_handle(hispi);

    kfree(irq_work);
    return;
}

irqreturn_t spi_isr(s32 irq, void *dev_id)
{
    spi_dev_s *hispi = (spi_dev_s *)dev_id;
    void __iomem *base_addr;
    u32 irq_status;

    if (hispi == NULL) {
        LOG(LOG_ERROR, "hispi is null");
        return IRQ_HANDLED;
    }

    base_addr = hispi->regs;
    /* 获取中断状态 */
    irq_status = readl(base_addr + SPI_ISR_REG);

    if (readl(base_addr + SPI_NINT_S_REG) || readl(base_addr + SPI_RXF_S_REG)) {
        spi_tx_rx_handle(hispi);
    } else {
        LOG(LOG_ERROR, "unknown irq status:0x%x", irq_status);
        spi_disable_intr(base_addr, irq_status);

        /* 清除发送fifo溢出中断 */
        writel(INT_MASK_TX_FULL, base_addr + SPI_ICR_REG);
    }

    return IRQ_HANDLED;
}