// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <asm/arch-hi309x/lp_subsys.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/io.h>
#include "hi3095_mmc.h"

struct emmc_host g_host = {NULL, 0x0, F_MAX, MMC_BUS_WIDTH_8, MMC_HS400_DDR_MODE};
struct emmc_dma_rw_infos g_dma_info = { 0 };
struct sdhci_adma2_32_desc g_dma_desc[MAX_DMA_DESC_NUM] = { 0 };
s32 g_irq_complete_state; /* 中断完成状态 */

int dma_init()
{
    g_host.dma_addr = (u8*)g_dma_desc;

    /* 地址对齐，len 说明，入参检查 */
    g_dma_info.dma_dir = MMC_DMA_NONE;
    g_dma_info.dma_request_state = MMC_REQUEST_NONE;

    return 0;
}

void mmc_idma_stop(void)
{
    return;
}

static s32 mmc_handle_cmd_status(u32 status, mmc_cmd *cmd)
{
    u32 index;

    for (index = 0; index < EMMC_CMD_RESPONSE_SIZE; index++) {
        cmd->rsp[index] = readl((uintptr_t)HISI_MCI_RSP_0 + index * 0x4);
    }

    if (status & MMC_INT_CMD_INDEX_ERR) {
        printf("mmc cmd code error, status: 0x%x\n", status);
        return -EIO;
    }

    if (status & MMC_INT_CMD_TIMEOUT_ERR) {
        printf("mmc cmd code error, status: 0x%x\n", status);
        return -EIO;
    }

    return 0;
}

static s32 mmc_wait_cmd_complete(mmc_cmd *cmd)
{
    u32 retry_count = WAIT_START_BIT_CLEAR_RETRY_COUNT;
    u32 reg_val;
    s32 ret;

    do {
        reg_val = readl(HISI_MCI_INT_ERR_STATUS);
        if (reg_val & MMC_INT_CMD_COM) {
            ret = mmc_handle_cmd_status(reg_val, cmd);
            writel(MMC_INT_CMD_COM, HISI_MCI_INT_ERR_STATUS);
            return ret;
        }

        udelay(1);
        retry_count--;
    } while (retry_count);

    printf("[HM]wait cmd com timeout(0x%x)\n", reg_val);

    return -ETIMEDOUT;
}

static s32 mmc_exec_cmd(mmc_cmd *cmd)
{
    u32 cmdr = MMC_CMD_INDEX(cmd->opcode);

    if (cmd->data_flag & MMC_DATA_WRITE) {
        cmdr |= MMC_DATA_PRESENT_SEL | MMC_MULTI_BLK_SEL | MMC_BLK_CNT_EN;
    } else if (cmd->data_flag & MMC_DATA_READ) {
        cmdr |= MMC_DATA_PRESENT_SEL | MMC_TRANSFER_DIRECTION | MMC_BLK_CNT_EN | MMC_MULTI_BLK_SEL;
    }

    switch (mmc_resp_type(cmd->cmd_flag)) {
        case EMMC_RSP_NONE:
            break;
        case EMMC_RSP_R1:
        case EMMC_RSP_R1B:
            cmdr |= (MMC_CMD_INDEX_CHECK_EN | MMC_CMD_CRC_CHECK_EN) | MMC_RSP_TYPE(RSP_LEN_48);
            break;
        case EMMC_RSP_R2:
            cmdr |= (MMC_CMD_CRC_CHECK_EN | MMC_RSP_TYPE(RSP_LEN_136));
            break;
        case EMMC_RSP_R3:
        case EMMC_RSP_R1_NO_CRC:
            cmdr |= MMC_RSP_TYPE(RSP_LEN_48);
            break;
        default:
            printf("[HM] type (0x%x) error\n", mmc_resp_type(cmd->cmd_flag));
            return -EIO;
    }

    if ((cmd->opcode == MMC_READ_MULTIPLE_BLOCK || cmd->opcode == MMC_WRITE_MULTIPLE_BLOCK) &&
        (cmd->rpmb_flag != RPMB_ENABLE)) {
        cmdr |= MMC_AUTO_CMD_EN(1);
    }

    cmdr |= cmd->dma_en ? MMC_DMA_EN : 0;

    writel(cmd->arg, HISI_MCI_CMD_ARG);
    writel(cmdr, HISI_MCI_CMD_TX_MODE);

    return mmc_wait_cmd_complete(cmd);
}

static s32 mmc_wait_transfer_ready(mmc_cmd *cmd)
{
    u32 retry_count = WAIT_IRQ_COMPLETE_RETRY_COUNT;
    u32 wait_bit = (cmd->data_flag & MMC_DATA_WRITE) ? MMC_INT_BUF_WR_READY : MMC_INT_BUF_RD_READY;

    do {
        if (readl(HISI_MCI_INT_ERR_STATUS) & wait_bit) {
            writel(wait_bit, HISI_MCI_INT_ERR_STATUS);
            return 0;
        }
        udelay(1);
        retry_count--;
    } while (retry_count);

    printf("[HM]mmc wait ready timeout(0x%x)\n", readl(HISI_MCI_INT_ERR_STATUS));

    return -ETIMEDOUT;
}

static s32 mmc_wait_transfer_complete(void)
{
    u32 retry_count = MAX_WAIT_TRANSFER_COM_CNT;

    do {
        if (readl(HISI_MCI_INT_ERR_STATUS) & MMC_INT_TRANSFER_COM) {
            writel(MMC_INT_TRANSFER_COM, HISI_MCI_INT_ERR_STATUS);
            return 0;
        }
        udelay(1);
        retry_count--;
    } while (retry_count);

    printf("[HM]wait transfer complete timeout, int_status:0x%x\n", readl(HISI_MCI_INT_ERR_STATUS));

    return -ETIMEDOUT;
}

