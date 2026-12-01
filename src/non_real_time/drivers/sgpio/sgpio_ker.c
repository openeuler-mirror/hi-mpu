// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: sgpio driver interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include "comm_knl_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "board_info.h"
#include "bdinfo.h"
#include "sgpio_ker.h"

/* 信号量，队列 */
sgpio_private_s sgpio_private[SGPIO_MAX_DEV_NUM];
u32 sgpio_int_event[SGPIO_MAX_DEV_NUM] = {0};
u8 sgpio_int_stat[SGPIO_MAX_DEV_NUM][SGPIO_MAX_PORT_NUM] = {0};

sgpio_com_s *sgpio_com = NULL;

/*****************************************************************************
 函 数 名  : sgpio_ioremap
 功能描述  : 映射ioconfig和sgpio的物理地址
 输入参数  : node
 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_ioremap(struct platform_device *pdev)
{
    u8 i;

    for (i = 0; i < SGPIO_MAX_DEV_NUM; i++) {
        sgpio_com->sgpio_base[i] = devm_platform_ioremap_resource(pdev, i);
        if (IS_ERR(sgpio_com->sgpio_base[i])) {
            LOG(LOG_ERROR, "sgpio%u ioremap failed!", i);
            return PTR_ERR(sgpio_com->sgpio_base[i]);
        }
    }

    return 0;
}

/*****************************************************************************
 函 数 名  : sgpio_sem_init
 功能描述  : 信号量初始化
 输入参数  : void
 输出参数  : 无
 返 回 值  : static void

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static void sgpio_sem_init(void)
{
    u32 id;

    for (id = 0; id < SGPIO_MAX_DEV_NUM; id++) {
        init_mutex(&sgpio_private[id].access_sem);
        init_waitqueue_head(&sgpio_private[id].wait_queue);
    }
}

/*****************************************************************************
 函 数 名  : sgpio_lock_init
 功能描述  : 锁初始化
 输入参数  : void
 输出参数  : 无
 返 回 值  : static void

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static void sgpio_lock_init(void)
{
    u32 i;

    for (i = 0; i < SGPIO_MAX_DEV_NUM; i++) {
        spin_lock_init(&sgpio_private[i].r_lock);
    }

    return ;
}

/*****************************************************************************
 函 数 名  : sgpio_irq_handler
 功能描述  : sgpio中断处理函数 还支持ioctl的
             获取中断状态的处理，
             当内核其它模块注册了中断才会处理
 输入参数  : int irq
             void *dev_id
 输出参数  : 无
 返 回 值  : static irqreturn_t

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static irqreturn_t sgpio_irq_handler(s32 irq, void *arg)
{
    u32 int_stat[SGPIO_GROUP_NUM] = {0};
    unsigned long flags_read = 0;
    u32 sgpio_id = *((u32 *)arg);
    u32 int_enb;
    u32 shift;
    u32 i, j;

    spin_lock_irqsave(&sgpio_private[sgpio_id].r_lock, flags_read);

    /* sgpio port输入数据 */
    for (i = 0; i < SGPIO_GROUP_NUM; i++) {
        int_stat[i] = readl(sgpio_com->sgpio_base[sgpio_id] + (REG_SGPIO_INT_STAT_0 + ITER_0(i)));

        /* 有中断发生 */
        if (int_stat[i] != 0) {
            sgpio_int_event[sgpio_id] = SGPIO_INT_STATE_READY;
        }

        for (j = 0; j < SGPIO_PORT_MAX_IN_ONEGROUP; j++) {
            /* 每8bit表示一个port的状态 */
            shift = j * OFFSET_8;
            sgpio_int_stat[sgpio_id][ITER_j(i, j)] = (int_stat[i] >> shift) & BITS_0_7;
            if (sgpio_int_stat[sgpio_id][ITER_j(i, j)]) {
                /* 屏蔽中断 */
                int_enb = readl(sgpio_com->sgpio_base[sgpio_id] + (REG_SGPIO_INT_ENB_0 + ITER_0(i)));
                int_enb &= (~(0xFFU << shift));
                writel(int_enb, sgpio_com->sgpio_base[sgpio_id] + (REG_SGPIO_INT_ENB_0 + ITER_0(i)));
            }
        }

        /* 清中断 */
        writel(int_stat[i], sgpio_com->sgpio_base[sgpio_id] + (REG_SGPIO_INT_STAT_0 + ITER_0(i)));
    }

    /* 唤醒读系统调用 */
    wake_up_interruptible(&sgpio_private[sgpio_id].wait_queue);

    spin_unlock_irqrestore(&sgpio_private[sgpio_id].r_lock, flags_read);

    return IRQ_HANDLED;
}

