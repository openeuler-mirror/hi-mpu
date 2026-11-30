// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <asm/arch-hi309x/lp_subsys.h>
#include <linux/delay.h>
#include "hi3095_mmc.h"

const u32 g_f_clk[MAX_CLK_COUNT] = { 400000, 300000, 200000, 100000 }; /* clk use 400000, 300000, 200000, 100000 */

/*****************************************************************************
 函 数 名  : mmc_non_dma_change_area
 功能描述  : EMMC切换分区(FIFO方式)
 输入参数  : u32 index: 分区标号,0:user,1-2:boot,3:RPMB,4-7:GPP
             u8 *buffer: 存放扩展寄存器的值
             u32 retry:出错尝试次数
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_non_dma_change_area(u8 index, u32 retry)
{
    s32 ret;
    u8 tmp_reg;
    u8 tmp[MMC_BLK_SIZE] = { 0 };
    u8 *buf = tmp;

    /* check parameter */
    if (index > PART_ACCESS_MASK) {
        return -1;
    }

    /* 读取EXT_CSD寄存器 */
    ret = mmc_non_dma_get_ext_csd(buf);
    if (ret) {
        return ret;
    }

    tmp_reg = buf[EXT_CSD_PART_CONF];
    tmp_reg &= ~PART_ACCESS_MASK;
    tmp_reg |= index;

    /* 切换分区 */
    do {
        ret = mmc_switch(EXT_CSD_PART_CONF, tmp_reg);
        if (ret == 0) {
            return 0;
        }
    } while (--retry);

    printf("[M]change area(0x%x) failed\n", index);
    return ret;
}

static void mmc_controller_rst(void)
{
    u32 retry_count = WAIT_CONTROLLER_RST_COUNT;
    u32 reg_val;

    /* LP分频配置使用默认值2分频 */
    mmc_control_cclk_disable();

    lp_subsys_reg_write(LPSC_SRST_REQ3, EMMC_SRST_REQ_HF | EMMC_SRST_REQ_BUS);

    udelay(100); /* 延时100us， 等待mmc解复位完成 */

    lp_subsys_reg_write(LPSC_RESET_DREQ3, EMMC_SRST_DREQ_HF | EMMC_SRST_DREQ_BUS);
    mmc_control_cclk_enable();

    do {
        lp_subsys_reg_read(LPSC_RESET_ST3, &reg_val);
        if ((reg_val & (EMMC_SRST_ST3_HF | EMMC_SRST_ST3_BUS)) == 0) {
            return;
        }
        udelay(1);
    } while (retry_count--);

    printf("[M] mmc controller reset failed.\n");

    return;
}

static void mmc_controller_hw_init(void)
{
    u32 reg_val;

    /* 选择DMA模式和电压类型 */
    reg_val = MMC_DMA_SELECT(ADMA2_64_SUPPORT) | MMC_SD_BUS_VOLTAGE(0x5);
    /* MMC进行power on */
    reg_val |= MMC_SD_BUS_POWER | MMC_HIGH_SPEED_ENABLE;
    writel(reg_val, HISI_MCI_CTR_BLK_GAP);

    /* 配置分频比 */
    reg_val = MMC_CLK_DIV(0) | MMC_CLK_DLY_DRV(0x7) | MMC_CLK_DLY_SAMPLE(1);
    writel(reg_val, HISI_MCI_CRG_CTRL_0);

    /* 配置分频寄存器div2和 data timeout counter value(asic删除) */
    reg_val = MMC_SDCLK_FREQ_LOWER(1) | MMC_DATA_TIMEOUT_CNT(MMC_DATA_TIMEOUT_COUNTER);
    writel(reg_val, HISI_MCI_CTRL);

    /* 开启时钟 */
    mmc_control_cclk_enable();
    mdelay(1);

    /* 软件强制开始门控 */
    reg_val = readl(HISI_MCI_CRG_CTRL_1);
    reg_val |= MMC_CFG_CTRL_1;
    writel(reg_val, HISI_MCI_CRG_CTRL_1);

    reg_val = readl(HISI_MCI_TIMING_CTRL_0);
    reg_val |= MMC_TIMING_CTRL_0;
    writel(reg_val, HISI_MCI_TIMING_CTRL_0);

    /* 中断enbale */
    writel(MMC_INTERRUPT_STATUS_ENABLE, HISI_MCI_INT_STATUS_EN);
    writel(MMC_INTERRUPT_TRANSFER_COM, HISI_MCI_INT_SIGNAL_EN);

    /* 中断清理 */
    writel(MMC_INTERRUPT_CLEAR, HISI_MCI_INT_ERR_STATUS);

    return;
}

