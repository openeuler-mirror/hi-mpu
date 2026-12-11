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

static u32 hi_mci_get_relative_addr(ulong phy_addr)
{
    u_lpsc_addr_extend0 lpsc_addr_extend0 = {};
    u_lpsc_addr_sel lpsc_addr_sel = {};
    ulong dmac_haddr = 0;
    ulong relative_addr;

    lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_ADDR_EXTEND0_OFFSET_ADDR, &lpsc_addr_extend0.val);

    lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_ADDR_SEL_OFFSET_ADDR, &lpsc_addr_sel.val);

    switch (lpsc_addr_extend0.bits.sdio_addr_remap_mode) {
        case 0x1:                                                                   /* mode 1 */
            dmac_haddr = (((u64)(lpsc_addr_extend0.bits.sdio_haddr_offset)) << 28); /* left shift 28 */
            break;

        case 0x2:                                                           /* mode 2 */
            dmac_haddr = (((u64)(lpsc_addr_sel.bits.sdio_addr_sel)) << 32); /* left shift 32 */
            break;

        default:
            break;
    }

    if (phy_addr < dmac_haddr) {
        LOG(LOG_ERROR, "(0x%x) (0x%x)is invalid!", lpsc_addr_extend0.val, lpsc_addr_sel.val);
        return (u32)phy_addr;
    }

    relative_addr = phy_addr - dmac_haddr;
    if ((relative_addr >> 32) != 0) { /* right shift 32 bits */
        LOG(LOG_ERROR, "(0x%x) (0x%x)is invalid!", lpsc_addr_extend0.val, lpsc_addr_sel.val);
        return (u32)phy_addr;
    }

    return (u32)relative_addr;
}

static void hi_mci_idma_start(const struct himci_host *host)
{
    u32 tmp;
    dma_addr_t dma_addr;

    dma_addr = hi_mci_get_relative_addr(host->dma_paddr);
    himci_writel(dma_addr, host->base + HISI_MCI_DBADDR);
    tmp = himci_readl(host->base + HISI_MCI_BMOD);
    tmp |= BMOD_DMA_EN;
    himci_writel(tmp, host->base + HISI_MCI_BMOD);

    return;
}

static void hi_mci_idma_stop(const struct himci_host *host)
{
    u32 tmp_reg;

    tmp_reg = himci_readl(host->base + HISI_MCI_BMOD);
    tmp_reg &= ~BMOD_DMA_EN;
    himci_writel(tmp_reg, host->base + HISI_MCI_BMOD);

    return;
}

static s32 hi_mci_setup_data(struct himci_host *host, struct mmc_data *data)
{
    u32 sg_length;
    ulong sg_phyaddr;
    u32 i;
    u32 max_des = (MMC_MAX_PAGE_COUNT * PAGE_SIZE) / sizeof(struct himci_des);
    u32 desc_cnt = 0;
    struct himci_des *des = NULL;

    host->data = data;

    if (data->flags & MMC_DATA_READ) {
        host->dma_dir = DMA_FROM_DEVICE;
    } else {
        host->dma_dir = DMA_TO_DEVICE;
    }

    if ((data->blksz > MMC_MAX_BLOCK_SIZE) || (data->blocks > MMC_MAX_BLOCK_COUNT) ||
        ((data->blksz * data->blocks) > (DMA_BUFFER * max_des))) {
        LOG(LOG_ERROR, "mci request blksz[0x%x] or blocks[0x%x] is too big!", data->blksz, data->blocks);
        return -EINVAL;
    }

    host->dma_sg = data->sg;
    host->dma_sg_num = (u32)dma_map_sg(mmc_dev(host->mmc), data->sg,
                                       (s32)data->sg_len, host->dma_dir);
    if (host->dma_sg_num == 0) {
        return -EIO;
    }

    des = (struct himci_des *)host->dma_vaddr;

    for (i = 0; i < host->dma_sg_num; i++) {
        sg_length = sg_dma_len(&data->sg[i]);
        sg_phyaddr = sg_dma_address(&data->sg[i]);
        while (sg_length) {
            des[desc_cnt].idmac_des_ctrl = DMA_DES_OWN | DMA_DES_NEXT_DES;
            des[desc_cnt].idmac_des_buf_addr = hi_mci_get_relative_addr(sg_phyaddr);
            /* idmac_des_next_addr is paddr for dma */
            des[desc_cnt].idmac_des_next_addr = hi_mci_get_relative_addr(host->dma_paddr +
                                                                         (desc_cnt + 1) * sizeof(struct himci_des));
            if (sg_length >= 0x1000) {
                des[desc_cnt].idmac_des_buf_size = 0x1000;
                sg_length -= 0x1000;
                sg_phyaddr += 0x1000;
            } else {
                /* data alignment */
                des[desc_cnt].idmac_des_buf_size = sg_length;
                sg_length = 0;
            }
            desc_cnt++;
        }
    }

    des[0].idmac_des_ctrl |= DMA_DES_FIRST_DES;

    if (desc_cnt != 0) {
        des[desc_cnt - 1].idmac_des_ctrl |= DMA_DES_LAST_DES;
        des[desc_cnt - 1].idmac_des_next_addr = 0;
    }

    return 0;
}