/*****************************************************************************
 函 数 名  : sgpio_init_irq
 功能描述  : sgpio注册中断号
 输入参数  : node
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_init_irq(struct platform_device *pdev)
{
    s32 ret, irq_num;
    u32 id;

    sgpio_com->sgpio_irq_name[0] = "SGPIO0";
    sgpio_com->sgpio_irq_name[1] = "SGPIO1";

    for (id = 0; id < SGPIO_IRQ_GROUP_MAX; id++) {
        sgpio_com->irq_flag[id] = id;
        irq_num = platform_get_irq(pdev, id);
        if (irq_num < 0) {
            LOG(LOG_ERROR, "sgpio irq error");
            ret = -EINVAL;
            goto err_exit;
        }
        sgpio_com->sgpio_virq[id] = (u32)irq_num;
        ret = request_irq(sgpio_com->sgpio_virq[id], sgpio_irq_handler, 0, sgpio_com->sgpio_irq_name[id],
            &sgpio_com->irq_flag[id]);
        if (ret) {
            LOG(LOG_ERROR, "can't get assigned irq SGPIO%d, Return code is %d", id, ret);
            goto err_exit;
        }
    }

    return 0;

err_exit:
    while (id) {
        id--;
        free_irq(sgpio_com->sgpio_virq[id], &sgpio_com->irq_flag[id]);
    }

    return ret;
}

/* ******************************************************************************
 函 数 名  : sgpio_init_cfg
 功能描述  : SPGIO初始化配置
 输入参数  : mode
             gp_count
             gp_sload_pattern
             clk
 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

****************************************************************************** */
static s32 sgpio_init_cfg(u32 id, u32 sgpio_clk_div, u32 sgpio_pin_num, u32 sgpio_load_inverse, u32 sgpio_clk_inverse)
{
    u_sgpio_cfg02 sgpio_cfg02;
    u_sgpio_cfg1 sgpio_cfg1;

    /* param check */
    if ((sgpio_pin_num < SGPIO_PORT_NUM_MIN) || (sgpio_pin_num > SGPIO_MAX_PORT_NUM)) {
        LOG(LOG_ERROR, "pin_num(%u) is invalid", sgpio_pin_num);
        return -EINVAL;
    }

    if ((sgpio_load_inverse != SGPIO_NO_INVERSE) && (sgpio_load_inverse != SGPIO_INVERSE)) {
        LOG(LOG_ERROR, "sgpio_load_inverse(%u) is invalid", sgpio_load_inverse);
        return -EINVAL;
    }

    if ((sgpio_clk_inverse != SGPIO_NO_INVERSE) && (sgpio_clk_inverse != SGPIO_INVERSE)) {
        LOG(LOG_ERROR, "sgpio_clk_inverse(%u) is invalid", sgpio_clk_inverse);
        return -EINVAL;
    }

    if ((sgpio_clk_div < SGPIO_CLK_DIV_MIN) || (sgpio_clk_div > SGPIO_CLK_DIV_MAX)) {
        LOG(LOG_ERROR, "sgpio_clock_divsion(%u) is invalid", sgpio_clk_div);
        return -EINVAL;
    }

    sgpio_cfg1.val = readl(sgpio_com->sgpio_base[id] + REG_SGPIO_CFG1);
    sgpio_cfg1.bits.sgpio_clk_div = sgpio_clk_div;
    writel(sgpio_cfg1.val, sgpio_com->sgpio_base[id] + REG_SGPIO_CFG1);

    sgpio_cfg02.val = readl(sgpio_com->sgpio_base[id] + REG_SGPIO_CFG0);
    sgpio_cfg02.bits.sgpio_pin_num = sgpio_pin_num;
    sgpio_cfg02.bits.sgpio_load_inverse = sgpio_load_inverse;
    sgpio_cfg02.bits.sgpio_clk_inverse = sgpio_clk_inverse;
    writel(sgpio_cfg02.val, sgpio_com->sgpio_base[id] + REG_SGPIO_CFG0);

    return 0;
}


/*******************************************************************************
 函 数 名  : sgpio_is_enable
 功能描述  : SPGIO是否使能
 输入参数  : id
             enable

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static u32 sgpio_get_enable(u32 id)
{
    u_sgpio_cfg02 sgpio_cfg02;

    sgpio_cfg02.val = readl(sgpio_com->sgpio_base[id] + REG_SGPIO_CFG0);
    return sgpio_cfg02.bits.sgpio_enable;
}

/*******************************************************************************
 函 数 名  : sgpio_enable
 功能描述  : SPGIO使能或去使能
 输入参数  : id
             enable

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_enable(u32 id, u32 enable)
{
    u_sgpio_cfg02 sgpio_cfg02;

    /* param check */
    if ((enable != 0) && (enable != 1)) {
        LOG(LOG_ERROR, "sgpio_enable is invalid %u", enable);
        return -EINVAL;
    }

    sgpio_cfg02.val = readl(sgpio_com->sgpio_base[id] + REG_SGPIO_CFG0);
    if (enable != sgpio_cfg02.bits.sgpio_enable) {
        sgpio_cfg02.bits.sgpio_enable = enable;
        writel(sgpio_cfg02.val, sgpio_com->sgpio_base[id] + REG_SGPIO_CFG0);
    }

    return 0;
}

