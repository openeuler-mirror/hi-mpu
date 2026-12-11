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
#include "hisi_emmc_init.h"
#include "hisi_emmc_phy.h"
#include "hisi_emmc_ops.h"

void hisi_mmc_wait_card_idle(struct mmc_host_priv_info *host)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(500); /* wait 500ms */

    while (himci_readl(host, HISI_MCI_PRESENT_STATE) & MMC_TRANSFER_CHECK_BIT) {
        if (time_after(jiffies, timeout)) {
            hisi_mmc_pr_err("Busy; trying anyway");
            UPDATE_EMMC_ERR_STAT(host, data_busy);
            break;
        }
        udelay(10); /* wait 10us */
    }

    return;
}

static void hisi_mmc_adma_write_desc(void **desc, dma_addr_t addr, u32 len, u32 cmd)
{
    struct sdhci_adma2_32_desc *dma_desc = *desc;

    dma_desc->cmd = cmd;
    dma_desc->len = ((len >= HISI_EMMC_DMA_SG_LEN) ? 0 : (u16)len);
    dma_desc->addr_lo = ADMA_ADDR_LO(addr);
    dma_desc->addr_hi = ADMA_ADDR_HI(addr);

    *desc += sizeof(struct sdhci_adma2_32_desc);
}

static s32 hisi_mmc_setup_data(struct mmc_host_priv_info *host, struct mmc_data *data)
{
    void *desc = host->dma_vaddr;
    struct scatterlist *sg;
    ulong sg_addr, flags;
    u32 sg_len, index;
    u32 sg_num;
    u32 val;

    if (data->flags & MMC_DATA_READ) {
        host->dma_dir = DMA_FROM_DEVICE;
    } else {
        spin_lock_irqsave(&host->lock, flags);
        host->write_total_bytes = host->write_total_bytes + (u64)data->blksz * data->blocks;
        spin_unlock_irqrestore(&host->lock, flags);
        host->dma_dir = DMA_TO_DEVICE;
    }

    sg_num = (u32)dma_map_sg(mmc_dev(host->mmc), data->sg, data->sg_len, host->dma_dir);
    if (!sg_num) {
        hisi_mmc_pr_err("dma map sg failed, sg_len: %u, dma_dir: %u", data->sg_len, host->dma_dir);
        UPDATE_EMMC_ERR_STAT(host, dma_map_sg_err);
        return -EIO;
    }

    for_each_sg(data->sg, sg, sg_num, index) {
        sg_addr = sg_dma_address(sg);
        sg_len = sg_dma_len(sg);
        while (sg_len >= HISI_EMMC_DMA_SG_LEN) {
            hisi_mmc_adma_write_desc(&desc, sg_addr, HISI_EMMC_DMA_SG_LEN,
                ADMA_DES_ACT(HISI_EMMC_TRAN) | ADMA_DES_VALID);
            sg_addr += HISI_EMMC_DMA_SG_LEN;
            sg_len -= HISI_EMMC_DMA_SG_LEN;
        }

        if (sg_len) {
            hisi_mmc_adma_write_desc(&desc, sg_addr, sg_len, ADMA_DES_ACT(HISI_EMMC_TRAN) | ADMA_DES_VALID);
        }
    }

    hisi_mmc_adma_write_desc(&desc, 0, 0, ADMA_DES_END | ADMA_DES_VALID);

    himci_writel(host, ADMA_ADDR_LO(host->dma_paddr), HISI_MCI_ADMA_ADDR_LOWER);
    himci_writel(host, ADMA_ADDR_HI(host->dma_paddr), HISI_MCI_ADMA_ADDR_UPPER);

    val = MMC_BLK_CNT(data->blocks) | MMC_TRANSFER_BLK_SIZE(data->blksz);
    himci_writel(host, val, HISI_MCI_SDMA_BLK_SIZE);

    return 0;
}

static void hisi_mmc_read_rsp_136(struct mmc_host_priv_info *host, struct mmc_command *cmd)
{
    u32 i, reg;

    for (i = 0; i < 4; i++) { /* 4个rsp word */
        reg = HISI_MCI_RSP_0 + (3 - i) * 4; /* 最大偏移为3个words，一个word有4个byte */
        cmd->resp[i] = himci_readl(host, reg);
    }

    /* CRC is stripped so we need to do some shifting */
    for (i = 0; i < 4; i++) {  /* 4个rsp word */
        cmd->resp[i] <<= 8; /* 左移8bit */
        if (i != 3) { /* 最大偏移为3个words */
            cmd->resp[i] |= cmd->resp[i + 1] >> 24; /* 右移24bit */
        }
    }
}