static s32 hi_mci_exec_cmd(struct himci_host *host, struct mmc_command *cmd, struct mmc_data *data)
{
    u32 cmdr = (cmd->opcode & 0x3f) | HISI_MMC_CMD_USE_HOLD_REG; /* opcode 占用6个bit需要&0x3f */

    host->cmd = cmd;
    if (data) {
        cmdr |= HISI_MMC_CMD_DAT_EXP;

        if (data->flags & MMC_DATA_WRITE) {
            cmdr |= HISI_MMC_CMD_DAT_WR;
        }

        if (!host->mrq->stop && (data->blocks > 1)) {
            cmdr |= HISI_MMC_CMD_SEND_STOP;
        }
    }

    if (cmd == host->mrq->stop) {
        cmdr |= HISI_MMC_CMD_STOP;
    } else {
        cmdr |= HISI_MMC_CMD_PRV_DAT_WAIT;
    }

    switch (mmc_resp_type(cmd)) {
        case MMC_RSP_NONE:
            break;
        case MMC_RSP_R1:
        case MMC_RSP_R1B:
            cmdr |= (HISI_MMC_CMD_RESP_EXP | HISI_MMC_CMD_RESP_CRC);
            break;
        case MMC_RSP_R2:
            cmdr |= (HISI_MMC_CMD_RESP_EXP | HISI_MMC_CMD_RESP_CRC | HISI_MMC_CMD_RESP_LONG);
            break;
        case MMC_RSP_R3:
        case MMC_RSP_R1_NO_CRC:
            cmdr |= HISI_MMC_CMD_RESP_EXP;
            break;
        default:
            LOG(LOG_ERROR, "Error type 0x%x, opcode 0x%x", mmc_resp_type(cmd), cmd->opcode);
    }

    if (cmd->opcode == MMC_GO_IDLE_STATE) {
        cmdr |= HISI_MMC_CMD_INIT;
    }

    himci_writel(cmd->arg, host->base + HISI_MCI_CMDARG);
    wmb();
    cmdr |= HISI_MMC_CMD_START;

    hi_mci_wait_card_idle(host);

    himci_writel(cmdr, host->base + HISI_MCI_CMD);

    return hi_mci_wait_cmd_tx_success(host);
}

static void hi_mci_finish_request(struct himci_host *host,
                                  struct mmc_request *mrq)
{
    if ((host == NULL) || (mrq == NULL)) {
        return;
    }

    host->mrq = NULL;
    host->cmd = NULL;
    host->data = NULL;
    mmc_request_done(host->mmc, mrq);

    return;
}

static void hi_mci_cmd_done(struct himci_host *host, u32 stats)
{
    u32 i;
    struct mmc_command *cmd = host->cmd;

    /* resp有4个寄存器需要读取 */
    for (i = 0; i < 4; i++) {
        /* R2此响应为获取EMMC CID和CSD 寄存器值 注意反序了 */
        if (mmc_resp_type(cmd) == MMC_RSP_R2) {
            cmd->resp[i] = himci_readl(host->base + HISI_MCI_RESP3 - i * 0x4); /*  每个寄存器占用 0x4 个字节 */
        } else {
            cmd->resp[i] = himci_readl(host->base + HISI_MCI_RESP0 + i * 0x4); /*  每个寄存器占用 0x4 个字节 */
        }
    }

    /* 检测命令应答错误 */
    if (stats & RTO_INT_STATUS) {
        cmd->error = -ETIMEDOUT;
        LOG(LOG_ERROR, "TIMEOUT: (RTO)Response timeout");
    }

    if (stats & RE_INT_STATUS) {
        cmd->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (RE)Response error");
    }

    if (stats & RCRC_INT_STATUS) {
        cmd->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (RCRC)Response CRC error");
    }

    host->cmd = NULL;

    return;
}