/*******************************************************************************
 函 数 名  : sgpio_get_indata_gp
 功能描述  : 获取SPGIO pin数据

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_get_indata_gp(sgpio_data_s *st_sgpio_data)
{
    u32 data_in[SGPIO_GROUP_NUM] = {0};
    u8 i;

    /* sgpio port输入数据 */
    for (i = 0; i < SGPIO_GROUP_NUM; i++) {
        data_in[i] = readl(sgpio_com->sgpio_base[st_sgpio_data->id] + (REG_SGPIO_DATA_IN_0 + ITER_0(i)));
        st_sgpio_data->data_out[ITER_0(i)] = (data_in[i] >> OFFSET_0) & BITS_0_7;
        st_sgpio_data->data_out[ITER_1(i)] = (data_in[i] >> OFFSET_8) & BITS_0_7;
        st_sgpio_data->data_out[ITER_2(i)] = (data_in[i] >> OFFSET_16) & BITS_0_7;
        st_sgpio_data->data_out[ITER_3(i)] = (data_in[i] >> OFFSET_24) & BITS_0_7;
    }

    return 0;
}

/*******************************************************************************
 函 数 名  : sgpio_set_indata_gp
 功能描述  : 配置SPGIO pin数据

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_set_indata_gp(sgpio_data_s *st_sgpio_data)
{
    u32 data_out[SGPIO_GROUP_NUM] = {0};
    u8 i;

    /* sgpio port输出数据配置 */
    for (i = 0; i < SGPIO_GROUP_NUM; i++) {
        data_out[i] = (((st_sgpio_data->data_in[ITER_0(i)]) << OFFSET_0) & BITS_0_7)
                    | (((st_sgpio_data->data_in[ITER_1(i)]) << OFFSET_8) & BITS_8_15)
                    | (((st_sgpio_data->data_in[ITER_2(i)]) << OFFSET_16) & BITS_16_23)
                    | ((((u32)(st_sgpio_data->data_in[ITER_3(i)])) << OFFSET_24) & BITS_24_31);

        writel(data_out[i], sgpio_com->sgpio_base[st_sgpio_data->id] + (REG_SGPIO_DATA_OUT_0 + ITER_0(i)));
    }

    return 0;
}


/*******************************************************************************
 函 数 名  : sgpio_set_data_by_port
 功能描述  : 根据port口，设置SPGIO pin数据

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_set_data_by_port(sgpio_data_by_port_s *st_sgpio_data)
{
    u32 port = st_sgpio_data->port;
    u32 shift_value;
    u32 sgpio_data;
    u32 data_out;
    u32 i;

    if (port >= SGPIO_PORT_MAX) {
        LOG(LOG_ERROR, "sgpio_set_indata:port is invalid %u", port);
        return -EINVAL;
    }

    /* 设置SGPIO_DATA_OUT寄存器 */
    i = port / SGPIO_PORT_MAX_IN_ONEGROUP;
    shift_value = (port % SGPIO_PORT_MAX_IN_ONEGROUP) * SGPIO_GROUP_NUM;

    /* sgpio port输出数据配置 */
    sgpio_data = readl(sgpio_com->sgpio_base[st_sgpio_data->id] + (REG_SGPIO_DATA_OUT_0 + ITER_0(i)));
    sgpio_data &= ~(BITS_0_7 << shift_value);

    /* for SGPIO_DATA_OUT_0 and SGPIO_DATA_OUT_1 and SGPIO_DATA_OUT_2 */
    data_out = ((u32)(st_sgpio_data->data_in) << (u32)shift_value);

    sgpio_data |= data_out;

    writel(sgpio_data, sgpio_com->sgpio_base[st_sgpio_data->id] + (REG_SGPIO_DATA_OUT_0 + ITER_0(i)));

    return 0;
}

/*******************************************************************************
函 数 名  : sgpio_get_data_by_port
功能描述  : 根据port口，获取SPGIO pin数据

输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_get_data_by_port(sgpio_data_by_port_s *st_sgpio_data)
{
    u32 port = st_sgpio_data->port;
    u32 shift_value;
    u32 data_in;
    u32 i;

    if (port >= SGPIO_PORT_MAX) {
        LOG(LOG_ERROR, "sgpio_get_data_by_port:port is invalid %u.", port);
        return -EINVAL;
    }

    /* 获取SGPIO_DATA_IN寄存器 */
    i = port / SGPIO_PORT_MAX_IN_ONEGROUP;
    shift_value = (port % SGPIO_PORT_MAX_IN_ONEGROUP) * SGPIO_GROUP_NUM;

    /* sgpio port输入数据 */
    data_in = readl(sgpio_com->sgpio_base[st_sgpio_data->id] + (REG_SGPIO_DATA_IN_0 + ITER_0(i)));

    /* for SGPIO_DATA_IN_0 and SGPIO_DATA_IN_1 and SGPIO_DATA_IN_2 */
    st_sgpio_data->data_out = (data_in >> shift_value) & BITS_0_7;

    return 0;
}

