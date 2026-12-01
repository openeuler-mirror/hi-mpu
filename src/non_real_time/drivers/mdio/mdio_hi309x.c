// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mdio module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/phy.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>

#include "mdio_csr_addr_define.h"
#include "mdio_c_union_define.h"
#include "mdio_usr_api.h"
#include "comm_knl_api.h"
#include "io_cfg_api.h"
#include "scene_mgmt_usr_api.h"
#include "mdio_pdata.h"
#include "mdio_hi309x.h"

static s32 mdio_wait_ready(struct mdio_pdata *pdata)
{
    u_mdio_command_reg mdio_cmd;
    u32 cnt = MAX_WAIT_CNT;

    while (cnt) {
        mdio_cmd.val = ioread32(pdata->base + MDIO_CSR_COMMAND_REG_OFFSET_ADDR);
        if (mdio_cmd.bits.mdio_start == 0) {
            break;
        }

        udelay(10); /* total wait 10 ms, 1000 cycles */
        cnt--;
    };

    if (cnt == 0) {
        return -ETIMEDOUT;
    }

    return 0;
}

static s32 mdio_check_sta(struct mdio_pdata *pdata)
{
    u_mdio_sta_reg mdio_sta;
    s32 ret;

    ret = mdio_wait_ready(pdata);
    if (ret) {
        LOG(LOG_ERROR, "mdio(%u) wait ready timeout!", pdata->mdio_id);
        return ret;
    }

    mdio_sta.val = ioread32(pdata->base + MDIO_CSR_STA_REG_OFFSET_ADDR);
    if (mdio_sta.bits.mdio_sta) {
        LOG(LOG_ERROR, "mdio(%u) check sta is err!", pdata->mdio_id);
        return -EFAULT;
    }

    return 0;
}

static void mdio_address_config(struct mdio_pdata *pdata, u32 reg_addr)
{
    u_mdio_addr_reg mdio_addr;

    mdio_addr.val = 0;
    mdio_addr.bits.mdio_address = reg_addr;
    iowrite32(mdio_addr.val, pdata->base + MDIO_CSR_ADDR_REG_OFFSET_ADDR);

    return;
}

static void mdio_wdata_config(struct mdio_pdata *pdata, u32 value)
{
    u_mdio_wdata_reg mdio_wdata;

    mdio_wdata.val = 0;
    mdio_wdata.bits.mdio_wdata = value;
    iowrite32(mdio_wdata.val, pdata->base + MDIO_CSR_WDATA_REG_OFFSET_ADDR);

    return;
}

static void mdio_cmd_send(struct mdio_pdata *pdata, u32 prt_addr, u32 dev_addr, u32 stype, u32 op_code)
{
    u_mdio_command_reg mdio_cmd;

    mdio_cmd.val = ioread32(pdata->base + MDIO_CSR_COMMAND_REG_OFFSET_ADDR);
    mdio_cmd.bits.mdio_st = stype;
    mdio_cmd.bits.mdio_start = 1;
    mdio_cmd.bits.mdio_op = op_code;
    mdio_cmd.bits.mdio_prtad = prt_addr;
    mdio_cmd.bits.mdio_devad = dev_addr;
    iowrite32(mdio_cmd.val, pdata->base + MDIO_CSR_COMMAND_REG_OFFSET_ADDR);

    return;
}

static s32 mdio_read_check(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 *val)
{
    /* 参数检查 */
    if (!val) {
        LOG(LOG_ERROR, "parm: val is NULL!");
        return -EINVAL;
    }

    if (mdio_id >= MDIO_MAX_DRV_NUM || phy_addr > MDIO_CLUSE22_MAX_PHY_ADDR ||
        reg_addr > MDIO_CLUSE22_MAX_PHY_REG_ADDR) {
        LOG(LOG_ERROR, "parm: mdio_id(%u) phy_addr(0x%x) reg_addr(0x%x) is invalid!",
            mdio_id, phy_addr, reg_addr);
        return -EINVAL;
    }

    return 0;
}

