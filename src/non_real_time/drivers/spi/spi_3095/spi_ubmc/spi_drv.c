// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisi spi controller driver source file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
 
#include "spi_drv.h"
#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys_csr_addr_define.h"
#include "spi_api.h"

spi_dev_s *g_hispi[SPI_CTRL_MAX];
static cdev_st *g_spi_cdev = NULL;
static bool g_init_flag = false;

/* Disable the controller and all interrupts */
static void hisi_spi_disable(spi_dev_s *hs)
{
    writel(0, hs->regs + SPI_SSIENR_REG);
    writel(IMR_MASK, hs->regs + SPI_IMR_REG);
    writel(ICR_MASK, hs->regs + SPI_ICR_REG);
}

static s32 spi_init_param_check(dev_spi_ioctl_std_init *std_init)
{
    if ((std_init->ctrl_id >= SPI_CTRL_MAX) || (std_init->cs_id >= DEFAULT_NUM_CS)) {
        LOG(LOG_ERROR, "ctrl_id(%u) cs_id(%u) error", std_init->ctrl_id, std_init->cs_id);
        return -EINVAL;
    }

    if (std_init->pro_type != HISPI_TYPE_SSPI) {
        LOG(LOG_ERROR, "parameter error: pro_type = %u", std_init->pro_type);
        return -EINVAL;
    }

    if ((std_init->frame_len < FRAME_LENGTH_2_BIT) || (std_init->frame_len > FRAME_LENGTH_32_BIT)) {
        LOG(LOG_ERROR, "parameter error: data frame_len(%u) out of range", std_init->frame_len);
        return -EINVAL;
    }

    if ((std_init->cmd_frame_len < FRAME_LENGTH_2_BIT) || (std_init->cmd_frame_len > FRAME_LENGTH_32_BIT)) {
        LOG(LOG_ERROR, "parameter error: cmd frame_len(%u) out of range", std_init->cmd_frame_len);
        return -EINVAL;
    }

    if (std_init->clk_pol >= HISPI_IDLE_CLOCK_POLARITYERR) {
        LOG(LOG_ERROR, "parameter error: clk_pol = %u", std_init->clk_pol);
        return -EINVAL;
    }

    if (std_init->clk_edge >= HISPI_CLOCK_EDGEERR) {
        LOG(LOG_ERROR, "parameter error: clk_edge = %u", std_init->clk_edge);
        return -EINVAL;
    }

    return 0;
}

static void spi_disable(void __iomem *base_addr)
{
    writel(SPI_DISEN, base_addr + SPI_SSIENR_REG);
    return;
}

static void spi_enable(void __iomem *base_addr)
{
    writel(SPI_EN, base_addr + SPI_SSIENR_REG);
    return;
}

static void spi_disable_intr(void __iomem *base_addr, u32 mask)
{
    u32 val;

    val = readl(base_addr + SPI_IMR_REG);
    val |= mask;
    writel(val, (base_addr + SPI_IMR_REG));

    return;
}

static void spi_enable_intr(void __iomem *base_addr, u32 mask)
{
    u32 val;

    val = readl(base_addr + SPI_IMR_REG);
    val &= ~mask;
    writel(val, (base_addr + SPI_IMR_REG));

    return;
}

static inline u32 spi_get_dfs(void __iomem *base_addr)
{
    return (readl(base_addr + SPI_CTRLR0_REG)) & CTRLR0_DFS_MASK;
}

static inline u32 spi_get_cfs(void __iomem *base_addr)
{
    return ((readl(base_addr + SPI_CTRLR0_REG)) & CTRLR0_CFS_MASK) >> CTRLR0_CFS_START_BIT;
}