static void int_enable_gp(sgpio_interrupt_dect_s st_int_dect, u32 int_enb[SGPIO_GROUP_NUM])
{
    u32 i;

    for (i = 0; i < SGPIO_GROUP_NUM; i++) {
        /* sgpio port中断使能配置 */
        writel(int_enb[i], sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_ENB_0 + ITER_0(i)));
    }

    return;
}

static s32 int_cfg_paracheck(sgpio_interrupt_dect_s st_int_dect)
{
    u32 i;

    if (st_int_dect.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: %u!!!", st_int_dect.id);
        return -EINVAL;
    }

    /* 参数检查 */
    for (i = 0; i < SGPIO_MAX_PORT_NUM; i++) {
        if (((st_int_dect.int_enable[i] != 0) && (st_int_dect.int_enable[i] != 1))
            || ((st_int_dect.int_sens_type1[i] != 0) && (st_int_dect.int_sens_type1[i] != 1))
            || ((st_int_dect.int_sens_type2[i] != 0) && (st_int_dect.int_sens_type2[i] != 1))) {
            LOG(LOG_ERROR, "sgpio interrupt param is invalid. id=%u", st_int_dect.id);
            return -EINVAL;
        }
    }

    return 0;
}

static void int_sub_cfg(sgpio_interrupt_dect_s st_int_dect)
{
    u32 int_sens_type1[SGPIO_GROUP_NUM] = {0};
    u32 int_sens_type2[SGPIO_GROUP_NUM] = {0};
    u32 int_enb[SGPIO_GROUP_NUM] = {0};
    int i;

    /* 修改配置前关闭SGPIO */
    sgpio_enable(st_int_dect.id, DISABLE);

    /* sgpio port中断配置 */
    for (i = 0; i < SGPIO_GROUP_NUM; i++) {
        int_enb[i] = ((st_int_dect.int_enable[ITER_0(i)] ? 0xFF : 0x0) << OFFSET_0)
                    | ((st_int_dect.int_enable[ITER_1(i)] ? 0xFF : 0x0) << OFFSET_8)
                    | ((st_int_dect.int_enable[ITER_2(i)] ? 0xFF : 0x0) << OFFSET_16)
                    | ((st_int_dect.int_enable[ITER_3(i)] ? 0xFF : 0x0) << OFFSET_24);

        int_sens_type1[i] = ((st_int_dect.int_sens_type1[ITER_0(i)] ? 0xFF : 0x0) << OFFSET_0)
                            | ((st_int_dect.int_sens_type1[ITER_1(i)] ? 0xFF : 0x0) << OFFSET_8)
                            | ((st_int_dect.int_sens_type1[ITER_2(i)] ? 0xFF : 0x0) << OFFSET_16)
                            | ((st_int_dect.int_sens_type1[ITER_3(i)] ? 0xFF : 0x0) << OFFSET_24);

        int_sens_type2[i] = ((st_int_dect.int_sens_type2[ITER_0(i)] ? 0xFF : 0x0) << OFFSET_0)
                            | ((st_int_dect.int_sens_type2[ITER_1(i)] ? 0xFF : 0x0) << OFFSET_8)
                            | ((st_int_dect.int_sens_type2[ITER_2(i)] ? 0xFF : 0x0) << OFFSET_16)
                            | ((st_int_dect.int_sens_type2[ITER_3(i)] ? 0xFF : 0x0) << OFFSET_24);
        /* sgpio port中断检测类型1配置 */
        writel(int_sens_type1[i], sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE1_0 + ITER_0(i)));

        /* sgpio port中断检测类型2配置 */
        writel(int_sens_type2[i], sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE2_0 + ITER_0(i)));
    }

    sgpio_enable(st_int_dect.id, ENABLE);

    /* sgpio port中断使能, 需要等待10ms，确定32路数据都已收到 */
    mdelay(10);

    int_enable_gp(st_int_dect, int_enb);

    return;
}

static s32 sgpio_interrupt_cfg_gp(unsigned long arg)
{
    sgpio_interrupt_dect_s st_int_dect = {0};
    unsigned long irq_flags = 0;

    if (copy_from_user(&st_int_dect, (void __user *)(uintptr_t)arg, sizeof(sgpio_interrupt_dect_s))) {
        LOG(LOG_ERROR, "copy from user failed!!!");
        return -EFAULT;
    }

    if (int_cfg_paracheck(st_int_dect)) {
        LOG(LOG_ERROR, "int cfg param check failed!!!");
        return -EINVAL;
    }

    spin_lock_irqsave(&sgpio_private[st_int_dect.id].r_lock, irq_flags);

    int_sub_cfg(st_int_dect);

    spin_unlock_irqrestore(&sgpio_private[st_int_dect.id].r_lock, irq_flags);

    return 0;
}