static s32 mmc_phy_zq_cal(void)
{
    u32 count;
    u32 reg_val;

    reg_val = readl(EMMC_PHY_IMPCTRL);
    reg_val &= ~(IMPCTRL_ZCOM_RSP_DLY_MASK);
    /* zcom_rsp_dly set as d'60 */
    reg_val |= ZCOMP_RSP_DLY;
    writel(reg_val, EMMC_PHY_IMPCTRL);

    reg_val = readl(EMMC_PHY_PHYINITCTRL);
    /* zcal_en set 1 to start impedance cal */
    reg_val |= ZCAL_EN;
    /* disable delay measuremnt to wait zq calc ready */
    reg_val &= ~DLYMEAS_EN;
    /* int_en & zcal_en all set to 1 */
    reg_val |= INIT_EN;
    writel(reg_val, EMMC_PHY_PHYINITCTRL);

    count = 0;
    do {
        if (count > WAIT_DONE_MAX_TIMES) { /*  delay total 3000us */
            printf("Phy_zq_cal wait timeout\n");
            printf("Phy init stat: 0x%08x\n", readl(EMMC_PHY_PHYINITSTAT));
            printf("The IMPSTATUS is %x\n", readl(EMMC_PHY_IMPSTATUS));
            return -1;
        }

        udelay(100); // 100us
        count++;
        reg_val = readl(EMMC_PHY_PHYINITCTRL);
    } while (reg_val & INIT_EN);

    return 0;
}

static s32 mmc_phy_init(void)
{
    u32 reg_val;

    // 关闭bist时钟
    reg_val = readl(EMMC_PHY_PHYINITCTRL);
    reg_val |= BIST_CLK;
    writel(reg_val, EMMC_PHY_PHYINITCTRL);

    udelay(MMC_DELAY_100US);

    // 关闭 data enable delay
    writel(0, EMMC_PHY_DATENA_DLY);

    /* pad置为上拉状态，strb下拉，cmd/data上拉 */
    reg_val = PUPD_EN_DATA | PUPD_EN_STROBE | PUPD_EN_CMD | PULLUP_DATA | PULLUP_CMD;
    writel(reg_val, EMMC_PHY_IOCTL_PUPD);

    /* RONSEL设置101，对应输出阻抗33欧 */
    reg_val = readl(EMMC_PHY_IOCTL_OD_RONSEL_2);
    reg_val |= EMMC_RONSEL_2;
    writel(reg_val, EMMC_PHY_IOCTL_OD_RONSEL_2);

    reg_val = readl(EMMC_PHY_IOCTL_RONSEL_1_0);
    reg_val |= EMMC_RONSEL_2;
    writel(reg_val, EMMC_PHY_IOCTL_RONSEL_1_0);

    /* enable phy input output */
    reg_val = readl(EMMC_PHY_IOCTL_IOE);
    reg_val |= DA_EMMC_IE | 0x6ff;
    writel(reg_val, EMMC_PHY_IOCTL_IOE);

    /* 卡关时钟 */
    reg_val = readl(HISI_MCI_CTRL);
    reg_val &= ~MMC_SD_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    // 配置phy tx时钟取反
    reg_val = readl(EMMC_PHY_DLY_CTL1);
    reg_val |= INV_TX_CLK;
    writel(reg_val, EMMC_PHY_DLY_CTL1);

    /* 卡开时钟 */
    reg_val = readl(HISI_MCI_CTRL);
    reg_val |= MMC_SD_CLK_EN;
    writel(reg_val, HISI_MCI_CTRL);

    /* do ZQ Calibration and so on, to be finish */
    return mmc_phy_zq_cal();
}

