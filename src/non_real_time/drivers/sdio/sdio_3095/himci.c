// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "himci.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys.h"
#include "comm_knl_api.h"
#include "mmc_usr_api.h"
#include "himci_ops.h"

static void hi_mci_sys_reset(const struct himci_host *host)
{
    u32 reg_value;
    ulong flags;

    local_irq_save(flags);

    reg_value = himci_readl(host->base + HISI_MCI_CTRL);
    reg_value |= CTRL_RESET | FIFO_RESET | DMA_RESET;
    himci_writel(reg_value, host->base + HISI_MCI_CTRL);

    reg_value = himci_readl(host->base + HISI_MCI_BMOD);
    reg_value |= BMOD_SWR | BURST_LENGTH | BURST_TYPE;
    himci_writel(reg_value, host->base + HISI_MCI_BMOD);

    local_irq_restore(flags);

    return;
}

void hi_mci_ctrl_power(const struct himci_host *host, u32 flag)
{
    himci_writel(flag, host->base + HISI_MCI_PWREN);

    return;
}

static u32 hi_mci_sys_card_detect(const struct himci_host *host)
{
    return himci_readl(host->base + HISI_MCI_CDETECT) & HIMCI_CARD0;
}

s32 hi_mci_wait_cmd_tx_success(struct himci_host *host)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(3000); /* 3000 ms */
    u32 reg_data;

    if (host == NULL) {
        return -EIO;
    }

    while (time_before(jiffies, timeout)) {
        /* START_CMD 为0 表示控制器已发送命令 */
        reg_data = himci_readl(host->base + HISI_MCI_CMD);
        if ((reg_data & START_CMD) == 0) {
            return 0;
        }

        /* 检测HLE_INT_STATUS硬件错误是否置位 */
        reg_data = himci_readl(host->base + HISI_MCI_RINTSTS);
        if (reg_data & HLE_INT_STATUS) {
            himci_writel(HLE_INT_STATUS, host->base + HISI_MCI_RINTSTS);
            LOG(LOG_ERROR, "Error: (HLE)Hardware locked write error,Other CMD is running");
            return -EIO;
        }
    }

    LOG(LOG_WARN, "wait cmd complete is timeout!");

    return -ETIMEDOUT;
}

/*****************************************************************************
 功能描述  : 等待颗粒处于idle状态
*****************************************************************************/
void hi_mci_wait_card_idle(struct himci_host *host)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(500); /* 500 ms */

    while (readl(host->base + HISI_MCI_STATUS) & DATA_BUSY) {
        if (time_after(jiffies, timeout)) {
            /* Command will fail; we'll pass error then */
            LOG(LOG_ERROR, "Busy; trying anyway");
            break;
        }
        udelay(10); /* just delay 10 us, then check again */
    }

    return;
}

void hi_mci_control_cclk(struct himci_host *host, u32 flag)
{
    u32 regs;
    u32 cmdr = HISI_MMC_CMD_UPD_CLK | HISI_MMC_CMD_PRV_DAT_WAIT | HISI_MMC_CMD_START;

    regs = himci_readl(host->base + HISI_MCI_CLKENA);
    if (flag == ENABLE) {
        regs |= CCLK_ENABLE;
    } else {
        regs &= CCLK_DISABLE;
    }
    himci_writel(regs, host->base + HISI_MCI_CLKENA);
    himci_writel(0x0, host->base + HISI_MCI_CMDARG);
    wmb();
    hi_mci_wait_card_idle(host);
    himci_writel(cmdr, host->base + HISI_MCI_CMD);

    if (hi_mci_wait_cmd_tx_success(host)) {
        LOG(LOG_WARN, "disable or enable clk is timeout!!");
    }

    return;
}

