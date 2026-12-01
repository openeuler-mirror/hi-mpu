// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gpio linux driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#include <asm/io.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/nand.h>
#include <linux/mtd/partitions.h>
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
#include "board_info.h"
#include "gpio_config_v2.h"
#include "gpio_ker.h"

static gpio_pri_mgr_s g_gpio_pri_mgr = { 0 };

static gpio_process_func_s g_func_ops = { 0 };

s32 gpio_check_init(void)
{
    if (g_gpio_pri_mgr.init_flag) {
        return 0;
    }

    LOG(LOG_ERROR, "gpio is not ready.");
    return -ENODEV;
}

u32 gpio_read_reg(u32 group, u32 offset)
{
    return readl(g_gpio_pri_mgr.gpio_base + group * GPIO_ADDR_OFFSET_LEN + offset);
}

void gpio_write_reg(u32 group, u32 offset, u32 val)
{
    writel(val, g_gpio_pri_mgr.gpio_base + group * GPIO_ADDR_OFFSET_LEN + offset);
}

gpio_process_func_s get_gpio_func_ops(void)
{
    return g_func_ops;
}

spinlock_t* get_gpio_group_lock(u32 group)
{
    if (group >= GPIO_GROUP_ARR_SIZE) {
        LOG(LOG_ERROR, "group(%u) is invalid.", group);
        return NULL;
    }

    return &g_gpio_pri_mgr.gpio_lock[group];
}

spinlock_t* get_gpio_group_register_lock(u32 group)
{
    if (group >= GPIO_GROUP_ARR_SIZE) {
        LOG(LOG_ERROR, "group(%u) is invalid.", group);
        return NULL;
    }

    return &g_gpio_pri_mgr.gpio_register_lock[group];
}

s32 gpio_get_group_pin_num(u32 pin, u32 *group, u32 *pin_num, u32 *pin_mask)
{
    u32 group_num;
    u32 pin_no;

    if (!g_func_ops.gpio_pin_num_valid(pin)) {
        LOG(LOG_ERROR, "The input pin(%u) is invalid", pin);
        return -EINVAL;
    }

    group_num = pin / GPIO_GROUP_MAX_PIN_NUM;
    pin_no = pin % GPIO_GROUP_MAX_PIN_NUM;

    if (pin_mask != NULL) {
        *pin_mask = (1U << pin_no);
    }

    if (pin_num != NULL) {
        *pin_num = pin_no;
    }

    if (group != NULL) {
        *group = group_num;
    }

    return 0;
}

static u32 gpio_get_ext_int_pin(u32 ext_index)
{
    gpio_int_mgr_s* gpio_int_mgr = g_func_ops.get_ext_int();
    return gpio_int_mgr->ext_int_info[ext_index].gpio_pin;
}

s32 gpio_isr_start(u32 pin)
{
    unsigned long flag;
    u32 pin_mask = 0;
    u32 group = 0;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, NULL, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    /* 中断屏蔽,0:不屏蔽;1:屏蔽 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTMASK, pin_mask, 0);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_isr_start);

s32 gpio_isr_stop(u32 pin)
{
    unsigned long flag;
    u32 pin_mask = 0;
    u32 group = 0;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, NULL, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    /* 中断屏蔽,0:不屏蔽;1:屏蔽 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTMASK, pin_mask, 1);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_isr_stop);

s32 gpio_isr_clean(u32 pin)
{
    unsigned long flag;
    u32 raw_int_status;
    u32 pin_mask = 0;
    u32 group = 0;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, NULL, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);
    raw_int_status = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_INTRAWSTATUS, pin_mask);
    if (raw_int_status == 1) {
        GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTCLR, pin_mask, 1);
    }
    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_isr_clean);

static s32 io_cfg_get_func_index(gpio_func_set_s *pin_set, u32 func_type, u32 *func_index)
{
    u32 i;

    /* 遍历功能集搜索指定的功能配置 */
    for (i = 0; i < pin_set->func_cnt; i++) {
        if (func_type == pin_set->func[i]) {
            *func_index = i;
            return 0;
        }
    }

    LOG(LOG_ERROR, "pin %u func %u not support cfg!", pin_set->pin, func_type);
    return -EFAULT;
}

