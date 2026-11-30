// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pwm module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/sysrq.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/clk.h>
#include <linux/slab.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/interrupt.h>

#include "bdinfo.h"
#include "board_info.h"
#include "pwm_ker.h"

/* 1000, 8, 60, and 2 are the data involved in the calculation formula. */
#define PWM_CALC_FAN_SPEED(pulse_cnt, measure_time) ((pulse_cnt) * 1000 * 8 * 60 / ((measure_time) + 1) / 2)

static fan_pwm_mgr *g_fan_pwm_mgr = NULL;

static u32 g_pwm_pad_cfg2[PWM_MAX_CHANNEL] = { 8, 0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12 };
static u32 g_fan_pad_cfg2[FAN_MAX_CHANNEL] = { 9, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27 };

static u32 g_pwm_pad_cfg1[PWM_MAX_CHANNEL] = { 11, 12, 13, 14, 15, 16, 17, 18, 19, 5, 20, 21 };
static u32 g_fan_pad_cfg1[FAN_MAX_CHANNEL] = { 0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 22, 23, 24, 25, 26, 27 };

static u32 *fan_pwm_get_pwm_pad_cfg(void)
{
    return (comm_hibmc_get_chip_version() == CHIP_HI1712) ? g_pwm_pad_cfg2 : g_pwm_pad_cfg1;
}

static u32 *fan_pwm_get_fan_pad_cfg(void)
{
    return (comm_hibmc_get_chip_version() == CHIP_HI1712) ? g_fan_pad_cfg2 : g_fan_pad_cfg1;
}

static s32 fan_pwm_mgr_pad_modify(u32 *fan_pad, u32 *pwm_pad)
{
    u32 i;

    /* 12 PWM */
    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        g_fan_pwm_mgr->pwm_fan_pad.pwm_pad[i] = pwm_pad[i];
    }

    /* 16 FAN */
    for (i = 0; i < FAN_MAX_CHANNEL; i++) {
        g_fan_pwm_mgr->pwm_fan_pad.fan_pad[i] = fan_pad[i];
    }

    return 0;
}

static s32 pwm_fan_pad_check_connect(u32 pad_num, u32 *connect_info)
{
    u32 connect_temp;

    if ((pad_num >= (FAN_MAX_CHANNEL + PWM_MAX_CHANNEL)) || (connect_info == NULL)) {
        LOG(LOG_ERROR, "pad 0x%x is out of range or para err", pad_num);
        return -EINVAL;
    }
    connect_temp = *connect_info;

    if (connect_temp & (1u << pad_num)) {
        LOG(LOG_ERROR, "pad 0x%x is repeat", pad_num);
        return -EFAULT;
    }
    connect_temp |= (1u << pad_num);
    *connect_info = connect_temp;

    return 0;
}

static s32 pwm_fan_check_pad_cfg(u32 *fan_pad, u32 *pwm_pad)
{
    u32 fan_pwm_pad_connect = 0;
    s32 ret;
    u32 i;

    for (i = 0; i < FAN_MAX_CHANNEL; i++) {
        ret = pwm_fan_pad_check_connect(fan_pad[i], &fan_pwm_pad_connect);
        if (ret) {
            LOG(LOG_ERROR, "fan 0x%x pad check err", i);
            return ret;
        }
    }

    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        ret = pwm_fan_pad_check_connect(pwm_pad[i], &fan_pwm_pad_connect);
        if (ret) {
            LOG(LOG_ERROR, "pwm 0x%x pad check err", i);
            return ret;
        }
    }

    if (fan_pwm_pad_connect != PWM_FAN_PAD_CONNECT_FULL) {
        LOG(LOG_ERROR, "connect info 0x%x not right", fan_pwm_pad_connect);
        return -EINVAL;
    }

    return ret;
}