void hi_mci_init_card(struct himci_host *host)
{
    u32 tmp_reg;
    ulong flags;

    if (host == NULL) {
        return;
    }

    hi_mci_sys_reset(host);

    hi_mci_ctrl_power(host, POWER_OFF);
    udelay(500); /* delay 500us */

    /* card power on */
    hi_mci_ctrl_power(host, POWER_ON);
    udelay(200); /* delay 200us */

    /* clear MMC host intr */
    himci_writel(ALL_INT_CLR, host->base + HISI_MCI_RINTSTS);

    spin_lock_irqsave(&host->lock, flags);
    host->pending_events = 0;
    spin_unlock_irqrestore(&host->lock, flags);

    /* MASK MMC host intr */
    tmp_reg = himci_readl(host->base + HISI_MCI_INTMASK);
    tmp_reg &= ~ALL_INT_MASK;
    tmp_reg |= DTO_INT_MASK;
    himci_writel(tmp_reg, host->base + HISI_MCI_INTMASK);

    /* enable inner DMA mode and close intr of MMC host controler */
    tmp_reg = himci_readl(host->base + HISI_MCI_CTRL);
    tmp_reg |= USE_INNER_DMA | INTR_EN;
    himci_writel(tmp_reg, host->base + HISI_MCI_CTRL);

    /* set timeout param */
    himci_writel(DATA_TIMEOUT | RESPONSE_TIMEOUT, host->base + HISI_MCI_TIMEOUT);

    /* set FIFO param */
    tmp_reg = BURST_SIZE | RX_WMARK | TX_WMARK;
    himci_writel(tmp_reg, host->base + HISI_MCI_FIFOTH);

    /* set cardthrtl */
    tmp_reg = CARD_READ_THRESHHOLD | BUSY_CLEAR_INT_ENABLE | CARD_READ_THR_EN;
    himci_writel(tmp_reg, host->base + HISI_MCI_CARDTHRCTL);

    return;
}

static void hi_mci_detect_card(struct timer_list *tl)
{
    struct himci_host *host = from_timer(host, tl, timer);
    u32 detect_retry_count = 0;
    u32 curr_status;
    u32 status[3]; /* need get 3 times status to check */
    ulong flags;
    u32 i;

    if (host == NULL) {
        return;
    }

    /* 去抖动 */
    for (;;) {
        for (i = 0; i < 3; i++) { /* read 3 times, make sure value is the same */
            status[i] = hi_mci_sys_card_detect(host);
            udelay(1);
        }

        /* 0、1、2是每隔1us读取的值，如果全部相同则认为没有抖动 */
        if ((status[0] == status[1]) && (status[0] == status[2])) {
            break;
        }

        detect_retry_count++;
        if (detect_retry_count >= MAX_RETRY_COUNT) {
            LOG(LOG_ERROR, "this is a dithering,card detect error!");
            goto err;
        }
    }

    curr_status = status[0];
    if (curr_status != host->card_status) {
        host->card_status = curr_status;
        if (curr_status != CARD_UNPLUGED) {
            spin_lock_irqsave(&host->card_lock, flags);
            hi_mci_init_card(host);
            spin_unlock_irqrestore(&host->card_lock, flags);
            LOG(LOG_INFO, "card connected!");
        } else {
            LOG(LOG_INFO, "card disconnected!");
        }

        mmc_detect_change(host->mmc, 0);
    }

err:
    mod_timer(&host->timer, jiffies + HI_MCI_DETECT_TIMEOUT);

    return;
}

/*****************************************************************************
 功能描述  : emmc 相位配置
*****************************************************************************/
s32 mmc_phase_config(const struct himci_host *host, u32 mode, u32 value)
{
    u_lpsc_emmc_func_ctrl lp_emmc_ctrl = {.val = 0};
    u32 drv_ps_sel;

    switch (mode) {
        case MMC_COMPATIBILITY_MODE:
            lp_emmc_ctrl.bits.sc_sdio_drv_ps_sel = 0x4;
            lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_EMMC_FUNC_CTRL_OFFSET_ADDR, lp_emmc_ctrl.val);
            return 0;
        case MMC_HS_SDR_MODE:
        case MMC_HS_DDR_MODE:
            /* 输入方向45 + 15级手动dll */
            lp_emmc_ctrl.bits.sc_sdio_sap_ps_sel = 0x1;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_dllmode = 0x1;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_slave_en = 0x1;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_dll_ssel = 0xf;
            break;
        case MMC_HS200_SDR_MODE:
            /* tuning 获取的值 */
            lp_emmc_ctrl.bits.sc_sdio_sap_ps_sel = value;
            break;
        case MMC_HS400_DDR_MODE:
            lp_emmc_ctrl.bits.sc_sdio_sap_ps_sel = 0x4;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_slave_en = 0x1;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_dllmode = 0x1;
            lp_emmc_ctrl.bits.sc_sdio_sap_dll_dll_ssel = 0x2;
            break;
        default:
            LOG(LOG_WARN, "mode(%u) error", mode);
            return -EFAULT;
    }

    /* 判断emmc是否分频，若分频配置时钟相位为 0x4(180度)， 否则配置为2 (90度) */
    drv_ps_sel = (readl(host->base + HISI_MCI_CLKDIV)) ? 0x4 : 0x2;
    lp_emmc_ctrl.bits.sc_sdio_drv_ps_sel  = drv_ps_sel;

    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_EMMC_FUNC_CTRL_OFFSET_ADDR, lp_emmc_ctrl.val);

    return 0;
}