s32 gpio_set_reuse_by_pinfunc(u32 pin, u32 func_type)
{
    gpio_func_set_s *pin_set_tbl = g_func_ops.get_pin_mult_tbl();
    gpio_func_set_s *pin_set = NULL;
    u32 func_index = 0;
    s32 ret;

    if (!g_func_ops.gpio_pin_num_valid(pin)) {
        LOG(LOG_ERROR, "invalid gpio pin num(=%u)", pin);
        return -EINVAL;
    }

    pin_set = &pin_set_tbl[pin];
    if (pin_set->pin != pin) {
        LOG(LOG_ERROR, "set is not order by pin,please check(pin %u)!", pin);
        return -EINVAL;
    }

    ret = io_cfg_get_func_index(pin_set, func_type, &func_index);
    if (ret) {
        LOG(LOG_ERROR, "pin %u func %u not support cfg!", pin, func_type);
        return -EFAULT;
    }

    ret = g_func_ops.io_cfg_reg_read_write_by_type(pin_set->reg_type[func_index], pin_set->reg_off[func_index],
        pin_set->reg_mask[func_index], pin_set->reg_val[func_index]);
    if (ret) {
        LOG(LOG_ERROR, "pin %u func %u write cfg err!", pin, func_type);
    }

    return ret;
}

static s32 gpio_get_reuse_by_pin(u32 pin)
{
    gpio_func_set_s *pin_set_tbl = g_func_ops.get_pin_mult_tbl();
    gpio_func_set_s *pin_set = NULL;
    s32 io_result = -1;
    u32 func_index = 0;
    u32 cfg_val = 0;
    u32 i = 0;
    s32 ret;

    if (!g_func_ops.gpio_pin_num_valid(pin)) {
        LOG(LOG_ERROR, "gpio pin num(=%u) out of range", pin);
        return -EINVAL;
    }

    pin_set = &pin_set_tbl[pin];
    if (pin_set->pin != pin) {
        LOG(LOG_ERROR, "set is not order by pin,please check(pin %u)!", pin);
        return -EINVAL;
    }

    ret = io_cfg_get_func_index(pin_set, FUNC_GPIO, &func_index);
    if (ret) {
        LOG(LOG_ERROR, "pin %u gpio not support cfg!", pin);
        return -EINVAL;
    }

    ret = g_func_ops.io_cfg_reg_read_by_type(pin_set->reg_type[i], pin_set->reg_off[i], pin_set->reg_mask[i], &cfg_val);
    if (ret) {
        LOG(LOG_ERROR, "pin %u read cfg err!", pin);
        return ret;
    }

    io_result = (cfg_val == pin_set->reg_val[func_index]) ? 0 : 1;

    return io_result;
}

static s32 gpio_set_reuse_status(u32 group, u32 pin)
{
    return gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin, FUNC_GPIO);
}

static s32 gpio_get_reuse_status(u32 group, u32 pin)
{
    return gpio_get_reuse_by_pin(group * GPIO_GROUP_MAX_PIN_NUM + pin);
}

static s32 gpio_open(struct inode *inodes, struct file *filp)
{
    return 0;
}

static s32 gpio_release(struct inode *inodes, struct file *filp)
{
    return 0;
}

static s32 gpio_check_reused_by_pin(const gpio_info_s *gpio_info, u32 group, u32 pin)
{
    s32 value;

    if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
        value = gpio_get_reuse_status(group, pin);
        if (value != 0) {
            LOG(LOG_ERROR, "the pin no %u is not reused by gpio", group * GPIO_GROUP_MAX_PIN_NUM + pin);
            return -ENODEV;
        }
    }

    return 0;
}

static s32 gpio_is_reused(const gpio_info_s *gpio_info)
{
    u32 group;
    u32 pin;

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (gpio_check_reused_by_pin(gpio_info, group, pin)) {
                return -ENODEV;
            }
        }
    }

    return 0;
}

static s32 gpio_set_reuse(const gpio_info_s *gpio_info)
{
    s32 ret = 0;
    u32 group;
    u32 pin;

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) == 0) {
                continue; /* 对应的mask位为0则无需设置复用 */
            }

            /* 将管脚复用为gpio */
            ret = gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin, FUNC_GPIO);
            if (ret != 0) {
                LOG(LOG_ERROR, "set reuse status failed.group=%u,pin=%u", group, pin);
                return ret;
            }
        }
    }

    return ret;
}

static void gpio_get_reuse(gpio_info_s * const gpio_info)
{
    s32 value;
    u32 group;
    u32 pin;

    (void)memset_s(gpio_info->gpio_value, sizeof(gpio_info->gpio_value), 0, sizeof(gpio_info->gpio_value));
    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) == 0) {
                continue;
            }

            value = gpio_get_reuse_by_pin(group * GPIO_GROUP_MAX_PIN_NUM + pin);
            if (value < 0) {
                LOG(LOG_ERROR, "get reuse status failed.group=%u,pin=%u", group, pin);
                continue;
            }
            gpio_info->gpio_value[group] |= (((u32)value) << pin);
        }
    }

    return;
}