static void hisi_mmc_handle_cmd_done(struct mmc_host_priv_info *host, struct mmc_command *cmd, u32 status)
{
    if (cmd->flags & MMC_RSP_PRESENT) {
        if (cmd->flags & MMC_RSP_136) {
            hisi_mmc_read_rsp_136(host, cmd);
        } else {
            cmd->resp[0] = himci_readl(host, HISI_MCI_RSP_0);
        }
    }

    if (status & MMC_INT_CMD_TIMEOUT_ERR) {
        cmd->error = -ETIMEDOUT;
        UPDATE_EMMC_ERR_STAT(host, cmd_timeout);
        hisi_mmc_pr_err("mmc cmd(%u) occur cmd timeout error(0x%x)", cmd->opcode, status);
    }

    if (status & MMC_INT_CMD_CRC_ERR) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, cmd_crc_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur cmd crc error(0x%x)", cmd->opcode, status);
    }

    if (status & MMC_INT_CMD_END_BIT_ERR) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, cmd_end_bit_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur cmd end bit error(0x%x)", cmd->opcode, status);
    }

    if (status & MMC_INT_CMD_INDEX_ERR) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, cmd_index_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur cmd index error(0x%x)", cmd->opcode, status);
    }

    if (status & MMC_INT_AUTO_CMD12_ERR) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, auto_cmd_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur auto cmd error(0x%x)", cmd->opcode, status);
    }

    if (status & MMC_INT_CMD_RESP_ERR) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, cmd_resp_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur cmd resp error(0x%x)", cmd->opcode, status);
    }

    if ((cmd->error == 0) && (status & MMC_INT_ERR)) {
        cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, intr_err);
        hisi_mmc_pr_err("mmc cmd(%u) occur intr error(0x%x)", cmd->opcode, status);
    }

    return;
}

static void hisi_mmc_wait_cmd_complete(struct mmc_host_priv_info *host, struct mmc_command *cmd)
{
    ulong timeout = jiffies + msecs_to_jiffies(500); /* 500ms */
    u32 status = himci_readl(host, HISI_MCI_INT_ERR_STATUS);

    while (!(status & MMC_INT_CMD_COM)) {
        if (time_after(jiffies, timeout)) {
            hisi_mmc_pr_err("mmc wait cmd com timeout");
            UPDATE_EMMC_ERR_STAT(host, cmd_req_timeout);
            cmd->error = -ETIME;
            break;
        }
        status = himci_readl(host, HISI_MCI_INT_ERR_STATUS);
    }

    himci_writel(host, MMC_INT_CMD_COM, HISI_MCI_INT_ERR_STATUS);
    hisi_mmc_handle_cmd_done(host, cmd, status);

    return;
}

static void hisi_mmc_exec_cmd(struct mmc_host_priv_info *host, struct mmc_command *cmd, struct mmc_data *data)
{
    u32 cmdr = MMC_CMD_INDEX(cmd->opcode);

    if (data) {
        if (data->flags & MMC_DATA_WRITE) {
            cmdr |= MMC_DATA_PRESENT_SEL | MMC_MULTI_BLK_SEL | MMC_BLK_CNT_EN | MMC_DMA_EN;
        } else if (data->flags & MMC_DATA_READ) {
            cmdr |= MMC_DATA_PRESENT_SEL | MMC_TRANSFER_DIRECTION | MMC_BLK_CNT_EN | MMC_MULTI_BLK_SEL | MMC_DMA_EN;
        }

        if (!host->mrq->stop && (data->blocks > 1)) {
            cmdr |= MMC_AUTO_CMD_EN(1);
        }
    }

    switch (mmc_resp_type(cmd)) {
        case MMC_RSP_NONE:
            break;
        case MMC_RSP_R1:
        case MMC_RSP_R1B:
            cmdr |= (MMC_CMD_INDEX_CHECK_EN | MMC_CMD_CRC_CHECK_EN) | MMC_RSP_TYPE(RSP_LEN_48);
            break;
        case MMC_RSP_R2:
            cmdr |= (MMC_CMD_CRC_CHECK_EN | MMC_RSP_TYPE(RSP_LEN_136));
            break;
        case MMC_RSP_R3:
        case MMC_RSP_R1_NO_CRC:
            cmdr |= MMC_RSP_TYPE(RSP_LEN_48);
            break;
        default:
            hisi_mmc_pr_err("Error type 0x%x, opcode 0x%x", mmc_resp_type(cmd), cmd->opcode);
            return;
    }

    himci_writel(host, cmd->arg, HISI_MCI_CMD_ARG);
    himci_writel(host, cmdr, HISI_MCI_CMD_TX_MODE);

    hisi_mmc_wait_cmd_complete(host, cmd);
}

