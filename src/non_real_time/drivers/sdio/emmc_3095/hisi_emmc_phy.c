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
#include "hisi_emmc_init.h"
#include "hisi_emmc_phy.h"

static s32 hisi_mmc_phy_zq_cal(struct mmc_host_priv_info *host)
{
    u32 count = 0;
    u32 reg_val;

    reg_val = phy_readl(host, HISI_PHY_IMPCTRL);
    reg_val &= ~(IMPCTRL_ZCOM_RSP_DLY_MASK);
    /* zcom_rsp_dly set as d'60 */
    reg_val |= ZCOMP_RSP_DLY;
    phy_writel(host, reg_val, HISI_PHY_IMPCTRL);

    reg_val = phy_readl(host, HISI_PHY_PHYINITCTRL);
    /* zcal_en set 1 to start impedance cal */
    reg_val |= ZCAL_EN;
    /* disable delay measuremnt to wait zq calc ready */
    reg_val &= ~DLYMEAS_EN;
    /* int_en & zcal_en all set to 1 */
    reg_val |= INIT_EN;
    phy_writel(host, reg_val, HISI_PHY_PHYINITCTRL);

    do {
        if (count > WAIT_DONE_MAX_TIMES) { /*  delay total 3000us */
            hisi_mmc_pr_err("Phy init en timeout, stat: 0x%x imp_status: 0x%x\n",
                            phy_readl(host, HISI_PHY_PHYINITSTAT), phy_readl(host, HISI_PHY_IMPSTATUS));
            return -ETIMEDOUT;
        }
        udelay(MMC_DELAY_100US);
        count++;
        reg_val = phy_readl(host, HISI_PHY_PHYINITCTRL);
    } while (reg_val & INIT_EN);

    return 0;
}

s32 hisi_mmc_phy_init(struct mmc_host_priv_info *host)
{
    u32 reg_val;

    /* 关闭bist时钟 */
    reg_val = phy_readl(host, HISI_PHY_PHYINITCTRL);
    reg_val |= BIST_CLK;
    phy_writel(host, reg_val, HISI_PHY_PHYINITCTRL);

    udelay(MMC_DELAY_100US);

    /* 关闭 data enable delay */
    phy_writel(host, 0, HISI_PHY_DATENA_DLY);

    /* pad置为上拉状态，strb下拉，cmd/data上拉 */
    reg_val = PUPD_EN_DATA | PUPD_EN_STROBE | PUPD_EN_CMD | PULLUP_DATA | PULLUP_CMD;
    phy_writel(host, reg_val, HISI_PHY_IOCTL_PUPD);

    /* RONSEL设置101，对应输出阻抗33欧 */
    reg_val = phy_readl(host, HISI_PHY_IOCTL_OD_RONSEL_2);
    reg_val |= EMMC_RONSEL_2;
    phy_writel(host, reg_val, HISI_PHY_IOCTL_OD_RONSEL_2);

    reg_val = phy_readl(host, HISI_PHY_IOCTL_RONSEL_1_0);
    reg_val |= EMMC_RONSEL_2;
    phy_writel(host, reg_val, HISI_PHY_IOCTL_RONSEL_1_0);

    /* enable phy input output */
    reg_val = phy_readl(host, HISI_PHY_IOCTL_IOE);
    reg_val |= DA_EMMC_IE | DA_EMMC_E;
    phy_writel(host, reg_val, HISI_PHY_IOCTL_IOE);

    /* 卡关时钟 */
    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val &= ~MMC_SD_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    /* 配置phy tx时钟取反 */
    reg_val = phy_readl(host, HISI_PHY_DLY_CTL1);
    reg_val |= INV_TX_CLK;
    phy_writel(host, reg_val, HISI_PHY_DLY_CTL1);

    /* 卡开时钟 */
    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val |= MMC_SD_CLK_EN;
    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);

    /* do ZQ Calibration and so on, to be finish */
    return hisi_mmc_phy_zq_cal(host);
}