static void gpio_save_level(u32 group, u32 pin)
{
    u32 pin_mask;
    u32 level;

    pin_mask = (1U << pin);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask, GPIO_DIR_INPUT);

    level = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_INPUT, pin_mask);
    level = level & 0x1;
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_OUTPUT, pin_mask, level);

    return;
}

static s32 gpio_set_dir(u32 group, u32 pin, u32 dir)
{
    unsigned long flag;
    u32 pin_mask;
    u32 old_dir; /* 获取原先的gpio方向 */

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    pin_mask = 1U << pin;
    old_dir = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask);
    /* 设置输出方向之前，且方向改变时，保存总线上的电平值 */
    if ((dir == GPIO_DIR_OUTPUT) && (old_dir != dir)) {
        gpio_save_level(group, pin);
    }

    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask, dir);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}

static s32 gpio_get_dir(gpio_info_s *gpio_info)
{
    u32 pin_mask;
    u32 pin_num;
    u32 value;
    u32 group;
    s32 ret;

    ret = gpio_is_reused(gpio_info);
    if (ret) {
        LOG(LOG_ERROR, "the pin group is not used by gpio");
        return -ENODEV;
    }

    (void)memset_s(gpio_info->gpio_value, sizeof(gpio_info->gpio_value), 0, sizeof(gpio_info->gpio_value));

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin_num = 0; pin_num < GPIO_GROUP_MAX_PIN_NUM; pin_num++) {
            if (((gpio_info->gpio_mask[group] >> pin_num) & 0x1) != 0) {
                pin_mask = 1U << pin_num;
                value = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask);
                gpio_info->gpio_value[group] |= (value << pin_num);
            }
        }
    }

    return 0;
}

static s32 gpio_check_dir_by_pin(const gpio_info_s *gpio_info, u32 group, u32 pin, u32 dir)
{
    u32 pin_mask;
    u32 value;

    if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
        pin_mask = 1U << pin;
        value = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask);
        if (value != dir) {
            LOG(LOG_ERROR, "the pin no %u dir is't the target value", group * GPIO_GROUP_MAX_PIN_NUM + pin);
            return -ENODEV;
        }
    }

    return 0;
}

static s32 gpio_check_direction(const gpio_info_s *gpio_info, u32 dir)
{
    u32 pin_num;
    u32 group;

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin_num = 0; pin_num < GPIO_GROUP_MAX_PIN_NUM; pin_num++) {
            if (gpio_check_dir_by_pin(gpio_info, group, pin_num, dir)) {
                return -ENODEV;
            }
        }
    }

    return 0;
}

static s32 gpio_get_level(gpio_info_s *gpio_info)
{
    unsigned long flag;
    u32 pin_mask;
    u32 group;
    u32 value;
    s32 ret;
    u32 pin;

    ret = gpio_is_reused(gpio_info);
    if (ret) {
        LOG(LOG_ERROR, "the pin group is not used by gpio");
        return ret;
    }

    ret = gpio_check_direction(gpio_info, GPIO_DIR_INPUT);
    if (ret) {
        LOG(LOG_ERROR, "the pin group dir is not all input");
        return ret;
    }

    (void)memset_s(gpio_info->gpio_value, sizeof(gpio_info->gpio_value), 0, sizeof(gpio_info->gpio_value));
    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
                pin_mask = 1U << pin;
                GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
                value = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_INPUT, pin_mask);
                gpio_info->gpio_value[group] |= (value << pin);
            }
        }

        spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);
    }

    return 0;
}

static s32 gpio_get_output_level(gpio_info_s *gpio_info)
{
    u32 pin_mask;
    u32 value;
    u32 group;
    u32 pin;

    if (gpio_is_reused(gpio_info)) {
        LOG(LOG_ERROR, "the pin group is not used by gpio");
        return -ENODEV;
    }

    (void)memset_s(gpio_info->gpio_value, sizeof(gpio_info->gpio_value), 0, sizeof(gpio_info->gpio_value));

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
                pin_mask = 1U << pin;
                value = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_INPUT, pin_mask);
                gpio_info->gpio_value[group] |= (value << pin);
            }
        }
    }

    return 0;
}