static irqreturn_t hisd_irq(s32 irq, void *dev_id)
{
    struct himci_host *host = (struct himci_host *)dev_id;
    u32 state;
    u32 int_mask;

    if (!host) {
        LOG(LOG_ERROR, "host is NULL");
        return IRQ_HANDLED;
    }

    spin_lock(&host->lock);

    /* 获取屏蔽中断状态 */
    state = himci_readl(host->base + HISI_MCI_MINTSTS);

    /* 获取原因的屏蔽的配置，并屏蔽所有的中断 */
    int_mask = himci_readl(host->base + HISI_MCI_INTMASK);
    himci_writel(0x0, host->base + HISI_MCI_INTMASK);

    /* 清除产生的中断 */
    himci_writel(state, host->base + HISI_MCI_RINTSTS);

    if (state & DTO_INT_STATUS) {
        host->pending_events |= HIMCI_PEND_DTO_M;
        wake_up(&host->intr_wait);
    }

    /* enable MMC host interrupt */
    himci_writel(int_mask, host->base + HISI_MCI_INTMASK);
    spin_unlock(&host->lock);

    return IRQ_HANDLED;
}

/*****************************************************************************
 功能描述  : 配置LP寄存器的SDIO分频系数
*****************************************************************************/
static void hi_mci_lp_clk_div_config(void)
{
    u_lpsc_crg_div_ctrl lpsc_crg_div_ctrl = {0};

    /* SDIO做16分频，AT阶段时钟频率400MHZ,分频后为25MHZ */
    lpsc_crg_div_ctrl.bits.sdio_clk_div_cnt = 0x10;

    /* sdio分频字段并赋值 */
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_CRG_DIV_CTRL_OFFSET_ADDR, 0x1f, lpsc_crg_div_ctrl.val);

    return;
}

/*****************************************************************************
 功能描述  : 配置SDIO 高地址扩展功能
*****************************************************************************/
static void hi_mci_haddr_extend_config(void)
{
    u_lpsc_addr_extend0 lpsc_addr_extend0 = {0};

    lpsc_addr_extend0.bits.sdio_addr_remap_mode = SDIO_ADDR_REMAP_MODE;
    lpsc_addr_extend0.bits.sdio_haddr_offset = SDIO_HADDR_OFFSET;
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_ADDR_EXTEND0_OFFSET_ADDR, SDIO_EXTEND_ADDR_BIT_MASK,
                             lpsc_addr_extend0.val);

    return;
}

/*****************************************************************************
 功能描述  : sdio控制器软复位
*****************************************************************************/
static void hi_mci_soft_reset(void)
{
    /* SDIO 配置为25M时需要将该bit位置1，当配置为50M时需要将该bit置0 */
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_MDIO_SDIO_CTRL_OFFSET_ADDR, MMC_CCLK_SAMP_CTRL, MMC_CCLK_SAMP_CTRL);

    return;
}

/*****************************************************************************
 功能描述  : mmc结构信息初始化
*****************************************************************************/
static void hi_mci_mmc_init(struct mmc_host *mmc)
{
    mmc->ops = hi_mci_get_ops();
    mmc->f_min = MMC_CCLK_MIN;

    /* 默认4bit */
    mmc->caps |= MMC_CAPS_MASK;
    mmc->caps2 |= MMC_CAP2_NO_MMC;
    mmc->f_max = SDIO_CCLK_MAX;

    mmc->max_segs = MMC_MAX_SEGMENTS;
    /* reload by this controller */
    mmc->max_blk_size = MMC_MAX_BLOCK_SIZE;
    mmc->max_blk_count = MMC_MAX_BLOCK_COUNT;
    mmc->max_req_size = mmc->max_blk_count * mmc->max_blk_size;
    mmc->ocr_avail = MMC_VDD_32_33 | MMC_VDD_33_34;

    return;
}