static void hisi_mmc_start_tuning(struct mmc_host_priv_info *host)
{
    u32 reg_val;

    reg_val = himci_readl(host, HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val |= EMMC_CTRL_EXEC_TUNING;
    reg_val &= ~EMMC_CTRL_TUNED_CLK;
    himci_writel(host, reg_val, HISI_MCI_AUTO_CMD_ERR_STS);

    reg_val = himci_readl(host, HISI_MCI_INT_STATUS_EN);
    reg_val |= EMMC_INT_STATUS_READ_READY;
    himci_writel(host, reg_val, HISI_MCI_INT_STATUS_EN);
}

static void hisi_mmc_wait_tuning_complete(struct mmc_host_priv_info *host)
{
    ulong timeout = jiffies + msecs_to_jiffies(MAX_WAIT_TUNING_TRANSFER_COM_CNT);

    do {
        if (himci_readl(host, HISI_MCI_INT_ERR_STATUS) & MMC_INT_BUF_RD_READY) {
            himci_writel(host, MMC_INT_BUF_RD_READY, HISI_MCI_INT_ERR_STATUS);
            return;
        }
        schedule();
    } while (time_before(jiffies, timeout));

    hisi_mmc_pr_err("mmc wait buf ready timeout");

    return;
}

static void hisi_mmc_send_hwtuning_cmd(struct mmc_host_priv_info *host, u32 opcode)
{
    u32 cmdr = 0;

    hisi_mmc_wait_card_idle(host);

    if (host->mmc->ios.bus_width == MMC_BUS_WIDTH_8) {
        himci_writel(host, MMC_TRANSFER_BLK_SIZE(TUNING_BLOCK_SIZE_128) | MMC_TUNING_ONE_BLOCK, HISI_MCI_SDMA_BLK_SIZE);
    } else {
        himci_writel(host, MMC_TRANSFER_BLK_SIZE(TUNING_BLOCK_SIZE_64) | MMC_TUNING_ONE_BLOCK, HISI_MCI_SDMA_BLK_SIZE);
    }

    cmdr |= (MMC_CMD_INDEX_CHECK_EN | MMC_CMD_CRC_CHECK_EN) | MMC_RSP_TYPE(RSP_LEN_48) |
            MMC_DATA_PRESENT_SEL | MMC_TRANSFER_DIRECTION | MMC_CMD_INDEX(opcode);
    cmdr &= MMC_AUTO_CMD_DIS;

    himci_writel(host, 0, HISI_MCI_CMD_ARG);
    himci_writel(host, cmdr, HISI_MCI_CMD_TX_MODE);

    hisi_mmc_wait_tuning_complete(host);
}

static void hisi_mmc_reset_tuning(struct mmc_host_priv_info *host)
{
    u32 reg_val;
    reg_val = himci_readl(host, HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val &= ~EMMC_CTRL_EXEC_TUNING;
    reg_val &= ~EMMC_CTRL_TUNED_CLK;
    himci_writel(host, reg_val, HISI_MCI_AUTO_CMD_ERR_STS);
}

static s32 hisi_mmc_execute_hwtuning(struct mmc_host_priv_info *host, u32 opcode)
{
    u32 reg_val;
    s32 i;

    for (i = 0; i < MAX_TUNING_LOOP; i++) {
        hisi_mmc_disable_clk(host);
        hisi_mmc_enable_clk(host);
        hisi_mmc_send_hwtuning_cmd(host, opcode);

        reg_val = himci_readl(host, HISI_MCI_AUTO_CMD_ERR_STS);
        if ((reg_val & EMMC_CTRL_EXEC_TUNING) == 0) {
            if (reg_val & EMMC_CTRL_TUNED_CLK) {
                return 0;
            }

            hisi_mmc_pr_err("%s: Tuning failed, falling back to fixed sampling clock", mmc_hostname(host->mmc));
            hisi_mmc_reset_tuning(host);
            return -EAGAIN;
        }
    }

    return -EIO;
}

bool hisi_mmc_get_hw_lock(void)
{
    u32 retry_num = MMC_GET_HW_LOCK_RETRY_COUNT;
    s32 ret;

    do {
        ret = hw_acquire_hard_lock(EMMC_CTLR_LOCK_ID);
        if (!ret) {
            return true;
        }
        msleep(1);
    } while (retry_num--);

    return false;
}

s32 hisi_mmc_hs200_tuning(struct mmc_host *mmc, u32 opcode)
{
    struct mmc_host_priv_info *host = mmc_priv(mmc);
    u32 val = 0;
    s32 ret;

    if (!hisi_mmc_get_hw_lock()) {
        hisi_mmc_pr_err("get hard lock failed");
        return -EBUSY;
    }

    /* dly2tuning 需要关闭dly2的软件控制 */
    val = phy_readl(host, HISI_PHY_DLY_CTL2);
    val &= ~(DLY_2_SWCTL_EN | DLY_2_SWCLK_EN);
    phy_writel(host, val, HISI_PHY_DLY_CTL2);

    hisi_mmc_start_tuning(host);
    ret = hisi_mmc_execute_hwtuning(host, opcode);
    hisi_mmc_disable_clk(host);
    hisi_mmc_enable_clk(host);

    if (ret) {
        hisi_mmc_pr_err("hw tuning fail! err = %d", ret);
        hw_release_hard_lock(EMMC_CTLR_LOCK_ID);
        UPDATE_EMMC_ERR_STAT(host, tuning_err);

        return ret;
    }

    /* 硬件tuning成功, 打印tuning得到的最佳相位点 */
    hisi_mmc_pr_info("hw tuning success!  best_phase = %u", himci_readl(host, HISI_MCI_TUNING_RESULT));
    hw_release_hard_lock(EMMC_CTLR_LOCK_ID);

    return 0;
}

static void hisi_mmc_set_sample_async(struct mmc_host_priv_info *host)
{
    u32 reg_val = 0;

    hisi_mmc_disable_clk(host);

    reg_val = himci_readl(host, HISI_MCI_CRG_CTRL_0);  /* 采用异步模式 */
    reg_val |= (MMC_PHY_ASYNC | SDMMC_CLK_DIV);
    himci_writel(host, reg_val, HISI_MCI_CRG_CTRL_0);

    lp_subsys_reg_read(LPSC_EMMC_CTRL, &reg_val);  /* 时钟经过delay2 */
    reg_val |= MMC_SAMPLE_CCLK_SEL;
    lp_subsys_reg_write(LPSC_EMMC_CTRL, reg_val);

    reg_val = himci_readl(host, HISI_MCI_TIMING_CTRL_0); /* 异步模式超时响应计数器 */
    reg_val &= ~MMC_CFG_RESP_CNT;
    reg_val |= MMC_CFG_RESP_SYNC;
    himci_writel(host, reg_val, HISI_MCI_TIMING_CTRL_0);

    hisi_mmc_enable_clk(host);
}

static void hisi_mmc_set_hs400_dly2(struct mmc_host_priv_info *host)
{
    u32 reg_val = 0;
    u32 val = 0;
    u32 dly2;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO2_OFFSET_ADDR, &val);
    dly2 = ((val & MMC_DLY2_BIT_MASK) >> MMC_DLY2_BIT_OFFSET);

    reg_val = phy_readl(host, HISI_PHY_DLY_CTL2);
    reg_val &= ~(DLY_2_CODE_MASK << DLY_2_CODE_SHIFT);
    reg_val |= ((DLY_2_CODE_MASK & dly2) << DLY_2_CODE_SHIFT);
    reg_val |= (DLY_2_SWCTL_EN | DLY_2_SWCLK_EN);
    phy_writel(host, reg_val, HISI_PHY_DLY_CTL2);

    hisi_mmc_pr_info("delaymeas_dly2 val: 0x%x", dly2);
}

static void hisi_mmc_set_hs400_dly1(struct mmc_host_priv_info *host)
{
    u32 reg_val = 0;
    u32 dly1;
    u32 val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO2_OFFSET_ADDR, &val);
    dly1 = ((val & MMC_HS400_DLY1_BIT_MASK) >> MMC_HS400_DLY1_BIT_OFFSET);

    /* dly1_code */
    reg_val = phy_readl(host, HISI_PHY_DLY_CTL1);
    reg_val &= ~(DLY_1_CODE_MASK << DLY_1_CODE_SHIFT);
    reg_val |= ((DLY_1_CODE_MASK & dly1) << DLY_1_CODE_SHIFT);
    phy_writel(host, reg_val, HISI_PHY_DLY_CTL1);

    hisi_mmc_pr_info("hs400 delaymeas_dly1 val: 0x%x", dly1);
}