static s32 gpio_set_level(const gpio_info_s *gpio_info)
{
    unsigned long flag;
    u32 pin_mask;
    u32 value;
    u32 group;
    u32 pin;
    s32 ret;

    ret = gpio_is_reused(gpio_info);
    if (ret) {
        LOG(LOG_ERROR, "the pin group is not used by gpio");
        return ret;
    }

    ret = gpio_check_direction(gpio_info, GPIO_DIR_OUTPUT);
    if (ret) {
        LOG(LOG_ERROR, "the pin group dir is not all output");
        return ret;
    }

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
                pin_mask = 1U << pin;
                value = (gpio_info->gpio_value[group] >> pin) & 0x1;
                GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
                GPIO_SET_REG_BIT_VAL(group, REG_GPIO_OUTPUT, pin_mask, value);
            }
        }

        spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);
    }

    return 0;
}

static s32 gpio_get_int_event(gpio_int_s *gpio_int)
{
    gpio_int_mgr_s* gpio_int_mgr = g_func_ops.get_ext_int();
    u32 int_num;
    u32 timeout;
    s32 ret;

    int_num = gpio_int->gpio_int_num;
    timeout = gpio_int->timeout;

    if (int_num >= TOTAL_USER_INT_NUM) {
        LOG(LOG_ERROR, "int_num:%u error", int_num);
        return -EINVAL;
    }

    ret = down_interruptible(&gpio_int_mgr->gpio_int_private[int_num].access_sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible int_num(%u) err(%d).", int_num, ret);
        return ret;
    }

    gpio_int->value = INT_NO_HAPPEN;

    /* 判断是否为一直等待 */
    if (timeout == WAIT_ALL_TIME) {
        /* 对应管脚的中断发生会在sr_handle中将contion置为ready，仅处理int0-int19共20个脚 */
        ret = wait_event_interruptible(gpio_int_mgr->gpio_int_private[int_num].wait_queue,
                                       (GPIO_INT_STATE_READY == gpio_int_mgr->int_event[int_num]));
        if (ret) {
            if (ret == -ERESTARTSYS) {
                ret = -EINTR;
            }
            goto exit1;
        }
    } else {
        ret = wait_event_interruptible_timeout(gpio_int_mgr->gpio_int_private[int_num].wait_queue,
                                               (GPIO_INT_STATE_READY == gpio_int_mgr->int_event[int_num]),
                                               (long)timeout);
        if (ret == -ERESTARTSYS) {
            ret = -EINTR;
            goto exit1;
        }

        if (!ret && gpio_int_mgr->int_event[int_num] != GPIO_INT_STATE_READY) {
            ret = -ETIMEDOUT;
            goto exit1;
        }

        ret = 0;
    }

    gpio_int->value = INT_HAPPEN;
    /* 调试使用 */
    gpio_int->rsv = jiffies;

    /* 获取一次后将软件保存的中断状态清除 */
    gpio_int_mgr->int_event[int_num] = GPIO_INT_STATE_IDLE;

exit1:
    up(&gpio_int_mgr->gpio_int_private[int_num].access_sem);
    return ret;
}

static s32 gpio_info_copy_and_check(gpio_info_s *gpio_info, unsigned long arg)
{
    s32 ret;

    if (copy_from_user(gpio_info, (void __user *)(uintptr_t)arg, sizeof(gpio_info_s))) {
        LOG(LOG_ERROR, "copy_from_user failed");
        return -EFAULT;
    }

    /* 检查最后一组gpio3、4的配置是否越界 */
    ret = g_func_ops.gpio_check_pin(gpio_info);
    if (ret) {
        LOG(LOG_ERROR, "input param error(%d)", ret);
    }

    return ret;
}

static s32 gpio_cmd_set_dir(const gpio_info_s *gpio_info)
{
    u32 group;
    u32 value;
    u32 pin;
    s32 ret;

    ret = gpio_is_reused(gpio_info);
    if (ret) {
        LOG(LOG_ERROR, "the pin group is not used by gpio");
        return ret;
    }

    for (group = 0; group < GPIO_MAX_GROUP_NUM; group++) {
        if (!gpio_info->gpio_mask[group]) {
            continue;
        }

        for (pin = 0; pin < GPIO_GROUP_MAX_PIN_NUM; pin++) {
            if (((gpio_info->gpio_mask[group] >> pin) & 0x1) != 0) {
                value = (gpio_info->gpio_value[group] >> pin) & 0x1; /* 要设置的方向值 */
                gpio_set_dir(group, pin, value);
            }
        }
    }

    return 0;
}