static s32 mmc_wait_bus_idle(u32 check_bit)
{
    u32 retry_count = MAX_WAIT_BUS_IDLE_CNT;

    do {
        if ((readl(HISI_MCI_PRESENT_STATE) & check_bit) == 0) {
            return 0;
        }
        udelay(1);

        retry_count--;
    } while (retry_count);

    printf("[HM]mmc wait timeout(0x%x)\n", readl(HISI_MCI_PRESENT_STATE));

    return -ETIMEDOUT;
}

static void mmc_set_block_cfg(u32 blk_cnt, u32 blk_size)
{
    u32 reg_val;

    reg_val = MMC_BLK_CNT(blk_cnt) | MMC_TRANSFER_BLK_SIZE(blk_size);
    writel(reg_val, HISI_MCI_SDMA_BLK_SIZE);

    return;
}

static void mmc_clear_interrupts(u32 int_bits)
{
    writel(int_bits, HISI_MCI_INT_ERR_STATUS);

    return;
}

s32 mmc_non_dma_request(mmc_cmd *cmd, u8 *buf)
{
    u32 len = cmd->n_block * MMC_BLK_SIZE;
    u32 index;
    s32 ret;

    g_dma_info.dma_dir = MMC_DMA_NONE;
    g_irq_complete_state = MMC_IRQ_IDLE;

    ret = mmc_wait_bus_idle(MMC_TRANSFER_CHECK_BIT);
    if (ret) {
        return ret;
    }

    mmc_clear_interrupts(MMC_ALL_INT);
    mmc_set_block_cfg(cmd->n_block, MMC_BLK_SIZE);

    cmd->dma_en = false;
    ret = mmc_exec_cmd(cmd);
    if (ret) {
        return ret;
    }

    if (buf) {
        ret = mmc_wait_transfer_ready(cmd);
        if (ret) {
            return ret;
        }

        if (cmd->data_flag & MMC_DATA_WRITE) {
            for (index = 0; index < len; index += sizeof(u32)) {
                writel(*((u32 *)(buf + index)), HISI_MCI_DATA_BUF_PORT);
            }
        } else {
            for (index = 0; index < len; index += sizeof(u32)) {
                *((u32 *)(buf + index)) = readl(HISI_MCI_DATA_BUF_PORT);
            }
        }

        return mmc_wait_transfer_complete();
    }

    return ret;
}

s32 mmc_control_cclk_disable(void)
{
    u32 reg_val;
    u32 cnt = 0;

    /* 步骤一：配置sd clock disable */
    reg_val = readl(HISI_MCI_CTRL);
    reg_val &= ~MMC_SD_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    /* 步骤二：配置internal clock disable */
    reg_val &= ~MMC_INTER_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    /* 步骤三：配置internal stable置为0 */
    while (readl(HISI_MCI_CTRL) & MMC_INTER_CLK_STABLE) {
        udelay(1);
        cnt++;
        if (cnt > MMC_MAX_WAIT_CLK_CNT) {
            printf("[HM]mmc control cclk disable timeout\n");
            return -ETIMEDOUT;
        }
    }

    return 0;
}

s32 mmc_control_cclk_enable(void)
{
    u32 reg_val;
    u32 cnt = 0;

    /* 步骤一：配置internal clock enable */
    reg_val = readl(HISI_MCI_CTRL);
    reg_val |= MMC_INTER_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    /* 步骤二：配置internal stable置为1 */
    while (!(readl(HISI_MCI_CTRL) & MMC_INTER_CLK_STABLE)) {
        udelay(1);
        cnt++;
        if (cnt >= MMC_MAX_WAIT_CLK_CNT) {
            printf("[HM]mmc control cclk enable timeout\n");
            return -ETIMEDOUT;
        }
    }

    /* 步骤三：配置sd clock enable */
    reg_val = readl(HISI_MCI_CTRL);
    reg_val |= MMC_SD_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    return 0;
}

static s32 mmc_control_cclk(u32 flag)
{
    if (flag) {
        return mmc_control_cclk_enable();
    } else {
        return mmc_control_cclk_disable();
    }
    return 0;
}


static u32 mmc_get_ctr_timing(u32 timing)
{
    u32 reg_val;

    reg_val = readl(HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val &= ~MMC_UHS_MODE_SEL(UHS_MODE_MASK);

    if (timing == MMC_HS_SDR_MODE) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_SDR50_MODE); // 高速模式使用sdr50
    } else if (timing == MMC_HS_DDR_MODE) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_DDR_MODE);
    } else if (timing == MMC_HS200_SDR_MODE) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS200_MODE);
    } else if (timing == MMC_HS400_DDR_MODE) {
        reg_val |= MMC_UHS_MODE_SEL(MMC_HS400_MODE);
    }

    return reg_val;
}


static void mmc_config_phy_delay_ctl(u32 timing)
{
    u32 delaymeas_code;
    u32 reg_val = 0;
    u32 delay1 = 0;
    u32 delay3 = 0;

    reg_val = readl(EMMC_PHY_DLY_CTL);
    delaymeas_code = reg_val & DLY_CODE_1T_MASK;
    printf("delaymeas_code_r: 0x%x\n", delaymeas_code);

    /* dly1_code */
    reg_val = readl(EMMC_PHY_DLY_CTL1);
    reg_val &= ~(DLY_1_CODE_MASK << DLY_1_CODE_SHIFT);

    if (timing == MMC_HS200_SDR_MODE) {
        delay1 = delaymeas_code / 2; /* hs200 set tx_clk as 1/2T */
    } else if (timing == MMC_HS400_DDR_MODE) {
        delay1 = delaymeas_code / 4; /* HS400 set tx_clk as 1/4T */
    } else if (timing == MMC_HS_DDR_MODE) {
        delay1 = MMC_DDR_DLY1(delaymeas_code); /* DDR52 采用1/2T测量 dly1为delaymeas_code *0.88 */
    }

    reg_val |= ((DLY_1_CODE_MASK & delay1) << DLY_1_CODE_SHIFT);
    writel(reg_val, EMMC_PHY_DLY_CTL1);

    if (timing == MMC_HS400_DDR_MODE) {
        /* HS400 还需要配置delay3 */
        reg_val = readl(EMMC_PHY_DLY_CTL1);
        reg_val &= ~(DLY_3_CODE_MASK << DLY_3_CODE_SHIFT);
        delay3 = delaymeas_code / HS400_DELAY_CODE3_T;
        reg_val |= ((DLY_3_CODE_MASK & delay3) << DLY_3_CODE_SHIFT);
        writel(reg_val, EMMC_PHY_DLY_CTL1);
    }
}

