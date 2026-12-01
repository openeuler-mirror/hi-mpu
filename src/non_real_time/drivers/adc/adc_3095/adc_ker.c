// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Analog-to-Digital Converter(ADC) driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/spinlock.h>
#include <linux/proc_fs.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>

#include "sysctrl.h"
#include "sysctrl_csr_addr_define.h"
#include "comm_knl_api.h"
#include "adc_usr_api.h"
#include "adc_ker.h"

static adc_host_s *g_adc_mgr = NULL;

static void adc_voltage_get(adc_voltage_s * const voltage)
{
    u32 reg_val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_VSENSOR_DATA_CH0_CH1 + (voltage->chan_id / ADC_CH_PER_REG) * ADC_DATA_REG_OFFSET,
                     &reg_val);

    voltage->voltage_val = (reg_val >> (ADC_DATA_REG_SHIFT_16 * (voltage->chan_id % ADC_CH_PER_REG))) &
                            ADC_VOL_VALUE_MASK;

    return;
}

static s32 adc_check_channel_id(u32 chan_id)
{
    if (chan_id >= ADC_CHANNEL_NUM) {
        LOG(LOG_ERROR, "error: chan_id(%u) must be 0 ~ 15", chan_id);
        return -EINVAL;
    }

    return 0;
}

static s32 adc_cmd_voltage_get(unsigned long arg)
{
    adc_voltage_s voltage = { 0 };
    unsigned long lockflags = 0;
    u32 dieid59 = 0;
    u32 dieid60 = 0;
    u32 k, b;
    s32 ret;
    u32 temp;

    /* vsensor trim一共39bit, 其中从低到高为K: 18bit, B: 15bit, bgr_trim_dc: 6bit */
    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID59_REG, &dieid59);
    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID60_REG, &dieid60);

    /* DIEID60[13:0]和 DIEID59[31:31] dieid60取对应值后左移1，构成高14bit */
    b = ((dieid60 & 0x3FFF) << 1) | ((dieid59 >> 31) & 0x1);
    k = (dieid59 >> 13) & 0x3FFFF; /* DIEID59[30:13] */

    temp = copy_from_user(&voltage, (void __user *)(uintptr_t)arg, sizeof(adc_voltage_s));
    if (temp) {
        LOG(LOG_ERROR, "error: copy_from_user failed");
        return -EFAULT;
    }

    ret = adc_check_channel_id(voltage.chan_id);
    if (ret) {
        return ret;
    }

    spin_lock_irqsave(&g_adc_mgr->adc_lock, lockflags);
    adc_voltage_get(&voltage);
    voltage.k_val = k;
    voltage.b_val = b;
    spin_unlock_irqrestore(&g_adc_mgr->adc_lock, lockflags);

    temp = copy_to_user((void __user *)(uintptr_t)arg, &voltage, sizeof(adc_voltage_s));
    if (temp) {
        LOG(LOG_ERROR, "error: copy_to_user failed, ret=%d", ret);
        ret = -EFAULT;
    }

    return ret;
}

static void adc_alarm_config_set(const adc_alarm_s *alarm)
{
    u32 reg_val;

    reg_val = alarm->lower_limit | (alarm->top_limit << ADC_ALARM_H_THRES_SHIFT);

    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_THRES_CH0 + alarm->chan_id * ADC_DATA_REG_OFFSET, reg_val);

    /* 清中断 */
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_INT_STATUS, BIT(alarm->chan_id));

    /* 开中断 */
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_INT_MASK, 0);

    return;
}

static s32 adc_cmd_alarm_config(unsigned long arg)
{
    unsigned long lockflags = 0;
    adc_alarm_s alarm = { 0 };
    s32 ret;
    u32 temp;

    temp = copy_from_user(&alarm, (void __user *)(uintptr_t)arg, sizeof(adc_alarm_s));
    if (temp) {
        LOG(LOG_ERROR, "error: copy alarm data from user failed");
        return -EAGAIN;
    }

    ret = adc_check_channel_id(alarm.chan_id);
    if (ret) {
        return ret;
    }

    if (alarm.top_limit <= alarm.lower_limit || alarm.top_limit > ADC_ALARM_THRES_MASK) {
        LOG(LOG_ERROR, "error: top_limit lower than lower_limit, or top_limit greater than 0x%x",
            ADC_ALARM_THRES_MASK);
        return -EINVAL;
    }

    spin_lock_irqsave(&g_adc_mgr->adc_lock, lockflags);
    adc_alarm_config_set(&alarm);
    spin_unlock_irqrestore(&g_adc_mgr->adc_lock, lockflags);

    return 0;
}

static irqreturn_t adc_interrupt_handle(s32 irq, void *arg)
{
    adc_voltage_s voltage = { 0 };
    unsigned long flags = 0;
    u32 int_status = 0;
    u32 int_mask = 0;
    s32 chan_id;

    /* 保护g_adc_mgr->alarm_msg */
    spin_lock_irqsave(&g_adc_mgr->adc_lock, flags);

    sysctrl_reg_read(SYSCTRL_CSR_VSENSOR_INT_STATUS, &int_status);
    g_adc_mgr->alarm_msg |= int_status;
    spin_unlock_irqrestore(&g_adc_mgr->adc_lock, flags);

    for (chan_id = 0; chan_id < ADC_CHANNEL_NUM; chan_id++) {
        if (BIT(chan_id) & int_status) {
            voltage.chan_id = chan_id;
            adc_voltage_get(&voltage);
            /* 清中断 */
            sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_INT_STATUS, BIT(chan_id));
            /* 关中断，防止中断刷屏 */
            sysctrl_reg_read(SYSCTRL_CSR_VSENSOR_INT_MASK, &int_mask);
            sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_INT_MASK, int_mask | BIT(chan_id));

            LOG(LOG_ERROR, "adc channel(%d) int: voltage out of range, val=0x%x", chan_id, voltage.voltage_val);
        }
    }

    return IRQ_HANDLED;
}