static s32 mdio_read_clause22(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 *val, struct mdio_pdata *pdata)
{
    u_mdio_sta_reg mdio_sta;
    u32 retry_count = 1;
    u32 rd_data;
    int retry = 0;

    if (mdio_wait_ready(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) read22 is busy!", mdio_id);

        up(&pdata->mdio_wr_sem);
        return -EBUSY;
    }

    do {
        retry = 0;
        mdio_cmd_send(pdata, phy_addr, reg_addr, MDIO_ST_22, MDIO_ST22_READ);

        if (mdio_check_sta(pdata)) {
        mdio_sta.val = ioread32(pdata->base + MDIO_CSR_STA_REG_OFFSET_ADDR);
            if ((retry_count != 0) && (mdio_sta.bits.mdio_sta)) {
                retry_count--;
                retry = 1;
            } else {
                LOG(LOG_ERROR, "mdio(%u) read22 check error!", mdio_id);
            up(&pdata->mdio_wr_sem);
                return -EFAULT;
            }
        }
    } while (retry != 0);

    rd_data = ioread32(pdata->base + MDIO_CSR_RDATA_REG_OFFSET_ADDR);
    *val = rd_data & 0xffff;

    return 0;
}

s32 mdio_read_22(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 *val)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_read_check(mdio_id, phy_addr, reg_addr, val);
    if (ret) {
        return ret;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) read22 down_interruptible failed!", mdio_id);
        return -EBUSY;
    }

    ret = mdio_read_clause22(mdio_id, phy_addr, reg_addr, val, pdata);

    up(&pdata->mdio_wr_sem);

    return ret;
}
EXPORT_SYMBOL(mdio_read_22);

static s32 mdio_write_check(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 value)
{
    /* 入参判断 */
    if (mdio_id >= MDIO_MAX_DRV_NUM || phy_addr > MDIO_CLUSE22_MAX_PHY_ADDR ||
        reg_addr > MDIO_CLUSE22_MAX_PHY_REG_ADDR || value > MDIO_MAX_WRITE_VALUE) {
        LOG(LOG_ERROR, "parm: mdio_id(%u) phy_addr(0x%x) reg_addr(0x%x) value(0x%x) is invalid!",
            mdio_id, phy_addr, reg_addr, value);
        return -EINVAL;
    }

    return 0;
}

static s32 mdio_write_clause22(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 value, struct mdio_pdata *pdata)
{
    u_mdio_sta_reg mdio_sta;
    u32 retry_count = 1;
    int retry = 0;

    if (mdio_wait_ready(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) write22 is busy!", mdio_id);

        up(&pdata->mdio_wr_sem);
        return -EBUSY;
    }

    do {
        retry = 0;
        mdio_wdata_config(pdata, value);

        mdio_cmd_send(pdata, phy_addr, reg_addr, MDIO_ST_22, MDIO_ST22_WRITE);

        if (mdio_check_sta(pdata)) {
        mdio_sta.val = ioread32(pdata->base + MDIO_CSR_STA_REG_OFFSET_ADDR);
            if ((retry_count != 0) && (mdio_sta.bits.mdio_sta)) {
                retry_count--;
                retry = 1;
            } else {
                LOG(LOG_ERROR, "mdio(%u) write22 check error!", mdio_id);
            up(&pdata->mdio_wr_sem);
                return -EFAULT;
            }
        }
    } while (retry != 0);

    return 0;
}

s32 mdio_write_22(u32 mdio_id, u32 phy_addr, u32 reg_addr, u32 value)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_write_check(mdio_id, phy_addr, reg_addr, value);
    if (ret) {
        return ret;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }
    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) write22 down_interruptible failed!", mdio_id);
        return -EBUSY;
    }

    ret = mdio_write_clause22(mdio_id, phy_addr, reg_addr, value, pdata);

    /* 释放信号量 */
    up(&pdata->mdio_wr_sem);

    return ret;
}
EXPORT_SYMBOL(mdio_write_22);