/*******************************************************************************
 函 数 名  : sgpio_interrupt_cfg_by_index
 功能描述  : 根据port口，配置SPGIO中断使能

 输出参数  : 无

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*******************************************************************************/
static s32 sgpio_interrupt_cfg_by_index(unsigned long arg)
{
    sgpio_interrupt_dect_by_port_s st_int_dect;
    unsigned long irq_flags = 0;
    u32 sens_type1_data;
    u32 sens_type2_data;
    u32 shift_value;
    u32 enb_data;
    u32 i;

    if (copy_from_user(&st_int_dect, (void __user *)(uintptr_t)arg, sizeof(sgpio_interrupt_dect_by_port_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_int_dect.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: %u!!!", st_int_dect.id);
        return -EINVAL;
    }
 
    if (st_int_dect.port >= SGPIO_PORT_MAX) {
        LOG(LOG_ERROR, "port is invalid: %u", st_int_dect.port);
        return -EINVAL;
    }

    /* 参数检查 */
    if (((st_int_dect.int_enable != 0) && (st_int_dect.int_enable != 1))
        || ((st_int_dect.int_sens_type1 != 0) && (st_int_dect.int_sens_type1 != 1))
        || ((st_int_dect.int_sens_type2 != 0) && (st_int_dect.int_sens_type2 != 1))) {
        LOG(LOG_ERROR, "interrupt param is invalid. enable=%u, id=%u, sens_type1=%u, sens_type2=%u.",
            st_int_dect.int_enable, st_int_dect.id, st_int_dect.int_sens_type1, st_int_dect.int_sens_type2);
        return -EINVAL;
    }

    /* 获取SGPIO_DATA_OUT寄存器 */
    i = st_int_dect.port / SGPIO_PORT_MAX_IN_ONEGROUP;
    shift_value = ((u32)((st_int_dect.port % 4UL) * 8UL));

    spin_lock_irqsave(&sgpio_private[st_int_dect.id].r_lock, irq_flags);
    /* 获取sgpio port中断使能配置 */
    enb_data = readl(sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_ENB_0 + ITER_0(i)));
    enb_data &= (~(0xFFUL << (u32)shift_value));
    enb_data |= ((st_int_dect.int_enable ? 0xFF : 0x0) << (u32)shift_value);

    /* 获取sgpio port中断检测类型1配置 */
    sens_type1_data = readl(sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE1_0 + ITER_0(i)));
    sens_type1_data &= (~(0xFFUL << (u32)shift_value));
    sens_type1_data |= ((st_int_dect.int_sens_type1 ? 0xFF : 0x0) << (u32)shift_value);

    /* 获取sgpio port中断检测类型2配置 */
    sens_type2_data = readl(sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE2_0 + ITER_0(i)));
    sens_type2_data &= (~(0xFFUL << (u32)shift_value));
    sens_type2_data |= ((st_int_dect.int_sens_type2 ? 0xFF : 0x0) << (u32)shift_value);

    /* 修改配置前关闭SGPIO */
    sgpio_enable(st_int_dect.id, DISABLE);

    /* sgpio port中断检测类型1配置 */
    writel(sens_type1_data, sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE1_0 + ITER_0(i)));

    /* sgpio port中断检测类型2配置 */
    writel(sens_type2_data, sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_SENS_TYPE2_0 + ITER_0(i)));

    sgpio_enable(st_int_dect.id, ENABLE);

    /* sgpio port中断使能, 需要等待10ms，确定32路数据都已收到 */
    mdelay(10);

    /* sgpio port中断使能配置 */
    writel(enb_data, sgpio_com->sgpio_base[st_int_dect.id] + (REG_SGPIO_INT_ENB_0 + ITER_0(i)));

    spin_unlock_irqrestore(&sgpio_private[st_int_dect.id].r_lock, irq_flags);

    return 0;
}

/*****************************************************************************
 函 数 名  : sgpio_reset
 功能描述  : 复位功能
 输入参数  : void
 输出参数  : 无
 返 回 值  : void

  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_reset(u32 id)
{
    u32 reset_mask = 0;

    reset_mask = (id == 0) ? MODULE_RST_MASK_SGPI0 : MODULE_RST_MASK_SGPI1;
    return m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR, reset_mask);
}

static s32 get_int_event_wait(u32 id, u32 timeout)
{
    s32 ret = 0;

        /* 判断是否为一直等待 */
    if (timeout == SGPIO_WAIT_ALL_TIME) {
        /* 对应port的中断发生会在isr_handle中将contion置为ready */
        ret = wait_event_interruptible(sgpio_private[id].wait_queue, (sgpio_int_event[id] == SGPIO_INT_STATE_READY));
        if (ret) {
            LOG(LOG_ERROR, "sgpio_get_int_event wait failed %d.", ret);
            if (ret == -ERESTARTSYS) {
                ret = -EINTR;
            }

            return ret;
        }
    } else {
        ret = wait_event_interruptible_timeout(sgpio_private[id].wait_queue,
                                               (SGPIO_INT_STATE_READY == sgpio_int_event[id]), (long)timeout);
        if (ret == -ERESTARTSYS) {
            LOG(LOG_ERROR, "sgpio_get_int_event wait failed(-ERESTARTSYS) %d.", ret);
            return -EINTR;
        }

        if (!ret && sgpio_int_event[id] != SGPIO_INT_STATE_READY) {
            LOG(LOG_ERROR, "sgpio_get_int_event wait timeout %d.", ret);
            return -ETIMEDOUT;
        }

        ret = 0;
    }

    return ret;
}