static s32 adc_cmd_get_alarm_msg(unsigned long arg)
{
    unsigned long lockflags = 0;
    u32 alarm_msg;
    s32 status = 0;
    u32 temp;

    spin_lock_irqsave(&g_adc_mgr->adc_lock, lockflags);
    alarm_msg = g_adc_mgr->alarm_msg;
    g_adc_mgr->alarm_msg = 0; /* 清零,后续中断再次更新 */
    spin_unlock_irqrestore(&g_adc_mgr->adc_lock, lockflags);

    temp = copy_to_user((void __user *)(uintptr_t)arg, &alarm_msg, sizeof(u32));
    if (temp) {
        LOG(LOG_ERROR, "copy to user failed");
        status = -EFAULT;
    }
    LOG(LOG_INFO, "g_alarm_msg = 0x%x", alarm_msg);

    return status;
}

static long adc_ioctl(struct file *files, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case ADC_CMD_VOLTAGE_GET:
            ret = adc_cmd_voltage_get(arg);
            break;
        case ADC_CMD_ALARM_CONFIG:
            ret = adc_cmd_alarm_config(arg);
            break;
        case ADC_CMD_GET_ALARM_MSG:
            ret = adc_cmd_get_alarm_msg(arg);
            break;
        default:
            LOG(LOG_ERROR, "adc ioctl cmd(0x%x) not support!", _IOC_NR(cmd));
            return -EINVAL;
    }

    return ret;
}

static const struct file_operations g_adc_fops = {
    .unlocked_ioctl = adc_ioctl,
    .owner = THIS_MODULE,
};

static void adc_module_init(void)
{
    u32 dieid60 = 0;
    u32 bgr_trim_dc;
    u32 ctrl0_val = 0;

    sysctrl_reg_read(SYSCTRL_CSR_EFUSE_DIEID60_REG, &dieid60);
    bgr_trim_dc = (dieid60 >> 14) & 0x3F; /* DIEID60[19:14] mask 0x3F */

    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_CTRL1_REG, VSENSOR_CTRL1_DEFAULT_CFG);
    ctrl0_val = VSENSOR_CHAN_EN | VSENSOR_BGR_TOP_EN;
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_CTRL0_REG, ctrl0_val);
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_AVERAGE_NUM, VSENSOR_AVERAGE_NUM);
    ctrl0_val |= bgr_trim_dc << VSENSOR_CRTL0_BGR_TRIM_DC_SHIFT;
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_CTRL0_REG, ctrl0_val);
    ctrl0_val |= VSENSOR_EN;
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_CTRL0_REG, ctrl0_val);
    ctrl0_val |= VSENSOR_START;
    sysctrl_reg_write(SYSCTRL_CSR_VSENSOR_CTRL0_REG, ctrl0_val);

    return;
}

static s32 adc_irq_init(struct device_node *node)
{
    s32 ret;

    /* 获取中断号 */
    g_adc_mgr->virq = irq_of_parse_and_map(node, 0);
    if (g_adc_mgr->virq == 0) {
        LOG(LOG_ERROR, "get irq and map error");
        return -EINVAL;
    }

    ret = request_irq(g_adc_mgr->virq, adc_interrupt_handle, 0, "adc", NULL);
    if (ret) {
        g_adc_mgr->virq = 0;
        LOG(LOG_ERROR, "request adc irq error: ret = %d", ret);
        return ret;
    }

    return 0;
}

static s32 adc_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    g_adc_mgr = (adc_host_s *)kzalloc(sizeof(adc_host_s), GFP_KERNEL);
    if (!g_adc_mgr) {
        LOG(LOG_ERROR, "adc kzalloc failed");
        return -ENOMEM;
    }

    platform_set_drvdata(pdev, g_adc_mgr);

    ret = comm_init_dev(&g_adc_mgr->adc_dev, &g_adc_fops, DEV_ADC_NAME);
    if (ret) {
        LOG(LOG_ERROR, "adc dev init failed!");
        goto err_comm_init_dev;
    }

    spin_lock_init(&g_adc_mgr->adc_lock);

    adc_module_init();

    ret = adc_irq_init(node);
    if (ret) {
        goto err_exit;
    }

    return ret;

err_exit:
    comm_cleanup_dev(&g_adc_mgr->adc_dev);
err_comm_init_dev:
    if (g_adc_mgr) {
        kfree(g_adc_mgr);
        g_adc_mgr = NULL;
    }

    return ret;
}

static s32 adc_remove(struct platform_device *pdev)
{
    if (g_adc_mgr) {
        /* 释放中断 */
        free_irq(g_adc_mgr->virq, NULL);
        g_adc_mgr->virq = 0;
        /* 字符设备清除 */
        comm_cleanup_dev(&g_adc_mgr->adc_dev);

        kfree(g_adc_mgr);
        g_adc_mgr = NULL;
    }

    return 0;
}

static const struct of_device_id g_adc_match_table[] = {
    { .compatible = "hisilicon, hisi-vsensor" }, {}
};

static struct platform_driver g_adc_driver = {
    .driver = {
        .name = DEV_ADC_NAME,
        .of_match_table = g_adc_match_table,
    },

    .probe = adc_probe,
    .remove = adc_remove,
};
module_platform_driver(g_adc_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("adc driver");