static u32 spi_get_frame_num(u32 ctrl_id, u32 len, bool is_tx)
{
    u32 byte_per_frame;
    u32 frame_len;

    /* 软件限制：读写操作只支持1、2、4字节对应的位宽 */
    if (is_tx) {
        frame_len = spi_get_cfs(g_hispi[ctrl_id]->regs);
    } else {
        frame_len = spi_get_dfs(g_hispi[ctrl_id]->regs);
    }

    if (((frame_len + 1) % BIT_PER_BYTE) || frame_len == FRAME_LENGTH_24_BIT) {
        LOG(LOG_ERROR, "data frame length %u should be 7, 15, or 31", frame_len);
        return 0;
    }

    byte_per_frame = (frame_len + 1) / BIT_PER_BYTE;

    if (byte_per_frame > 0) {
        return (len / byte_per_frame);
    } else {
        return 0;
    }
}

static s32 spi_data_len_check(u32 ctrl_id, u32 length, u32 max_size, bool is_tx)
{
    u32 frame_len;

    if ((length == 0) || (length > max_size)) {
        LOG(LOG_ERROR, "input length = %u is outof size(1 ~ %u)", length, max_size);
        return -EINVAL;
    }

    if (is_tx) {
        frame_len = spi_get_cfs(g_hispi[ctrl_id]->regs);
    } else {
        frame_len = spi_get_dfs(g_hispi[ctrl_id]->regs);
    }

    if (frame_len == FRAME_LENGTH_16_BIT) {
        if (length % 2) { /* 帧长为16bit时,输入字节数必须是2的整数倍 */
            LOG(LOG_ERROR, "frame length is 16bit, input length(%u) must be multiple of 2", length);
            return -EINVAL;
        }
    }

    if (frame_len == FRAME_LENGTH_32_BIT) {
        if (length % 4) { /* 帧长为32bit时,输入字节数必须是4的整数倍 */
            LOG(LOG_ERROR, "frame length is 32bit, input length(%u) must be multiple of 4", length);
            return -EINVAL;
        }
    }

    return 0;
}

static s32 spi_read_para_check(dev_spi_id *spi_id, u8 *send_cmd, u32 cmd_len, u8 *p_data, u32 data_len)
{
    u32 ctl_id = spi_id->ctrl_id;
    u32 cs = spi_id->cs_id;
    s32 ret;

    if ((cs >= DEFAULT_NUM_CS) || (ctl_id >= SPI_CTRL_MAX)) {
        LOG(LOG_ERROR, "parameter ctrlid 0x%x, cs = 0x%x, out of range!", ctl_id, cs);
        return -EINVAL;
    }

    if (send_cmd == NULL) {
        LOG(LOG_ERROR, "send_cmd is null");
        return -EINVAL;
    }

    if (p_data == NULL) {
        LOG(LOG_ERROR, "p_data is null");
        return -EINVAL;
    }

    ret = spi_data_len_check(ctl_id, cmd_len, TX_CMD_SIZE, true);
    if (ret) {
        LOG(LOG_ERROR, "cmd lenth(%u) is invalid", cmd_len);
        return -EINVAL;
    }
    return spi_data_len_check(ctl_id, data_len, RX_DATA_SIZE, false);
}

static void spi_read_config(dev_spi_id *spi, u32 tx_frame_num, u32 rx_frame_num)
{
    u32 ctrl_id = spi->ctrl_id;
    void __iomem *base_addr;

    base_addr = g_hispi[ctrl_id]->regs;
    spi_disable(base_addr);

    /* 设置spi模块为CMD模式 */
    DRV_32BIT_REG_SET_FIELD((base_addr + SPI_CTRLR0_REG),
                            CTRLR0_TMOD_START_BIT, CTRLR0_TMOD_END_BIT,
                            SPI_TRAS_MODE_CMD);

    writel((rx_frame_num - 1) & CTRLR1_NDF_MASK, base_addr + SPI_CTRLR1_REG);
    DRV_32BIT_REG_SET_FIELD(base_addr + SPI_CTRLR1_REG, CTRLR1_NCF_START_BIT, CTRLR1_NCF_END_BIT,
                            (tx_frame_num - 1) & CTRLR1_NCF_MASK);
    writel(SPI_CMD_REG_RD, base_addr + SPI_CMDWR_REG);

    /* 设置从机 */
    if (spi->cs_id == SPI_SLAVE_0_E) {
        writel(SER_REG_VALUE_SLAVE_0, base_addr + SPI_SER_REG);
    } else if (spi->cs_id == SPI_SLAVE_1_E) {
        writel(SER_REG_VALUE_SLAVE_1, base_addr + SPI_SER_REG);
    }

    /* 修改接收中断水线深度 */
    writel(rx_frame_num < RX_FIFO_SIZE ? rx_frame_num - 1: RX_FIFO_SIZE - 1, base_addr + SPI_RXFTLR_REG);
    writel(SEND_LINE_VAL, base_addr + SPI_TXFTLR_REG);
    spi_enable_intr(base_addr, INT_MASK_TX_EMPTY | INT_MASK_RX_FULL);

    /* 使能spi */
    spi_enable(base_addr);

    return;
}