static s32 fan_pwm_mgr_check_init(u32 *fan_pad, u32 *pwm_pad)
{
    u32 board_id;
    u32 plat_id;

    board_id = bdinfo_get_board_id();
    plat_id = bdinfo_get_platform_id();
    if ((plat_id == BOARD_PLATM_TAISHAN) && (board_id == TAISHAN_BOARD_ID_2480)) {
        pwm_pad[7] = 22;  /* pwm7 to pad22 */
        pwm_pad[8] = 23;  /* pwm8 to pad23 */
        fan_pad[10] = 18; /* fan10 to pad18 */
        fan_pad[11] = 19; /* fan11 to pad19 */
    }

    if ((plat_id == BOARD_PLATM_PANGEA_V6) && ((board_id == PANGEA_V6_BOARD_ID_MANAGEBOARD) ||
        (board_id == PANGEA_V6_BOARD_ID_STL6MGTD10))) {
        pwm_pad[1] = 1;  /* pwm1 to pad1 */
        pwm_pad[3] = 3;  /* pwm3 to pad3 */
        fan_pad[1] = 12; /* fan1 to pad12 */
        fan_pad[3] = 14; /* fan3 to pad14 */
    }

    /* Check the configuration information. */
    if (pwm_fan_check_pad_cfg(fan_pad, pwm_pad)) {
        LOG(LOG_ERROR, " pwm_fan_check_pad_cfg failed!");
        return -EFAULT;
    }

    return fan_pwm_mgr_pad_modify(fan_pad, pwm_pad);
}

void __iomem *pwm_fan_baseoffset_convert(u32 type, u32 chan)
{
    u32 dest_chan = PWM_FIRST_HALF;

    if (type == FAN_TYPE) {
        dest_chan = FAN_FIRST_HALF;
    }

    if (chan > dest_chan) {
        return (g_fan_pwm_mgr->infra_pwm_map_addr + FAN_PWM_SECOND_BASE_OFFSET);
    }

    return g_fan_pwm_mgr->infra_pwm_map_addr;
}

/*
 * Convert the global channel numbers 0-11 and 0-15 to the internal channel numbers 0-5 and 0-7 of each module.
 */
u32 pwm_fan_chan_convert(u32 type, u32 ori_chan)
{
    u32 dest_chan = PWM_FIRST_HALF;
    u32 res_chan;

    if (type == FAN_TYPE) {
        dest_chan = FAN_FIRST_HALF;
    }

    if (ori_chan > dest_chan) {
        res_chan = ori_chan - dest_chan;
        res_chan -= 1;
        return res_chan;
    }

    return ori_chan;
}

static u32 pwm_get_prd(u32 ori_chan)
{
    void __iomem *pwm_map_addr;
    u32 offset;
    u32 prd;

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, ori_chan);

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, ori_chan) * PWM_CH_OFFSET);
    prd = readl(pwm_map_addr + offset);

    return (prd + 1);
}

static void pwm_set_prd(u32 chan, u32 prd)
{
    void __iomem *pwm_map_addr;
    u32 offset;

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, chan);
    if (prd & 0xF0000000) {
        LOG(LOG_WARN, "warning:pwm prd val fault,ignore bit31-28");
    }

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, chan) * PWM_CH_OFFSET);
    writel((prd - 1) & 0x0FFFFFFF, pwm_map_addr + offset);

    return;
}

static s32 pwm_set_duty_ratio(const pwm_info_s *pwm_info, u32 precision)
{
    void __iomem *pwm_map_addr;
    u32 offset;
    u32 prd;

    if (pwm_info->channel_id >= PWM_MAX_CHANNEL) {
        LOG(LOG_ERROR, "pwm chanel %u out of change ( 0--11 )", pwm_info->channel_id);
        return -EINVAL;
    }

    if (pwm_info->ratio > precision) {
        LOG(LOG_ERROR, "pwm chanel(%u) precision %u out of change", pwm_info->channel_id, pwm_info->ratio);
        return -EINVAL;
    }

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, pwm_info->channel_id);

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, pwm_info->channel_id) * PWM_CH_OFFSET);
    prd = pwm_get_prd(pwm_info->channel_id);
    writel(0, pwm_map_addr + offset + PWM_PWH_OFFSET);

    /* pwl 100/1000-User-configured duty cycle because of the negation logic */
    writel(prd - prd * pwm_info->ratio / precision, pwm_map_addr + offset + PWM_PWL_OFFSET);

    return 0;
}

