// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gpio linux driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#include <linux/mtd/mtd.h>
#include "comm_knl_api.h"
#include "gpio_ker.h"


/*****************************************************************************
 函 数 名  : gpio_set_interrupt
 功能描述  : 设置gpio中断模式并注册函数指针，供内部模块使用
             handler为null时，关闭对应管脚的中断，其他模块有注册该函数时在卸载驱动时
             需要置handler值为null
 输入参数  : u32 pin, 管脚号
             u8 flag, 标识
             gpio_isr handler 中断处理函数
             void* data 中断处理函数的参数
             其中flag表示触发中断的方式，值的范围为0--3,
             0:低电平触发；1:高电平触发；2:下降沿触发；3:上升沿触发
 输出参数  : 无
 返 回 值  : s32 成功返回0 失败返回其它错误码
 修改历史      :
  1.日    期   : 2026年3月5日
    修改内容   : 新生成函数

*****************************************************************************/
static s32 gpio_set_interrupt(u32 pin, u8 flag, gpio_isr handler, void *data)
{
    gpio_int_mgr_s* gpio_int_mgr = get_gpio_func_ops().get_ext_int();
    unsigned long register_lock_flag;
    unsigned long lock_flag;
    u32 group_num = 0;
    u32 group_pin = 0;
    u32 pin_mask = 0;
    s32 ret;

    /* gpio中断类型，0：电平触发方式；1：边沿触发方式 */
    s32 gpio_int_type;

    /*
     * gpio中断信号极性选择
     * 0：低电平（GPIO_INTTYPE_LEVEL对应控制位为0）或下降沿有效
     * 1：高电平（GPIO_INTTYPE_LEVEL对应控制位设置为0）或上升沿
     */
    s32 gpio_int_plarity;

    if (flag > GPIO_IRQ_TYPE) {
        LOG(LOG_ERROR, "gpio irq_type(=%u) out of range(0--3)", flag);
        return -EINVAL;
    }

    if (gpio_check_init() || gpio_get_group_pin_num(pin, &group_num, &group_pin, &pin_mask)) {
        LOG(LOG_ERROR, "gpio (pin=%u) check failed.", pin);
        return -EINVAL;
    }

    gpio_int_type = (flag >> 1) & 0x1;
    gpio_int_plarity = flag & 0x1;

    spin_lock_irqsave(get_gpio_group_register_lock(group_num), register_lock_flag);
    spin_lock_irqsave(get_gpio_group_lock(group_num), lock_flag);

    /* 配置gpio为正常gpio脚 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTEN, pin_mask, 0);

    /* 方向修改为输入 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_DIR, pin_mask, 0);

    /* 设置 边沿 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTTYPE, pin_mask, gpio_int_type);

    /* 设置 极性 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTPOLARITY, pin_mask, gpio_int_plarity);

    /* 清中断 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTCLR, pin_mask, 1);

    /* 设置 清毛刺 */
    GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTDEBOUNCE, pin_mask, 1);

    /* 添加10us的延时,清除去毛刺功能对gpio的影响 */
    udelay(10);

    /* 设置inten为1 设置GPIO0_INTEN为INT模式 */
    if (handler) {
        GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTEN, pin_mask, 1);
    } else {
        GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTEN, pin_mask, 0);
    }

    gpio_int_mgr->gpio_isr_handler[pin].isr = handler;
    gpio_int_mgr->gpio_isr_handler[pin].data = data;
    spin_unlock_irqrestore(get_gpio_group_lock(group_num), lock_flag);
    spin_unlock_irqrestore(get_gpio_group_register_lock(group_num), register_lock_flag);

    /* 设置为gpio复用 */
    ret = gpio_set_reuse_by_pinfunc(group_num * GPIO_GROUP_MAX_PIN_NUM + group_pin, FUNC_GPIO);
    if (ret) {
        LOG(LOG_ERROR, "gpio set reuse error %d", ret);
        return ret;
    }

    return 0;
}

s32 gpio_isr_register(u32 pin, u8 flag, gpio_isr handler, void *data)
{
    return gpio_set_interrupt(pin, flag, handler, data);
}
EXPORT_SYMBOL(gpio_isr_register);

s32 gpio_isr_unregister(u32 pin)
{
    return gpio_set_interrupt(pin, 0, NULL, NULL);
}
EXPORT_SYMBOL(gpio_isr_unregister);

static s32 gpio_get_ext_index_by_pin(u32 group, u32 pin)
{
    gpio_int_mgr_s* gpio_int_mgr = get_gpio_func_ops().get_ext_int();
    ext_int_s *ext_info = &gpio_int_mgr->ext_int_info[0];
    u32 gpio_num;
    u32 i;

    gpio_num = group * GPIO_GROUP_MAX_PIN_NUM + pin;
    for (i = 0; i < TOTAL_INT_NUM; i++) {
        if (ext_info[i].gpio_pin == gpio_num) {
            return i;
        }
    }
    LOG(LOG_ERROR, "The input group(%u) and pin(%u) are invalid", group, pin);
    return -EINVAL;
}

irqreturn_t irq_handler(s32 irq, void *dev_id)
{
    gpio_int_mgr_s* gpio_int_mgr = get_gpio_func_ops().get_ext_int();
    unsigned long register_lock_flag;
    u32 group_num, count_i, pin_mask;
    u32 int_status, gpio_num, i;
    s32 ext_index;

    group_num = *((u32 *)dev_id);
    count_i = get_gpio_func_ops().get_group_pin_count(group_num);
    spin_lock_irqsave(get_gpio_group_register_lock(group_num), register_lock_flag);
    for (i = 0; i < count_i; i++) {
        pin_mask = get_gpio_func_ops().get_group_pin_mask(group_num, i);
        int_status = GPIO_GET_REG_BIT_VAL(group_num, REG_GPIO_INTSTATUS, pin_mask);
        if (int_status == 1) {
            /* 清中断 */
            GPIO_SET_REG_BIT_VAL(group_num, REG_GPIO_INTCLR, pin_mask, 1);

            ext_index = gpio_get_ext_index_by_pin(group_num, i);
            if (ext_index >= 0) {
                gpio_int_mgr->int_event[ext_index] = GPIO_INT_STATE_READY;
                wake_up_interruptible(&gpio_int_mgr->gpio_int_private[ext_index].wait_queue);
            }

            /* 增加gpio收到中断函数时，对回调函数的操作 */
            gpio_num = group_num * GPIO_GROUP_MAX_PIN_NUM + i;
            if (gpio_int_mgr->gpio_isr_handler[gpio_num].isr) {
                (void)(*(gpio_int_mgr->gpio_isr_handler[gpio_num]).isr)(gpio_int_mgr->gpio_isr_handler[gpio_num].data);
            }
        }
    }
    spin_unlock_irqrestore(get_gpio_group_register_lock(group_num), register_lock_flag);

    return IRQ_HANDLED;
}