s32 mdio_read_ext(u32 mdio_id, u32 phy_addr, u32 rw_reg_1, u32 wr_value_1, u32 rw_reg_2, u32 *val)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_write_check(mdio_id, phy_addr, rw_reg_1, wr_value_1);
    if (ret) {
        return ret;
    }

    ret = mdio_read_check(mdio_id, phy_addr, rw_reg_2, val);
    if (ret) {
        return ret;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) down_interruptible failed!", mdio_id);
        return -EBUSY;
    }

    ret = mdio_write_clause22(mdio_id, phy_addr, rw_reg_1, wr_value_1, pdata);
    if (ret) {
        goto exit;
    }

    /* 按page方式扩展寄存器的phy切page后，需要延时 */
    mdelay(1);

    ret = mdio_read_clause22(mdio_id, phy_addr, rw_reg_2, val, pdata);

exit:
    /* 释放信号量 */
    up(&pdata->mdio_wr_sem);

    return ret;
}
EXPORT_SYMBOL(mdio_read_ext);

s32 mdio_write_ext(u32 mdio_id, u32 phy_addr, u32 rw_reg_1, u32 wr_value_1, u32 rw_reg_2, u32 value)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_write_check(mdio_id, phy_addr, rw_reg_1, wr_value_1);
    if (ret) {
        return ret;
    }

    ret = mdio_write_check(mdio_id, phy_addr, rw_reg_2, value);
    if (ret) {
        return ret;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) down_interruptible failed!", mdio_id);
        return -EBUSY;
    }

    ret = mdio_write_clause22(mdio_id, phy_addr, rw_reg_1, wr_value_1, pdata);
    if (ret) {
        goto exit;
    }

    /* 按page方式扩展寄存器的phy切page后，需要延时 */
    mdelay(1);

    ret = mdio_write_clause22(mdio_id, phy_addr, rw_reg_2, value, pdata);

exit:
    /* 释放信号量 */
    up(&pdata->mdio_wr_sem);

    return ret;
}
EXPORT_SYMBOL(mdio_write_ext);

static s32 mdio_rw45_send_addr(u32 mdio_id, u32 prt_addr, u32 dev_addr, u32 reg_addr_16bit)
{
    struct mdio_pdata *pdata;

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    /* step1: 配置phy dev中的寄存器地址 */
    mdio_address_config(pdata, reg_addr_16bit);

    /* step2: 发送写地址命令 */
    mdio_cmd_send(pdata, prt_addr, dev_addr, MDIO_ST_45, MDIO_ST45_WRITE_ADDR);

    /* step3: 等待写地址命令完成 */
    if (mdio_check_sta(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) rw45 send_addr(0x%x) check err!", mdio_id, reg_addr_16bit);
        return -EFAULT;
    }

    return 0;
}

static s32 mdio_rd45_read_data(u32 mdio_id, u32 prt_addr, u32 dev_addr, u32 *rd_data_16bit)
{
    struct mdio_pdata *pdata;

    if (!rd_data_16bit) {
        LOG(LOG_ERROR, "mdio(%u) read45 rd_data_16bit is NULL!", mdio_id);
        return -EINVAL;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    /* step1: 发送读数据命令 */
    mdio_cmd_send(pdata, prt_addr, dev_addr, MDIO_ST_45, MDIO_ST45_READ);

    /* step2: 等待mdio完成 */
    if (mdio_check_sta(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) read45 check err!", mdio_id);
        return -EFAULT;
    }

    /* step3: 读取16bit数据 */
    *rd_data_16bit = ioread32(pdata->base + MDIO_CSR_RDATA_REG_OFFSET_ADDR);

    return 0;
}

static s32 mdio_wr45_write_data(u32 mdio_id, u32 prt_addr, u32 dev_addr, u32 wr_data_16bit)
{
    struct mdio_pdata *pdata;

    pdata = mdio_get_pdata_by_id(mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_id);
        return -EINVAL;
    }

    /* step1: 配置写的值 */
    mdio_wdata_config(pdata, wr_data_16bit);

    /* step2: 发送写数据命令 */
    mdio_cmd_send(pdata, prt_addr, dev_addr, MDIO_ST_45, MDIO_ST45_WRITE_DATA);

    /* step3: 等待写命令完成 */
    if (mdio_check_sta(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) write45(%u) check error!", mdio_id, wr_data_16bit);
        return -EFAULT;
    }

    return 0;
}