static s32 pwm_get_duty_ratio(pwm_info_s *pwm_info, u32 precision)
{
    void __iomem *pwm_map_addr;
    u32 high_level_time;
    u32 offset;
    u32 prd;

    if (pwm_info->channel_id >= PWM_MAX_CHANNEL) {
        LOG(LOG_ERROR, "pwm chanel id %u out of change ( 0--11 )", pwm_info->channel_id);
        return -EINVAL;
    }

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, pwm_info->channel_id);
    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, pwm_info->channel_id) * PWM_CH_OFFSET);
    offset = offset + PWM_PWL_OFFSET;
    high_level_time = readl(pwm_map_addr + offset);

    prd = pwm_get_prd(pwm_info->channel_id);
    if (!prd) {
        LOG(LOG_ERROR, "pwm channel(%u) cycle prd = %u is invalid", pwm_info->channel_id, prd);
        return -EINVAL;
    }

    high_level_time = (prd - high_level_time) * precision / prd;
    pwm_info->ratio = high_level_time;

    return 0;
}

/*
 * To calculate the actual speed of the fan (FFAN) based on the pulse count M read from register FAN_SRx:
 * which, M represent the number of pulses output within a certain time period T, the time window size is calculated as
 * T = (N + 1) / 8, where N is the value of the register SURE_TIME[13:0] (physical address 0x2001A108),
 * with a default value of 3999.
 * The fan generates 2 pulses per revolution. Therefore, the fan speed value is calculated as:
 * S = M×60/T/(number of pulses per fan revolution), with the unit is rad/min.
 */
static s32 pwm_get_fan_speed(fan_info_s *fan_info)
{
    void __iomem *pwm_map_addr;
    s32 ready_flag = 0; /* Ready signal for saving the fan speed value each time */
    s32 times_i = 0;
    u32 time_reg;
    u32 offset;
    u32 speed;

    if (fan_info->channel_id >= FAN_MAX_CHANNEL) {
        LOG(LOG_ERROR, "pwm chanel %u out of change ( 0--15 )", fan_info->channel_id);
        return -EINVAL;
    }

    pwm_map_addr = pwm_fan_baseoffset_convert(FAN_TYPE, fan_info->channel_id);
    offset = FAN_INFO_OFFSET + (pwm_fan_chan_convert(FAN_TYPE, fan_info->channel_id) * FAN_REG_OFFSET);

    /* The fan speed can be read only when the fan speed is stable. */
    while (ready_flag != 1) {
        if (times_i > 0x500) {
            LOG(LOG_ERROR, "get fan speed time out");
            return -ETIME;
        }
        speed = readl(pwm_map_addr + offset);
        ready_flag = (speed >> FAN_SRD_BIT) & 0x1;
        times_i++;
        msleep(1);
    }

    time_reg = readl(pwm_map_addr + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);
    speed = speed & 0xFF;
    speed = PWM_CALC_FAN_SPEED(speed, time_reg);

    fan_info->speed = speed;

    return 0;
}

static void pwm_all_prd_init(void)
{
    u32 board_id;
    u32 plat_id;
    u32 i;

    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        /*
         * Note that the value of Cycling_NUM should not be too large.
         * Otherwise, overflow may occur when the duty cycle is calculated.
         */
        pwm_set_prd(i, CYCLE_NUM);
    }

    plat_id = bdinfo_get_platform_id();
    board_id = bdinfo_get_board_id();
    if ((plat_id == BOARD_PLATM_PANGEA_V6) && ((board_id == PANGEA_V6_BOARD_ID_MANAGEBOARD) ||
        (board_id == PANGEA_V6_BOARD_ID_STL6MGTD10))) {
        pwm_set_prd(PWM3, CYCLE_NUM_PG);
    }
}

static s32 pwm_set_ratio_hold(u32 en)
{
    s32 ret;

    ret = lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_RESET_SEL_OFFSET_ADDR, 0x1, (en ? 0 : 1));
    if (ret) {
        LOG(LOG_ERROR, "set pwm reset hold en 0x%x err", en);
    }

    return ret;
}

