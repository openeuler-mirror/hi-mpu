// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: pwm module sdk interface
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

#ifdef UBMC_FLAGS
#include "dfx_module_api.h"
#endif

#include "usr_data.h"
#include "pwm_api.h"
#include "pwm_ker.h"

/* 1000, 8, 60, and 2 are the data involved in the calculation formula. */
#define PWM_CALC_FAN_SPEED(pulse_cnt, measure_time) ((pulse_cnt) * 1000 * 8 * 60 / ((measure_time) + 1) / 2)
#define PWM_LIGHT_FLAG_ENABLE       0xa5

typedef union {
    struct {
        u32 flag : 8;       /* [0..7] 闪烁灯使能标记，为0xA5表示使能，其他值表示不使能 */
        u32 indi_pwm : 4;   /* [8..11]正常启动指示灯对应pwm */
        u32 warn_pwm : 4;   /* [12..15]连续重启失败次数6次及以上，告警灯对应的pwm */
        u32 rsvd : 16;      /* 保留字段 */
    };
    u32 val;
} pwm_light_cfg_u;

static fan_pwm_mgr *g_fan_pwm_mgr = NULL;

static u32 g_pwm_pad_cfg[PWM_MAX_CHANNEL] = { 5, 7, 9, 11, 13, 17, 19, 21, 23, 1, 3, 25 };
static u32 g_fan_pad_cfg[FAN_MAX_CHANNEL] = { 4, 6, 8, 10, 12, 16, 18, 20, 22, 0, 2, 24, 26, 27, 14, 15 };

static u32 *fan_pwm_get_pwm_pad_cfg(void)
{
    return g_pwm_pad_cfg;
}

static u32 *fan_pwm_get_fan_pad_cfg(void)
{
    return g_fan_pad_cfg;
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
        LOG(LOG_ERROR, "pad 0x%x is repeat, connect info is 0x%x", pad_num, connect_temp);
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
    /* Check the configuration information. */
    if (pwm_fan_check_pad_cfg(fan_pad, pwm_pad)) {
        LOG(LOG_ERROR, " pwm_fan_check_pad_cfg failed!");
        return -EFAULT;
    }

    return fan_pwm_mgr_pad_modify(fan_pad, pwm_pad);
}

void __iomem *pwm_fan_baseoffset_convert(u32 type, u32 chan)
{
    u32 half_chan = (type == PWM_TYPE) ? PWM_FIRST_HALF : FAN_FIRST_HALF;

    return g_fan_pwm_mgr->infra_pwm_map_addr + ((chan > half_chan) ? FAN_PWM_SECOND_BASE_OFFSET : 0);
}

/*
 * Convert the global channel numbers 0-11 and 0-15 to the internal channel numbers 0-5 and 0-7 of each module.
 */
u32 pwm_fan_chan_convert(u32 type, u32 ori_chan)
{
    u32 half_chan = (type == PWM_TYPE) ? PWM_FIRST_HALF : FAN_FIRST_HALF;

    return (ori_chan > half_chan) ? (ori_chan - half_chan - 1) : ori_chan;
}

static u32 pwm_get_prd(u32 ori_chan)
{
    void __iomem *pwm_map_addr;
    u32 offset;
    u32 prd;

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, ori_chan);

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, ori_chan) * PWM_CH_OFFSET);
    prd = readl(pwm_map_addr + offset) & PWM_PRD_MASK;

    return (prd + 1);
}

static void pwm_set_prd(u32 chan, u32 prd)
{
    void __iomem *pwm_map_addr;
    u32 offset;

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, chan);

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, chan) * PWM_CH_OFFSET);
    writel((prd - 1) & PWM_PRD_MASK, pwm_map_addr + offset);

    return;
}

static s32 pwm_set_duty_ratio(const pwm_info_s *pwm_info, u32 precision)
{
    void __iomem *pwm_map_addr;
    u32 offset;
    u32 prd;

    if (pwm_info->channel_id >= PWM_MAX_CHANNEL) {
        LOG(LOG_ERROR, "pwm channel %u out of range ( 0--11 )", pwm_info->channel_id);
        return -EINVAL;
    }

    if (pwm_info->ratio > precision) {
        LOG(LOG_ERROR, "pwm channel(%u) precision %u out of range", pwm_info->channel_id, pwm_info->ratio);
        return -EINVAL;
    }

    pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, pwm_info->channel_id);

    offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, pwm_info->channel_id) * PWM_CH_OFFSET);
    prd = pwm_get_prd(pwm_info->channel_id);
    writel(0, pwm_map_addr + offset + PWM_PWH_OFFSET);

    /* pwl 100/1000-User-configured duty cycle because of the negation logic */
    writel(prd - (u32)((u64)prd * pwm_info->ratio / precision), pwm_map_addr + offset + PWM_PWL_OFFSET);

    return 0;
}