static s32 mdio_read_45_check_parameter(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    u32 reg_addr_max = rw45_xbit ? MDIO_CLUSE45_MAX_PHY_REG_ADDR_32BIT : MDIO_CLUSE45_MAX_PHY_REG_ADDR;
    u32 mdio_id = mdio_rw45->mdio_id;
    u32 prt_addr = mdio_rw45->prt_addr;
    u32 dev_addr = mdio_rw45->dev_addr;
    u32 reg_addr = mdio_rw45->reg_addr;

    if (mdio_id >= MDIO_MAX_DRV_NUM || prt_addr > MDIO_CLUSE45_MAX_PHY_ADDR ||
        dev_addr > MDIO_CLUSE45_MAX_PHY_DEV_ADDR || reg_addr > reg_addr_max) {
        LOG(LOG_ERROR, "mdio read45 parm: mdio_id(%u) prt_addr(0x%x) dev_addr(0x%x) reg_addr(0x%x) is invalid",
            mdio_id, prt_addr, dev_addr, reg_addr);
        return -EINVAL;
    }

    return 0;
}

static s32 mdio_read_45_address_config(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    s32 ret;

    if (rw45_xbit == MDIO_ST45_RW_32BIT) {
        /* 配置phy dev中的寄存器地址，高16位 */
        ret = mdio_rw45_send_addr(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                                  mdio_rw45->dev_addr, (mdio_rw45->reg_addr >> MDIO_ST45_RW_OFFSET) &
                                  MDIO_ST45_RW_MASK);
        if (ret) {
            return ret;
        }
    }

    /* 配置phy dev中的寄存器地址，低16位 */
    return mdio_rw45_send_addr(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                               mdio_rw45->dev_addr, mdio_rw45->reg_addr & MDIO_ST45_RW_MASK);
}

static s32 mdio_read_45_data_read(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    u32 rd_data;
    s32 ret;

    if (rw45_xbit == MDIO_ST45_RW_32BIT) {
        /* 读取数据高16位 */
        if ((ret = mdio_rd45_read_data(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                                       mdio_rw45->dev_addr, &rd_data)) != 0) {
            LOG(LOG_ERROR, "mdio(%u) read45 high 16bit data failed!", mdio_rw45->mdio_id);
            return ret;
        }
        mdio_rw45->value = (rd_data & MDIO_ST45_RW_MASK) << MDIO_ST45_RW_OFFSET;
    } else {
        mdio_rw45->value = 0;
    }

    /* 读取数据低16位 */
    if ((ret = mdio_rd45_read_data(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                                   mdio_rw45->dev_addr, &rd_data)) != 0) {
        return ret;
    }
    mdio_rw45->value |= rd_data & MDIO_ST45_RW_MASK;

    return 0;
}

static s32 mdio_read_45(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_read_45_check_parameter(mdio_rw45, rw45_xbit);
    if (ret) {
        return -EINVAL;
    }

    pdata = mdio_get_pdata_by_id(mdio_rw45->mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_rw45->mdio_id);
        return -EINVAL;
    }

    /* 获取信号量 */
    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) read45 down_interruptible failed!", mdio_rw45->mdio_id);
        return -EBUSY;
    }

    if (mdio_wait_ready(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) read45 is busy!", mdio_rw45->mdio_id);
        ret = -EBUSY;
        goto exit;
    }

    ret = mdio_read_45_address_config(mdio_rw45, rw45_xbit);
    if (ret) {
        goto exit;
    }

    ret = mdio_read_45_data_read(mdio_rw45, rw45_xbit);
    if (ret) {
        goto exit;
    }

exit:
    up(&pdata->mdio_wr_sem);
    return ret;
}

