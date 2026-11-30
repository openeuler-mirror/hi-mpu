/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <linux/module.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <linux/delay.h>
#include "../timer/timer.h"

#define TEST_TIMER_ID         0      // Timer ID （timer5 被WDG占用）
#define SECONDS               10     // 计数器倒计时至0所用时间 单位为s
#define IRQ_WAIT_TIME         25     // 测试IRQ等待中断触发的时间
#define TIMER0_CONTROL        0x10
#define TIMER0_LOAD_LOW_BITS  32

static unsigned int irq_counter = 0;
struct hisi_timer *timer = NULL;

static int set_load_val(bool set_bgload, u64 seconds)
{
    u32 load_val_l, load_val_h;
    u64 regval;
    int ret;

    regval = seconds * SYS_APB_CLOCK_FREQ;
    load_val_h = (u32)(regval >> TIMER0_LOAD_LOW_BITS); /* 获取高32bits, 底32bits */
    load_val_l = (u32)regval;
    if (set_bgload) {
        ret = timer->ops->set_bgload_value(timer, load_val_l, load_val_h);
    } else {
        ret = timer->ops->set_load_value(timer, load_val_l, load_val_h);
    }

    return ret;
}

static int set_timer_ctrl(void)
{
    int ret;

    ret = set_load_val(false, SECONDS);
    if (ret) {
        return ret;
    }

    /*
     * 配置timer模式、分频、32/64位计数器
     * 参数2：计数器模式：TIMER_FREE_RUN、TIMER_PERIODIC、TIMER_ONESHOT
     * 参数3：分频系数：TIMER_NO_PREDIV、TIMER_16_PREDIV、TIMER_256_PREDIV、TIMER_RSVD_PREDIV
     * 参数4：32/64位计数器：TIMER_CNT_32BIT、TIMER_CNT_64BIT
     */
    ret = timer->ops->set_timer_ctrl(timer, TIMER_PERIODIC, TIMER_NO_PREDIV, TIMER_CNT_64BIT);
    if (ret) {
        return ret;
    }

    /* 关闭调试输出 */
    (void)timer->ops->debug_on(timer, 0);

    return 0;
}

static void print_timer_config(hisi_timer_mode mode, hisi_timer_prediv prediv, hisi_timer_cnt_sz cnt_sz)
{
    switch (mode) {
        case TIMER_FREE_RUN:
            printk("mode: TIMER_FREE_RUN\n");
            break;
        case TIMER_PERIODIC:
            printk("mode: TIMER_PERIODIC\n");
            break;
        case TIMER_ONESHOT:
            printk("mode: TIMER_ONESHOT\n");
            break;
        default:
            printk("mode: other mode\n");
            break;
    }

    switch (prediv) {
        case TIMER_NO_PREDIV:
            printk("prediv: TIMER_NO_PREDIV\n");
            break;
        case TIMER_16_PREDIV:
            printk("prediv: TIMER_16_PREDIV\n");
            break;
        case TIMER_256_PREDIV:
            printk("prediv: TIMER_256_PREDIV\n");
            break;
        case TIMER_RSVD_PREDIV:
            printk("prediv: TIMER_RSVD_PREDIV\n");
            break;
        default:
            printk("prediv: other prediv\n");
            break;
    }

    switch (cnt_sz) {
        case TIMER_CNT_32BIT:
            printk("cnt_sz: TIMER_CNT_32BIT\n");
            break;
        case TIMER_CNT_64BIT:
            printk("cnt_sz: TIMER_CNT_64BIT\n");
            break;
        default:
            printk("cnt_sz: other cnt_sz\n");
            break;
    }
}

static void get_timer_ctrl_test(void)
{
    hisi_timer_mode mode;
    hisi_timer_prediv prediv;
    hisi_timer_cnt_sz cnt_sz;

    s32 en;
    s32 reg_val;
    s32 new_reg_val;

    printk("-------------------Get timer ctrl-------------------\n");
    (void)timer->ops->get_timer_ctrl(timer, &mode, &prediv, &cnt_sz);
    (void)timer->ops->get_timer_ctrl(timer, &mode, &prediv, &cnt_sz);

    print_timer_config(mode, prediv, cnt_sz);

    printk("\nStart timer...\n");
    (void)timer->ops->start(timer);
    (void)timer->ops->get_enable(timer, &en);
    printk("Timer: %s\n", en ? "enable" : "disenable");

    printk("\nStop timer(Read and Write Timer reg)...\n");
    (void)timer->ops->read_reg(timer, TIMER0_CONTROL, &reg_val);
    (void)timer->ops->write_reg(timer, TIMER0_CONTROL, reg_val & ~(BIT(7)));   // bit(7)为禁止timer
    printk("Old reg_val: 0x%02x, Write reg_val: 0x%02x\n", reg_val, reg_val & ~(0x80));
    (void)timer->ops->read_reg(timer, TIMER0_CONTROL, &new_reg_val);
    (void)timer->ops->get_enable(timer, &en);
    printk("Read new reg_val: 0x%02x\n", new_reg_val);
    printk("Timer: %s\n", en ? "enable" : "disable");
    printk("-----------------------------------------------------\n\n");
}