static void hisi_mmc_handle_data_done(struct mmc_host_priv_info *host, struct mmc_data *data, u32 status)
{
    if (status & MMC_INT_DATA_TIMEOUT_ERR) {
        UPDATE_EMMC_ERR_STAT(host, data_timeout_err);
        data->error = -ETIMEDOUT;
    }

    if (status & MMC_INT_DATA_CRC_ERR) {
        UPDATE_EMMC_ERR_STAT(host, data_crc_err);
        data->error = -EILSEQ;
    }

    if (status & MMC_INT_DATA_END_BIT_ERR) {
        UPDATE_EMMC_ERR_STAT(host, data_end_bit_err);
        data->error = -EILSEQ;
    }

    if (status & MMC_INT_ADMA_ERR) {
        UPDATE_EMMC_ERR_STAT(host, adma_err);
        data->error = -EIO;
    }

    if ((data->error == 0) && (status & MMC_INT_ERR)) {
        UPDATE_EMMC_ERR_STAT(host, intr_err);
        data->error = -EILSEQ;
    }

    if (data->error) {
        hisi_mmc_pr_err("data transfer occur exection error(0x%x)", status);
    }

    return;
}

static void hisi_mmc_wait_data_complete(struct mmc_host_priv_info *host)
{
    ulong flags;
    u32 status;
    s32 ret;

    ret = wait_event_timeout(host->dto_wait, test_bit(MMC_DTO_BIT, &host->flag), (long)MMC_WAIT_EVENT_TIMEOUT);
    if (ret <= 0) {
        hisi_mmc_pr_err("data wait event timeout");
        UPDATE_EMMC_ERR_STAT(host, dma_complete_timeout);
        host->mrq->data->error = -ETIME;
    }

    status = himci_readl(host, HISI_MCI_INT_ERR_STATUS);
    himci_writel(host, status, HISI_MCI_INT_ERR_STATUS);

    hisi_mmc_handle_data_done(host, host->mrq->data, status);

    spin_lock_irqsave(&host->lock, flags);
    host->flag &= ~BIT(MMC_DTO_BIT);
    spin_unlock_irqrestore(&host->lock, flags);

    return;
}

static s32 hisi_mmc_prepare_data(struct mmc_host_priv_info *host, struct mmc_request *mrq)
{
    s32 ret;

    if (!mrq->data) {
        return 0;
    }

    ret = hisi_mmc_setup_data(host, mrq->data);
    if (ret) {
        mrq->data->error = ret;
        hisi_mmc_pr_err("data setup failed");
    }

    return ret;
}

static void hisi_mmc_send_data(struct mmc_host_priv_info *host, struct mmc_request *mrq)
{
    hisi_mmc_exec_cmd(host, mrq->cmd, mrq->data);

    if (!(mrq->data && !mrq->cmd->error)) {
        return;
    }

    hisi_mmc_wait_data_complete(host);

    if (!mrq->data->error) {
        mrq->data->bytes_xfered = mrq->data->blocks * mrq->data->blksz;
    } else {
        mrq->data->bytes_xfered = 0;
    }

    if (mrq->stop) {
        hisi_mmc_exec_cmd(host, mrq->stop, NULL);
    }
}

static void hisi_mmc_request(struct mmc_host *mmc, struct mmc_request *mrq)
{
    struct mmc_host_priv_info *host = mmc_priv(mmc);
    u32 reg_val;
    s32 ret;

    if (!hisi_mmc_get_hw_lock()) {
        mrq->cmd->error = -EILSEQ;
        UPDATE_EMMC_ERR_STAT(host, get_hardlock_fail);
        mmc_request_done(host->mmc, mrq);
        hisi_mmc_pr_err("get hard lock failed");
        return;
    }

    /* 和hiss交叉执行时，确保此时为adma */
    reg_val = himci_readl(host, HISI_MCI_CTR_BLK_GAP);
    reg_val &= ~DMA_SELECT_MASK;
    reg_val |= MMC_DMA_SELECT(ADMA2_64_SUPPORT);

    himci_writel(host, reg_val, HISI_MCI_CTR_BLK_GAP);

    /* 执行命令之前先等待总线idle */
    hisi_mmc_wait_card_idle(host);

    ret = hisi_mmc_prepare_data(host, mrq);
    if (ret) {
        goto done;
    }

    host->mrq = mrq;
    hisi_mmc_send_data(host, mrq);

    if (mrq->data) {
        dma_unmap_sg(mmc_dev(host->mmc), mrq->data->sg, mrq->data->sg_len, host->dma_dir);
    }

done:
    host->mrq = NULL;
    mmc_request_done(host->mmc, mrq);
    hw_release_hard_lock(EMMC_CTLR_LOCK_ID);
}