s32 mmc_phy_delay_measurement(u32 timing)
{
    u32 reg_val;
    u32 count;

    reg_val = readl(EMMC_PHY_PHYCTRL2);

    if (timing == MMC_HS_DDR_MODE) {
        reg_val &= ~PHY_DLYMEAS_1T_SEL; /* ddr52 采用1/2T测量 */
    } else {
        reg_val |= PHY_DLYMEAS_1T_SEL;
    }
    /* phy_dlymeas_update on */
    reg_val |= PHY_DLYMEAS_UPDATE;
    writel(reg_val, EMMC_PHY_PHYCTRL2);

    reg_val = readl(EMMC_PHY_PHYINITCTRL);
    reg_val &= ~ZCAL_EN;
    reg_val |= (INIT_EN | DLYMEAS_EN);
    writel(reg_val, EMMC_PHY_PHYINITCTRL);

    count = 0;
    do {
        if (count > WAIT_DONE_MAX_TIMES) { /* delay total 3000us */
            printf("wait for delay measurement done timeout");
            return -ETIMEDOUT;
        }
        udelay(MMC_DELAY_100US);
        count++;
        reg_val = readl(EMMC_PHY_PHYINITCTRL);
    } while (reg_val & INIT_EN);

    mmc_config_phy_delay_ctl(timing);

    reg_val = readl(EMMC_PHY_PHYCTRL2);
    /* phy_dlymeas_update off at dlymeas_done */
    reg_val &= ~PHY_DLYMEAS_UPDATE;
    writel(reg_val, EMMC_PHY_PHYCTRL2);

    return 0;
}


static s32 mmc_set_hs_timing(u32 timing)
{
    s32 ret;
    u8 set_timing;

    if (timing == MMC_HS_SDR_MODE) {
        set_timing = CONFIG_EXT_CSD_TIMING_HS_SPEED;
    } else if (timing == MMC_HS_DDR_MODE) {
        set_timing = CONFIG_EXT_CSD_TIMING_HS_SPEED;
    } else if (timing == MMC_HS200_SDR_MODE) {
        set_timing = CONFIG_EXT_CSD_TIMING_HS200;
    } else if (timing == MMC_HS400_DDR_MODE) {
        set_timing = CONFIG_EXT_CSD_TIMING_HS400;
    } else {
        set_timing = 0x0;
    }

    printf("[HM] set hs timing(0x%x)\n", set_timing);
    ret = mmc_switch(EXT_CSD_HS_TIMING, set_timing);
    if (ret) {
        printf("[HM] set hs timing(0x%x) fail\n", set_timing);
        return ret;
    }

    return 0;
}


/*****************************************************************************
 函 数 名  : mmc_get_csd
 功能描述  : 获取emmc颗粒的CSD寄存器值
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_get_csd(void)
{
    mmc_cmd cmd = { 0 };
    s32 ret;

    cmd.opcode = MMC_SEND_CSD;
    cmd.cmd_flag = EMMC_RSP_R2;
    cmd.arg = EMMC_RCA << 16; // [31-16]:rca,[15-0]:位填充

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        printf("[HM]get CSD failed(%d)\n", ret);
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_non_dma_get_ext_csd
 功能描述  : 获取emmc颗粒的扩展CSD寄存器值
 输入参数  : 存储扩展CSD寄存器值地址
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

s32 mmc_non_dma_get_ext_csd(u8 *buf)
{
    mmc_cmd cmd = { 0 };
    s32 ret;

    cmd.opcode = MMC_SEND_EXT_CSD;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.arg = 0;
    cmd.data_flag = MMC_DATA_READ;
    cmd.n_block = 1;

    ret = mmc_non_dma_request(&cmd, buf);
    if (ret) {
        printf("[HM]get ext_csd failed(%d)\n", ret);
        return ret;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_set_cclk
 功能描述  : 配置时钟寄存器
 输入参数  : cclk 时钟
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
static s32 mmc_set_cclk(u32 cclk)
{
    u32 clk_base = MMC_ASIC_CLK_BASE;
    u32 clk_freq;
    u32 reg_val;

    if (cclk > clk_base || cclk == 0) {
        printf("[HM]set clk %u is error!\n", cclk);
        return -EINVAL;
    }

    clk_freq = clk_base / (MMC_SDCLK_FREQ_COEFFI * cclk); /* 时钟公式 FSD_CLK = FCCLK_IN /（2*clk_divider） */
    if (clk_freq > MMC_SDCLK_FREQ_MAX) {
        clk_freq = MMC_SDCLK_FREQ_MAX;
    }

    reg_val = readl(HISI_MCI_CTRL);
    reg_val &= ~MMC_GET_SDCLK_FREQ;
    reg_val |= (MMC_SDCLK_FREQ_LOWER(clk_freq) | MMC_SDCLK_FREQ_UPEER(MMC_GET_VALUE_UPEER(clk_freq)));
    writel(reg_val, HISI_MCI_CTRL);

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_config_clock
 功能描述  : 设置EMMC颗粒时钟
 输入参数  : cclk 时钟
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_config_clock(u32 cclk)
{
    s32 ret;

    /* 关时钟 */
    ret = mmc_control_cclk(0);
    if (ret) {
        return ret;
    }

    /* 设置分频系数 */
    ret = mmc_set_cclk(cclk);
    if (ret) {
        return ret;
    }

    /* 开时钟 */
    return mmc_control_cclk(1);
}