static void spi_clear_rxfifo(u32 ctrl_id)
{
    void __iomem *base_addr;
    u32 rx_tmp_value;
    u32 rx_num_tmp;
    u32 i = 0;

    base_addr = g_hispi[ctrl_id]->regs;
    rx_num_tmp = readl(base_addr + SPI_RX_NUM_REG);
    while (rx_num_tmp && (i < RX_DATA_SIZE)) {
        i++;
        rx_num_tmp = readl(base_addr + SPI_RX_NUM_REG);
        rx_tmp_value = readl(base_addr + SPI_DR0_REG);
        (void)rx_tmp_value;
    }

    return;
}

static s32 spi_wait_spi_idle(u32 ctrl_id)
{
    /* 配置最大超时时间400ms, SPI状态由忙到闲的时间与时钟频率有关, 实测在10us到300+ms之间 */
    unsigned long timeout = jiffies + msecs_to_jiffies(400);
    void __iomem *base_addr = g_hispi[ctrl_id]->regs;

    /* 检测SPI处于空闲状态 */
    while (readl(base_addr + SPI_SR_REG) & BIT(0)) {
        if (time_after(jiffies, timeout)) {
            printk_ratelimited("wait spi idle timeout\n");
            return -ETIME;
        }
        usleep_range(1, 2); /* usleep 1~2 us */
    };

    return 0;
}

static void spi_init_irq_work(spi_dev_s *hispi)
{
    spi_work_s *irq_work;

    irq_work = kzalloc(sizeof(spi_work_s), GFP_ATOMIC);
    if (!irq_work) {
        return;
    }

    irq_work->hispi = hispi;

    INIT_WORK(&irq_work->work, spi_irq_work_handle);
    queue_work(hispi->irq_workq, &irq_work->work);

    return;
}

static s32 hisi_spi_read(u32 ctrl_id, u32 cs_id, u8 *rx_buf, u32 rx_len)
{
    u32 timeout = 500 * HZ / 1000; /* 500ms, 1000表示转换为ms */
    void __iomem *base_addr;
    s32 ret;

    g_hispi[ctrl_id]->rx_text_pos = rx_buf;
    g_hispi[ctrl_id]->rx_text_len = rx_len;
    g_hispi[ctrl_id]->r_wait_flags = 1;

    base_addr = g_hispi[ctrl_id]->regs;
    writel(INT_ENABLE, base_addr + SPI_RXF_M_REG);

    spi_init_irq_work(g_hispi[ctrl_id]);

    /* 等待中断处理完发送时钟和接收数据，并将r_wait_flags置0 */
    ret = wait_event_interruptible_timeout(g_hispi[ctrl_id]->r_select_wait,
                                           (g_hispi[ctrl_id]->r_wait_flags == 0), (long)timeout);
    if (!ret) {
        /*
         * wait_event_interruptible_timeout如果没有及时得到调度，即使条件满足了也会返回0
         * 所以这里再判断一下条件是否满足，来确保是否真的超时
         */
        if (g_hispi[ctrl_id]->r_wait_flags) {
            LOG(LOG_ERROR, "wait_event_interruptible_timeout timeout fail!");
            return -ETIMEDOUT;
        }
    } else if (ret == -ERESTARTSYS) {
        return -EINTR;
    }

    return 0;
}