static s32 pwm_set_reset_low_limit_ratio(u32 high_ratio)
{
    s32 ret;

    if (high_ratio > HIGH_RATIO) {
        LOG(LOG_INFO, "save ratio 0x%x too big!, fix to max value.", high_ratio);
        high_ratio = HIGH_RATIO;
    }

    /* 1711 use eco_nonuse5，1712 use eco_nonuse2 */
    if (comm_hibmc_get_chip_version() == CHIP_HI1712) {
        ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECO_NONUSE2_OFFSET_ADDR, high_ratio);
    } else {
        ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECO_NONUSE5_OFFSET_ADDR, high_ratio);
    }

    if (ret) {
        LOG(LOG_ERROR, "set ratio 0x%x err", high_ratio);
    }

    return ret;
}

static s32 pwm_hold_cur_duty_ratio(u32 cmd, unsigned long arg)
{
    pwm_rst_ctrl_s bmc_rst_ctrl = { 0 };
    s32 ret;

    if (copy_from_user((void *)&bmc_rst_ctrl, (void __user *)(uintptr_t)arg, sizeof(pwm_rst_ctrl_s))) {
        LOG(LOG_ERROR, "pwm_hold_cur_duty_ratio from_user fail!");
        return -EFAULT;
    }

    ret = pwm_set_reset_low_limit_ratio(bmc_rst_ctrl.ratio);
    if (ret) {
        return ret;
    }

    ret = pwm_set_ratio_hold(bmc_rst_ctrl.rst_hold_en);

    return ret;
}

static s32 pwm_cmd_get_duty_ratio(u32 cmd, unsigned long arg)
{
    u32 precision = (cmd == PWM_CMD_GET_DUTY_RATIO) ? LOW_RATIO : HIGH_RATIO;
    pwm_info_s pwm_info = { 0 };
    s32 ret;

    if (copy_from_user(&pwm_info, (void *)(uintptr_t)arg, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "copy_from_user errs");
        return -EINVAL;
    }

    ret = pwm_get_duty_ratio(&pwm_info, precision);
    if (ret < 0) {
        LOG(LOG_ERROR, "err(%d) pwm get duty ratio, cmd:%u", ret, _IOC_NR(cmd));
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &pwm_info, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "pwm get low duty ratio copy_to_user err,cmd:%u", _IOC_NR(cmd));
        return -EINVAL;
    }

    return ret;
}

static s32 pwm_cmd_set_duty_ratio(u32 cmd, unsigned long arg)
{
    u32 precision = (cmd == PWM_CMD_SET_DUTY_RATIO) ? LOW_RATIO : HIGH_RATIO;
    pwm_info_s pwm_info = { 0 };
    s32 ret;

    if (copy_from_user(&pwm_info, (void *)(uintptr_t)arg, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "copy_from_user err");
        return -EINVAL;
    }

    ret = pwm_set_duty_ratio(&pwm_info, precision);

    return ret;
}

static s32 pwm_cmd_get_fan_speed(u32 cmd, unsigned long arg)
{
    fan_info_s fan_info = { 0 };
    s32 ret;

    if (copy_from_user(&fan_info, (void *)(uintptr_t)arg, sizeof(fan_info_s))) {
        LOG(LOG_ERROR, "copy_from_user err");
        return -EINVAL;
    }

    ret = pwm_get_fan_speed(&fan_info);
    if (ret < 0) {
        LOG(LOG_ERROR, "err(%d) pwm_get_fan_speed", ret);
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &fan_info, sizeof(fan_info_s))) {
        LOG(LOG_ERROR, "copy_to_user err");
        return -EINVAL;
    }

    return ret;
}