/*****************************************************************************
 函 数 名  : mmc_go_idle
 功能描述  : EMMC进入idle状态
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_go_idle(void)
{
    mmc_cmd cmd = { 0 };
    s32 ret;

    cmd.opcode = MMC_GO_IDLE_STATE;
    cmd.cmd_flag = EMMC_RSP_NONE;
    cmd.arg = 0;
    cmd.data_flag = 0;

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        printf("[HM] goto idle fail\n");
    }
    // 延时2毫秒等待emmc进入idle状态
    mdelay(2);

    return ret;
}


/*****************************************************************************
 函 数 名  : mmc_send_op_cond_iter
 功能描述  :  获取OCR寄存器的值，然后主机发送支持的OCR值
 输入参数  : ocr: 命令的ocr参数
            rocr: 卡侧返回的ocr值
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_send_op_cond_iter(u32 ocr, u32 *rocr)
{
    s32 ret;
    mmc_cmd cmd = { 0 };

    cmd.opcode = MMC_SEND_OP_COND;
    cmd.data_flag = 0;
    cmd.cmd_flag = EMMC_RSP_R3;
    cmd.arg = ocr;

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        printf("[HM] set voltage mode fail\n");
        return -EIO;
    }

    if (rocr) {
        *rocr = cmd.rsp[0];
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_get_cid
 功能描述  :  获取cid寄存器的值
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_get_cid(void)
{
    mmc_cmd cmd = { 0 };
    s32 ret;

    cmd.opcode = MMC_ALL_SEND_CID;
    cmd.cmd_flag = EMMC_RSP_R2;
    cmd.arg = 0;

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        printf("[HM] get CID fail\n");
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_send_rca
 功能描述  : 主机发送CMD3,给设备分配一个相对设备地址(RCA),要求: RCA > 1
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_send_rca(void)
{
    mmc_cmd cmd = { 0 };
    u32 rca = EMMC_RCA;
    s32 ret;

    cmd.opcode = MMC_SET_RELATIVE_ADDR;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.arg = rca << 16; // [31-16]:rca,[15-0]:位填充

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        printf("[HM] assign RCA fail\n");
    }

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_select_card
 功能描述  : 主机发送带RCA的参数命令来选定设备，把设备至于transfer状态
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_select_card(void)
{
    mmc_cmd cmd = { 0 };
    u32 rca = EMMC_RCA;

    cmd.opcode = MMC_SELECT_CARD;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.arg = rca << 16; // [31-16]:rca,[15-0]:位填充

    return mmc_non_dma_request(&cmd, NULL);
}

/*****************************************************************************
 函 数 名  : mmc_set_bus_width
 功能描述  : 设置EMMC 卡总线位宽
 输入参数  : s32 width: 目标位宽
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static s32 mmc_set_bus_width(u32 width, u32 timing)
{
    u8 set_width;
    s32 ret;

    if (width == MMC_BUS_WIDTH_8) {
        set_width = EXT_CSD_BUS_WIDTH_8;
        if ((timing == MMC_HS_DDR_MODE) || (timing == MMC_HS400_DDR_MODE)) {
            set_width = EXT_CSD_DDR_BUS_WIDTH_8;
        }
    } else if (width == MMC_BUS_WIDTH_4) {
        set_width = EXT_CSD_BUS_WIDTH_4;
        if ((timing == MMC_HS_DDR_MODE) || (timing == MMC_HS400_DDR_MODE)) {
            set_width = EXT_CSD_DDR_BUS_WIDTH_4;
        }
    } else {
        set_width = EXT_CSD_BUS_WIDTH_1;
    }

    ret = mmc_switch(EXT_CSD_BUS_WIDTH, set_width);
    if (ret) {
        printf("[HM]set bus_width(0x%x) error\n", set_width);
        return ret;
    }

    return 0;
}


/*****************************************************************************
 函 数 名  : mmc_get_ctr_bus_width
 功能描述  : 设置EMMC 卡总线位宽
 输入参数  : s32 width: 目标位宽
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/

static u32 mmc_get_ctr_bus_width(u32 width)
{
    u32 reg_val;

    reg_val = readl(HISI_MCI_CTR_BLK_GAP);
    reg_val &= ~(MMC_DATA_TRANSFER_WIDTH_8 | MMC_DATA_TRANSFER_WIDTH_4);

    // 获取控制器配置的位宽模式
    if (width == MMC_BUS_WIDTH_8) {
        reg_val |= MMC_DATA_TRANSFER_WIDTH_8;
    } else if (width == MMC_BUS_WIDTH_4) {
        reg_val |= MMC_DATA_TRANSFER_WIDTH_4;
    }

    return reg_val;
}

/*****************************************************************************
 功能描述  : 协商电压值和访问方式
 输入参数  : ocr emmc卡返回的ocr值
 输出参数  : ocr 协商过后的ocr值

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : h00456716
    修改内容   : 新生成函数
*****************************************************************************/

static u32 mmc_select_voltage(u32 ocr)
{
    u32 voltages = MMC_VDD_32_33 | MMC_VDD_33_34;

    ocr &= voltages;       // select voltages
    ocr = ocr | (1 << 30); // left shift 30,select access mode,

    return ocr;
}

/*****************************************************************************
 函 数 名  : mmc_set_sample_async
 功能描述  : 配置DDR/HS200使用异步模式，使用phy时钟
*****************************************************************************/