static s32 hisi_spi_write(u32 ctrl_id, u32 cs_id, u8 *tx_buf, u32 tx_len)
{
    u32 timeout = 500 * HZ / 1000; /* 500ms, 1000表示转换为ms */
    unsigned long lockflags = 0;
    void __iomem *base_addr;
    u32 tx_tmp_val;
    u32 tx_tmp_num;
    u32 frame_len;
    u32 len;
    s32 ret;

    base_addr = g_hispi[ctrl_id]->regs;
    g_hispi[ctrl_id]->w_wait_flags = 1;

    tx_tmp_num = readl(base_addr + SPI_TX_NUM_REG);
    len = ((TX_FIFO_SIZE - tx_tmp_num) > tx_len) ? tx_len : (TX_FIFO_SIZE - tx_tmp_num);
    frame_len = spi_get_cfs(base_addr);

    /* 开启中断，中断类型为传输结束中断 */
    writel(INT_ENABLE, base_addr + SPI_NINT_M_REG);

    spin_lock_irqsave(&g_hispi[ctrl_id]->spi_lock, lockflags);
    while (len > 0) {
        if (frame_len == FRAME_LENGTH_32_BIT) {
            tx_tmp_val = (tx_buf == NULL) ? SPI_START_RECEIVE : ((*(u32 *)tx_buf) & 0xffffffff);
            if (tx_buf) {
                tx_buf = tx_buf + 4; /* 4表示每次加4个字节 */
            }
        } else if (frame_len == FRAME_LENGTH_16_BIT) {
            tx_tmp_val = (tx_buf == NULL) ? SPI_START_RECEIVE : ((*(u16 *)tx_buf) & 0xffff);
            if (tx_buf) {
                tx_buf = tx_buf + 2; /* 2表示每次加2个字节 */
            }
        } else {
            tx_tmp_val = (tx_buf == NULL) ? SPI_START_RECEIVE : ((*tx_buf) & 0xff);
            if (tx_buf) {
                tx_buf++;
            }
        }
        writel(tx_tmp_val, base_addr + SPI_DR0_REG);
        len--;
    }
    spin_unlock_irqrestore(&g_hispi[ctrl_id]->spi_lock, lockflags);

    /* 等待中断处理完收发，并将w_wait_flags置0 */
    ret = wait_event_interruptible_timeout(g_hispi[ctrl_id]->w_select_wait,
                                           (g_hispi[ctrl_id]->w_wait_flags == 0), (long)timeout);
    if (!ret) {
        /*
         * wait_event_interruptible_timeout如果没有及时得到调度，即使条件满足了也会返回0
         * 所以这里再判断一下条件是否满足，来确保是否真的超时
         */
        if (g_hispi[ctrl_id]->w_wait_flags) {
            LOG(LOG_ERROR, "wait_event_interruptible_timeout timeout fail(%d)!", ret);
            return -ETIMEDOUT;
        }
    } else if (ret == -ERESTARTSYS) {
        return -EINTR;
    }

    return spi_wait_spi_idle(ctrl_id);
}

static s32 spi_data_read(dev_spi_id *spi, u8 *tx_buf, u32 tx_len, u8 *rx_buf, u32 rx_len)
{
    u32 rx_frame_num, tx_frame_num;
    u32 ctrl_id = spi->ctrl_id;
    u32 cs_id = spi->cs_id;
    s32 ret;

    rx_frame_num = spi_get_frame_num(ctrl_id, rx_len, false);
    tx_frame_num = spi_get_frame_num(ctrl_id, tx_len, true);
    if (rx_frame_num == 0 || tx_frame_num == 0) {
        return -EINVAL;
    }

    spi_read_config(spi, tx_frame_num, rx_frame_num);

    ret = hisi_spi_write(ctrl_id, cs_id, tx_buf, tx_frame_num);
    if (ret) {
        return ret;
    }

    ret = hisi_spi_read(ctrl_id, cs_id, rx_buf, rx_len);

    spi_clear_rxfifo(ctrl_id);
    return ret;
}

