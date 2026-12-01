// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/freezer.h>
#include <linux/mm.h>
#include <linux/mmc/mmc.h>
#include <linux/mmc/card.h>
#include <linux/module.h>
#include <linux/spinlock_types.h>
#include <linux/uaccess.h>
#include <linux/../../drivers/mmc/core/mmc_ops.h>
#include "comm_knl_api.h"
#include "hwlock_com_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "hisi_emmc_ops.h"
#include "hisi_emmc_phy.h"
#include "hisi_emmc_api.h"
#include "hisi_emmc_init.h"

#define HISI_MMC_DMA_WIDTH_64BIT 64

void hisi_mmc_power_on(struct mmc_host_priv_info *host, bool power_on)
{
    u32 reg_val;

    /* 通过该寄存器进行配置power on */
    reg_val = himci_readl(host, HISI_MCI_CTR_BLK_GAP);
    if (power_on) {
        reg_val |= MMC_SD_BUS_POWER;
    } else {
        reg_val &= ~MMC_SD_BUS_POWER;
    }
    himci_writel(host, reg_val, HISI_MCI_CTR_BLK_GAP);
}

void hisi_mmc_enable_clk(struct mmc_host_priv_info *host)
{
    ulong timeout = jiffies + msecs_to_jiffies(3000);
    u32 reg_val;

    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val |= MMC_INTER_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    /* 等待interbal clock stable置1 */
    while (!(himci_readl(host, HISI_MCI_CLK_CTRL) & MMC_INTER_CLK_STABLE)) {
        if (time_after(jiffies, timeout)) {
            hisi_mmc_pr_err("mmc wait internal clock stable 1 timeout");
            break;
        }
        schedule();
    }

    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val |= MMC_SD_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);
}

void hisi_mmc_disable_clk(struct mmc_host_priv_info *host)
{
    ulong timeout = jiffies + msecs_to_jiffies(3000);
    u32 reg_val;

    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val &= ~MMC_SD_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    reg_val &= ~MMC_INTER_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    /* 等待interbal clock stable置0 */
    while (himci_readl(host, HISI_MCI_CLK_CTRL) & MMC_INTER_CLK_STABLE) {
        if (time_after(jiffies, timeout)) {
            hisi_mmc_pr_err("mmc wait internal clock stable 0 timeout");
            break;
        }
        schedule();
    }
}

void hisi_mmc_init_controller(struct mmc_host_priv_info *host)
{
    u32 reg_val;

    /* 选择DMA模式和电压类型 */
    reg_val = MMC_DMA_SELECT(ADMA2_64_SUPPORT) | MMC_SD_BUS_VOLTAGE(0x5);
    /* MMC进行power on */
    reg_val |= MMC_SD_BUS_POWER | MMC_HIGH_SPEED_ENABLE;
    himci_writel(host, reg_val, HISI_MCI_CTR_BLK_GAP);

    /* 配置分频比 */
    reg_val = MMC_CLK_DIV(0) | MMC_CLK_DLY_DRV(0x7) | MMC_CLK_DLY_SAMPLE(1);

    himci_writel(host, reg_val, HISI_MCI_CRG_CTRL_0);

    /* 配置分频寄存器div2 */
    reg_val = MMC_SDCLK_FREQ_LOWER(1);
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    reg_val |= MMC_DATA_TIMEOUT_CNT(MMC_DATA_TIMEOUT_COUNTER);
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    hisi_mmc_enable_clk(host);

    /* 软件强制开始门控 */
    reg_val = himci_readl(host, HISI_MCI_CRG_CTRL_1);
    reg_val |= (0xff << 0x8);
    himci_writel(host, reg_val, HISI_MCI_CRG_CTRL_1);

    himci_writel(host, HISI_EMMC_TIMING, HISI_MCI_TIMING_CTRL_0);

    /* 同步模式时钟不经过delay2 */
    lp_subsys_reg_read(LPSC_EMMC_CTRL, &reg_val);
    reg_val &= ~MMC_SAMPLE_CCLK_SEL;
    lp_subsys_reg_write(LPSC_EMMC_CTRL, reg_val);

    /* 中断enbale */
    himci_writel(host, MMC_INT_ALL, HISI_MCI_INT_STATUS_EN);

    /* 开启数据完成中断上报 */
    himci_writel(host, MMC_INT_TRANSFER_COM, HISI_MCI_INT_SIGNAL_EN);

    /* 中断清理 */
    himci_writel(host, MMC_INT_ALL, HISI_MCI_INT_ERR_STATUS);
}