static void mmc_set_sample_async(void)
{
    u32 reg_val;

    mmc_control_cclk_disable();

    reg_val = readl(HISI_MCI_CRG_CTRL_0);  // 采用异步模式
    reg_val |= (MMC_PHY_ASYNC | SDMMC_CLK_DIV);
    writel(reg_val, HISI_MCI_CRG_CTRL_0);

    lp_subsys_reg_read(LPSC_EMMC_CTRL, &reg_val);  // clk go through delay2
    reg_val |= MMC_SAMPLE_CCLK_SEL;
    lp_subsys_reg_write(LPSC_EMMC_CTRL, reg_val);

    reg_val = readl(HISI_MCI_TIMING_CTRL_0); // 异步模式超时响应计数器
    reg_val &= ~MMC_CFG_RESP_CNT;
    reg_val |= MMC_CFG_RESP_SYNC;
    writel(reg_val, HISI_MCI_TIMING_CTRL_0);

    mmc_control_cclk_enable();
}


static s32 mmc_select_hs400_timing_config(void)
{
    u32 ctr_timing = 0;
    s32 ret;

    // HS400模式需要先设置成HS200，执行完tuning后，设置成高速模式，频率设置成低频，再设置位宽为DDR，timing为HS400
    ret = mmc_set_hs_timing(MMC_HS_SDR_MODE);
    if (ret) {
        return ret;
    }

    ret = mmc_config_clock(MMC_SET_WIDTH_CLK);
    if (ret) {
        printf("mmc config sdr clock fail\n");
        return ret;
    }

    ret = mmc_set_bus_width(g_host.global_type, MMC_HS400_DDR_MODE);
    if (ret) {
        return ret;
    }

    ret = mmc_set_hs_timing(MMC_HS400_DDR_MODE);
    if (ret) {
        return ret;
    }

    ret = mmc_config_clock(g_host.global_clk);
    if (ret) {
        printf("mmc config clock fail\n");
        return ret;
    }

    ctr_timing = mmc_get_ctr_timing(MMC_HS400_DDR_MODE);
    writel(ctr_timing, HISI_MCI_AUTO_CMD_ERR_STS);

    return mmc_phy_delay_measurement(MMC_HS400_DDR_MODE);
}

/*****************************************************************************
 函 数 名  : mmc_select_timing_mode
 功能描述  : 配置切换模式后需要更新的位宽、模式、时钟
*****************************************************************************/

/* 基础配置 */
static s32 mmc_set_basic_config(u32 timing, u32 *ctr_bus_width, u32 *ctr_timing)
{
    s32 ret;

    ret = mmc_set_bus_width(g_host.global_type, timing);
    if (ret) return ret;

    /* 先设置成sdr模式，再由sdr模式设置成HS200 */
    ret = mmc_set_hs_timing(MMC_HS_SDR_MODE);
    if (ret) {
        return ret;
    }

    ret = mmc_set_hs_timing(timing);
    if (ret) return ret;

    *ctr_bus_width = mmc_get_ctr_bus_width(g_host.global_type);
    *ctr_timing = mmc_get_ctr_timing(timing);

    ret = mmc_config_clock(g_host.global_clk);
    if (ret) return ret;

    /* 配置控制器的速率模式及位宽模式 */
    writel(*ctr_timing, HISI_MCI_AUTO_CMD_ERR_STS);
    writel(*ctr_bus_width, HISI_MCI_CTR_BLK_GAP);

    return 0;
}

/* 高级时序配置 */
static s32 mmc_set_advanced_timing_config(u32 timing)
{
    s32 ret;

    if (!(g_host.global_timing == MMC_HS200_SDR_MODE ||
          g_host.global_timing == MMC_HS_DDR_MODE ||
          g_host.global_timing == MMC_HS400_DDR_MODE)) {
        return 0;
    }

    mmc_set_sample_async();

    ret = mmc_phy_delay_measurement(timing);
    if (ret) return ret;

    /* HS200调谐 */
    if (timing == MMC_HS200_SDR_MODE) {
        ret = mmc_hs200_tuning();
        if (ret) {
            printf("[HM]mmc hs200 tuning fail\n");
            return ret;
        }
    }

    /* HS400配置 */
    if (g_host.global_timing == MMC_HS400_DDR_MODE) {
        ret = mmc_select_hs400_timing_config();
        if (ret) {
            printf("[HM] mmc hs400 set timing and width fail\n");
            return ret;
        }
    }

    return 0;
}

static s32 mmc_select_timing_config(void)
{
    u32 ctr_bus_width = 0;
    u32 ctr_timing = 0;
    u32 timing;
    s32 ret;

    /* 第一步：确定时序模式 */
    timing = (g_host.global_timing == MMC_HS400_DDR_MODE) ?
             MMC_HS200_SDR_MODE : g_host.global_timing;

    /* 第二步：处理DDR50特殊模式 */
    if (timing == MMC_HS_DDR_MODE) {
        ret = mmc_set_hs_timing(timing);
        if (ret) return ret;
        udelay(MMC_DELAY_100US);
    }

    /* 第三步：基础配置 */
    ret = mmc_set_basic_config(timing, &ctr_bus_width, &ctr_timing);
    if (ret) return ret;

    /* 第四步：高级时序配置 */
    ret = mmc_set_advanced_timing_config(timing);
    if (ret) return ret;

    /* 第五步：设置大容量擦除组 */
    return mmc_switch(EXT_CSD_ERASE_GROUP_DEF, 0x1);
}