s32 kernspi_read_data(dev_spi_id *spi_id, u8 *cmd, u32 cmd_len, u8 *data, u32 data_len)
{
    u32 ctrl_id;
    s32 ret;

    if (!g_init_flag) {
        return -ENODEV;
    }
    if (!spi_id) {
        LOG(LOG_ERROR, "Error: spi_id is NULL");
        return -EINVAL;
    }

    ctrl_id = spi_id->ctrl_id;

    ret = spi_read_para_check(spi_id, cmd, cmd_len, data, data_len);
    if (ret) {
        LOG(LOG_ERROR, "read spi_read_para_check err!");
        return ret;
    }

    /* 获取信号量 */
    ret = down_interruptible(&g_hispi[ctrl_id]->spi_bus_sem);
    if (ret) {
        /* 模块级可维可测记录 */
        LOG(LOG_ERROR, "down_interruptible sem error!");
        return ret;
    }

    ret = spi_data_read(spi_id, cmd, cmd_len, data, data_len);
    if (ret < 0) {
        LOG(LOG_ERROR, "call 0x%x spi_data_read() failed!", ctrl_id);
    }

    /* 释放信号量 */
    up(&g_hispi[ctrl_id]->spi_bus_sem);

    return ret;
}
EXPORT_SYMBOL(kernspi_read_data);

static void spi_write_config(dev_spi_id *spi, u32 cf_len)
{
    void __iomem *base_addr = g_hispi[spi->ctrl_id]->regs;
    u32 cs_id = spi->cs_id;

    spi_disable(base_addr);

    /* 设置spi为CMD模式 */
    DRV_32BIT_REG_SET_FIELD(base_addr + SPI_CTRLR0_REG, CTRLR0_TMOD_START_BIT, CTRLR0_TMOD_END_BIT,
                            SPI_TRAS_MODE_CMD);
    /* 设置从机 */
    if (cs_id == SPI_SLAVE_0_E) {
        writel(SER_REG_VALUE_SLAVE_0, base_addr + SPI_SER_REG);
    } else if (cs_id == SPI_SLAVE_1_E) {
        writel(SER_REG_VALUE_SLAVE_1, base_addr + SPI_SER_REG);
    }

    /* 设置发送帧数 */
    writel(((cf_len - 1) & CTRLR1_NCF_MASK) << CTRLR1_NCF_START_BIT, base_addr + SPI_CTRLR1_REG);
    writel(SPI_CMD_REG_WR, base_addr + SPI_CMDWR_REG);

    writel(SEND_LINE_VAL, base_addr + SPI_TXFTLR_REG);

    /* 使能spi */
    spi_enable(base_addr);

    return;
}

static s32 spi_data_write(dev_spi_id *spi, u8 *tx_buf, u32 tx_len)
{
    u32 tx_frame_num;

    tx_frame_num = spi_get_frame_num(spi->ctrl_id, tx_len, true);
    if (tx_frame_num == 0) {
        return -EINVAL;
    }

    spi_write_config(spi, tx_frame_num);

    return hisi_spi_write(spi->ctrl_id, spi->cs_id, tx_buf, tx_frame_num);
}

static s32 spi_write_para_check(dev_spi_id *spi, u8 *cmd, u32 cmd_len)
{
    s32 ret;

    if (!spi) {
        LOG(LOG_ERROR, "Error: spi is NULL");
        return -EINVAL;
    }

    if (spi->ctrl_id >= SPI_CTRL_MAX || spi->cs_id >= DEFAULT_NUM_CS) {
        LOG(LOG_ERROR, "invalid parameter:cs_id:%u, ctrl_id:%u", spi->cs_id, spi->ctrl_id);
        return -EINVAL;
    }

    if (cmd == NULL) {
        LOG(LOG_ERROR, "cmd buffer invalid");
        return -EINVAL;
    }

    ret = spi_data_len_check(spi->ctrl_id, cmd_len, TX_CMD_SIZE, true);
    if (ret) {
        LOG(LOG_ERROR, "cmdlen(%u) is invaild", cmd_len);
        return -EINVAL;
    }

    return 0;
}