static s32 pwm_get_duty_ratio(pwm_info_s *pwm_info, u32 precision)
{
    void __iomem *pwm_map_addr;
    u32 high_level_time;
    u32 offset;
    u32 prd;

    if (pwm_info->channel_id >= PWM_MAX_CHANNEL) {
        LOG(LOG_ERROR, "pwm channel id %u out of range ( 0--11 )", pwm_info->channel_id);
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

    if (prd < high_level_time) {
        pwm_info->ratio = 0;
    } else {
        pwm_info->ratio = (u64)(prd - high_level_time) * precision / prd;
    }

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
        LOG(LOG_ERROR, "fan channel %u out of range ( 0--15 )", fan_info->channel_id);
        return -EINVAL;
    }

    pwm_map_addr = pwm_fan_baseoffset_convert(FAN_TYPE, fan_info->channel_id);
    offset = FAN_INFO_OFFSET + (pwm_fan_chan_convert(FAN_TYPE, fan_info->channel_id) * FAN_REG_OFFSET);

    /* The fan speed can be read only when the fan speed is stable. */
    while (ready_flag != 1) {
        if (times_i > PWM_FAN_TIME_OUT) {
            LOG(LOG_ERROR, "get fan speed timeout");
            return -ETIME;
        }
        speed = readl(pwm_map_addr + offset);
        ready_flag = (speed >> FAN_SRD_BIT) & 0x1;
        times_i++;
        msleep(1);
    }

    time_reg = readl(pwm_map_addr + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);
    if (time_reg == 0) {
        LOG(LOG_ERROR, "get measure time 0, channel %u", fan_info->channel_id);
        return -EFAULT;
    }

    speed = PWM_CALC_FAN_SPEED(speed & 0xff, time_reg);
    fan_info->speed = speed;

    return 0;
}

static void pwm_all_prd_init(void)
{
    pwm_light_cfg_u light_cfg;
    s32 ret;
    u32 i;

    ret = usr_data_read(PWM_LIGHT_CFG, &light_cfg.val);
    if (ret != 0) {
        LOG(LOG_WARN, "get env %u failed: %d", PWM_LIGHT_CFG, ret);
        light_cfg.val = 0;
    }

    LOG(LOG_PRINT, "get pwm light cfg: 0x%x, indi_pwm: 0x%x", light_cfg.val, light_cfg.indi_pwm);
    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        if ((light_cfg.flag == PWM_LIGHT_FLAG_ENABLE) && (i == light_cfg.indi_pwm)) {
            pwm_set_prd(i, CYCLE_NUM_2HZ);
        } else {
            pwm_set_prd(i, CYCLE_NUM); /* 注意CYCLE_NUM的值不应该过大,否则计算占空比时容易溢出 */
        }
    }
}

static void pwm_set_ratio_hold(u32 en)
{
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_RESET_SEL_OFFSET_ADDR, 0x1, (en ? 0 : 1));

    return;
}

static void pwm_set_reset_low_limit_ratio(u32 high_ratio)
{
    if (high_ratio > HIGH_RATIO) {
        LOG(LOG_WARN, "save ratio 0x%x too big!, fix to max value.", high_ratio);
        high_ratio = HIGH_RATIO;
    }

    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_ECO_NONUSE2_OFFSET_ADDR, high_ratio);

    return;
}

static s32 pwm_hold_cur_duty_ratio(u32 cmd, unsigned long arg)
{
    pwm_rst_ctrl_s bmc_rst_ctrl = { 0 };

    if (copy_from_user((void *)&bmc_rst_ctrl, (void __user *)(uintptr_t)arg, sizeof(pwm_rst_ctrl_s))) {
        LOG(LOG_ERROR, "pwm_hold_cur_duty_ratio from_user fail!");
        return -EFAULT;
    }

    pwm_set_reset_low_limit_ratio(bmc_rst_ctrl.ratio);

    pwm_set_ratio_hold(bmc_rst_ctrl.rst_hold_en);

    return 0;
}

static s32 pwm_cmd_get_duty_ratio(u32 cmd, unsigned long arg)
{
    u32 precision = (cmd == PWM_CMD_GET_DUTY_RATIO) ? LOW_RATIO : HIGH_RATIO;
    pwm_info_s pwm_info = { 0 };
    s32 ret;

    if (copy_from_user(&pwm_info, (void *)(uintptr_t)arg, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "get duty ratio copy from user failed.");
        return -EFAULT;
    }

    ret = pwm_get_duty_ratio(&pwm_info, precision);
    if (ret < 0) {
        LOG(LOG_ERROR, "err(%d) pwm get duty ratio, cmd:%u", ret, _IOC_NR(cmd));
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &pwm_info, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "pwm get low duty ratio copy_to_user err,cmd:%u", _IOC_NR(cmd));
        return -EFAULT;
    }

    return ret;
}

static s32 pwm_cmd_set_duty_ratio(u32 cmd, unsigned long arg)
{
    u32 precision = (cmd == PWM_CMD_SET_DUTY_RATIO) ? LOW_RATIO : HIGH_RATIO;
    pwm_info_s pwm_info = { 0 };
    s32 ret;

    if (copy_from_user(&pwm_info, (void *)(uintptr_t)arg, sizeof(pwm_info_s))) {
        LOG(LOG_ERROR, "set duty ratio copy from user failed.");
        return -EFAULT;
    }

    ret = pwm_set_duty_ratio(&pwm_info, precision);

    return ret;
}