static s32 mdio_write_45_check_param(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    u32 reg_addr_max = rw45_xbit ? MDIO_CLUSE45_MAX_PHY_REG_ADDR_32BIT : MDIO_CLUSE45_MAX_PHY_REG_ADDR;
    u32 value_max = rw45_xbit ? MDIO_MAX_WRITE_VALUE_32BIT : MDIO_MAX_WRITE_VALUE;
    u32 mdio_id = mdio_rw45->mdio_id;
    u32 prt_addr = mdio_rw45->prt_addr;
    u32 dev_addr = mdio_rw45->dev_addr;
    u32 reg_addr = mdio_rw45->reg_addr;
    u32 value = mdio_rw45->value;

    if (mdio_id >= MDIO_MAX_DRV_NUM || prt_addr > MDIO_CLUSE45_MAX_PHY_ADDR || value > value_max ||
        dev_addr > MDIO_CLUSE45_MAX_PHY_DEV_ADDR || reg_addr > reg_addr_max) {
        LOG(LOG_ERROR, "mdio write45 parm mdio_id(%u) prt_addr(0x%x) dev_addr(0x%x) reg_addr(0x%x) value(0x%x) invalid",
            mdio_id, prt_addr, dev_addr, reg_addr, value);
        return -EINVAL;
    }

    return 0;
}

static s32 mdio_write_45(mdio_rw45_s *mdio_rw45, u32 rw45_xbit)
{
    struct mdio_pdata *pdata;
    s32 ret;

    ret = mdio_write_45_check_param(mdio_rw45, rw45_xbit);
    if (ret) {
        return -EINVAL;
    }

    pdata = mdio_get_pdata_by_id(mdio_rw45->mdio_id);
    if (pdata == NULL) {
        LOG(LOG_ERROR, "mdio(%u) not init", mdio_rw45->mdio_id);
        return -EINVAL;
    }

    /* 获取信号量 */
    if (down_interruptible(&pdata->mdio_wr_sem)) {
        LOG(LOG_ERROR, "mdio(%u) write45 down_interruptible failed!", mdio_rw45->mdio_id);
        return -EBUSY;
    }

    /* step1: 等待mdio空闲 */
    if (mdio_wait_ready(pdata)) {
        LOG(LOG_ERROR, "mdio(%u) write45 is busy!", mdio_rw45->mdio_id);
        ret = -EBUSY;
        goto exit;
    }

    if (rw45_xbit == MDIO_ST45_RW_32BIT) {
        /* step2: 配置phy dev中的寄存器地址，高16位 */
        ret = mdio_rw45_send_addr(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                                  mdio_rw45->dev_addr, (mdio_rw45->reg_addr >> MDIO_ST45_RW_OFFSET) &
                                  MDIO_ST45_RW_MASK);
        if (ret) {
            LOG(LOG_ERROR, "mdio(%u) write45 high 16bit addr failed!", mdio_rw45->mdio_id);
            goto exit;
        }
    }

    /* step3: 配置phy dev中的寄存器地址，低16位 */
    ret = mdio_rw45_send_addr(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                              mdio_rw45->dev_addr, mdio_rw45->reg_addr & MDIO_ST45_RW_MASK);
    if (ret) {
        goto exit;
    }

    if (rw45_xbit == MDIO_ST45_RW_32BIT) {
        /* step4: 配置写入数据, 高16位 */
        ret = mdio_wr45_write_data(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                                   mdio_rw45->dev_addr, (mdio_rw45->value >> MDIO_ST45_RW_OFFSET) & MDIO_ST45_RW_MASK);
        if (ret) {
            LOG(LOG_ERROR, "mdio(%u) write45 high 16bit data failed!", mdio_rw45->mdio_id);
            goto exit;
        }
    }

    /* step5: 配置写入数据, 低16位 */
    ret = mdio_wr45_write_data(mdio_rw45->mdio_id, mdio_rw45->prt_addr,
                               mdio_rw45->dev_addr, mdio_rw45->value & MDIO_ST45_RW_MASK);

exit:
    up(&pdata->mdio_wr_sem);
    return ret;
}

static irqreturn_t mdio_isr(s32 irq, void *p)
{
    u_mdio_auto_intr mdio_auto_intr;
    struct mdio_pdata *pdata = (struct mdio_pdata *)p;

    mdio_auto_intr.val = ioread32(pdata->base + MDIO_CSR_AUTO_INTR_OFFSET_ADDR);
    LOG(LOG_ERROR, "gmac(mask:%u) link is changed!", mdio_auto_intr.val);
    iowrite32(mdio_auto_intr.val, pdata->base + MDIO_CSR_AUTO_INTR_OFFSET_ADDR);

    return IRQ_HANDLED;
}