s32 kernspi_write_data(dev_spi_id *spi, u8 *cmd, u32 cmd_len)
{
    u32 ctrl_id;
    u32 cs_id;
    s32 ret;

    if (!g_init_flag) {
        return -ENODEV;
    }
    ret = spi_write_para_check(spi, cmd, cmd_len);
    if (ret) {
        return ret;
    }

    ctrl_id = spi->ctrl_id;
    cs_id = spi->cs_id;

    /* 获取信号量 */
    ret = down_interruptible(&g_hispi[ctrl_id]->spi_bus_sem);
    if (ret) {
        /* 模块级可维可测记录 */
        LOG(LOG_ERROR, "down_interruptible sem error (%d)! cs_id = %u, out of range!", ret, cs_id);
        return ret;
    }

    ret = spi_data_write(spi, cmd, cmd_len);
    if (ret < 0) {
        LOG(LOG_ERROR, "ctrl_id %u spi_data_write failed(%d)!!", ctrl_id, ret);
    }

    /* 释放信号量 */
    up(&g_hispi[ctrl_id]->spi_bus_sem);

    return ret;
}
EXPORT_SYMBOL(kernspi_write_data);

static s32 spi_baudrate_cfg(u32 ctrl_id, u32 baud_rate, u32 *is_var_duty_cycle)
{
    void __iomem *base_addr;
    u32 freq_div;

    if (!baud_rate) {
        LOG(LOG_ERROR, "baud_rate(%u) must not be zero", baud_rate);
        return -EINVAL;
    }
    base_addr = g_hispi[ctrl_id]->regs;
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
        return 0;
    }
    /* 波特率 = 内部时钟/分频系数, freq_div分频因子必须为偶数 */
    /* 判断是否是偶数，是奇数就减1 */
    if ((freq_div & 0x1) != 0) {
        freq_div--;
    }

    if ((freq_div < SPI_MIN_DIV) || (freq_div > SPI_MAX_DIV)) {
        LOG(LOG_ERROR, "freq_div out of range");
        return -EINVAL;
    }

    /* 默认使用占空比50%的随路时钟，则配置分频因子到BAUDR寄存器 */
    writel(freq_div, base_addr + SPI_BAUDR_REG);

    return 0;
}

static void spi_lp_sys_init(u32 ctrl_id)
{
    u_lpsc_spi_ctrl_1712 lpsc_per10;
    u32 lp_spi_val = 0;

    lpsc_per10.val = 0;

    if (ctrl_id == 0) {
        lpsc_per10.bits.spi0_in_n = 1;
        lp_spi_val = BIT(0); /* BIT 0代表spi0 in */
    } else {
        lpsc_per10.bits.spi1_in_n = 1;
        lp_spi_val = BIT(6); /* BIT 6代表spi1 in */
    }

    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SPI_CTRL_OFFSET_ADDR, lpsc_per10.val, lp_spi_val);

    return;
}