static void hi_mci_data_done(struct himci_host *host, u32 stats, u32 flag)
{
    struct mmc_data *data = host->data;

    if (data == NULL) {
        LOG(LOG_ERROR, "data is null pointer!");
        return;
    }

    if (stats & HTO_INT_STATUS) {
        data->error = -ETIMEDOUT;
        LOG(LOG_ERROR, "TIMEOUT: (HTO)Data starvation by host timeout");
    }

    if (stats & DRTO_INT_STATUS) {
        data->error = -ETIMEDOUT;
        LOG(LOG_ERROR, "TIMEOUT: (DRTO)Data read timeout");
    }

    if (stats & EBE_INT_STATUS) {
        data->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (EBE)End bit error");
    }

    if ((stats & SBE_INT_STATUS) && (flag & MMC_DATA_READ)) {
        data->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (SBE)Start bit error");
    }

    if (stats & FRUN_INT_STATUS) {
        data->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (FRUN)FIFO underrun/overrun error");
    }

    if (stats & DCRC_INT_STATUS) {
        data->error = -EILSEQ;
        LOG(LOG_ERROR, "Error: (DCRC)Data CRC error");
    }

    /* 记录传输的字节数 */
    if (!data->error) {
        data->bytes_xfered = data->blocks * data->blksz;
    } else {
        data->bytes_xfered = 0;
    }

    host->data = NULL;

    return;
}

static s32 hi_mci_wait_cmd_complete(struct himci_host *host)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(500); /* 500ms */
    u32 cmd_irq_reg;
    struct mmc_command *cmd = host->cmd;

    if (cmd == NULL) {
        LOG(LOG_ERROR, "cmd is null pointer!");
        return -EIO;
    }

    do {
        cmd_irq_reg = himci_readl(host->base + HISI_MCI_RINTSTS);
        if (cmd_irq_reg & CD_INT_STATUS) {
            himci_writel((CD_INT_STATUS | RTO_INT_STATUS |
                            RCRC_INT_STATUS | RE_INT_STATUS),
                            host->base + HISI_MCI_RINTSTS);
            hi_mci_cmd_done(host, cmd_irq_reg);
            return 0;
        }

        schedule();
    } while (time_before(jiffies, timeout));

    cmd->error = -ETIMEDOUT;
    LOG(LOG_ERROR, "wait cmd request complete is timeout!");
    return -ETIMEDOUT;
}

static s32 hi_mci_wait_data_complete(struct himci_host *host, u32 flag)
{
    unsigned long timeout = msecs_to_jiffies(30000); /* 超时时间30000ms即30s */
    u32 data_irq_reg;
    s32 ret = 0;
    long time;
    ulong flags;
    u32 retry_count = MAX_RETRY_COUNT;

    time = wait_event_timeout(host->intr_wait, test_bit(HIMCI_PEND_DTO_B, &host->pending_events), timeout);
    if (time <= 0) {
        LOG(LOG_ERROR, "wait data complete is timeout!");
        ret = -ETIMEDOUT;
    }

    data_irq_reg = himci_readl(host->base + HISI_MCI_RINTSTS);

    if ((ret == 0) && (flag & MMC_DATA_WRITE)) {
        do {
            if (!(himci_readl(host->base + HISI_MCI_STATUS) & DATA_BUSY)) {
                break;
            }
            mdelay(1); /* wait 1 ms */
            retry_count--;
        } while (retry_count);

        if (retry_count == 0) {
            LOG(LOG_ERROR, "card busy timeout!");
            ret = -ETIMEDOUT;
        }
    }

    himci_writel(HISI_MCI_INT_STATUS, host->base + HISI_MCI_RINTSTS);

    spin_lock_irqsave(&host->lock, flags);
    host->pending_events &= ~HIMCI_PEND_DTO_M;
    spin_unlock_irqrestore(&host->lock, flags);

    hi_mci_data_done(host, data_irq_reg, flag);

    return ret;
}

static s32 hi_mci_wait_dma_complete(struct himci_host *host)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(500); /* 500ms */
    struct himci_des *des = NULL;

    if (host == NULL) {
        return -EIO;
    }

    des = (struct himci_des *)host->dma_vaddr;
    while (time_before(jiffies, timeout)) {
        /* 判断DMA完成后 BIT31位0 */
        if (!(des[0].idmac_des_ctrl & DMA_DONE)) {
            return 0;
        }
    }

    LOG(LOG_ERROR, "wait dma complete is timeout!");
    return -ETIMEDOUT;
}