static s32 pwm_cmd_get_fan_speed(u32 cmd, unsigned long arg)
{
    fan_info_s fan_info = { 0 };
    s32 ret;

    if (copy_from_user(&fan_info, (void *)(uintptr_t)arg, sizeof(fan_info_s))) {
        LOG(LOG_ERROR, "get fan speed copy from user failed.");
        return -EFAULT;
    }

    ret = pwm_get_fan_speed(&fan_info);
    if (ret < 0) {
        LOG(LOG_ERROR, "err(%d) pwm_get_fan_speed", ret);
        return ret;
    }

    if (copy_to_user((void *)(uintptr_t)arg, &fan_info, sizeof(fan_info_s))) {
        LOG(LOG_ERROR, "get fan speed copy to user failed.");
        return -EFAULT;
    }

    return ret;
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

        default:
            LOG(LOG_ERROR, "param cmd invalid cmd = 0x%x-0x%x", cmd, _IOC_NR(cmd));
            return -EINVAL;
    }

    return ret;
}

static void fan_pwm_map_pad_init(void)
{
    u32 pad_pwm_oen = 0;
    u32 pad_offset;
    u32 chan;

    for (chan = 0; chan < PWM_MAX_CHANNEL; chan++) {
        pad_offset = g_fan_pwm_mgr->pwm_fan_pad.pwm_pad[chan];
        lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_PWM_SEL0_OFFSET_ADDR + pad_offset * PWM_PAD_WIDTH, chan);
        pad_pwm_oen |= (1UL << g_fan_pwm_mgr->pwm_fan_pad.pwm_pad[chan]);
    }

    for (chan = 0; chan < FAN_MAX_CHANNEL; chan++) {
        lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_FAN_SEL0_OFFSET_ADDR + chan * PWM_PAD_WIDTH,
                            g_fan_pwm_mgr->pwm_fan_pad.fan_pad[chan]);
    }

    lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_PAD_PWM_OEN_OFFSET_ADDR, pad_pwm_oen);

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

static s32 pwm_device_configure(struct platform_device *pdev)
{
    pwm_all_prd_init();
    /* 设置风扇时间窗大小 */
    writel(FAN_MEASURE_TIME_VALUE, g_fan_pwm_mgr->infra_pwm_map_addr + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);
    writel(FAN_MEASURE_TIME_VALUE,
           g_fan_pwm_mgr->infra_pwm_map_addr + FAN_PWM_SECOND_BASE_OFFSET + PWM_CSR_MEASURE_TIME_OFFSET_ADDR);
    dev_set_drvdata(&pdev->dev, g_fan_pwm_mgr);

    return 0;
}

static s32 pwm_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    pwm_set_ratio_hold(0);

    g_fan_pwm_mgr = (fan_pwm_mgr *)kzalloc(sizeof(fan_pwm_mgr), GFP_KERNEL);
    if (g_fan_pwm_mgr == NULL) {
        LOG(LOG_ERROR, "kzalloc fan pwm mgr failed!");
        return -ENOMEM;
    }

    if (pwm_fan_pad_check_init(fan_pwm_get_fan_pad_cfg(), fan_pwm_get_pwm_pad_cfg())) {
        LOG(LOG_ERROR, " pwm_fan_pad_check_init failed!");
        ret = -EFAULT;
        goto exit0;
    }

    ret = pwm_ioremap(node);
    if (ret) {
        LOG(LOG_ERROR, "pwm of_iomap failed, ret: %d", ret);
        goto exit0;
    }
    
#ifdef UBMC_FLAGS
    ret = dfx_lastword_register("pwm", LASTWORD_MODULE_PWM, pwm_dfx_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "register dfx lastword failed, ret: %d", ret);
        goto exit1;
    }
#endif

    pwm_device_configure(pdev);
    ret = comm_init_dev(&g_fan_pwm_mgr->infra_pwm_dev, &g_infra_pwm_fops, DEV_PWM_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "call comm_init_dev failed, ret: %d", ret);
#ifdef UBMC_FLAGS
        goto exit2;
#endif
    }
    
    LOG(LOG_INFO, "pwm_init ok!");
    return 0;

#ifdef UBMC_FLAGS
exit2:
    dfx_lastword_unregister(LASTWORD_MODULE_PWM);

exit1:
    pwm_ioremap_exit();
#endif

exit0:
    kfree(g_fan_pwm_mgr);
    g_fan_pwm_mgr = NULL;

    return ret;
}

static s32 pwm_remove(struct platform_device *pdev)
{
    if (g_fan_pwm_mgr) {
        comm_cleanup_dev(&g_fan_pwm_mgr->infra_pwm_dev);
#ifdef UBMC_FLAGS
        dfx_lastword_unregister(LASTWORD_MODULE_PWM);
#endif
        pwm_ioremap_exit();
        kfree(g_fan_pwm_mgr);
        g_fan_pwm_mgr = NULL;
    }

    LOG(LOG_INFO, "pwm remove sucess!");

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