/*****************************************************************************
 函 数 名  : hi_mci_irq_init
 功能描述  : 中断初始化

 修改历史      :
  1.日    期   : 2020年5月14日
    作    者   : xujunsheng
    修改内容   : 新生成函数
*****************************************************************************/
static s32 hi_mci_irq_init(struct platform_device *pdev, struct himci_host *host)
{
    s32 ret;
    s32 irq;

    irq = platform_get_irq(pdev, 0);
    if (irq < 0) {
        LOG(LOG_ERROR, "no IRQ defined");
        return irq;
    }

    ret = request_irq((u32)irq, hisd_irq, 0, pdev->name, host);
    if (ret) {
        LOG(LOG_ERROR, "request_irq error");
        return ret;
    }
    host->irq = (u32)irq;

    return 0;
}

/*****************************************************************************
 功能描述  : host结构信息初始化
*****************************************************************************/
static s32 hi_mci_host_init(struct platform_device *pdev, struct himci_host *host,
                            struct mmc_host *mmc)
{
    s32 ret;
    struct resource *res = NULL;

    /* 设置内部DMA支持总线地址34位 */
    ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(MMC_DMA_BIT_MAST));
    if (ret) {
        LOG(LOG_ERROR, "himci set mask and coherent failed");
        return -ENOMEM;
    }

    host->dma_vaddr = (u32 *)dma_alloc_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE,
                                                &host->dma_paddr,
                                                GFP_KERNEL);
    if (!host->dma_vaddr) {
        LOG(LOG_ERROR, "no mem for himci dma");
        return -ENOMEM;
    }

    host->mmc = mmc;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "himci get resource failed");
        return -ENOMEM;
    }

    host->base = devm_ioremap(&pdev->dev, res->start, resource_size(res));
    if (!host->base) {
        LOG(LOG_ERROR, "no mem for himci base");
        return -ENOMEM;
    }

    /* 配置EMMC控制器 */
    spin_lock_init(&host->lock);
    spin_lock_init(&host->card_lock);

    hi_mci_init_card(host);

    init_waitqueue_head(&host->intr_wait);

    host->card_status = hi_mci_sys_card_detect(host);

    ret = hi_mci_irq_init(pdev, host);
    if (ret) {
        LOG(LOG_ERROR, "irq init error");
        return ret;
    }

    return 0;
}

static void hi_mci_timer_init(struct himci_host *host)
{
    timer_setup(&host->timer, hi_mci_detect_card, 0);
    host->timer.expires = jiffies + HI_MCI_DETECT_TIMEOUT;
    add_timer(&host->timer);

    return;
}

static void hi_mci_init_err_handle(struct platform_device *pdev, struct himci_host *host,
                                   struct mmc_host *mmc)
{
    if (host) {
        if (host->dma_vaddr) {
            dma_free_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE,
                              host->dma_vaddr, host->dma_paddr);
        }

        if (host->irq >= 0) {
            free_irq((u32)host->irq, host);
        }
    }

    if (mmc) {
        mmc_free_host(mmc);
    }

    return;
}

static s32 hi_mci_hw_init(struct platform_device *pdev)
{
    struct mmc_host *mmc = NULL;
    struct himci_host *host = NULL;
    s32 ret;

    /* 软复位控制器和配置相位 */
    hi_mci_soft_reset();

    /* 配置LP分频系数 */
    hi_mci_lp_clk_div_config();

    /* 配置地址扩展 */
    hi_mci_haddr_extend_config();

    mmc = mmc_alloc_host(sizeof(struct himci_host), &pdev->dev);
    if (!mmc) {
        LOG(LOG_ERROR, "no mem for hi mci host controller");
        ret = -ENOMEM;
        goto out;
    }

    hi_mci_mmc_init(mmc);

    host = (struct himci_host *)mmc_priv(mmc);
    host->irq = -1;
    ret = hi_mci_host_init(pdev, host, mmc);
    if (ret) {
        LOG(LOG_ERROR, "himci host init failed");
        goto out;
    }

    ret = mmc_add_host(mmc);
    if (ret) {
        LOG(LOG_ERROR, "cannot add mmc host");
        goto out;
    }
    platform_set_drvdata(pdev, mmc);

    hi_mci_timer_init(host);

    return 0;
out:
    hi_mci_init_err_handle(pdev, host, mmc);
    return ret;
}