static s32 hi_mci_prepare_data(struct himci_host *host, struct mmc_request *mrq)
{
    u32 tmp_reg, blk_size, fifo_count = 0;
    ulong flags;
    s32 ret;

    if (!mrq->data) {
        himci_writel(0, host->base + HISI_MCI_BYTCNT);
        himci_writel(0, host->base + HISI_MCI_BLKSIZ);
        return 0;
    }

    /* prepare data */
    ret = hi_mci_setup_data(host, mrq->data);
    if (ret) {
        mrq->data->error = ret;
        LOG(LOG_WARN, "data setup is error(%d)!", ret);
        return ret;
    }

    blk_size = mrq->data->blksz * mrq->data->blocks;
    himci_writel(blk_size, host->base + HISI_MCI_BYTCNT);
    himci_writel(mrq->data->blksz, host->base + HISI_MCI_BLKSIZ);

    tmp_reg = himci_readl(host->base + HISI_MCI_CTRL);
    tmp_reg |= (FIFO_RESET | USE_INNER_DMA);
    himci_writel(tmp_reg, host->base + HISI_MCI_CTRL);

    do {
        tmp_reg = himci_readl(host->base + HISI_MCI_CTRL);
        fifo_count++;
        if (fifo_count >= MAX_RETRY_COUNT) {
            LOG(LOG_ERROR, "fifo reset is timeout!");
            hi_mci_idma_stop(host);
            dma_unmap_sg(mmc_dev(host->mmc), mrq->data->sg, (s32)mrq->data->sg_len, host->dma_dir);
            /* clear MMC host intr */
            spin_lock_irqsave(&host->lock, flags);
            himci_writel(ALL_INT_CLR, host->base + HISI_MCI_RINTSTS);
            spin_unlock_irqrestore(&host->lock, flags);

            return -ETIMEDOUT;
        }
    } while (tmp_reg & FIFO_RESET);

    /* start DMA */
    hi_mci_idma_start(host);

    return 0;
}

static void hi_mci_send_data(struct himci_host *host, struct mmc_request *mrq)
{
    s32 ret;

    /* send command */
    ret = hi_mci_exec_cmd(host, mrq->cmd, mrq->data);
    if (ret) {
        mrq->cmd->error = ret;
        LOG(LOG_ERROR, "cmd execute is error!");
        return;
    }

    /* wait command send complete */
    ret = hi_mci_wait_cmd_complete(host);
    if (ret) {
        return;
    }

    if (!(mrq->data && !mrq->cmd->error)) {
        return;
    }

    /* start data transfer */
    if (mrq->data) {
        /* wait data transfer complete */
        ret = hi_mci_wait_data_complete(host, mrq->data->flags);
        if (ret) {
            mrq->data->error = ret;
            return;
        }

        ret = hi_mci_wait_dma_complete(host);
        if (ret) {
            return;
        }

        if (mrq->stop) {
            /* send stop command */
            ret = hi_mci_exec_cmd(host, mrq->stop, host->data);
            if (ret) {
                mrq->cmd->error = (u32)ret;
                return;
            }

            ret = hi_mci_wait_cmd_complete(host);
            if (ret) {
                return;
            }
        }
    }

    return;
}

void hi_mci_request(struct mmc_host *mmc, struct mmc_request *mrq)
{
    struct himci_host *host = (struct himci_host *)mmc_priv(mmc);
    s32 ret;
    ulong flags;

    if (mrq == NULL || host == NULL) {
        return;
    }

    host->mrq = mrq;
    if (host->card_status == CARD_UNPLUGED) {
        mrq->cmd->error = -ENODEV;
        goto REQUEST_DONE;
    }

    ret = hi_mci_prepare_data(host, mrq);
    if (ret) {
        goto REQUEST_DONE;
    }

    hi_mci_send_data(host, mrq);

    if (mrq->data) {
        hi_mci_idma_stop(host);
        dma_unmap_sg(mmc_dev(host->mmc), mrq->data->sg, (s32)mrq->data->sg_len,
                     host->dma_dir);
    }

    /* clear MMC host intr */
    spin_lock_irqsave(&host->lock, flags);
    himci_writel(ALL_INT_CLR, host->base + HISI_MCI_RINTSTS);
    spin_unlock_irqrestore(&host->lock, flags);
REQUEST_DONE:
    hi_mci_wait_card_idle(host);
    hi_mci_finish_request(host, mrq);

    return;
}

