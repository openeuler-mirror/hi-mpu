// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * i2s driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include "comm_knl_api.h"
#include "i2s.h"
#include "i2s_usr_api.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "i2s_core.h"

void i2s_soft_reset(void)
{
    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR, I2S_RST_MASK, 0x1);
    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_RESET_DREQ2_OFFSET_ADDR, I2S_RST_MASK, 0x1);
}

s32 aiao_init(i2s_dev_s *i2s_dev)
{
    s32 ret;

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    writel(i2s_dev->phys_mmz_addr, i2s_dev->i2s_base + I2S_BUFF_SADDR_LOW_OFFSET);
    writel(I2S_DDR_SIZE, i2s_dev->i2s_base + I2S_BUFF_SIZE_OFFSET);
    writel(I2S_TRANS_SIZE, i2s_dev->i2s_base + I2S_TRANS_SIZE_OFFSET);

    writel(OUTSTAND_CFG, i2s_dev->i2s_base + I2S_VHB_OUTSTANDING_OFFSET);
    // Clock Configuation
    writel(AIAO_MCLK_DIV, i2s_dev->i2s_base + I2S_CRG_CFG0);
    writel(SWITCH_BCLK_CFG, i2s_dev->i2s_base + I2S_SWITCH_BCLK);

    /* Enable the interrupt enable for TX channel 0 and trans int interrupt enable. */
    writel(AIAO_INT_CFG, i2s_dev->i2s_base + AIAO_INT_ENA);
    writel(I2S_TRANS_INT, i2s_dev->i2s_base + I2S_INI_ENA_OFFSET);

    i2s_dev->dsp_ctrl.bits.volume = DEFAULT_VOLUME;
    i2s_dev->dsp_ctrl.bits.tx_enable = 0x1;
    writel(i2s_dev->dsp_ctrl.val, i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);

    up(&i2s_dev->sem);

    return 0;
}

static u32 i2s_get_busy_size(i2s_dev_s *i2s_dev)
{
    u32 rptr;
    u32 wptr;

    rptr = readl(i2s_dev->i2s_base + I2S_BUFF_RPTR_OFFSET);
    wptr = readl(i2s_dev->i2s_base + I2S_BUFF_WPTR_OFFSET);

    /* 该情况不会出现，除非芯片异常 */
    if (rptr > i2s_dev->capability) {
        rptr = i2s_dev->capability;
        LOG(LOG_WARN, "i2s read rptr reg_val err!");
    }

    return (wptr >= rptr) ? (wptr - rptr) : (i2s_dev->capability - rptr + wptr);
}

u32 i2s_query_buf_info(i2s_dev_s *i2s_dev, bool mode)
{
    u32 size;

    size = i2s_get_busy_size(i2s_dev);
    if (size > i2s_dev->capability) {
        LOG(LOG_ERROR, "get size is larger than capability, busy size: %u", size);
        return 0;
    }

    if (mode) {
        return size;
    }

    size = i2s_dev->capability - size;

    return size >= I2S_TX_MIN_UNIT ? size : 0;
}

static u32 circ_buf_write(i2s_dev_s *i2s_dev, const u8 *from, u32 len)
{
    u32 wptr_pos;

    wptr_pos = readl(i2s_dev->i2s_base + I2S_BUFF_WPTR_OFFSET);
    if ((len == 0) || (circ_buf_write_data(i2s_dev, from, len, wptr_pos) != len)) {
        return 0;
    }

    wptr_pos = saturate_add(wptr_pos, len, i2s_dev->capability);
    writel(wptr_pos, i2s_dev->i2s_base + I2S_BUFF_WPTR_OFFSET);

    return len;
}

u32 i2s_write_data(i2s_dev_s *i2s_dev, const u8 *from, u32 len)
{
    u32 free_size;

    free_size = i2s_query_buf_info(i2s_dev, FREE_SIZE);
    if (free_size < len) {
        LOG(LOG_ERROR, "free_size less than len!, free size: %u", free_size);
        return 0;
    }

    return circ_buf_write(i2s_dev, from, len);
}

s32 i2s_mute(bool enable, i2s_dev_s *i2s_dev)
{
    s32 ret;

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    if (enable) {
        i2s_dev->dsp_ctrl.bits.mute_en = 1;
    } else {
        i2s_dev->dsp_ctrl.bits.mute_en = 0;
    }

    writel(i2s_dev->dsp_ctrl.val, i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);

    up(&i2s_dev->sem);

    return ret;
}

s32 i2s_tx_enable(bool enable, i2s_dev_s *i2s_dev)
{
    s32 ret;

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    if (enable) {
        i2s_dev->dsp_ctrl.bits.tx_enable = 0;                                       /* 防pop音 */
        writel(i2s_dev->dsp_ctrl.val, i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);
    }

    i2s_dev->dsp_ctrl.bits.tx_enable = enable;
    writel(i2s_dev->dsp_ctrl.val, i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);

    up(&i2s_dev->sem);

    return 0;
}

s32 i2s_cfg(i2s_cfg_s *cfg, i2s_dev_s *i2s_dev)
{
    s32 ret;

    if (cfg->precision != PRECIS_24BIT && cfg->precision != PRECIS_16BIT) {
        LOG(LOG_ERROR, "precision value is invaild!, precision: %u", cfg->precision);
        return -EINVAL;
    }

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    i2s_dev->if_attri.bits.ch_num = (cfg->channel == false) ? 0 : 1;
    i2s_dev->if_attri.bits.precision = cfg->precision;

    switch (cfg->fs) {
        case FS_8:
            i2s_dev->crg_cfg.bits.bclk_div = BCLK_DIV_CFG_12;
            i2s_dev->crg_cfg.bits.fsclk_div = FSCLK_DIV_CFG_64;
            break;

        case FS_16:
            i2s_dev->crg_cfg.bits.bclk_div = BCLK_DIV_CFG_6;
            i2s_dev->crg_cfg.bits.fsclk_div = FSCLK_DIV_CFG_64;
            break;

        case FS_32:
            i2s_dev->crg_cfg.bits.bclk_div = BCLK_DIV_CFG_3;
            i2s_dev->crg_cfg.bits.fsclk_div = FSCLK_DIV_CFG_64;
            break;

        case FS_48:
            i2s_dev->crg_cfg.bits.bclk_div = BCLK_DIV_CFG_2;
            i2s_dev->crg_cfg.bits.fsclk_div = FSCLK_DIV_CFG_64;
            break;
        
        case FS_96:
            i2s_dev->crg_cfg.bits.bclk_div = BCLK_DIV_CFG_1;
            i2s_dev->crg_cfg.bits.fsclk_div = FSCLK_DIV_CFG_64;
            break;

        default:
            LOG(LOG_ERROR, "fs value is invaild!, fs: %u", cfg->fs);
            up(&i2s_dev->sem);
            return -EINVAL;
    }

    writel(i2s_dev->crg_cfg.val, i2s_dev->i2s_base + I2S_CRG_CFG1);
    writel(i2s_dev->if_attri.val, i2s_dev->i2s_base + I2S_IF_ATTRI_OFFSET);

    up(&i2s_dev->sem);

    return ret;
}

s32 i2s_info_parse(i2s_dev_s *i2s_dev)
{
    s32 ret;
 
    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }
 
    i2s_dev->dsp_ctrl.val = readl(i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);
    i2s_dev->if_attri.val = readl(i2s_dev->i2s_base + I2S_IF_ATTRI_OFFSET);
    i2s_dev->crg_cfg.val = readl(i2s_dev->i2s_base + I2S_CRG_CFG1);
 
    up(&i2s_dev->sem);
 
    return ret;
}