static void sgpio_get_int_envent_state(u32 id, sgpio_int_s *sgpio_int)
{
    unsigned long flag = 0;
    u32 i;

    spin_lock_irqsave(&sgpio_private[id].r_lock, flag);

    sgpio_int->value = sgpio_int_event[id];
    for (i = 0; i < SGPIO_MAX_PORT_NUM; i++) {
        sgpio_int->data_out[i] = sgpio_int_stat[id][i];
    }

    /* 获取一次后将软件保存的中断状态清除 */
    sgpio_int_event[id] = SGPIO_INT_STATE_IDLE;
    /* 清除对应组中断状态 */
    (void)memset_s(sgpio_int_stat[id], (SGPIO_MAX_PORT_NUM * (sizeof(u8))), 0x0, (SGPIO_MAX_PORT_NUM * (sizeof(u8))));

    spin_unlock_irqrestore(&sgpio_private[id].r_lock, flag);
}


/*****************************************************************************
 函 数 名  : sgpio_get_int_event
 功能描述  : 获取中断事件,当中断曾经发生过，但未获取过，可获取中断曾经的发生状态为1;
 输入参数  : const sgpio_int_s *sgpio_int
 输出参数  : buf
 返 回 值  :
 调用函数  :
 被调函数  :
 说明      :
 修改历史      : 支持获取中断事件永久等待，知道中断产生
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_get_int_event(sgpio_int_s *sgpio_int, char __user *buf)
{
    u32 timeout = sgpio_int->timeout;
    u32 id = sgpio_int->id;
    s32 ret;

    ret = down_interruptible(&sgpio_private[id].access_sem);
    if (ret) {
        LOG(LOG_ERROR, "sgpio_get_int_event access_sem fail %u.", id);
        return ret;
    }

    sgpio_int->value = SGPIO_INT_STATE_IDLE;

    ret = get_int_event_wait(id, timeout);
    if (ret) {
        goto exit;
    }

    sgpio_get_int_envent_state(id, sgpio_int);

    if (copy_to_user(buf, sgpio_int, sizeof(sgpio_int_s))) {
        LOG(LOG_ERROR, "copy to user failed. id=%u.", id);
        ret = -EFAULT;
    }

exit:
    up(&sgpio_private[id].access_sem);

    return ret;
}

static s32 sgpio_cmd_set_data_gp(unsigned long arg)
{
    sgpio_data_s st_sgpio_data = {0};
    unsigned long irq_flags = 0;
    s32 ret;
   
    if (copy_from_user(&st_sgpio_data, (void __user *)(uintptr_t)arg, sizeof(sgpio_data_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_sgpio_data.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: %u!!!", st_sgpio_data.id);
        return -EINVAL;
    }

    spin_lock_irqsave(&sgpio_private[st_sgpio_data.id].r_lock, irq_flags);
    ret = sgpio_set_indata_gp(&st_sgpio_data);
    spin_unlock_irqrestore(&sgpio_private[st_sgpio_data.id].r_lock, irq_flags);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO get data failed: %u!!", st_sgpio_data.id);
    }

    return ret;
}

static s32 sgpio_cmd_set_data_by_port(unsigned long arg)
{
    sgpio_data_by_port_s st_sgpio_data_by_port = {0};
    unsigned long irq_flags = 0;
    s32 ret;

    if (copy_from_user(&st_sgpio_data_by_port, (void __user *)(uintptr_t)arg, sizeof(sgpio_data_by_port_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_sgpio_data_by_port.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: id=%u!!!", st_sgpio_data_by_port.id);
        return -EINVAL;
    }

    spin_lock_irqsave(&sgpio_private[st_sgpio_data_by_port.id].r_lock, irq_flags);
    ret = sgpio_set_data_by_port(&st_sgpio_data_by_port);
    spin_unlock_irqrestore(&sgpio_private[st_sgpio_data_by_port.id].r_lock, irq_flags);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO set data by port failed: id=%u!!", st_sgpio_data_by_port.id);
    }
    
    return ret;
}

static s32 sgpio_cmd_reset(unsigned long arg)
{
    u32 id;

    if (copy_from_user(&id, (void __user *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed.");
        return -EFAULT;
    }

    if (id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: %u!!!", id);
        return -EINVAL;
    }

    return sgpio_reset(id);
}

static s32 sgpio_cmd_get_int_event(unsigned long arg)
{
    sgpio_int_s st_int_s = {0};

    if (copy_from_user(&st_int_s, (void __user *)(uintptr_t)arg, sizeof(sgpio_int_s))) {
        LOG(LOG_ERROR, "copy from user failed.");
        return -EFAULT;
    }

    if (st_int_s.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: id=%u!!!", st_int_s.id);
        return -EINVAL;
    }

    return sgpio_get_int_event(&st_int_s, (char __user *)(void *)(uintptr_t)arg);
}

static s32 sgpio_cmd_get_indata_gp_by_port(unsigned long arg)
{
    sgpio_data_by_port_s st_sgpio_data_by_port = {0};
    s32 ret;

    if (copy_from_user(&st_sgpio_data_by_port, (void __user *)(uintptr_t)arg, sizeof(sgpio_data_by_port_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_sgpio_data_by_port.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: %u!!!", st_sgpio_data_by_port.id);
        return -EINVAL;
    }

    ret = sgpio_get_data_by_port(&st_sgpio_data_by_port);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO get data by port failed: id=%u!!", st_sgpio_data_by_port.id);
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &st_sgpio_data_by_port, sizeof(sgpio_data_by_port_s))) {
        LOG(LOG_ERROR, "SGPIO copy to user failed!!!");
        return -EFAULT;
    }

    return ret;
}

static s32 sgpio_cmd_get_indata_gp(unsigned long arg)
{
    sgpio_data_s st_sgpio_data = {0};
    s32 ret;

    if (copy_from_user(&st_sgpio_data, (void __user *)(uintptr_t)arg, sizeof(sgpio_data_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_sgpio_data.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: id=%u!!!", st_sgpio_data.id);
        return -EINVAL;
    }

    ret = sgpio_get_indata_gp(&st_sgpio_data);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO get data failed: id=%u!!", st_sgpio_data.id);
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &st_sgpio_data, sizeof(sgpio_data_s))) {
        LOG(LOG_ERROR, "SGPIO copy to user failed!!!");
        return -EFAULT;
    }

    return ret;
}

static s32 sgpio_cmd_enable(unsigned long arg)
{
    sgpio_enable_s st_sgpio_enable = {0};
    unsigned long irq_flags = 0;
    s32 ret;

    if (copy_from_user(&st_sgpio_enable, (void __user *)(uintptr_t)arg, sizeof(sgpio_enable_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user failed!!!");
        return -EFAULT;
    }

    if (st_sgpio_enable.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: id=%u!!!", st_sgpio_enable.id);
        return -EINVAL;
    }

    spin_lock_irqsave(&sgpio_private[st_sgpio_enable.id].r_lock, irq_flags);
    ret = sgpio_enable(st_sgpio_enable.id, st_sgpio_enable.enable);
    spin_unlock_irqrestore(&sgpio_private[st_sgpio_enable.id].r_lock, irq_flags);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO sgpio_enable failed: id=%u!!", st_sgpio_enable.id);
    }

    return ret;
}

static s32 sgpio_cmd_init_cfg(unsigned long arg)
{
    sgpio_init_cfg_s st_sgpio_init = {0};
    unsigned long irq_flags = 0;
    u32 is_enable = 0;
    s32 ret;

    if (copy_from_user(&st_sgpio_init, (void __user *)(uintptr_t)arg, sizeof(sgpio_init_cfg_s))) {
        LOG(LOG_ERROR, "SGPIO copy from user fail!!!");
        return -EFAULT;
    }

    if (st_sgpio_init.id >= SGPIO_IRQ_GROUP_MAX) {
        LOG(LOG_ERROR, "SGPIO id is invalid: id=%u!!!", st_sgpio_init.id);
        return -EINVAL;
    }

    spin_lock_irqsave(&sgpio_private[st_sgpio_init.id].r_lock, irq_flags);
    /* 关闭SGPIO前保存初始值 */
    is_enable = sgpio_get_enable(st_sgpio_init.id);

    /* 修改配置前关闭SGPIO */
    (void)sgpio_enable(st_sgpio_init.id, DISABLE);

    ret = sgpio_init_cfg(st_sgpio_init.id, st_sgpio_init.sgpio_clk_div, st_sgpio_init.sgpio_pin_num,
                         st_sgpio_init.sgpio_load_inverse, st_sgpio_init.sgpio_clk_inverse);
    if (ret) {
        LOG(LOG_ERROR, "SGPIO init failed: id=%u!!", st_sgpio_init.id);
    }
    /* 如果初始SGPIO就是使能的，才再恢复使能。防止篡改初始使能情况 */
    if (is_enable) {
        (void)sgpio_enable(st_sgpio_init.id, ENABLE);
    }

    spin_unlock_irqrestore(&sgpio_private[st_sgpio_init.id].r_lock, irq_flags);

    return ret;
}