static s32 gpio_cmd_reuse(u32 cmd, unsigned long arg)
{
    gpio_info_s gpio_info = { 0 }; /* 保存GPIO的消息,包含配置的mask和val，mask为1则配置 */
    s32 ret;

    ret = gpio_info_copy_and_check(&gpio_info, arg);
    if (ret) {
        LOG(LOG_ERROR, "gpio param check error(%d)", ret);
        return ret;
    }

    if (cmd == GPIO_CMD_SET_REUSE) {
        return gpio_set_reuse(&gpio_info);
    }

    if (cmd == GPIO_CMD_GET_REUSE) {
        gpio_get_reuse(&gpio_info);
        if (copy_to_user((void __user *)(uintptr_t)arg, &gpio_info, sizeof(gpio_info_s))) {
            LOG(LOG_ERROR, "GPIO_CMD_GET_REUSE copy_to_user failed");
            return -EFAULT;
        }
        return ret;
    }
    LOG(LOG_ERROR, "cmd(%u) isn't supported.", _IOC_NR(cmd));
    return -ENOTTY;
}

static s32 gpio_cmd_direction(u32 cmd, unsigned long arg)
{
    gpio_info_s gpio_info = { 0 }; /* 保存GPIO的消息,包含配置的mask和val，mask为1则配置 */
    s32 ret;

    ret = gpio_info_copy_and_check(&gpio_info, arg);
    if (ret) {
        LOG(LOG_ERROR, "gpio_info copy or check error(%d)", ret);
        return ret;
    }

    if (cmd == GPIO_CMD_SETDIR) {
        return gpio_cmd_set_dir(&gpio_info);
    }

    if (cmd == GPIO_CMD_GETDIR) {
        ret = gpio_get_dir(&gpio_info);
        if (ret) {
            LOG(LOG_ERROR, "gpio_get_dir error(%d)", ret);
            return ret;
        }

        if (copy_to_user((void __user *)(uintptr_t)arg, &gpio_info, sizeof(gpio_info_s))) {
            LOG(LOG_ERROR, "GPIO_CMD_GETDIR copy_to_user failed");
            return -EFAULT;
        }
        return ret;
    }
    LOG(LOG_ERROR, "cmd(%u) isn't supported.", _IOC_NR(cmd));
    return -ENOTTY;
}

static s32 gpio_cmd_level(u32 cmd, unsigned long arg)
{
    gpio_info_s gpio_info = { 0 }; /* 保存GPIO的消息,包含配置的mask和val，mask为1则配置 */
    s32 ret_value;

    ret_value = gpio_info_copy_and_check(&gpio_info, arg);
    if (ret_value) {
        LOG(LOG_ERROR, "gpio_info copy or check error(%d)", ret_value);
        return ret_value;
    }

    switch (cmd) {
        case GPIO_CMD_SETLEVEL:
            ret_value = gpio_set_level(&gpio_info);
            break;

        case GPIO_CMD_GETLEVEL:
            ret_value = gpio_get_level(&gpio_info);
            if (ret_value) {
                LOG(LOG_ERROR, "gpio_get_level error(%d)", ret_value);
                return ret_value;
            }

            if (copy_to_user((void __user *)(uintptr_t)arg, &gpio_info, sizeof(gpio_info_s))) {
                LOG(LOG_ERROR, "GPIO_CMD_GETLEVEL copy_to_user failed");
                return -EFAULT;
            }
            break;

        case GPIO_CMD_OUTPUT_GETLEVEL:
            ret_value = gpio_get_output_level(&gpio_info);
            if (ret_value) {
                LOG(LOG_ERROR, "gpio get output level error(%d)", ret_value);
                return ret_value;
            }

            if (copy_to_user((void __user *)(uintptr_t)arg, &gpio_info, sizeof(gpio_info_s))) {
                LOG(LOG_ERROR, "GPIO_CMD_OUTPUT_GETLEVEL copy_to_user failed");
                return -EFAULT;
            }
            break;

        default:
            LOG(LOG_ERROR, "cmd(%u) isn't supported.", _IOC_NR(cmd));
            return -ENOTTY;
    }

    return ret_value;
}