static void mmc_start_tuning(void)
{
    u32 reg_val;

    reg_val = readl(HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val |= MMC_CTRL_EXEC_TUNING;
    reg_val &= ~MMC_CTRL_TUNED_CLK;
    writel(reg_val, HISI_MCI_AUTO_CMD_ERR_STS);

    reg_val = readl(HISI_MCI_INT_STATUS_EN);
    reg_val |= MMC_INT_STATUS_READ_READY;
    writel(reg_val, HISI_MCI_INT_STATUS_EN);
}

static s32 mmc_wait_tuning_complete(void)
{
    u32 retry_count = MAX_WAIT_TRANSFER_COM_CNT;

    do {
        if (readl(HISI_MCI_INT_ERR_STATUS) & MMC_INT_BUF_RD_READY) {
            writel(MMC_INT_BUF_RD_READY, HISI_MCI_INT_ERR_STATUS);
            return 0;
        }

        udelay(1);
        retry_count--;
    } while (retry_count);

    printf("[HM]mmc wait buf ready timeout\n");

    return -ETIMEDOUT;
}

static void mmc_send_hwtuning_cmd(void)
{
    u32 cmdr = 0;

    mmc_wait_bus_idle(MMC_TRANSFER_CHECK_BIT);

    if (g_host.global_type == MMC_BUS_WIDTH_8) {
    writel(MMC_TRANSFER_BLK_SIZE(TUNING_BLOCK_SIZE_128) | MMC_TUNING_ONE_BLOCK, HISI_MCI_SDMA_BLK_SIZE);
    } else {
        writel(MMC_TRANSFER_BLK_SIZE(TUNING_BLOCK_SIZE_64) | MMC_TUNING_ONE_BLOCK, HISI_MCI_SDMA_BLK_SIZE);
    }

    cmdr |= (MMC_CMD_INDEX_CHECK_EN | MMC_CMD_CRC_CHECK_EN) | MMC_RSP_TYPE(RSP_LEN_48) | MMC_DATA_PRESENT_SEL |
        MMC_TRANSFER_DIRECTION | MMC_CMD_INDEX(MMC_SEND_TUNING_HS200);

    cmdr &= MMC_AUTO_CMD_DIS;

    writel(0, HISI_MCI_CMD_ARG);
    writel(cmdr, HISI_MCI_CMD_TX_MODE);

    mmc_wait_tuning_complete();
}

static void mmc_reset_tuning(void)
{
    u32 reg_val;
    reg_val = readl(HISI_MCI_AUTO_CMD_ERR_STS);
    reg_val &= ~MMC_CTRL_EXEC_TUNING;
    reg_val &= ~MMC_CTRL_TUNED_CLK;
    writel(reg_val, HISI_MCI_AUTO_CMD_ERR_STS);
}

static s32 mmc_execute_hwtuning(void)
{
    u32 reg_val;
    s32 i;

    for (i = 0; i < MAX_TUNING_LOOP; i++) {
        mmc_control_cclk_disable();
        mmc_control_cclk_enable();
        mmc_send_hwtuning_cmd();

        reg_val = readl(HISI_MCI_AUTO_CMD_ERR_STS);
        if ((reg_val & MMC_CTRL_EXEC_TUNING) == 0) {
            if (reg_val & MMC_CTRL_TUNED_CLK) {
                return 0; // success
            }

            printf("mmc Tuning failed, falling back to fixed sampling clock");
            mmc_reset_tuning();
            return -EAGAIN;
        }
    }

    return -EIO;
}

s32 mmc_hs200_tuning(void)
{
    s32 ret;

    mmc_start_tuning();
    ret = mmc_execute_hwtuning();
    mmc_control_cclk_disable();
    mmc_control_cclk_enable();

    if (ret) {
        printf("hw tuning fail! err = %d", ret);
        return ret;
    }

    /* 硬件tuning成功, 打印tuning得到的最佳相位点 */
    printf("hw tuning success!  best_phase = %u\n", readl(HISI_MCI_TUNING_RESULT));

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_card_ready
 功能描述  : 初始化EMMC卡
 输入参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_card_ready(void)
{
    s32 ret;
    u32 retry = CARD_RETRY_COUNT;
    u32 ocr = 0;
    u32 rocr = 0;
    /* send CMD0,to put card into idle status */
    ret = mmc_go_idle();
    if (ret) {
        return ret;
    }

    // send CMD1 to get and verify voltage type and range, and access mode.
    // if CMD1's response is busy, we must wait for busy bit clear.
    ret = mmc_send_op_cond_iter(0, &ocr);
    if (ret) {
        printf("send CMD1 fail\n");
        return ret;
    }

    ocr = mmc_select_voltage(ocr);
    do {
        ret = mmc_send_op_cond_iter(ocr, &rocr);
        if (ret) {
            return ret;
        }

        retry--;
        if (retry == 0) {
            printf("send CMD1 time out\n");
            return -EIO;
        }
        mdelay(10);               // 每次循环延时10毫秒
    } while (!(rocr & OCR_BUSY)); // 这里退出条件为rocr中BIT31置1

    // send CMD2 getting cid
    ret = mmc_get_cid();
    if (ret) {
        return ret;
    }

    // send CMD3 alloc relative device address
    ret = mmc_send_rca();
    if (ret) {
        return ret;
    }

    // send CMD9 getting card's csd info
    ret = mmc_get_csd();
    if (ret) {
        return ret;
    }

    // send CMD7 to select a card
    ret = mmc_select_card();
    if (ret) {
        return ret;
    }

    ret = mmc_select_timing_config();
    if (ret) {
        return ret;
    }

    /* enable reset */
    return mmc_enable_reset();
}

static u32 mmc_get_boundary(void)
{
    u32 reg_val, carry_out_cnt, index;
    u32 boundary_size = MMC_SDMA_BOUNDARY_BASE_SIZE;

    reg_val = readl(HISI_MCI_SDMA_BLK_SIZE);
    carry_out_cnt = (reg_val >> MMC_SDMA_BOUNDARY_OFFSET) & MMC_SDMA_BOUNDARY_MASK;
    for (index = 0; index < carry_out_cnt; index++) {
        boundary_size = (boundary_size << 1);
    }

    return boundary_size;
}

static void mmc_sdma_setup_data(dma_haddr_t buf)
{
    writel((u32)buf, HISI_MCI_SDMA_ADDR_LOW);

    return;
}

static void mmc_adma_setup_data(dma_haddr_t buf, u32 len)
{
    struct sdhci_adma2_32_desc *des = (struct sdhci_adma2_32_desc *)(uintptr_t)(g_host.dma_addr);
    u32 base_buf_addr = (u32)buf;
    u32 total_len = 0;
    u32 index = 0;
    u32 remain_size;

    while (total_len < len) {
        des[index].addr = (base_buf_addr + index * MAX_ONE_DES_SIZE);
        remain_size = len - total_len;
        des[index].len = ((remain_size >= MAX_ONE_DES_SIZE) ? 0 : remain_size);
        des[index].cmd = ADMA_DES_ACT(0x2) | ADMA_DES_VALID;
        des[index].cmd |= ((remain_size > MAX_ONE_DES_SIZE) ? 0 : ADMA_DES_END);
        total_len += (remain_size > MAX_ONE_DES_SIZE) ? MAX_ONE_DES_SIZE : remain_size;
        index++;
    }

    writel((uintptr_t)(g_host.dma_addr), HISI_MCI_ADMA_ADDR_LOWER);
    writel(0x0, HISI_MCI_ADMA_ADDR_UPPER);

    return;
}

static s32 mmc_wait_dma_complete(void)
{
    u32 retry_count = MAX_WAIT_TRANSFER_COM_CNT;

    do {
        if (readl(HISI_MCI_INT_ERR_STATUS) & MMC_INT_DMA_INTERRUPT) {
            writel(MMC_INT_DMA_INTERRUPT, HISI_MCI_INT_ERR_STATUS);
            return 0;
        }

        udelay(1);
        retry_count--;
    } while (retry_count);

    printf("[HM]mmc wait dma complete timeout\n");

    return -ETIMEDOUT;
}

static s32 mmc_dma_request(mmc_cmd *cmd, dma_haddr_t buf)
{
    u32 len = cmd->n_block * MMC_BLK_SIZE;
    u32 total_size = 0;
    u32 boundary_size = 0;
    u32 reg_val;
    s32 ret;

    ret = mmc_wait_bus_idle(MMC_TRANSFER_CHECK_BIT);
    if (ret) {
        return ret;
    }

    if (!buf) {
        printf("[HM]bus is null\n");
        return -EINVAL;
    }

    mmc_clear_interrupts(MMC_ALL_INT);

    reg_val = readl(HISI_MCI_CTR_BLK_GAP);
    if ((reg_val & DMA_SELECT_MASK) == 0) {
        boundary_size = mmc_get_boundary();
        total_size += boundary_size;
        mmc_sdma_setup_data(buf);
    } else {
        mmc_adma_setup_data(buf, len);
    }

    mmc_set_block_cfg(cmd->n_block, MMC_BLK_SIZE);
    cmd->dma_en = true;

    ret = mmc_exec_cmd(cmd);
    if (ret) {
        return ret;
    }

    if ((reg_val & DMA_SELECT_MASK) == 0) {
        while (total_size < len) {
            ret = mmc_wait_dma_complete();
            if (ret) {
                return ret;
            }

            mmc_sdma_setup_data(buf + total_size);
            total_size += boundary_size;
        }
    }

    return mmc_wait_transfer_complete();
}

/*****************************************************************************
 函 数 名  : mmc_irq_rw_blcoks
 功能描述  : EMMC读写接口(DMA方式)
 输入参数  : u32 start_addr: 读/写的起始地址
             u32 type: 0:读，1: 写
             u32 num: 读写数据block大小
             dma_haddr_t buf: 外部buffer，存放读写的内容
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_irq_rw_blcoks(u32 start_addr, u32 type, u32 num, dma_haddr_t buf)
{
    s32 ret;
    mmc_cmd cmd = { 0 };

    cmd.arg = start_addr;
    cmd.n_block = num;
    cmd.data_flag = type;
    cmd.opcode = (type == MMC_DATA_READ) ? MMC_READ_MULTIPLE_BLOCK : MMC_WRITE_MULTIPLE_BLOCK;
    cmd.cmd_flag = EMMC_RSP_R1;

    ret = mmc_dma_request(&cmd, buf);
    if (ret) {
        printf("dma request failed(%d)\n", ret);
        return ret;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_non_dma_rw_blcoks
 功能描述  : EMMC读写接口(DMA方式)
 输入参数  : u32 start_addr: 读/写的起始地址
             u32 type: 0:读，1: 写
             u32 num: 读写数据block大小
             u8 *buf: 外部buffer，存放读写的内容
 输出参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_non_dma_rw_blcoks(u32 start_addr, u32 type, u32 num, u8 *buf)
{
    s32 ret;
    mmc_cmd cmd = { 0 };

    cmd.data_flag = type;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.n_block = 1;
    cmd.opcode = (type == MMC_DATA_READ) ? MMC_READ_SINGLE_BLOCK : MMC_WRITE_BLOCK;

    while (num > 0) {
        cmd.arg = start_addr;
        ret = mmc_non_dma_request(&cmd, buf);
        if (ret) {
            printf("[HM] emmc read/write failed\n");
            return ret;
        }

        num--;
        start_addr++;
        buf += MMC_BLK_SIZE;
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : mmc_clr_protect
 功能描述  : 清除用户分区的临时写保护
 输入参数  : addr 扇区保护组地址
 返 回 值  : s32
 说明      : 根据扇区地址所在的保护组清除，若保护类型为上电或永久此函数返回失败

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_clr_protect(u32 addr)
{
    mmc_cmd cmd = { 0 };
    u32 retry = EMMC_SEND_CMD_RETRY_COUNT;
    s32 ret;

    cmd.opcode = MMC_CLR_WRITE_PROT;
    cmd.cmd_flag = EMMC_RSP_R1B;
    cmd.arg = addr;

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        return -1;
    }

    (void)memset(&cmd, 0, sizeof(mmc_cmd));
    cmd.opcode = MMC_SEND_STATUS;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.arg = EMMC_RCA << 16; /* [31-16]:rca,[15-0]:位填充 */

    do {
        ret = mmc_non_dma_request(&cmd, NULL);
        if (ret) {
            printf("[HM] mmc_request error\n");
            return -1;
        }

        if ((cmd.rsp[0] & MMC_STATUS_RDY_FOR_DATA) &&
            (cmd.rsp[0] & MMC_STATUS_CURR_STATE) != MMC_STATE_PRG) {
            return 0;
        } else if (cmd.rsp[0] & MMC_STATUS_MASK) {
            printf("[HM] cmd status error: 0x%x\n", cmd.rsp[0]);
            return -EIO;
        }

        udelay(10); /* delay 10us */
        retry--;
    } while (retry > 0);
    printf("[HM] retry time out\n");

    return -EIO;
}

/*****************************************************************************
 函 数 名  : mmc_enable_reset
 功能描述  : 使能EMMCK颗粒复位
 输入参数  : 无
 输出参数  : 无
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年12月10日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_enable_reset(void)
{
    s32 ret;
    u8 tmp_reg;
    u8 tmp[MMC_BLK_SIZE] = { 0 };
    u8 *buf = tmp;
    s32 retry = 3;

    /* 读取EXT_CSD寄存器 */
    ret = mmc_non_dma_get_ext_csd(buf);
    if (ret) {
        return ret;
    }

    tmp_reg = buf[EXT_CSD_RST_N_FUNCTION];
    if (tmp_reg) {
        return 0;
    }

    /* 使能复位信号 */
    do {
        ret = mmc_switch(EXT_CSD_RST_N_FUNCTION, 0x1);
        if (ret == 0) {
            return 0;
        }

        retry--;
    } while (retry);

    printf("mmc enable reset fail\n");

    return ret;
}