static irqreturn_t hisi_mmc_irq_handler(s32 irq, void *dev_id)
{
    struct mmc_host_priv_info *host = (struct mmc_host_priv_info *)dev_id;
    u32 status;
    s32 ret;

    ret = hw_query_lock_status(EMMC_CTLR_LOCK_ID);
    if (ret != A55_LOCKED) {
        return IRQ_HANDLED;
    }

    ret = hw_acquire_hard_lock(EMMC_CTLR_LOCK_ID);
    if (ret != 0) {
        return IRQ_HANDLED;
    }

    spin_lock(&host->lock);
    status = himci_readl(host, HISI_MCI_INT_ERR_STATUS);
    if (status & MMC_INT_TRANSFER_COM) {
        himci_writel(host, MMC_INT_TRANSFER_COM, HISI_MCI_INT_ERR_STATUS);
        host->flag |= BIT(MMC_DTO_BIT);
        wake_up(&host->dto_wait);
    }

    spin_unlock(&host->lock);
    hw_release_hard_lock(EMMC_CTLR_LOCK_ID);

    return IRQ_HANDLED;
}

static void hisi_mmc_shutdown(struct platform_device *pdev)
{
    s32 ret;

    ret = hw_query_lock_status(EMMC_CTLR_LOCK_ID);
    if (ret == A55_LOCKED) {
        hw_release_hard_lock(EMMC_CTLR_LOCK_ID);
    }
}

const struct file_operations mmc_fops = {.owner = THIS_MODULE, .unlocked_ioctl = hisi_mmc_ioctl};
void hisi_mmc_reset_whole_hw(struct mmc_host_priv_info *host)
{
    hisi_mmc_disable_clk(host);
    lp_subsys_reg_write(LPSC_SRST_REQ3, MMC_SRST_REQ_HF | MMC_SRST_REQ_BUS);
    /* 延时100us */
    udelay(100);

    lp_subsys_reg_write(LPSC_RESET_DREQ3, MMC_SRST_DREQ_HF | MMC_SRST_DREQ_BUS);
    hisi_mmc_enable_clk(host);

    return;
}

static void hisi_mmc_init(struct mmc_host *mmc)
{
    mmc->ops = hisi_emmc_get_ops();
    mmc->f_min = MMC_CLK_MIN;
    mmc->f_max = MMC_CLK_MAX;
    mmc->max_segs = MMC_MAX_SEGMENTS;
    mmc->max_blk_size = MMC_MAX_BLOCK_SIZE;
    mmc->max_blk_count = MMC_MAX_BLOCK_COUNT;
    mmc->max_req_size = mmc->max_blk_count * mmc->max_blk_size;
    mmc->ocr_avail = MMC_VDD_32_33 | MMC_VDD_33_34;
    mmc->caps |= MMC_CAP_4_BIT_DATA | MMC_CAP_8_BIT_DATA | MMC_CAP_MMC_HIGHSPEED | MMC_CAP_HW_RESET;
    mmc->caps2 |= MMC_CAP2_NO_SDIO | MMC_CAP2_NO_SD | MMC_CAP2_HS200_1_8V_SDR | MMC_CAP2_HS400_1_8V;
}

static s32 hisi_mmc_host_init_resources(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    /* 映射主寄存器区域 */
    host->base = devm_platform_ioremap_resource(pdev, 0);
    if (IS_ERR(host->base)) {
        hisi_mmc_pr_err("host base ioremap failed");
        return PTR_ERR(host->base);
    }

    /* 映射PHY寄存器区域 */
    host->phy_base = devm_platform_ioremap_resource(pdev, 1);
    if (IS_ERR(host->phy_base)) {
        hisi_mmc_pr_err("host phy base ioremap failed");
        return PTR_ERR(host->phy_base);
    }

    return 0;
}

static s32 hisi_mmc_host_init_dma(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    s32 ret;

    /* 配置DMA掩码 */
    ret = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(HISI_MMC_DMA_WIDTH_64BIT));
    if (ret) {
        hisi_mmc_pr_err("hisi emmc set mask and coherent failed, ret(%d)", ret);
        return ret;
    }

    /* 分配DMA缓冲区 */
    host->dma_vaddr = dma_alloc_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE, &host->dma_paddr, GFP_KERNEL);
    if (!host->dma_vaddr) {
        hisi_mmc_pr_err("alloc dma vaddr failed");
        return -ENOMEM;
    }

    return 0;
}