static s32 gpio_cmd_int_config(u32 cmd, unsigned long arg)
{
    gpio_int_set_s gpio_int_config; /* 设置外部中断引脚的中断触发极性 */
    unsigned long flag;
    u32 gpio_int_id;
    u32 pin_mask;
    u32 group;
    u32 pin;
    s32 ret;

    if (copy_from_user(&gpio_int_config, (void __user *)(uintptr_t)arg, sizeof(gpio_int_config))) {
        LOG(LOG_ERROR, "CMD %u copy_from_user failed", cmd);
        return -EFAULT;
    }

    gpio_int_id = gpio_int_config.gpio_int_num;
    if (gpio_int_id >= TOTAL_USER_INT_NUM) {
        LOG(LOG_ERROR, "gpio_int_id:%u error", gpio_int_id);
        return -EINVAL;
    }

    if (gpio_int_config.int_level > UP_TYPE) {
        LOG(LOG_ERROR, "gpio_int_config.int_level:%u error", gpio_int_config.int_level);
        return -EINVAL;
    }

    group = gpio_get_ext_int_pin(gpio_int_id) / GPIO_GROUP_MAX_PIN_NUM;
    pin = gpio_get_ext_int_pin(gpio_int_id) % GPIO_GROUP_MAX_PIN_NUM;
    pin_mask = 1U << pin;

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    /* 配置gpio为正常gpio脚 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);

    /* 方向修改为输入 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask, 0);
    /* 设置 边沿 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTTYPE, pin_mask, EDGE_TYPE);
    /* 设置 极性 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTPOLARITY, pin_mask, gpio_int_config.int_level);
    /* 清中断 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTCLR, pin_mask, 1);
    /* 设置 清毛刺 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTDEBOUNCE, pin_mask, 1);

    /* 添加10us的延时,清除去毛刺功能对gpio的影响 */
    udelay(10);

    /* 设置inten为1 设置GPIO0_INTEN为INT模式 */
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 1);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    /* 设置ioconfig为GPIO */
    ret = gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin, FUNC_GPIO);

    return ret;
}

static s32 gpio_cmd_get_int_event(u32 cmd, unsigned long arg)
{
    gpio_int_s gpio_int; /* 用于获取中断状态 */
    s32 ret;

    if (copy_from_user(&gpio_int, (void __user *)(uintptr_t)arg, sizeof(gpio_int_s))) {
        LOG(LOG_ERROR, "CMD %u copy_from_user failed", cmd);
        return -EFAULT;
    }

    ret = gpio_get_int_event(&gpio_int);
    if (ret) {
        LOG(LOG_ERROR, "gpio_get_int_event failed(%d)", ret);
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &gpio_int, sizeof(gpio_int_s))) {
        LOG(LOG_ERROR, "arg copy_from_user failed");
        ret = -EFAULT;
    }

    return ret;
}

static s32 gpio_cmd_io_drive_config(u32 cmd, unsigned long arg)
{
    io_drive_config_info_s io_drive_config_info;
    s32 ret;

    if (copy_from_user(&io_drive_config_info, (void __user *)(uintptr_t)arg, sizeof(io_drive_config_info_s))) {
        LOG(LOG_ERROR, "CMD %u copy_from_user failed", cmd);
        return -EFAULT;
    }

    switch (cmd) {
        case GPIO_SET_IO_DRIVE_CONFIG:
            ret = g_func_ops.gpio_set_drive_config(&io_drive_config_info);
            break;

        case GPIO_GET_IO_DRIVE_CONFIG:
            ret = g_func_ops.gpio_get_drive_config(&io_drive_config_info);
            if (ret) {
                LOG(LOG_ERROR, "gpio_get_drive_config error(%d)", ret);
                return ret;
            }

            if (copy_to_user((void __user *)(uintptr_t)arg, &io_drive_config_info, sizeof(io_drive_config_info))) {
                LOG(LOG_ERROR, "GPIO_GET_IO_DRIVE_CONFIG copy_to_user failed");
                return -EFAULT;
            }
            break;

        default:
            LOG(LOG_ERROR, "cmd(%u) isn't supported.", _IOC_NR(cmd));
            return -ENOTTY;
    }

    return ret;
}

static long gpio_ioctl(struct file *files, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        /* 只能将对应管脚设置为gpio复用 */
        case GPIO_CMD_SET_REUSE:
        case GPIO_CMD_GET_REUSE:
            ret = gpio_cmd_reuse(cmd, arg);
            break;

        case GPIO_CMD_SETDIR:
        case GPIO_CMD_GETDIR:
            ret = gpio_cmd_direction(cmd, arg);
            break;

        case GPIO_CMD_GETLEVEL: /* 获取gpio脚为输入脚的且mask为1的输入电平值 */
        case GPIO_CMD_OUTPUT_GETLEVEL:
        case GPIO_CMD_SETLEVEL:
            ret = gpio_cmd_level(cmd, arg);
            break;

        case GPIO_CMD_INT_CONFIG: /* 初始化int0-int19的某管脚的中断触发方式 */
            ret = gpio_cmd_int_config(cmd, arg);
            break;

        case GPIO_CMD_GET_INT_EVENT:
            ret = gpio_cmd_get_int_event(cmd, arg);
            break;

        case GPIO_GET_IO_DRIVE_CONFIG:
        case GPIO_SET_IO_DRIVE_CONFIG:
            ret = gpio_cmd_io_drive_config(cmd, arg);
            break;

        default:
            LOG(LOG_ERROR, "cmd(%u) isn't supported.", _IOC_NR(cmd));
            ret = -ENOTTY;
    }

    return ret;
}