static s32 mdio_init(struct mdio_pdata *pdata, u32 freq)
{
    u_mdio_command_reg mdio_command;

    if (pdata->mdio_id >= MDIO_MAX_DRV_NUM) {
        LOG(LOG_ERROR, "mdio init mdio_id(%u) is invalid!", pdata->mdio_id);
        return -EINVAL;
    }

    mdio_command.val = 0;
    mdio_command.bits.mdio_clk_sel_exp = ((freq >> 1) & 0x1);
    mdio_command.bits.mdio_clk_sel = (freq & 0x1);
    mdio_command.bits.mdio_auto_scan = 0;
    iowrite32(mdio_command.val, pdata->base + MDIO_CSR_COMMAND_REG_OFFSET_ADDR);

    return 0;
}

static s32 mdio_open(struct inode *inodes, struct file *filp)
{
    return 0;
}

static s32 mdio_release(struct inode *inodes, struct file *filp)
{
    return 0;
}

static s32 mdio_ioctl_read(unsigned long arg)
{
    mdio_ioctl_read_s ioctl_read;
    u32 value = 0;
    s32 ret;

    if (copy_from_user(&ioctl_read, (void __user *)(uintptr_t)arg, sizeof(mdio_ioctl_read_s))) {
        LOG(LOG_ERROR, "mdio read copy_from_user failed!");
        return -EFAULT;
    }

    ret = mdio_read_22(ioctl_read.mdio_id, ioctl_read.phy_addr, ioctl_read.reg_addr, &value);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)ioctl_read.value, &value, sizeof(value))) {
        LOG(LOG_ERROR, "mdio read copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

static s32 mdio_ioctl_write(unsigned long arg)
{
    mdio_ioctl_write_s ioctl_write;

    if (copy_from_user(&ioctl_write, (void __user *)(uintptr_t)arg, sizeof(mdio_ioctl_write_s))) {
        LOG(LOG_ERROR, "mdio write copy_from_user fail!");
        return -EFAULT;
    }

    return mdio_write_22(ioctl_write.mdio_id, ioctl_write.phy_addr, ioctl_write.reg_addr, ioctl_write.value);
}

static s32 mdio_ioctl_read45(unsigned long arg, u32 rw45_xbit)
{
    mdio_rw45_s mdio_rw45;
    s32 ret;

    if (copy_from_user(&mdio_rw45, (void __user *)(uintptr_t)arg, sizeof(mdio_rw45_s))) {
        LOG(LOG_ERROR, "mdio read copy_from_user failed!");
        return -EFAULT;
    }

    ret = mdio_read_45(&mdio_rw45, rw45_xbit);
    if (ret) {
        LOG(LOG_ERROR, "mdio read45(%u) addr(0x%x) failed!", rw45_xbit, mdio_rw45.reg_addr);
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &mdio_rw45, sizeof(mdio_rw45_s))) {
        LOG(LOG_ERROR, "mdio read copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

static s32 mdio_ioctl_write45(unsigned long arg, u32 rw45_xbit)
{
    mdio_rw45_s mdio_rw45;

    if (copy_from_user(&mdio_rw45, (void __user *)(uintptr_t)arg, sizeof(mdio_rw45_s))) {
        LOG(LOG_ERROR, "mdio write45 copy_from_user fail!");
        return -EFAULT;
    }

    return mdio_write_45(&mdio_rw45, rw45_xbit);
}

static s32 mdio_ioctl_read_ext(unsigned long arg)
{
    mdio_ioctl_read_ext_s ioctl_read_ext;
    u32 value = 0;
    s32 ret;

    if (copy_from_user(&ioctl_read_ext, (void __user *)(uintptr_t)arg, sizeof(mdio_ioctl_read_ext_s))) {
        LOG(LOG_ERROR, "mdio read ext copy_from_user failed!");
        return -EFAULT;
    }

    ret = mdio_read_ext(ioctl_read_ext.mdio_id, ioctl_read_ext.phy_addr, ioctl_read_ext.rw_reg_1,
                        ioctl_read_ext.wr_value_1, ioctl_read_ext.rw_reg_2, &value);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)ioctl_read_ext.value, &value, sizeof(value))) {
        LOG(LOG_ERROR, "mdio read ext copy_to_user failed!");
        return -EFAULT;
    }

    return 0;
}

static s32 mdio_ioctl_write_ext(unsigned long arg)
{
    mdio_ioctl_write_ext_s ioctl_write_ext;

    if (copy_from_user(&ioctl_write_ext, (void __user *)(uintptr_t)arg, sizeof(mdio_ioctl_write_ext_s))) {
        LOG(LOG_ERROR, "mdio write ext copy_from_user fail!");
        return -EFAULT;
    }

    return mdio_write_ext(ioctl_write_ext.mdio_id, ioctl_write_ext.phy_addr, ioctl_write_ext.rw_reg_1,
                          ioctl_write_ext.wr_value_1, ioctl_write_ext.rw_reg_2, ioctl_write_ext.value);
}

static long mdio_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case MDIO_CMD_READ:
            ret = mdio_ioctl_read(arg);
            break;

        case MDIO_CMD_WRITE:
            ret = mdio_ioctl_write(arg);
            break;

        case MDIO_CMD_READ45:
            ret = mdio_ioctl_read45(arg, MDIO_ST45_RW_16BIT);
            break;

        case MDIO_CMD_WRITE45:
            ret = mdio_ioctl_write45(arg, MDIO_ST45_RW_16BIT);
            break;

        case MDIO_CMD_READ45_32BIT:
            ret = mdio_ioctl_read45(arg, MDIO_ST45_RW_32BIT);
            break;

        case MDIO_CMD_WRITE45_32BIT:
            ret = mdio_ioctl_write45(arg, MDIO_ST45_RW_32BIT);
            break;

        case MDIO_CMD_WRITE_EXT:
            ret = mdio_ioctl_write_ext(arg);
            break;

        case MDIO_CMD_READ_EXT:
            ret = mdio_ioctl_read_ext(arg);
            break;

        default:
            LOG(LOG_ERROR, "mdio cmd(0x%x) isn't support!", _IOC_NR(cmd));
            ret = -EINVAL;
    }

    return ret;
}