static s32 pwm_cmd_reset(u32 cmd, unsigned long arg)
{
    u32 rst_cfg_val;
    s32 ret = 0;
    u32 reset_type = 1;

    if (copy_from_user(&reset_type, (void *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "pwm_cmd_get reset type from_user fail");
        return -EFAULT;
    }

    if (reset_type > 1) {
        LOG(LOG_ERROR, "type para err 0x%x!", reset_type);
        return -EINVAL;
    }

    ret = lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_RESET_SEL_OFFSET_ADDR, 0x1, reset_type);
    if (ret) {
        LOG(LOG_ERROR, "set reset type 0x%x err", reset_type);
        return ret;
    }

    if (comm_hibmc_get_chip_version()==CHIP_HI1712) {
        rst_cfg_val = BIT(31);  // Hi3095 PWM reset register with offset 31 bits
    } else {
        rst_cfg_val = BIT(0);  // Hi3093 PWM reset register with offset 0 bits
    }
    ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR, rst_cfg_val);
    if (ret) {
        LOG(LOG_ERROR, "reset err");
        return ret;
    }

    ret = lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_RESET_DREQ1_OFFSET_ADDR, rst_cfg_val);
    if (ret) {
        LOG(LOG_ERROR, "Undo reset err");
        return ret;
    }

    pwm_all_prd_init();

    udelay(20); /* udelay 20 us */

    return 0;
}

static long pwm_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case PWM_CMD_GET_DUTY_RATIO:
        case PWM_CMD_GET_HIGH_DUTY_RATIO:
            ret = pwm_cmd_get_duty_ratio(cmd, arg);
            break;

        /*
         * Set the initial pulse value of each channel and the time when the high and low levels start.
         * Set the fan speed by the exhaust ratio.
         */
        case PWM_CMD_SET_DUTY_RATIO:
        case PWM_CMD_SET_HIGH_DUTY_RATIO:
            ret = pwm_cmd_set_duty_ratio(cmd, arg);
            break;

        /* Obtains the fan speed. */
        case PWM_CMD_GET_FAN_SPEED:
            ret = pwm_cmd_get_fan_speed(cmd, arg);
            break;

        case PWM_CMD_ENABLE_RESET_SPEED:
            ret = pwm_hold_cur_duty_ratio(cmd, arg);
            break;

        case PWM_CMD_RESET:
            ret = pwm_cmd_reset(cmd, arg);
            break;

        default:
            LOG(LOG_ERROR, "param cmd invalid cmd = 0x%x-0x%x", cmd, _IOC_NR(cmd));
            return -EINVAL;
    }

    return ret;
}

void pwm_dfx_dump(void)
{
    void __iomem *pwm_map_addr;
    u32 high_level_time;
    u32 offset;
    u32 ratio;
    u32 prd;
    u32 i;

    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, i);
        offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, i) * PWM_CH_OFFSET);
        prd = readl(pwm_map_addr + offset) + 1;
        offset = offset + PWM_PWL_OFFSET;
        high_level_time = readl(pwm_map_addr + offset);
        ratio = (prd - high_level_time) * LOW_RATIO / prd;
        pwm_counter_msg("pwm num: %u, period: 0x%x, high level: 0x%x, ratio: %u.\n", i, prd, high_level_time, ratio);
    }

    return;
}
EXPORT_SYMBOL(pwm_dfx_dump);

static void fan_pwm_map_pad_init(void)
{
    u32 pad_pwm_oen = 0;
    u32 pad_offset;
    u32 chan;

    for (chan = 0; chan < PWM_MAX_CHANNEL; chan++) {
        pad_offset = g_fan_pwm_mgr->pwm_fan_pad.pwm_pad[chan];
        (void)lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_PWM_SEL0_OFFSET_ADDR + pad_offset * PWM_PAD_WIDTH, chan);
        pad_pwm_oen |= (1UL << g_fan_pwm_mgr->pwm_fan_pad.pwm_pad[chan]);
    }

    for (chan = 0; chan < FAN_MAX_CHANNEL; chan++) {
        (void)lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_FAN_SEL0_OFFSET_ADDR + chan * PWM_PAD_WIDTH,
                                  g_fan_pwm_mgr->pwm_fan_pad.fan_pad[chan]);
    }

    (void)lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_PWM_OEN_OFFSET_ADDR, pad_pwm_oen);

    return;
}