int emmc_init(void)
{
    u32 retry = 0;
    s32 ret;

    mmc_controller_rst();
    mmc_phy_init();
    mmc_controller_hw_init();

    ret = dma_init();
    if (ret) {
        printf("[M] dma init error\n");
        return ret;
    }

    g_irq_complete_state = MMC_IRQ_IDLE;

    do {
        ret = mmc_config_clock(g_f_clk[retry]);
        if (ret) {
            printf("[M] mmc_config_clock(0x%x) failed\n", retry);
            return ret;
        }

        mdelay(2); /* delay 2 ms */
        ret = mmc_card_ready();
        if (ret == 0) {
            return 0;
        }
        retry++;
    } while (retry < MAX_CLK_COUNT);

    printf("[M] mmc init fail.\n");

    return ret;
}

static s32 mmc_dma_rdwr_data(dma_haddr_t buf, u32 start, u32 num, u32 rw_flag)
{
    dma_haddr_t data_buf = buf;
    u32 start_blk = start;
    u32 total_num = num;
    u32 rdwr_blks;
    s32 ret;

    do {
        printf("%d blocks remaining to read or write\n", total_num);
        rdwr_blks = (total_num > MAX_ONE_TIME_TRANSMIT_BLK) ? MAX_ONE_TIME_TRANSMIT_BLK : total_num;
        total_num -= rdwr_blks;

        ret = mmc_irq_rw_blcoks(start_blk, rw_flag, rdwr_blks, data_buf);
        if (ret) {
            printf("[M]mmc rw blk(%u) failed!\n", num);
            break;
        }

        start_blk += rdwr_blks;
        data_buf += (rdwr_blks * MMC_BLK_SIZE);
    } while (total_num > 0);

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_dma_read
 功能描述  : EMMC读数据接口(DMA方式),要求数据传输的最大size为64M
 输入参数  : dma_haddr_t buf: 待写入的数据地址
             u32 start: 写EMMC的起始block
             u32 num: 写数据的block数量
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数
*****************************************************************************/
s32 mmc_dma_read(unsigned char *buf, u32 start, u32 num)
{
    s32 ret;

    if (!buf || (num == 0)) {
        printf("[M]read param num(%u) error!\n", num);
        return -1;
    }

    ret = mmc_dma_rdwr_data((dma_haddr_t)(uintptr_t)buf, start, num, MMC_DATA_READ);
    mmc_idma_stop();
    g_dma_info.dma_request_state = MMC_REQUEST_NONE;

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_dma_write
 功能描述  : EMMC写数据接口(DMA方式)
 输入参数  : dma_haddr_t buf: 待写入的数据地址
             u32 start: 写EMMC的起始block
             u32 num: 写数据的block数量
             u32 retry:出错尝试次数
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_dma_write(unsigned char *buf, u32 start, u32 num)
{
    s32 ret;

    if (!buf || (num == 0)) {
        printf("[M]write param num(%u) error!\n", num);
        return -1;
    }

    ret = mmc_dma_rdwr_data((dma_haddr_t)(uintptr_t)buf, start, num, MMC_DATA_WRITE);
    mmc_idma_stop();
    g_dma_info.dma_request_state = MMC_REQUEST_NONE;

    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_non_dma_read
 功能描述  : EMMC读数据接口(FIFO方式)
 输入参数  : u8 *buf: 数据的存放地址
             u32 start: 读EMMC的起始block
             u32 num: 读数据的block数量
             u32 retry:出错尝试次数
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_non_dma_read(u8 *buf, u32 start, u32 num, u32 retry)
{
    s32 ret;
    u32 try_times = retry;

    if (!buf || (num == 0)) {
        printf("[M]nondma read param num(%u) error!\n", num);
        return -1;
    }

    try_times = (try_times == 0) ? 1 : try_times;
    do {
        ret = mmc_non_dma_rw_blcoks(start, MMC_DATA_READ, num, buf);
        if (ret == 0) {
            goto READ_EXIT;
        }
    } while (--try_times);

READ_EXIT:
    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_non_dma_write
 功能描述  : EMMC写数据接口(FIFO方式)
 输入参数  : u8 *buf: 数据的存放地址
             u32 start: 写EMMC的起始block
             u32 num: 写数据的block数量
             u32 retry:出错尝试次数
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2018年10月23日
    作    者   : q00445249
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_non_dma_write(u8 *buf, u32 start, u32 num, u32 retry)
{
    s32 ret;
    u32 try_times = retry;

    if (!buf || (num == 0)) {
        printf("[M]nodma write param num(%u) error!\n", num);
        return -1;
    }

    try_times = (try_times == 0) ? 1 : try_times;
    do {
        ret = mmc_non_dma_rw_blcoks(start, MMC_DATA_WRITE, num, buf);
        if (ret == 0) {
            goto WRITE_EXIT;
        }
    } while (--try_times);

WRITE_EXIT:
    return ret;
}

/*****************************************************************************
 函 数 名  : mmc_switch
 功能描述  : 更改存储扩展CSD寄存器值
 输入参数  : index 寄存器标号
             value 寄存器值
 返 回 值  : s32

 修改历史      :
  1.日    期   : 2018年11月14日
    作    者   : h00456716
    修改内容   : 新生成函数

*****************************************************************************/
s32 mmc_switch(u8 index, u8 value)
{
    u32 retries = MMC_SWITCH_TRIES;
    mmc_cmd cmd = { 0 };
    s32 ret;

    cmd.opcode = MMC_SWITCH;
    cmd.cmd_flag = EMMC_RSP_R1B;
    /* [31:26]: 0, [25:24]: access, [23:16]: index, [15:8]: value, [7:3]: 0, [2:0]:command */
    cmd.arg = (MMC_SWITCH_MODE_WRITE_BYTE << MMC_SWITCH_ACCESS) | (index << MMC_SWITCH_INDEX) |
              (value << MMC_SWITCH_VALUE);

    ret = mmc_non_dma_request(&cmd, NULL);
    if (ret) {
        return ret;
    }

    (void)memset(&cmd, 0, sizeof(mmc_cmd));

    /* query device status */
    cmd.opcode = MMC_SEND_STATUS;
    cmd.cmd_flag = EMMC_RSP_R1;
    cmd.arg = EMMC_RCA << 16; /* [31-16]:rca,[15-0]:位填充 */
    do {
        ret = mmc_non_dma_request(&cmd, NULL);
        if (ret) {
            return ret;
        } else {
            if ((cmd.rsp[0] & MMC_STATUS_RDY_FOR_DATA) &&
                (cmd.rsp[0] & MMC_STATUS_CURR_STATE) != MMC_STATE_PRG) {
                break;
            } else if (cmd.rsp[0] & MMC_STATUS_MASK) {
                printf("[HM]cmd response error: 0x%x\n", cmd.rsp[0]);
                return -1;
            }
        }
        udelay(1);
    } while (retries--);

    return 0;
}

s32 mmc_get_cur_area(u32 index, u8 *value)
{
    s32 ret;
    u8 tmp[MMC_BLK_SIZE] = { 0 };
    u8 *buf = tmp;

    if (!value) {
        return -1;
    }
    /* 读取EXT_CSD寄存器 */
    ret = mmc_non_dma_get_ext_csd(buf);
    if (ret) {
        return ret;
    }

    *value = buf[index] & PART_ACCESS_MASK;

    return 0;
}