static s32 spi_ctrl_config(dev_spi_ioctl_std_init *std_init)
{
    u32 ctrl_id = std_init->ctrl_id;
    void __iomem *base_addr;
    u32 is_var_duty_cycle = 0;
    u32 tmp_value;
    s32 ret;

    base_addr = g_hispi[ctrl_id]->regs;
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SPI_CTRL_OFFSET_ADDR, SPI_LP_SYS_CLEAR,
                             SPI_LP_SYS_CLEAR);
    spi_disable(base_addr);

    ret = spi_baudrate_cfg(ctrl_id, std_init->baud, &is_var_duty_cycle);
    if (ret) {
        return ret;
    }

    /* 设置SPI CTRLR0控制寄存器 */
    tmp_value = readl(base_addr + SPI_CTRLR0_REG);

    /* 通过占空比可调的方式配置随路时钟 */
    if (is_var_duty_cycle) {
        tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SPI_DUTY_BIT, CTRLR0_SPI_DUTY_BIT, 1);
    } else {
        /* 这个分支不能省略，这是为了防止设置20M频率后，设置更低频率时，不能设置时钟为固定占空比模式 */
        tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SPI_DUTY_BIT, CTRLR0_SPI_DUTY_BIT, 0);
    }
    /* 设置master */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_WMODE_BIT, CTRLR0_WMODE_BIT, 0);
    /* 设置控制帧长度 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_CFS_START_BIT, CTRLR0_CFS_END_BIT,
                                    std_init->cmd_frame_len);

    /* 设置为CMD模式 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_TMOD_START_BIT, CTRLR0_TMOD_END_BIT,
                                    SPI_TRAS_MODE_CMD);

    /* 还回使能禁用 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SRL_BIT, CTRLR0_SRL_BIT,
                                    SPI_NOT_LOOP_BACK);
    /* moto spi 帧格式 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_FRF_START_BIT, CTRLR0_FRF_END_BIT,
                                    SPI_DEFAULT_FRAME_FORMAT);
    /* 数据帧长度 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_DFS_START_BIT, CTRLR0_DFS_END_BIT,
                                    std_init->frame_len);
    /* 时钟极性和相位 */
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SCPOL_BIT, CTRLR0_SCPOL_BIT,
                                    std_init->clk_pol);
    tmp_value = DRV_32BIT_SET_FIELD(tmp_value, CTRLR0_SCPH_BIT, CTRLR0_SCPH_BIT,
                                    std_init->clk_edge);
    /* 设置lpsubsys的spi控制 */
    spi_lp_sys_init(ctrl_id);

    writel(tmp_value, base_addr + SPI_CTRLR0_REG);

    /* 关闭所有中断 */
    spi_disable_intr(base_addr, 0xFFFFFFFF);

    /* 延时寄存器SPIWAITR，SPILEADR，SPITRAILR使用默认值4 */
    /* 水线寄存器TXFTLR/RXFTLR的默认值均为2, FIFO深度固定为16, 这里不再做初始配置 */

    /* 设置从机, spi模块发出片选信号 */
    if (std_init->cs_id == SPI_SLAVE_0_E) {
        writel(SER_REG_VALUE_SLAVE_0, base_addr + SPI_SER_REG);
    } else if (std_init->cs_id == SPI_SLAVE_1_E) {
        writel(SER_REG_VALUE_SLAVE_1, base_addr + SPI_SER_REG);
    }

    spi_enable(base_addr);

    return 0;
}

s32 kernspi_init(dev_spi_ioctl_std_init *std_init)
{
    u32 ctrl_id;
    s32 ret;

    if (!g_init_flag) {
        return -ENODEV;
    }
    if (!std_init) {
        LOG(LOG_ERROR, "Error: std_init is NULL");
        return -EINVAL;
    }

    ret = spi_init_param_check(std_init);
    if (ret) {
        return ret;
    }

    ctrl_id = std_init->ctrl_id;

    ret = down_interruptible(&g_hispi[ctrl_id]->spi_bus_sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible sem error!");
        return ret;
    }

    ret = spi_ctrl_config(std_init);
    up(&g_hispi[ctrl_id]->spi_bus_sem);

    return ret;
}
EXPORT_SYMBOL(kernspi_init);

static long hisi_spi_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    return spi_process(cmd, arg);
}

static const struct file_operations g_spi_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = hisi_spi_ioctl,
};

static s32 hisi_spi_dev_init(void)
{
    s32 ret;

    if (!g_spi_cdev) {
        g_spi_cdev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
        if (!g_spi_cdev) {
            LOG(LOG_ERROR, "kzalloc mem fail!");
            return -ENOMEM;
        }

        ret = comm_init_dev(g_spi_cdev, &g_spi_fops, DEV_SPI_NAME);
        if (ret) {
            kfree(g_spi_cdev);
            g_spi_cdev = NULL;
            LOG(LOG_ERROR, "spi dev init fail!");
            return ret;
        }
    }

    return 0;
}