static void hi_mci_set_cclk(struct himci_host *host, u32 cclk)
{
    u32 cmdr = HISI_MMC_CMD_UPD_CLK | HISI_MMC_CMD_PRV_DAT_WAIT | HISI_MMC_CMD_START;
    u32 reg_value;

    if (cclk == 0) {
        LOG(LOG_WARN, "cclk is zero!");
        return;
    }

    if (cclk < SDIO_CLK_BASE) {
        reg_value = SDIO_CLK_BASE / (cclk * 2); /* Clock division value is 2 * N */
        if (SDIO_CLK_BASE % (cclk * 2)) { /* Clock division value is 2 * N */
            reg_value++;
        }

        if (reg_value > 0xFF) {
            reg_value = 0xFF;
        }
    } else if (cclk == SDIO_CLK_BASE) {
        reg_value = 0;
    } else {
        LOG(LOG_WARN, "cclk %u is invalid, use max config!", cclk);
        reg_value = 0;
    }

    himci_writel(reg_value, host->base + HISI_MCI_CLKDIV);
    himci_writel(0x0, host->base + HISI_MCI_CMDARG);
    wmb();
    hi_mci_wait_card_idle(host);
    himci_writel(cmdr, host->base + HISI_MCI_CMD);
    if (hi_mci_wait_cmd_tx_success(host) != 0) {
        LOG(LOG_WARN, "set card clk %u divider is failed!!!", cclk);
    }

    return;
}

/*****************************************************************************
 功能描述  : 提供给内核设置时钟位宽电源
*****************************************************************************/
static void hi_mci_set_ios(struct mmc_host *mmc, struct mmc_ios *ios)
{
    struct himci_host *host = (struct himci_host *)mmc_priv(mmc);
    u32 tmp_reg;

    if ((host == NULL) || (ios == NULL)) {
        return;
    }

    switch (ios->power_mode) {
        case MMC_POWER_OFF:
            hi_mci_ctrl_power(host, POWER_OFF);
            break;
        case MMC_POWER_UP:
        case MMC_POWER_ON:
            hi_mci_ctrl_power(host, POWER_ON);
            break;
        default:
            break;
    }

    if (ios->clock) {
        hi_mci_control_cclk(host, DISABLE);
        hi_mci_set_cclk(host, ios->clock);
        hi_mci_control_cclk(host, ENABLE);
    } else {
        hi_mci_control_cclk(host, DISABLE);
    }

    /* clear bus width to 1bit first */
    tmp_reg = himci_readl(host->base + HISI_MCI_CTYPE);
    tmp_reg &= ~(CARD_WIDTH_0 | CARD_WIDTH_1);

    if (MMC_BUS_WIDTH_8 == ios->bus_width) {
        tmp_reg |= CARD_WIDTH_0;
    } else if (MMC_BUS_WIDTH_4 == ios->bus_width) {
        tmp_reg |= CARD_WIDTH_1;
    }

    himci_writel(tmp_reg, host->base + HISI_MCI_CTYPE);

    if (ios->timing == MMC_TIMING_MMC_DDR52) {
        (void)mmc_phase_config(host, MMC_HS_DDR_MODE, 0);
        /* 0x10000使能DDR模式 */
        himci_writel(0x10000, host->base + HISI_MCI_UHS_REG);
    } else if (ios->timing == MMC_TIMING_MMC_HS) {
        (void)mmc_phase_config(host, MMC_HS_SDR_MODE, 0);
        himci_writel(0x0, host->base + HISI_MCI_UHS_REG);
    } else {
        himci_writel(0x0, host->base + HISI_MCI_UHS_REG);
    }

    return;
}

static u32 hi_mci_ctrl_card_readonly(const struct himci_host *host)
{
    return himci_readl(host->base + HISI_MCI_WRTPRT) & HIMCI_CARD0;
}

static s32 hi_mci_get_ro(struct mmc_host *mmc)
{
    struct himci_host *host = (struct himci_host *)mmc_priv(mmc);

    return hi_mci_ctrl_card_readonly(host);
}

static void hi_mci_hw_reset(struct mmc_host *mmc)
{
    struct himci_host *host = (struct himci_host *)mmc_priv(mmc);
    ulong flags;

    spin_lock_irqsave(&host->card_lock, flags);
    hi_mci_init_card(host);
    spin_unlock_irqrestore(&host->card_lock, flags);

    return;
}

static const struct mmc_host_ops g_hi_mci_ops = {
    .request = hi_mci_request,
    .set_ios = hi_mci_set_ios,
    .get_ro = hi_mci_get_ro,
    .card_hw_reset = hi_mci_hw_reset,
};

const struct mmc_host_ops *hi_mci_get_ops(void)
{
    return &g_hi_mci_ops;
}
