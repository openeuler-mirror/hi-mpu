// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx misc sysctrl func code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/mm.h>
#include <linux/mm_types.h>
#include "comm_knl_api.h"
#include "board_info.h"
#include "bdinfo.h"
#include "gpio_config_v2.h"
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "usr_data.h"
#include "dfx_lastword_adapter.h"

#define GPIO_INVALID_ST 132
#define GPIO_INVALID_END 139
#define GPIO_INVALID_SPEC_PIN 125
#define GPIO_TEST_PIN  127

typedef int (*gpio_isr)(void *);
static lastword_int_mgn_s g_int_mgn = { 0 };
static atomic_t g_print_atomic = ATOMIC_INIT(0);

int request_fiq(void (*fiq_callback_func)(unsigned int), unsigned int fiq_num)
{
    fiq_callback_func(fiq_num);
    return 0;
}

int free_fiq(void (*fiq_callback_func)(unsigned int), unsigned int fiq_num)
{
    return 0;
}

static s32 gpio_int_parse_in_env(void)
{
    u32 is_gpio_record = FUNC_GPIO;
    u32 gpio_pin = GPIO_TEST_PIN;
    s32 ret = 0;

    ret = usr_data_read(DFX_LASTWORD_IS_GPIO, &is_gpio_record);
    if (ret) {
        LOG(LOG_ERROR, "get usrdata(dfxLastWordIsGpio) failed, ret=%d", ret);
        return -EINVAL;
    }

    if (is_gpio_record != FUNC_GPIO) {
        LOG(LOG_PRINT, "disable record lastword by gpio.is_gpio_record=%u", is_gpio_record);
        return -EINVAL;
    }

    ret = usr_data_read(DFX_LASTWORD_GPIO_PIN, &gpio_pin);
    if (ret || gpio_pin >= MAX_GPIO_CNT_V2 || gpio_pin == GPIO_INVALID_SPEC_PIN ||
        (gpio_pin >= GPIO_INVALID_ST && gpio_pin <= GPIO_INVALID_END)) {
        LOG(LOG_ERROR, "get usrdata(dfxLastWordGpioPin) ret=%d, gpio pin(=%u).", ret, gpio_pin);
        return -EINVAL;
    }

    LOG(LOG_PRINT, "record lastword by gpio_pin=%u", gpio_pin);
    g_int_mgn.gpio_id = gpio_pin;

    return 0;
}

static s32 dfx_request_gpio_func(u32 pin, u8 flag, gpio_isr handler, void *data)
{
    s32 ret = 0;

    ret = gpio_isr_stop(pin);
    if (ret) {
        LOG(LOG_ERROR, "gpio isr stop failed(ret=%d), gpio pin(=%u).", ret, pin);
        return ret;
    }

    ret = gpio_isr_register(pin, flag, handler, data);
    if (ret) {
        LOG(LOG_ERROR, "gpio isr register failed(ret=%d), gpio pin(=%u).", ret, pin);
        return ret;
    }

    ret = gpio_isr_start(pin);
    if (ret) {
        LOG(LOG_ERROR, "gpio isr start failed(ret=%d), gpio pin(=%u).", ret, pin);
        gpio_isr_unregister(pin);
    }

    return ret;
}

static void dfx_free_gpio_func(u32 pin)
{
    gpio_isr_stop(pin);
    gpio_isr_unregister(pin);
}

static s32 dfx_lastword_extern_gpio_int_parse(void)
{
    return gpio_int_parse_in_env();
}

static s32 dfx_lastword_fiq_parse(void)
{
    struct device_node *node;
    u32 int_param[FIQ_NUM_LEN] = { 0 };
    s32 ret = 0;

    node = of_find_compatible_node(NULL, NULL, "arm,hisi_fiq");
    if (!node) {
        LOG(LOG_ERROR, "hisi fiq node does not exist");
        return -ENODEV;
    }

    if (of_property_read_u32_array(node, "interrupts", int_param, FIQ_NUM_LEN)) {
        LOG(LOG_ERROR, "hisi fiq node does not have interrupts property");
        ret = -EINVAL;
        goto exit;
    }

    g_int_mgn.fiq_id = int_param[1] + INTERRUPT_NUM_OFF;

exit:
    of_node_put(node);
    return ret;
}