static void hisi_spi_dev_exit(void)
{
    if (g_spi_cdev) {
        comm_cleanup_dev(g_spi_cdev);
        kfree(g_spi_cdev);
        g_spi_cdev = NULL;
    }

    return;
}

static void hisi_spi_iounmap(void __iomem *addr)
{
    if (addr) {
        iounmap(addr);
        addr = NULL;
    }
    return;
}

static s32 hisi_spi_controller_init(spi_dev_s *hs, struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    u32 ctl_id;
    s32 ret;

    ret = of_property_read_u32(node, "ctlid", &ctl_id);
    if (ret) {
        LOG(LOG_ERROR, "read ctl_id err %d", ret);
        return ret;
    }

    hs->id = ctl_id;
    hisi_spi_disable(hs);
    return hisi_spi_dev_init();
}

static void hisi_spi_hs_init(spi_dev_s *hs)
{
    init_mutex(&hs->spi_bus_sem);
    init_waitqueue_head(&hs->w_select_wait);
    init_waitqueue_head(&hs->r_select_wait);
    spin_lock_init(&hs->spi_lock);
    hs->w_wait_flags = 0;
    hs->r_wait_flags = 0;
    hs->rx_text_pos = NULL;
    hs->rx_text_len = 0;
    hs->fifo_len = TX_FIFO_SIZE;

    return;
}

static int hisi_spi_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    spi_dev_s *hs;
    s32 ret;

    hs = devm_kzalloc(&pdev->dev, sizeof(spi_dev_s), GFP_KERNEL);
    if (!hs) {
        LOG(LOG_ERROR, "devm kzalloc failed!");
        return -ENOMEM;
    }

    platform_set_drvdata(pdev, hs);

    hs->irq = platform_get_irq(pdev, 0);
    if (hs->irq < 0) {
        return -EFAULT;
    }

    hs->dev = dev;
    hs->regs = of_iomap(pdev->dev.of_node, 0);
    if (hs->regs == NULL) {
        LOG(LOG_ERROR, "spi ioremap error!");
        return -ENOMEM;
    }

    ret = hisi_spi_controller_init(hs, pdev);
    if (ret) {
        goto exit_iounmap;
    }

    g_hispi[hs->id] = hs;
    hisi_spi_hs_init(hs);

    ret = devm_request_irq(dev, hs->irq, spi_isr, 0, dev_name(dev), hs);
    if (ret) {
        LOG(LOG_ERROR, "failed to get IRQ=%d, ret=%d", hs->irq, ret);
        goto exit_close_dev;
    }

    hs->irq_workq = alloc_ordered_workqueue("hs_irq_workq%d", 0, hs->id);
    if (!hs->irq_workq) {
        LOG(LOG_ERROR, "failed to create irq workqueue");
        ret = -ENOMEM;
        goto exit_close_dev;
    }
    g_init_flag = true;
    return 0;

exit_close_dev:
    hisi_spi_dev_exit();
exit_iounmap:
    hisi_spi_iounmap(hs->regs);

    return ret;
}

static s32 hisi_spi_remove(struct platform_device *pdev)
{
    spi_dev_s *hs = platform_get_drvdata(pdev);

    hisi_spi_dev_exit();

    flush_workqueue(hs->irq_workq);
    destroy_workqueue(hs->irq_workq);

    hisi_spi_disable(hs);

    hisi_spi_iounmap(hs->regs);
    return 0;
}

static const struct of_device_id hisi_spi_of_match[] = {
    { .compatible = "hisilicon,hisi-spi" }, {}
};

static struct platform_driver hisi_spi_driver = {
    .probe	= hisi_spi_probe,
    .remove	= hisi_spi_remove,
    .driver	= {
        .name  = "hi1712-spi",
        .owner = THIS_MODULE,
        .of_match_table = hisi_spi_of_match,
    },
};

module_platform_driver(hisi_spi_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("spi driver");