static void hisi_mmc_set_hs400_dly3(struct mmc_host_priv_info *host)
{
    u32 reg_val = 0;
    u32 val = 0;
    u32 dly3;

    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO2_OFFSET_ADDR, &val);
    dly3 = ((val & MMC_HS400_DLY3_BIT_MASK) >> MMC_HS400_DLY3_BIT_OFFSET);

    reg_val = phy_readl(host, HISI_PHY_DLY_CTL1);
    reg_val &= ~(DLY_3_CODE_MASK << DLY_3_CODE_SHIFT);

    reg_val |= ((DLY_3_CODE_MASK & dly3) << DLY_3_CODE_SHIFT);
    phy_writel(host, reg_val, HISI_PHY_DLY_CTL1);

    hisi_mmc_pr_info("hs400 delaymeas_dly3 val: 0x%x", dly3);
}

static void hisi_mmc_config_phy_delay_ctl(struct mmc_host_priv_info *host, u32 timing)
{
    u32 delaymeas_code;
    u32 reg_val = 0;
    u32 delay1 = 0;
    u32 delay2 = 0;
    u32 delay3 = 0;

    reg_val = phy_readl(host, HISI_PHY_DLY_CTL);
    delaymeas_code = reg_val & DLY_CODE_1T_MASK;
    hisi_mmc_pr_info("delaymeas_code_r: 0x%x", delaymeas_code);

    /* 若为sfc启动，MMC_SAVE_DLY_DONE标志不会置位 */
    sysctrl_reg_read(SYSCTRL_CSR_A55_ASSERT_INFO0_OFFSET_ADDR, &reg_val);
    if (reg_val & MMC_SAVE_DLY_DONE) {
        if (timing == MMC_TIMING_MMC_HS200) {
            hisi_mmc_set_hs400_dly1(host);
            hisi_mmc_set_hs400_dly2(host);
            hisi_mmc_set_hs400_dly3(host);
        }

        return;
    }

    /* dly1_code */
    reg_val = phy_readl(host, HISI_PHY_DLY_CTL1);
    reg_val &= ~(DLY_1_CODE_MASK << DLY_1_CODE_SHIFT);

    if (timing == MMC_TIMING_MMC_HS200 || timing == MMC_TIMING_MMC_HS400) {
        delay1 = delaymeas_code / 8; /* HS200/HS400 set tx_clk as 1/8T */
    } else if (timing == MMC_TIMING_MMC_DDR52) {
        delay1 = delaymeas_code / 2; /* DDR52 1/2T 采用1/2T测量 最终即1/4T */
    }

    reg_val |= ((DLY_1_CODE_MASK & delay1) << DLY_1_CODE_SHIFT);
    phy_writel(host, reg_val, HISI_PHY_DLY_CTL1);

    /* DDR52 不做tuning需要配置delay2 ，hs200和hs400做tuning不需要配置delay2 */
    if (timing == MMC_TIMING_MMC_DDR52) {
        reg_val = phy_readl(host, HISI_PHY_DLY_CTL2);
        reg_val &= ~(DLY_2_CODE_MASK << DLY_2_CODE_SHIFT);
        delay2 = delaymeas_code / 2; /* DDR52 1/2T 采用1/2T测量 最终即1/4T */
        reg_val |= ((DLY_2_CODE_MASK & delay2) << DLY_2_CODE_SHIFT);
        phy_writel(host, reg_val, HISI_PHY_DLY_CTL2);
    } else if (timing == MMC_TIMING_MMC_HS400) {
        /* HS400 还需要配置delay3 */
        reg_val = phy_readl(host, HISI_PHY_DLY_CTL1);
        reg_val &= ~(DLY_3_CODE_MASK << DLY_3_CODE_SHIFT);
        delay3 = delaymeas_code / 4; /* HS400 set dly3 as 1/4T */
        reg_val |= ((DLY_3_CODE_MASK & delay3) << DLY_3_CODE_SHIFT);
        phy_writel(host, reg_val, HISI_PHY_DLY_CTL1);
    }
}