static s32 mmc_exec_divide(struct mmc_div_gp_size *gp_mult, u32 len)
{
    u32 i;
    s32 ret;

    for (i = 0; i < MMC_GPP_NUM; i++) {
        ret = mmc_switch((EXT_CSD_GP_SIZE_BASE + 0 + i * GPP_BASE_OFFSET), gp_mult[i].gp_mult_0);
        if (ret) {
            return ret;
        }

        ret = mmc_switch((EXT_CSD_GP_SIZE_BASE + 0x1 + i * GPP_BASE_OFFSET), gp_mult[i].gp_mult_1);
        if (ret) {
            return ret;
        }

        ret = mmc_switch((EXT_CSD_GP_SIZE_BASE + 0x2 + i * GPP_BASE_OFFSET), gp_mult[i].gp_mult_2);
        if (ret) {
            return ret;
        }
    }

    /* 设置分区属性 */
    ret = mmc_switch(EXT_PARTITIONS_ATTRIBUTE0, 0x11);
    if (ret) {
        return ret;
    }

    /* 设置分区属性 */
    ret = mmc_switch(EXT_PARTITIONS_ATTRIBUTE1, 0x11);
    if (ret) {
        return ret;
    }

    /* 设置完成标志 */
    return mmc_switch(PARTITION_SETTING_COMPLETED, 0x1);
}