s32 gpio_config(u32 pin)
{
    u32 pin_no = 0;
    u32 group = 0;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, &pin_no, NULL)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    return gpio_set_reuse_status(group, pin_no);
}
EXPORT_SYMBOL(gpio_config);

s32 gpio_write_regs(u32 pin, u8 val_arg)
{
    unsigned long flag;
    u32 pin_mask = 0;
    u32 group = 0;
    u32 pin_no = 0;
    s32 ret;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, &pin_no, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    ret = gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin_no, FUNC_GPIO);
    if (ret) {
        LOG(LOG_ERROR, "gpio set reuse error %d", ret);
        return ret;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    val_arg = val_arg & 0x1;
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_OUTPUT, pin_mask, val_arg);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_write_regs);

s32 gpio_write(u32 pin, u8 val_arg)
{
    unsigned long flag;
    u32 pin_mask = 0;
    u32 pin_num = 0;
    u32 group = 0;
    s32 ret;

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, &pin_num, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    ret = gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin_num, FUNC_GPIO);
    if (ret) {
        LOG(LOG_ERROR, "gpio set reuse error %d", ret);
        return ret;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    val_arg = val_arg & 0x1;
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask, GPIO_DIR_OUTPUT);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_OUTPUT, pin_mask, val_arg);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_write);

s32 gpio_read(u32 pin, u8 *val_arg)
{
    unsigned long flag;
    u32 pin_mask = 0;
    u32 pin_no = 0;
    u32 group = 0;
    s32 ret;

    if (!val_arg) {
        LOG(LOG_ERROR, "Error: val_arg is NULL");
        return -EINVAL;
    }

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group, &pin_no, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    ret = gpio_set_reuse_by_pinfunc(group * GPIO_GROUP_MAX_PIN_NUM + pin_no, FUNC_GPIO);
    if (ret) {
        LOG(LOG_ERROR, "gpio set reuse error %d", ret);
        return ret;
    }

    spin_lock_irqsave(&g_gpio_pri_mgr.gpio_lock[group], flag);

    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_INTEN, pin_mask, 0);
    GPIO_SET_REG_BIT_VAL(group, REG_GPIO_DIR, pin_mask, GPIO_DIR_INPUT);
    *val_arg = GPIO_GET_REG_BIT_VAL(group, REG_GPIO_INPUT, pin_mask);

    spin_unlock_irqrestore(&g_gpio_pri_mgr.gpio_lock[group], flag);

    return 0;
}
EXPORT_SYMBOL(gpio_read);

static const struct file_operations g_gpio_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = gpio_ioctl,
    .open = gpio_open,
    .release = gpio_release,
};

static s32 gpio_init_irq(struct platform_device *pdev)
{
    s32 ret, irq_num;
    u32 i;

    for (i = 0; i < GPIO_MAX_GROUP_NUM; i++) {
        g_gpio_pri_mgr.irq_flag[i] = i;
        ret = sprintf_s(g_gpio_pri_mgr.gpio_irq_name[i], MAX_GPIO_IRQNAME_LEN, "gpio_irq%u", i);
        if (ret < 0) {
            LOG(LOG_ERROR, "init gpio name error(%d)", ret);
            goto err_exit;
        }

        irq_num = platform_get_irq(pdev, i);
        if (irq_num < 0) {
            LOG(LOG_ERROR, "get irq(%u) error", i);
            ret = -EINVAL;
            goto err_exit;
        }
        g_gpio_pri_mgr.virq[i] = (u32)irq_num;
        ret = request_irq(g_gpio_pri_mgr.virq[i], irq_handler, 0, g_gpio_pri_mgr.gpio_irq_name[i],
                          &g_gpio_pri_mgr.irq_flag[i]);
        if (ret) {
            LOG(LOG_ERROR, "can't get assigned gpio_irq%u, Return code is %d", i, ret);
            goto err_exit;
        }
    }

    return 0;

err_exit:
    while (i) {
        i--;
        free_irq(g_gpio_pri_mgr.virq[i], &g_gpio_pri_mgr.irq_flag[i]);
        g_gpio_pri_mgr.virq[i] = 0;
    }

    return ret;
}