static void hisi_mmc_set_clk(struct mmc_host_priv_info *host, u32 clk)
{
    u32 clk_base = MMC_ASIC_CLK_BASE;
    u32 clk_freq;
    u32 reg_val;

    if (clk > clk_base || clk == 0) {
        hisi_mmc_pr_err("set clk %u is error!", clk);
        return;
    }

    clk_freq = clk_base / (MMC_SDCLK_FREQ_COEFFI * clk);
    if (clk_freq > MMC_SDCLK_FREQ_MAX) {
        clk_freq = MMC_SDCLK_FREQ_MAX;
    }

    reg_val = himci_readl(host, HISI_MCI_CLK_CTRL);
    reg_val &= ~MMC_GET_SDCLK_FREQ;

    reg_val |= (MMC_SDCLK_FREQ_LOWER(clk_freq) | MMC_SDCLK_FREQ_UPEER(MMC_GET_SDCLK_FREQ_UPEER(clk_freq)));

    himci_writel(host, reg_val, HISI_MCI_CLK_CTRL);
}

static void hisi_mmc_set_ios(struct mmc_host *mmc, struct mmc_ios *ios)
{
    struct mmc_host_priv_info *host = mmc_priv(mmc);
    u32 reg_val;

    if (!hisi_mmc_get_hw_lock()) {
        hisi_mmc_pr_err("get hard lock failed");
        return;
    }

    switch (ios->power_mode) {
        case MMC_POWER_OFF:
            hisi_mmc_power_on(host, 0);
            break;
        case MMC_POWER_UP:
        case MMC_POWER_ON:
            hisi_mmc_power_on(host, 1);
            break;
        default:
            break;
    }

    if (ios->clock) {
        hisi_mmc_disable_clk(host);
        hisi_mmc_set_clk(host, ios->clock);
        hisi_mmc_enable_clk(host);
    } else {
        hisi_mmc_disable_clk(host);
    }

    reg_val = himci_readl(host, HISI_MCI_CTR_BLK_GAP);
    reg_val &= ~(MMC_DATA_TRANSFER_WIDTH_4 | MMC_DATA_TRANSFER_WIDTH_8);
    if (MMC_BUS_WIDTH_8 == ios->bus_width) {
        reg_val |= MMC_DATA_TRANSFER_WIDTH_8;
    } else if (MMC_BUS_WIDTH_4 == ios->bus_width) {
        reg_val |= MMC_DATA_TRANSFER_WIDTH_4;
    }
    himci_writel(host, reg_val, HISI_MCI_CTR_BLK_GAP);

    reg_val = himci_readl(host, HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val &= ~MMC_UHS_MDOE_MASK;
    if (ios->timing == MMC_TIMING_MMC_DDR52) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS50_DDR_MODE);
    } else if (ios->timing == MMC_TIMING_MMC_HS) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS50_MODE);
    } else if (ios->timing == MMC_TIMING_MMC_HS200) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS200_MODE);
    } else if (ios->timing == MMC_TIMING_MMC_HS400) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS400_MODE);
    }

    host->timing = ios->timing;
    himci_writel(host, reg_val, HISI_MCI_AUTO_CMD_ERR_STS);

    (void)hisi_mmc_phy_delay_measure(host, ios->timing);
    hw_release_hard_lock(EMMC_CTLR_LOCK_ID);
}

static void hisi_mmc_reset_hw(struct mmc_host *mmc)
{
    struct mmc_host_priv_info *host = mmc_priv(mmc);

    hisi_mmc_reset_whole_hw(host);

    (void)hisi_mmc_phy_init(host);

    hisi_mmc_init_controller(host);
}

static const struct mmc_host_ops hisi_mmc_ops = {
    .request = hisi_mmc_request,
    .set_ios = hisi_mmc_set_ios,
    .card_hw_reset = hisi_mmc_reset_hw,
    .execute_tuning = hisi_mmc_hs200_tuning,
};

const struct mmc_host_ops *hisi_emmc_get_ops(void)
{
    return &hisi_mmc_ops;
}