static s32 hisi_mmc_host_init_hardware(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    /* 初始化硬件状态 */
    host->irq = -1;
    host->write_total_time = jiffies;
    spin_lock_init(&host->lock);
    mutex_init(&host->mmc_stat_lock);

    /* 重置硬件 */
    hisi_mmc_reset_whole_hw(host);

    /* 初始化PHY */
    (void)hisi_mmc_phy_init(host);

    /* 配置LP分频 */
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_CRG_DIV_CTRL_OFFSET_ADDR,
                             LPSC_CRG_EMMC_DIV_CTRL1_MASK, LPSC_CRG_EMMC_CLK_DIV_CMT);

    /* 初始化控制器 */
    hisi_mmc_init_controller(host);

    return 0;
}

static s32 hisi_mmc_host_init_irq(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    s32 irq, ret;

    /* 获取中断号 */
    irq = platform_get_irq(pdev, 0);
    if (irq < 0) {
        hisi_mmc_pr_err("get irq failed");
        return -EFAULT;
    }

    /* 初始化等待队列 */
    init_waitqueue_head(&host->dto_wait);
    (void)memset_s(&host->stat, sizeof(struct mmc_error_statistics), 0, sizeof(struct mmc_error_statistics));

    /* 注册中断处理程序 */
    ret = request_irq(irq, hisi_mmc_irq_handler, 0, pdev->name, host);
    if (ret) {
        hisi_mmc_pr_err("request irq failed");
        return ret;
    }

    host->irq = irq;
    return 0;
}

static s32 hisi_mmc_host_register_device(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    s32 ret;

    /* 配置misc设备 */
    host->miscdev.minor = MISC_DYNAMIC_MINOR;
    host->miscdev.name = DEV_MMC_NAME;
    host->miscdev.fops = &mmc_fops;
    host->miscdev.parent = &pdev->dev;

    /* 注册设备 */
    ret = misc_register(&host->miscdev);
    if (ret) {
        hisi_mmc_pr_err("register misc dev failed");
        return ret;
    }

    return 0;
}

static void hisi_mmc_host_cleanup(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    /* 释放中断 */
    if (host->irq != -1) {
        free_irq((u32)host->irq, host);
        host->irq = -1;
    }

    /* 释放DMA资源 */
    if (host->dma_vaddr) {
        dma_free_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE, host->dma_vaddr, host->dma_paddr);
        host->dma_vaddr = NULL;
    }
}

static s32 hisi_mmc_host_init(struct platform_device *pdev, struct mmc_host_priv_info *host)
{
    s32 ret;

    /* 1. 初始化资源 */
    ret = hisi_mmc_host_init_resources(pdev, host);
    if (ret) {
        goto cleanup;
    }

    /* 2. 初始化DMA */
    ret = hisi_mmc_host_init_dma(pdev, host);
    if (ret) {
        goto cleanup;
    }

    /* 3. 初始化硬件 */
    ret = hisi_mmc_host_init_hardware(pdev, host);
    if (ret) {
        goto cleanup;
    }

    /* 4. 初始化中断 */
    ret = hisi_mmc_host_init_irq(pdev, host);
    if (ret) {
        goto cleanup;
    }

    /* 5. 注册设备 */
    ret = hisi_mmc_host_register_device(pdev, host);
    if (ret) {
        goto cleanup;
    }

    return 0;

cleanup:
    hisi_mmc_host_cleanup(pdev, host);
    return ret;
}

static void hisi_remove_proc(struct mmc_host_priv_info *host)
{
    if (host->mmc_proc.file) {
        remove_proc_entry(PROC_NAME_MMC_PROTECT_FLAG, host->mmc_proc.root_dir);
        host->mmc_proc.file = NULL;
    }

    if (host->mmc_proc.root_dir) {
        remove_proc_entry(PROC_NAME_MMC_NAME_KER, NULL);
        host->mmc_proc.root_dir = NULL;
    }

    return;
}

static s32 proc_mmc_protect_file_ops_show(struct seq_file *m, void *v)
{
    u32 protect_flag = 0;
    u32 val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO0_OFFSET_ADDR, &val);
    if (val & MMC_PROTECT_MASK) {
        protect_flag = 1;
    }

    seq_printf(m, "%u\n", protect_flag);

    return 0;
}