static void gpio_int_mgr_init(void)
{
    gpio_int_mgr_s* gpio_int_mgr = g_func_ops.get_ext_int();
    ext_int_s *ext_info = &gpio_int_mgr->ext_int_info[0];
    u32 group;
    s32 id;

    /* 把gpio软中断号与gpio管脚号对应,并给出gpio管脚所在的组和mask, 后把init_flag标志置1 */
    for (id = 0; id < TOTAL_INT_NUM; id++) {
        group = ext_info[id].gpio_pin / GPIO_GROUP_MAX_PIN_NUM;
        gpio_int_mgr->ext_int_pin_mask[group] |= (1U << (ext_info[id].gpio_pin % GPIO_GROUP_MAX_PIN_NUM));
    }

    gpio_int_mgr->init_flag = 1;

    /* 初始化gpio中断管脚需要用到的信号量 */
    for (id = 0; id < TOTAL_INT_NUM; id++) {
        init_mutex(&gpio_int_mgr->gpio_int_private[id].access_sem);
        init_waitqueue_head(&gpio_int_mgr->gpio_int_private[id].wait_queue);
    }

    return;
}

static s32 gpio_pri_mgr_init(struct platform_device *pdev)
{
    u32 id;

    g_gpio_pri_mgr.gpio_base = devm_platform_ioremap_resource(pdev, 0);
    if (IS_ERR(g_gpio_pri_mgr.gpio_base)) {
        LOG(LOG_ERROR, "gpio regs remap failed");
        return PTR_ERR(g_gpio_pri_mgr.gpio_base);
    }

    for (id = 0; id < GPIO_MAX_GROUP_NUM; id++) {
        spin_lock_init(&g_gpio_pri_mgr.gpio_lock[id]);
        spin_lock_init(&g_gpio_pri_mgr.gpio_register_lock[id]);
    }

    return 0;
}

static void gpio_init_process_func(void)
{
    g_func_ops.get_ext_int = get_ext_int_v2;
    g_func_ops.get_pin_mult_tbl = get_init_pin_mult_tbl;
    g_func_ops.gpio_pin_num_valid = gpio_pin_num_valid_v2;
    g_func_ops.gpio_set_drive_config = gpio_set_drive_config_v2;
    g_func_ops.gpio_get_drive_config = gpio_get_drive_config_v2;
    g_func_ops.gpio_check_pin = gpio_check_pin_v2;
    g_func_ops.get_group_pin_count = get_group_pin_count_v2;
    g_func_ops.get_group_pin_mask = get_group_pin_mask_v2;
    g_func_ops.io_cfg_reg_read_write_by_type = io_cfg_reg_read_write_by_type_v2;
    g_func_ops.io_cfg_reg_read_by_type = io_cfg_reg_read_by_type_v2;
}

static void gpio_free_irq(void)
{
    u32 i;

    /* 释放中断处理函数 */
    for (i = 0; i < GPIO_MAX_GROUP_NUM; i++) {
        free_irq(g_gpio_pri_mgr.virq[i], &g_gpio_pri_mgr.irq_flag[i]);
        g_gpio_pri_mgr.virq[i] = 0;
    }

    return;
}

static s32 gpio_probe(struct platform_device *pdev)
{
    s32 ret;

    /* 初始化gpio在对应版本的处理方法 */
    gpio_init_process_func();

    /* gpio 软中断需要的结构初始化(不涉及内存分配,设备注册) */
    gpio_int_mgr_init();

    /* gpio 私有结构初始化(中断信息除外) */
    ret = gpio_pri_mgr_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "gpio int mgr init error(%d)", ret);
        return ret;
    }

    /* 初始化中断信息 */
    ret = gpio_init_irq(pdev);
    if (ret) {
        LOG(LOG_ERROR, "gpio init irq failed");
        return ret;
    }

    ret = comm_init_dev(&g_gpio_pri_mgr.gpio_dev, (struct file_operations *)&g_gpio_fops, GPIO_DEV_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "gpio dev init failed");
        goto err_exit;
    }
    g_gpio_pri_mgr.init_flag = 1;

    LOG(LOG_INFO, "gpio init ok!");
    return 0;

err_exit:
    gpio_free_irq();
    return ret;
}

static s32 gpio_remove(struct platform_device *pdev)
{
    g_gpio_pri_mgr.init_flag = 0;
    comm_cleanup_dev(&g_gpio_pri_mgr.gpio_dev);
    gpio_free_irq();
    return 0;
}

static const struct of_device_id g_gpio_dt_ids[] = {
    {.compatible = "hisilicon,hisi-gpio" },
    {}
};

static struct platform_driver g_gpio_driver = {
    .driver = {
        .name = GPIO_DEV_NAME_KER,
        .of_match_table = g_gpio_dt_ids,
    },

    .probe = gpio_probe,
    .remove = gpio_remove,
};
module_platform_driver(g_gpio_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("gpio driver");