static s32 pwm_fan_pad_check_init(u32 *fan_pad, u32 *pwm_pad)
{
    s32 ret;

    ret = fan_pwm_mgr_check_init(fan_pad, pwm_pad);
    if (ret) {
        LOG(LOG_ERROR, "fan pwm mgr check and init fail(%d)", ret);
        return -EINVAL;
    }

    fan_pwm_map_pad_init();

    return 0;
}

static void pwm_ioremap_exit(void)
{
    if (g_fan_pwm_mgr->infra_pwm_map_addr) {
        iounmap(g_fan_pwm_mgr->infra_pwm_map_addr);
        g_fan_pwm_mgr->infra_pwm_map_addr = NULL;
    }

    return;
}

static s32 pwm_ioremap(struct device_node *node)
{
    g_fan_pwm_mgr->infra_pwm_map_addr = of_iomap(node, 0);
    if (!g_fan_pwm_mgr->infra_pwm_map_addr) {
        LOG(LOG_ERROR, "g_infra_pwm_map_addr error!");
        return -EIO;
    }

    return 0;
}

static const struct file_operations g_infra_pwm_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = pwm_ioctl
};

static s32 pwm_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    ret = pwm_set_ratio_hold(0);
    if (ret) {
        LOG(LOG_ERROR, "set ratio hold failed");
    }

    g_fan_pwm_mgr = (fan_pwm_mgr *)kzalloc(sizeof(fan_pwm_mgr), GFP_KERNEL);
    if (g_fan_pwm_mgr == NULL) {
        LOG(LOG_ERROR, " kzalloc failed!");
        return -ENOMEM;
    }

    dev_set_drvdata(&pdev->dev, g_fan_pwm_mgr);

    ret = comm_init_dev(&g_fan_pwm_mgr->infra_pwm_dev, &g_infra_pwm_fops, DEV_PWM_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "call comm_init_dev failed!");
        ret = -ENOMEM;
        goto exit0;
    }

    if (pwm_fan_pad_check_init(fan_pwm_get_fan_pad_cfg(), fan_pwm_get_pwm_pad_cfg())) {
        LOG(LOG_ERROR, " pwm_fan_pad_check_init failed!");
        ret = -EFAULT;
        goto exit1;
    }

    ret = pwm_ioremap(node);
    if (ret) {
        LOG(LOG_ERROR, "pwm of_iomap failed");
        goto exit1;
    }

    pwm_all_prd_init();

    /* Set the time window size of the fan to 1999 and the corresponding time value to 250 ms. */
    writel(FAN_MEASURE_TIME_VALUE, g_fan_pwm_mgr->infra_pwm_map_addr + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);
    writel(FAN_MEASURE_TIME_VALUE,
           g_fan_pwm_mgr->infra_pwm_map_addr + FAN_PWM_SECOND_BASE_OFFSET + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);

    LOG(LOG_INFO, "pwm_init ok!");
    return 0;

exit1:
    comm_cleanup_dev(&g_fan_pwm_mgr->infra_pwm_dev);

exit0:
    kfree(g_fan_pwm_mgr);
    g_fan_pwm_mgr = NULL;

    return ret;
}

static s32 pwm_remove(struct platform_device *pdev)
{
    if (g_fan_pwm_mgr) {
        pwm_ioremap_exit();

        comm_cleanup_dev(&g_fan_pwm_mgr->infra_pwm_dev);

        kfree(g_fan_pwm_mgr);
        g_fan_pwm_mgr = NULL;
    }

    LOG(LOG_INFO, "pwm_clean ok!");

    return 0;
}

static const struct of_device_id g_pwm_match[] = {
    { .compatible = "hisilicon, hi309x-pwm" }, {}
};

static struct platform_driver g_pwm_driver = {
    .driver = {
        .name = DEV_PWM_NAME_KER,
        .of_match_table = g_pwm_match,
    },

    .probe = pwm_probe,
    .remove = pwm_remove,
};
module_platform_driver(g_pwm_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("pwm driver");