static void print_cnt_value(void)
{
    u64 old_val, new_val;
    u32 val_l, val_h;

    (void)timer->ops->get_cnt_value(timer, &val_l, &val_h);
    old_val = ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l;
    printk("Timer value: %llu\n", old_val);

    msleep(1000);   // sleep 1000ms

    (void)timer->ops->get_cnt_value(timer, &val_l, &val_h);
    new_val = ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l;
    printk("Sleep 1s, New timer value: %llu, diff: %llu\n", new_val, old_val - new_val);
}

static void cnt_test(void)
{
    printk("--------------------Get cnt test---------------------\n");
    printk("Start timer...\n");
    (void)timer->ops->start(timer);
    print_cnt_value();

    printk("\nStop timer...\n");
    (void)timer->ops->stop(timer);
    print_cnt_value();
    printk("-----------------------------------------------------\n\n");
}

// 中断处理程序
static void test_irq_handler(struct hisi_timer *hitimer)
{
    printk("[IRQ] The timer counting ends. counter: %d\n", ++irq_counter);
    return;
}

static void timer_irq_test(void)
{
    int ret = 0;

    printk("-------------------Timer irq ctrl--------------------\n");
    ret = set_load_val(false, SECONDS);  // 清除当前计数值
    if (ret) {
        printk("Set load val fail.");
        return;
    }

    /* 注册中断处理函数 */
    (void)timer->ops->register_irq_handler(timer, test_irq_handler);

    printk("Start timer...\n");
    (void)timer->ops->start(timer);

    /* 使能timer中断 */
    printk("\nEnable irq, wait interrupt log...\n");
    (void)timer->ops->enable_irq(timer);
    msleep(IRQ_WAIT_TIME * 1000);   // sleep IRQ_WAIT_TIME*1000 ms
    printk("...After %ds\n", IRQ_WAIT_TIME);
    printk("\nDisable irq, wait interrupt log...\n");
    (void)timer->ops->disable_irq(timer);

    msleep(IRQ_WAIT_TIME * 1000);   // sleep IRQ_WAIT_TIME*1000 ms
    printk("...After %ds\n", IRQ_WAIT_TIME);

    printk("\nStop timer...\n");
    (void)timer->ops->stop(timer);
    printk("-----------------------------------------------------\n\n");
}

static void set_load_test(void)
{
    u32 val_l, val_h;

    printk("-------------------Set load test---------------------\n");

    printk("Start timer and irq...\n");
    (void)timer->ops->start(timer);
    (void)timer->ops->enable_irq(timer);

    printk("\nSet timer load...\n");
    set_load_val(false, SECONDS);
    (void)timer->ops->get_cnt_value(timer, &val_l, &val_h);
    printk("Timer value: %llu\n", ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l);
    msleep(8000);  // sleep 8000 ms
    printk("...After 8s\n");

    printk("\nSet timer bgload...\n");
    set_load_val(true, 500);   // 设置计数器倒计时 500s
    (void)timer->ops->get_bgload_value(timer, &val_l, &val_h);
    printk("bgload_value: %llu\n", ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l);
    (void)timer->ops->get_cnt_value(timer, &val_l, &val_h);
    printk("Timer value: %llu\n", ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l);

    msleep(2000);  // sleep 2000 ms
    printk("\n...After 2s, waiting for the count to return to zero\n");
    (void)timer->ops->get_cnt_value(timer, &val_l, &val_h);
    printk("Timer value: %llu\n", ((u64)val_h << TIMER0_LOAD_LOW_BITS) + (u64)val_l);
    printk("-----------------------------------------------------\n\n");
}

static int __init my_module_init(void)
{
    int ret;

    timer = hitimer_request(TEST_TIMER_ID, "timer_test", NULL);
    if (timer == NULL) {
        LOG(LOG_ERROR, "Failed to request hitimer\n");
        return -EFAULT;
    }

    (void)timer->ops->set_priv_data(timer, "Private data test");
    printk("\nUser data test: %s\n\n", (u8 *)timer->ops->get_priv_data(timer));

    ret = set_timer_ctrl();
    if (ret) {
        LOG(LOG_ERROR, "Set timer ctrl fail! %d\n", ret);
        hitimer_release(TEST_TIMER_ID, "timer_test");
        return ret;
    }
    cnt_test();   // 当前计数值测试

    get_timer_ctrl_test();  // 获取timer配置测试

    timer_irq_test();  // timer中断测试

    set_load_test();

    return 0;
}

static void __exit my_module_exit(void) {
    if (timer) {
        /* 停止timer */
        (void)timer->ops->stop(timer);

        /* 去使能中断 */
        (void)timer->ops->disable_irq(timer);

        /* 释放timer */
        hitimer_release(TEST_TIMER_ID, "timer_test");
    }

    return;
}

module_init(my_module_init);
module_exit(my_module_exit);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_DESCRIPTION("A simple API example to test timer");