s32 hisi_mmc_phy_delay_measure(struct mmc_host_priv_info *host, u32 timing)
{
    u32 count = 0;
    u32 reg_val;

    if (timing != MMC_TIMING_MMC_DDR52 && timing != MMC_TIMING_MMC_HS200 &&
        timing != MMC_TIMING_MMC_HS400) {
        return 0;
    }

    hisi_mmc_set_sample_async(host);

    /* dly2 tuning时需要measure值 */
    reg_val = phy_readl(host, HISI_PHY_PHYCTRL2);

    if (timing == MMC_TIMING_MMC_DDR52) {
        reg_val &= ~PHY_DLYMEAS_1T_SEL; /* ddr52 采用1/2T测量 */
    } else {
        reg_val |= PHY_DLYMEAS_1T_SEL;
    }
    /* phy_dlymeas_update on */
    reg_val |= PHY_DLYMEAS_UPDATE;
    phy_writel(host, reg_val, HISI_PHY_PHYCTRL2);

    reg_val = phy_readl(host, HISI_PHY_PHYINITCTRL);
    reg_val &= ~ZCAL_EN;
    reg_val |= (INIT_EN | DLYMEAS_EN);
    phy_writel(host, reg_val, HISI_PHY_PHYINITCTRL);

    do {
        if (count > WAIT_DONE_MAX_TIMES) { /* delay total 3000us */
            UPDATE_EMMC_ERR_STAT(host, measure_done_err);
            hisi_mmc_pr_err("wait for delay measurement done timeout");
            return -ETIMEDOUT;
        }
        udelay(MMC_DELAY_100US);
        count++;
        reg_val = phy_readl(host, HISI_PHY_PHYINITCTRL);
    } while (reg_val & INIT_EN);

    hisi_mmc_config_phy_delay_ctl(host, timing);

    reg_val = phy_readl(host, HISI_PHY_PHYCTRL2);
    /* phy_dlymeas_update off at dlymeas_done */
    reg_val &= ~PHY_DLYMEAS_UPDATE;
    phy_writel(host, reg_val, HISI_PHY_PHYCTRL2);

    return 0;
}