static s32 proc_mmc_protect_file_ops_open(struct inode *inodes, struct file *files)
{
    return single_open(files, proc_mmc_protect_file_ops_show, NULL);
}

static s32 hisi_mmc_proc_init(struct mmc_host_priv_info *host)
{
    host->mmc_proc.ops.proc_open = proc_mmc_protect_file_ops_open;
    host->mmc_proc.ops.proc_release = single_release;
    host->mmc_proc.ops.proc_read = seq_read;
    host->mmc_proc.root_dir = proc_mkdir(PROC_NAME_MMC_NAME_KER, NULL);
    if (!host->mmc_proc.root_dir) {
        hisi_mmc_pr_err("proc mkdir failed.");
        return -ENOMEM;
    }

    host->mmc_proc.file = proc_create(PROC_NAME_MMC_PROTECT_FLAG, PROC_FILE_MODE,
                                      host->mmc_proc.root_dir, &host->mmc_proc.ops);
    if (!host->mmc_proc.file) {
        hisi_mmc_pr_err("proc create failed.");
        goto proc_exit;
    }

    return 0;

proc_exit:
    remove_proc_entry(PROC_NAME_MMC_NAME_KER, NULL);
    host->mmc_proc.root_dir = NULL;

    return -ENOMEM;
}

static void hisi_mmc_host_deinit(struct platform_device *pdev, struct mmc_host_priv_info *host, struct mmc_host *mmc)
{
    misc_deregister(&host->miscdev);
    free_irq((u32)host->irq, host);
    dma_free_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE, host->dma_vaddr, host->dma_paddr);
}

static s32 hisi_mmc_probe(struct platform_device *pdev)
{
    struct mmc_host_priv_info *host;
    struct mmc_host *mmc;
    s32 ret;

    mmc = mmc_alloc_host(sizeof(struct mmc_host_priv_info), &pdev->dev);
    if (!mmc) {
        hisi_mmc_pr_err("mmc alloc host failed");
        return -ENOMEM;
    }

    hisi_mmc_init(mmc);
    host = mmc_priv(mmc);
    ret = hisi_mmc_host_init(pdev, host);
    if (ret) {
        hisi_mmc_pr_err("mmc host init failed");
        goto free_host;
    }

    host->mmc = mmc;
    platform_set_drvdata(pdev, mmc);

    ret = mmc_add_host(mmc);
    if (ret) {
        hisi_mmc_pr_err("mmc add host failed");
        goto host_deinit;
    }

    ret = hisi_mmc_proc_init(host);
    if (ret) {
        hisi_mmc_pr_err("mmc proc init failed");
        goto proc_deinit;
    }

    return 0;

proc_deinit:
    mmc_remove_host(mmc);
host_deinit:
    hisi_mmc_host_deinit(pdev, host, mmc);
free_host:
    mmc_free_host(mmc);

    return ret;
}

static s32 hisi_mmc_remove(struct platform_device *pdev)
{
    struct mmc_host_priv_info *host;
    struct mmc_host *mmc;

    mmc = (struct mmc_host *)platform_get_drvdata(pdev);
    if (mmc) {
        mmc_remove_host(mmc);
        host = (struct mmc_host_priv_info *)mmc_priv(mmc);
        if (host) {
            misc_deregister(&host->miscdev);
            hisi_remove_proc(host);
            hisi_mmc_power_on(host, 0);
            hisi_mmc_disable_clk(host);
            dma_free_coherent(&pdev->dev, MMC_MAX_PAGE_COUNT * PAGE_SIZE, host->dma_vaddr, host->dma_paddr);
            free_irq((u32)host->irq, host);
        }
        mmc_free_host(mmc);
    }
    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id hisi_mmc_of_match[] = {
    {.compatible = "hisilicon, hisi-emmc"},
    {},
};

static struct platform_driver hisi_mmc_driver = {
    .probe = hisi_mmc_probe,
    .remove = hisi_mmc_remove,
    .shutdown = hisi_mmc_shutdown,
    .driver =
        {
            .name = "hisi_emmc",
            .of_match_table = hisi_mmc_of_match,
        },
};

module_platform_driver(hisi_mmc_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hisilicon EMMC driver");