static s32 hi_mci_remove(struct platform_device *pdev)
{
    struct mmc_host *mmc = NULL;
    struct himci_host *host = NULL;

    mmc = (struct mmc_host *)platform_get_drvdata(pdev);
    if (mmc) {
        mmc_remove_host(mmc);
        host = (struct himci_host *)mmc_priv(mmc);
        if (host) {
            (void)del_timer_sync(&host->timer);
            hi_mci_ctrl_power(host, POWER_OFF);
            hi_mci_control_cclk(host, DISABLE);
            dma_free_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE,
                              host->dma_vaddr, host->dma_paddr);
            free_irq((u32)host->irq, host);
        }
        mmc_free_host(mmc);
    }

    platform_set_drvdata(pdev, NULL);

    return 0;
}

static void hi_mci_shutdown(struct platform_device *pdev)
{
    return;
}

#ifdef CONFIG_PM
static s32 hi_mci_suspend(struct platform_device *dev, pm_message_t state)
{
    struct mmc_host *mmc = (struct mmc_host *)platform_get_drvdata(dev);
    struct himci_host *host = NULL;
    s32 ret = 0;

    if (mmc) {
        host = (struct himci_host *)mmc_priv(mmc);
        (void)del_timer_sync(&host->timer);
    }

    return ret;
}

static s32 hi_mci_resume(struct platform_device *dev)
{
    struct mmc_host *mmc = (struct mmc_host *)platform_get_drvdata(dev);
    struct himci_host *host = NULL;
    ulong flags;

    if (mmc) {
        host = (struct himci_host *)mmc_priv(mmc);
        /* enable mmc clk */
        /* enable card */
        spin_lock_irqsave(&host->card_lock, flags);
        hi_mci_init_card(host);
        spin_unlock_irqrestore(&host->card_lock, flags);
        add_timer(&host->timer);
    }

    return 0;
}
#endif

/* 文件操作结构体 */
static const struct file_operations g_sdio_fops = {
    .owner = THIS_MODULE,
};

static s32 hi_mci_probe(struct platform_device *pdev)
{
    struct himci_host *host = NULL;
    struct mmc_host *mmc = NULL;
    s32 ret;

    ret = hi_mci_hw_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "hicmi hw init err!");
        return ret;
    }

    mmc = (struct mmc_host *)platform_get_drvdata(pdev);
    host = (struct himci_host *)mmc_priv(mmc);

    host->mmc_dev = (cdev_st *)devm_kzalloc(&pdev->dev, sizeof(cdev_st), GFP_KERNEL);
    if (host->mmc_dev == NULL) {
        hi_mci_remove(pdev);
        LOG(LOG_ERROR, "malloc mmc_dev failed!");
        return -ENOMEM;
    }

    ret = comm_init_dev(host->mmc_dev, &g_sdio_fops, DEV_SDIO_NAME);
    if (ret) {
        LOG(LOG_ERROR, "comm_init_dev err");
        hi_mci_remove(pdev);
    }

    return ret;
}

static s32 hi_mci_cdev_remove(struct platform_device *pdev)
{
    struct himci_host *host = NULL;
    struct mmc_host *mmc = NULL;

    mmc = (struct mmc_host *)platform_get_drvdata(pdev);
    if (mmc) {
        host = (struct himci_host *)mmc_priv(mmc);
        /* 字符设备清除 */
        if (host->mmc_dev) {
            comm_cleanup_dev(host->mmc_dev);
        }
    }

    return hi_mci_remove(pdev);
}

static const struct of_device_id g_hi_mci_of_match[] = {
    { .compatible = "hisilicon, hisi-sdio" }, {}
};

static struct platform_driver g_hi_mci_driver = {
    .probe = hi_mci_probe,
    .remove = hi_mci_cdev_remove,
    .shutdown = hi_mci_shutdown,
#ifdef CONFIG_PM
    .suspend = hi_mci_suspend,
    .resume = hi_mci_resume,
#endif
    .driver = {
    .name = "hi_sdio",
    .of_match_table = g_hi_mci_of_match,
    },
};

module_platform_driver(g_hi_mci_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("MMC/SD driver for the Hisilicon MMC/SD Host Controller");