const struct file_operations g_mdio_fops = {
    .owner = THIS_MODULE,
    .open = mdio_open,
    .release = mdio_release,
    .unlocked_ioctl = mdio_ioctl,
};

static s32 mdio_remove(struct platform_device *pdev)
{
    struct mdio_pdata *pdata = platform_get_drvdata(pdev);

    if (!pdata) {
        return 0;
    }

    if (pdata->mdio_dev) {
        comm_cleanup_dev(pdata->mdio_dev);
        kfree(pdata->mdio_dev);
        pdata->mdio_dev = NULL;
    }

    if (pdata->mdio_virq) {
        free_irq(pdata->mdio_virq, pdata);
        pdata->mdio_virq = 0;
    }

    if (pdata->base) {
        iounmap((void *)pdata->base);
        pdata->base = NULL;
    }

    if (pdata->mdio_id < MDIO_MAX_DRV_NUM) {
        mdio_clear_pdata(pdata->mdio_id);
    }

    kfree(pdata);
    return 0;
}

static s32 mdio_workable(struct device_node *node, u32 *mdio_id)
{
    if (of_property_read_u32(node, "mdio_id", mdio_id)) {
        return -EINVAL;
    }

    /* mdio id只有工控场景会用1和2，所以如果不是工控场景且mdio id大于0就返错 */
    if (!scene_mgmt_is_ic_scenario() && *mdio_id > 0) {
        return -EIO;
    }

    if (*mdio_id >= MDIO_MAX_DRV_NUM) {
        return -ENOSPC;
    }

    return 0;
}