s32 mmc_gpp_divide(gpp_size_s *gpp_size)
{
    struct mmc_div_gp_size gp_mult[MMC_GPP_NUM] = {0};
    unsigned int partion_support = PARTITIONING_EN | EXT_ATTRIBUTE_EN;
    unsigned int wp_gp_size, tmp, i;
    unsigned char tmp_buf[MMC_BLK_SIZE] = {0};
    unsigned char *buf = tmp_buf;
    int ret;

    for (i = 0; i < gpp_size->gpp_num; i++) {
        printf("mmcblk0gp%d: %dKB\n", i, gpp_size->gpp_size[i]);
    }
    ret = mmc_non_dma_get_ext_csd(buf);
    if (ret) {
        printf("get ext csd failed\n");
        return ret;
    }

    if (buf[PARTITION_SETTING_COMPLETED] & 0x1) {
        printf("gpp have divided\n");
        return 0;
    }

    if ((buf[EXT_CSD_PARTITIONING_SUPPORT] & partion_support) != partion_support) {
        printf("device not support divide gpp\n");
        return -EINVAL;
    }

    wp_gp_size = MMC_BLK_SIZE * buf[EXT_CSD_HC_WP_GRP_SIZE] * buf[EXT_CSD_HC_ERASE_GRP_SIZE];
    for (i = 0; i < gpp_size->gpp_num; i++) {
        tmp = (gpp_size->gpp_size[i]) / wp_gp_size;
        gp_mult[i].gp_mult_0 = tmp & 0xff;
        gp_mult[i].gp_mult_1 = (tmp & 0xff00) >> 8; /* 向右偏移8位 */
        gp_mult[i].gp_mult_2 = (tmp & 0xff0000) >> 16; /* 向右偏移16位 */
        printf("wp_gp_size :%u\n", wp_gp_size);
        printf("gp_mult_0 :%u\n", gp_mult[i].gp_mult_0);
        printf("gp_mult_1 :%u\n", gp_mult[i].gp_mult_1);
        printf("gp_mult_2 :%u\n", gp_mult[i].gp_mult_2);
    }

    return mmc_exec_divide(gp_mult, MMC_GPP_NUM);
}