/* 使用该注册接口的回调函数需要支持并发场景,并且在模块生命周期结束时调用dfx_lastword_unregister */
s32 dfx_lastword_register(const char *module_name, u32 idx, void (*module_lastword)(void *), void *arg)
{
    unsigned long flags;
    s32 ret;

    if (!g_int_mgn.init_flag) {
        LOG(LOG_ERROR, "dfx lastword register failed, init status err");
        return -ENODEV;
    }

    spin_lock_irqsave(&g_int_mgn.dying_lock, flags);
    ret = dfx_callback_register(DFX_LASTWORD_TPYE, module_name, idx, module_lastword, arg);
    spin_unlock_irqrestore(&g_int_mgn.dying_lock, flags);

    if (ret) {
        LOG(LOG_ERROR, "[%u]dfx lastword register failed, callback register ret:%d", idx, ret);
    }

    return ret;
}
EXPORT_SYMBOL(dfx_lastword_register);

void dfx_lastword_unregister(u32 idx)
{
    unsigned long flags;

    if (!g_int_mgn.init_flag) {
        return;
    }

    spin_lock_irqsave(&g_int_mgn.dying_lock, flags);
    dfx_callback_unregister(DFX_LASTWORD_TPYE, idx);
    spin_unlock_irqrestore(&g_int_mgn.dying_lock, flags);
}
EXPORT_SYMBOL(dfx_lastword_unregister);

static inline void dfx_lastword_record(void)
{
    unsigned long flags;
    u32 i;

    /* 调用各特性记录临终遗言的回调 */
    spin_lock_irqsave(&g_int_mgn.dying_lock, flags);
    for (i = 0; i < MAX_LASTWORD_MODULE; i++) {
        dfx_callback_process(DFX_LASTWORD_TPYE, i);
    }
    spin_unlock_irqrestore(&g_int_mgn.dying_lock, flags);
}

static int dfx_lastword_gpio_record(void *data)
{
    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD START(GPIO) *********/");
    dfx_lastword_record();
    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD END(GPIO) *********/");

    return 0;
}

static void dfx_lastword_irq_record(u32 fiq)
{
    /* fiq为0时是GPIO触发的日志记录，非零时为ATF狗超时触发的临终遗言 */
    if (fiq && atomic_add_return(1, &g_print_atomic) != 1) {
        return;
    }

    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD START(IRQ) *********/");
    dfx_lastword_record();
    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD END(IRQ) *********/");
}

static long dfx_lastword_record_shell(u32 cmd, unsigned long arg)
{
    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD START(CMD) *********/");
    dfx_lastword_record();
    KBOX_LOG(KBOX_COUNTER, "/********* LASTWORD END(CMD) *********/");

    return 0;
}

static void dfx_lastword_free_int(void)
{
    if (g_int_mgn.fiq_registered) {
        g_int_mgn.fiq_registered = 0;
        free_fiq(dfx_lastword_irq_record, g_int_mgn.fiq_id);
    }

    if (g_int_mgn.gpio_registered) {
        g_int_mgn.gpio_registered = 0;
        dfx_free_gpio_func(g_int_mgn.gpio_id);
    }
}

s32 dfx_lastword_init(void)
{
    dfx_user_func_s lastword_func = { 0 };

    spin_lock_init(&g_int_mgn.dying_lock);
    g_int_mgn.init_flag = 1;

    if (dfx_lastword_fiq_parse() == 0) {
        if (request_fiq(dfx_lastword_irq_record, g_int_mgn.fiq_id)) {
            LOG(LOG_ERROR, "request_fiq failed");
            return -EINVAL;
        }
        g_int_mgn.fiq_registered = 1;
    }

    if (dfx_lastword_extern_gpio_int_parse() == 0) {
        if (dfx_request_gpio_func(g_int_mgn.gpio_id, RISING_EDGE, (gpio_isr)dfx_lastword_gpio_record, NULL)) {
            dfx_lastword_free_int();
            LOG(LOG_ERROR, "request gpio func failed");
            return -EINVAL;
        }
        g_int_mgn.gpio_registered = 1;
    } else {
        LOG(LOG_PRINT, "no use extern int for dfx lastword.");
    }

    lastword_func.command = DFX_CMD_DYING_SAYINGS;
    lastword_func.routine = dfx_lastword_record_shell;
    if (dfx_core_register_user_func(&lastword_func, 1)) {
        dfx_lastword_free_int();
        LOG(LOG_ERROR, "dfx lastword register func failed.");
        return -EINVAL;
    }

    return 0;
}

void dfx_lastword_exit(void)
{
    dfx_lastword_free_int();
    (void)memset_s(&g_int_mgn, sizeof(g_int_mgn), 0, sizeof(g_int_mgn));
}