static s32 mdio_init_pdata(u32 mdio_id)
{
    struct mdio_pdata *pdata;
    s32 ret;

    pdata = (struct mdio_pdata *)kzalloc(sizeof(struct mdio_pdata), GFP_KERNEL);
    if (!pdata) {
        LOG(LOG_ERROR, "alloc mdio pdata failed!");
        return -ENOMEM;
    }

    ret = snprintf_s(pdata->dev_name, sizeof(pdata->dev_name), sizeof(pdata->dev_name) - 1,
                     "%s_%u", DEV_MDIO_KER_NAME, mdio_id);
    if (ret < 0) {
        goto pdata_init_err;
    }

    pdata->mdio_id = mdio_id;
    ret = mdio_set_pdata(pdata);
    if (ret) {
        goto pdata_init_err;
    }

    return 0;

    pdata_init_err:
    kfree(pdata);
    return ret;
}

static s32 mdio_init_dev(u32 mdio_id)
{
    struct mdio_pdata *pdata = mdio_get_pdata_by_id(mdio_id);
    s32 ret;

    if (!pdata) {
        return -EINVAL;
    }

    pdata->mdio_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (!pdata->mdio_dev) {
        LOG(LOG_ERROR, "alloc mdio dev failed!");
        return -ENOMEM;
    }

    ret = comm_init_dev(pdata->mdio_dev, &g_mdio_fops, pdata->dev_name);
    if (ret) {
        LOG(LOG_ERROR, "mdio comm_init_dev failed!");
        kfree(pdata->mdio_dev);
        pdata->mdio_dev = NULL;
    }

    return ret;
}

static void mdio_pdata_uninit(struct mdio_pdata *pdata, u32 mdio_id)
{
    kfree(pdata);
    mdio_clear_pdata(mdio_id);
}

static s32 mdio_virq_register(struct device_node *node, struct mdio_pdata *pdata)
{
    s32 ret = 0;

    pdata->mdio_virq = irq_of_parse_and_map(node, 0);
    if (pdata->mdio_virq == 0) {
        LOG(LOG_ERROR, "irq_of_parse_and_map(%u) error", pdata->mdio_virq);
        return -ENOMEM;
    }

    ret = request_irq(pdata->mdio_virq, mdio_isr, 0, pdata->dev_name, pdata);
    if (ret) {
        LOG(LOG_ERROR, "mdio request_irq(%u) failed(%d).\n", pdata->mdio_virq, ret);
        pdata->mdio_virq = 0;
    }

    return ret;
}

static s32 mdio_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    struct mdio_pdata *pdata;
    u32 mdio_id;
    s32 ret;

    ret = mdio_workable(node, &mdio_id);
    if (ret == -EIO) {
        /* 为了消除非工控场景下mdio_1和mdio_2加载失败的打印 */
        return 0;
    } else if (ret) {
        return ret;
    }

    ret = mdio_init_pdata(mdio_id);
    if (ret) {
        return ret;
    }

    pdata = mdio_get_pdata_by_id(mdio_id);

    sema_init(&pdata->mdio_wr_sem, 1);

    pdata->base = of_iomap(node, 0);
    if (!pdata->base) {
        LOG(LOG_ERROR, "mdio iomap failed!");
        ret = -EIO;
        goto iomap_err;
    }

    ret = mdio_virq_register(node, pdata);
    if (ret) {
        goto irq_register_err;
    }

    ret = mdio_init(pdata, MDIO_FREQUENCE_1);
    if (ret) {
        LOG(LOG_ERROR, "mdio init failed(0x%x).\n", ret);
        goto init_err;
    }
    platform_set_drvdata(pdev, pdata);

    /* Configuring I/O Multiplexing */
    ret = mdio_init_dev(mdio_id);
    if (ret) {
        goto init_err;
    }

    LOG(LOG_PRINT, "mdio_%u init success!", mdio_id);
    return 0;

init_err:
    free_irq(pdata->mdio_virq, pdata);

irq_register_err:
    iounmap((void *)pdata->base);
    pdata->base = NULL;

iomap_err:
    mdio_pdata_uninit(pdata, mdio_id);

    return ret;
}

static const struct of_device_id g_mdio_match[] = {
    { .compatible = "hisilicon, hisi-mdio" }, {}
};

static struct platform_driver g_mdio_driver = {
    .driver = {
        .name = DEV_MDIO_KER_NAME,
        .of_match_table = g_mdio_match,
    },

    .probe = mdio_probe,
    .remove = mdio_remove,
};
module_platform_driver(g_mdio_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("mdio driver");