/*****************************************************************************
 函 数 名  : sgpio_ioctl
 功能描述  : 设备文件操作接口函数
 输入参数  : struct inode *inode
             struct file *file
             u32 cmd
             unsigned long arg
 输出参数  : 无
 返 回 值  : static int

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static long sgpio_ioctl(struct file *files, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case SGPIO_CMD_INIT_CFG:
            ret = sgpio_cmd_init_cfg(arg);
            break;

        case SGPIO_CMD_ENABLE:
            ret = sgpio_cmd_enable(arg);
            break;

        case SGPIO_CMD_GET_INDATA_GP:
            ret = sgpio_cmd_get_indata_gp(arg);
            break;

        case SGPIO_CMD_GET_INDATA_GP_BY_PORT:
            ret = sgpio_cmd_get_indata_gp_by_port(arg);
            break;

        case SGPIO_CMD_SET_INTERRUPT_DETECT:
            ret = sgpio_interrupt_cfg_gp(arg);
            break;

        case SGPIO_CMD_SET_INTERRUPT_DETECT_BY_PORT:
            ret = sgpio_interrupt_cfg_by_index(arg);
            break;

        case SGPIO_CMD_GET_INT_EVENT:
            ret = sgpio_cmd_get_int_event(arg);
            break;

        case SGPIO_CMD_RESET:
            ret = sgpio_cmd_reset(arg);
            break;

        case SGPIO_CMD_SET_DATA_BY_PORT:
            ret = sgpio_cmd_set_data_by_port(arg);
            break;

        case SGPIO_CMD_SET_DATA_GP:
            ret = sgpio_cmd_set_data_gp(arg);
            break;

        default:
            LOG(LOG_ERROR, "sgpio cmd(%u) is invalid", _IOC_NR(cmd));
            ret = -ENOTTY;
    }

    if (ret) {
        LOG(LOG_ERROR, "SGPIO sgpio_ioctl failed, cmd: %u!!", _IOC_NR(cmd));
    }

    return ret;
}

static void sgpio_free_irq(void)
{
    u32 id;

    for (id = 0; id < SGPIO_IRQ_GROUP_MAX; id++) {
        free_irq(sgpio_com->sgpio_virq[id], &sgpio_com->irq_flag[id]);
    }
}

static const struct file_operations sgpio_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = sgpio_ioctl,
};

/*****************************************************************************
 函 数 名  : sgpio_probe
 功能描述  : sgpio模块的初始化函数
 输入参数  : void
 输出参数  : 无
 返 回 值  : int

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_probe(struct platform_device *pdev)
{
    cdev_st *sgpio_dev = NULL;
    s32 ret;

    sgpio_com = (sgpio_com_s *)devm_kzalloc(&pdev->dev, sizeof(sgpio_com_s), GFP_KERNEL);
    if (!sgpio_com) {
        LOG(LOG_ERROR, "sgpio_common kzalloc err");
        return -ENOMEM;
    }

    sgpio_dev = (cdev_st *)devm_kzalloc(&pdev->dev, sizeof(cdev_st), GFP_KERNEL);
    if (!sgpio_dev) {
        LOG(LOG_ERROR, "sgpio_dev malloc failed!");
        return -ENOMEM;
    }

    /* 信号量初始化 */
    sgpio_sem_init();

    /* lock初始化 */
    sgpio_lock_init();

    /* 地址映射 */
    ret = sgpio_ioremap(pdev);
    if (ret) {
        LOG(LOG_ERROR, "sgpio dev ioremap failed!");
        return ret;
    }

    /* 中断初始化 */
    ret = sgpio_init_irq(pdev);
    if (ret) {
        LOG(LOG_ERROR, "sgpio irq init failed!");
        return ret;
    }

    dev_set_drvdata(&pdev->dev, sgpio_dev);

    ret = comm_init_dev(sgpio_dev, &sgpio_fops, SGPIO_DEV_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "sgpio dev init failed!");
        goto err_exit;
    }

    LOG(LOG_PRINT, "sgpio probe OK!");

    return 0;

err_exit:
    sgpio_free_irq();
    return ret;
}

/*****************************************************************************
 函 数 名  : sgpio_remove
 功能描述  : 退出sgpio模块的函数
 输出参数  : 无
 返 回 值  : static int

 修改历史      :
  1.日    期   : 2026年3月25日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 sgpio_remove(struct platform_device *pdev)
{
    cdev_st *sgpio_dev = NULL;

    sgpio_dev = dev_get_drvdata(&pdev->dev);
    if (sgpio_dev) {
        comm_cleanup_dev(sgpio_dev);
    }

    sgpio_free_irq();

    return 0;
}

static const struct of_device_id sgpio_match[] = {
    {.compatible = "hisilicon, hisi-sgpio"},
    {}
};

static struct platform_driver sgpio_driver = {
    .driver = {
        .name = SGPIO_DEV_NAME_KER,
        .of_match_table = sgpio_match,
    },

    .probe  = sgpio_probe,
    .remove = sgpio_remove,
};
module_platform_driver(sgpio_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("HiSilicon sgpio driver");