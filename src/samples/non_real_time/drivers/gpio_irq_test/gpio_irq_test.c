/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <linux/module.h>
#include <linux/gpio.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/delay.h>

#define TEST_GPIO_LABEL "test-gpio"
#define TEST_IRQ_LABEL "test-irq-handler"

static int test_gpio = 79;      // GPIO号
static int irq_counter = 0;     // 中断计数

// 中断处理程序
static irqreturn_t test_irq_handler(int irq, void *dev_id)
{
    pr_info("Interrupt triggered! IRQ: %d, counter: %d\n", irq, ++irq_counter);
    return IRQ_HANDLED;
}


static int __init my_module_init(void) {
    int ret;
    int irq_num;
    int gpio_pin = test_gpio;
    struct gpio_chip *chip = gpio_to_chip(gpio_pin);

    ret = gpio_request(gpio_pin, "my_gpio");
    if (ret < 0) {
        pr_err("Couldn't request GPIO %d\n", gpio_pin);
        return -1;
    }

    ret = gpio_direction_input(gpio_pin);
    if (ret) {
        pr_err("Couldn't set GPIO direction\n");
        goto err_free_gpio;
    }

    irq_num = gpio_to_irq(gpio_pin);
    if (irq_num < 0) {
        pr_err("Couldn't get IRQ number for GPIO %d\n", gpio_pin);
        goto err_free_gpio;
    }

    /*
        IRQ_TYPE_EDGE_RISING   上升沿触发中断
        IRQ_TYPE_EDGE_FALLING  下降沿触发中断
        IRQ_TYPE_LEVEL_HIGH    高电平触发中断
        IRQ_TYPE_LEVEL_LOW     低电平触发中断
    */
    ret = irq_set_irq_type(irq_num, IRQ_TYPE_EDGE_RISING);
    if (ret) {
        pr_err("Couldn't set GPIO interrupt type\n");
        goto err_free_gpio;
    }

    ret = request_irq(irq_num, (irq_handler_t)test_irq_handler, IRQF_SHARED, TEST_IRQ_LABEL, chip);
    if (ret) {
        pr_err("Couldn't request IRQ for GPIO %d\n", gpio_pin);
        goto err_free_gpio;
    }

    return 0;

err_free_gpio:
    gpio_free(gpio_pin);
    return -1;
}

static void __exit my_module_exit(void) {
    int gpio_pin = test_gpio;
    int irq_num = gpio_to_irq(gpio_pin);

    // 释放 IRQ
    free_irq(irq_num, gpio_to_chip(gpio_pin));
    // 释放 GPIO
    gpio_free(gpio_pin);

    pr_info("Test module unloaded successfully\n");
}

module_init(my_module_init);
module_exit(my_module_exit);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_DESCRIPTION("A simple example to test gpio irq");