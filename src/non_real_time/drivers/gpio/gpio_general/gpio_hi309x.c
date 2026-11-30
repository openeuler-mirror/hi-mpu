// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gpio linux driver, which can be used with the Linux GPIO general-purpose input/output framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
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
#include <linux/gpio/driver.h>

#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "io_config_t_addr_define.h"
#include "io_config_r_addr_define.h"
#include "io_config.h"
#include "board_info.h"
#include "io_cfg_api.h"
#include "gpio_hi309x.h"

struct hisi_gpio {
    struct gpio_chip chip;
    struct device *dev;
    struct irq_domain *domain;
    void __iomem *reg_base;
    unsigned int group;
    spinlock_t lock;
    unsigned int line_num;
    struct irq_chip irq_chip;
    int irq;
};

static u32 g_ori_reuse_val[GPIO_GROUP_MAX_PIN_NUM];

#define to_hisi_gpio(x) container_of(x, struct hisi_gpio, chip)

static void hisi_gpio_lock(spinlock_t *lock, unsigned long *flags)
{
    spin_lock_irqsave(lock, *flags);
}

static void hisi_gpio_unlock(spinlock_t *lock, const unsigned long *flags)
{
    spin_unlock_irqrestore(lock, *flags);
}

static inline u32 hisi_gpio_read_reg(struct gpio_chip *chip, unsigned int off)
{
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    void __iomem *reg = hgpio->reg_base + off;

    return readl(reg);
}

static inline void hisi_gpio_write_reg(struct gpio_chip *chip, unsigned int off, u32 val)
{
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    void __iomem *reg = hgpio->reg_base + off;

    writel(val, reg);
}

static void hisi_gpio_set_debounce(struct gpio_chip *chip, unsigned int off, u32 debounce)
{
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    if (debounce) {
        hisi_gpio_write_reg(chip, REG_GPIO_INTDEBOUNCE, BIT(off));
    } else {
        hisi_gpio_write_reg(chip, REG_GPIO_INTDEBOUNCE, ~BIT(off));
    }
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static int hisi_gpio_set_config(struct gpio_chip *chip, unsigned int offset, unsigned long config)
{
    u32 config_arg;
    u32 config_para = pinconf_to_config_param(config);

    switch (config_para) {
        case PIN_CONFIG_INPUT_DEBOUNCE:
            config_arg = pinconf_to_config_argument(config);
            hisi_gpio_set_debounce(chip, offset, config_arg);
            break;
        default:
            return -ENOTSUPP;
    }

    return 0;
}

static void hisi_gpio_set_ack(struct irq_data *d)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    hisi_gpio_write_reg(chip, REG_GPIO_INTCLR, BIT(irqd_to_hwirq(d)));
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static void hisi_gpio_irq_set_mask(struct irq_data *d)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    unsigned int val;

    hisi_gpio_lock(&hgpio->lock, &flags);
    val = hisi_gpio_read_reg(chip, REG_GPIO_INTMASK);
    hisi_gpio_write_reg(chip, REG_GPIO_INTMASK, val | BIT(irqd_to_hwirq(d)));
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static void hisi_gpio_irq_clr_mask(struct irq_data *d)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    unsigned int val;

    hisi_gpio_lock(&hgpio->lock, &flags);
    val = hisi_gpio_read_reg(chip, REG_GPIO_INTMASK);
    hisi_gpio_write_reg(chip, REG_GPIO_INTMASK, val & (~BIT(irqd_to_hwirq(d))));
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static int hisi_gpio_irq_set_type(struct irq_data *d, u32 type)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned int mask = BIT(irqd_to_hwirq(d));
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    unsigned int type_val;
    unsigned int polarity_val;

    hisi_gpio_lock(&hgpio->lock, &flags);
    switch (type) {
        case IRQ_TYPE_EDGE_RISING:
            type_val = hisi_gpio_read_reg(chip, REG_GPIO_INTTYPE);
            hisi_gpio_write_reg(chip, REG_GPIO_INTTYPE, type_val | mask);
            polarity_val = hisi_gpio_read_reg(chip, REG_GPIO_INTPOLARITY);
            hisi_gpio_write_reg(chip, REG_GPIO_INTPOLARITY, polarity_val | mask);
            break;
        case IRQ_TYPE_EDGE_FALLING:
            type_val = hisi_gpio_read_reg(chip, REG_GPIO_INTTYPE);
            hisi_gpio_write_reg(chip, REG_GPIO_INTTYPE, type_val | mask);
            polarity_val = hisi_gpio_read_reg(chip, REG_GPIO_INTPOLARITY);
            hisi_gpio_write_reg(chip, REG_GPIO_INTPOLARITY, polarity_val & (~mask));
            break;
        case IRQ_TYPE_LEVEL_HIGH:
            type_val = hisi_gpio_read_reg(chip, REG_GPIO_INTTYPE);
            hisi_gpio_write_reg(chip, REG_GPIO_INTTYPE, type_val & (~mask));
            polarity_val = hisi_gpio_read_reg(chip, REG_GPIO_INTPOLARITY);
            hisi_gpio_write_reg(chip, REG_GPIO_INTPOLARITY, polarity_val | mask);
            break;
        case IRQ_TYPE_LEVEL_LOW:
            type_val = hisi_gpio_read_reg(chip, REG_GPIO_INTTYPE);
            hisi_gpio_write_reg(chip, REG_GPIO_INTTYPE, type_val & (~mask));
            polarity_val = hisi_gpio_read_reg(chip, REG_GPIO_INTPOLARITY);
            hisi_gpio_write_reg(chip, REG_GPIO_INTPOLARITY, polarity_val & (~mask));
            break;
        default:
            hisi_gpio_unlock(&hgpio->lock, &flags);
            return -EINVAL;
    }

    hisi_gpio_unlock(&hgpio->lock, &flags);
    return 0;
}

static void hisi_gpio_irq_enable(struct irq_data *d)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    unsigned int val;

    hisi_gpio_irq_clr_mask(d);

    hisi_gpio_lock(&hgpio->lock, &flags);
    val = hisi_gpio_read_reg(chip, REG_GPIO_INTEN);
    hisi_gpio_write_reg(chip, REG_GPIO_INTEN, val | (BIT(irqd_to_hwirq(d))));
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static void hisi_gpio_irq_disable(struct irq_data *d)
{
    struct gpio_chip *chip = irq_data_get_irq_chip_data(d);
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    unsigned int val;

    hisi_gpio_irq_set_mask(d);

    hisi_gpio_lock(&hgpio->lock, &flags);
    val = hisi_gpio_read_reg(chip, REG_GPIO_INTEN);
    hisi_gpio_write_reg(chip, REG_GPIO_INTEN, val & (~BIT(irqd_to_hwirq(d))));
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static irqreturn_t hisi_gpio_irq_handler(int irq, void *arg)
{
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = (struct hisi_gpio *)arg;
    unsigned long i = 0;
    unsigned long irq_status;

    irq_status = hisi_gpio_read_reg(&hgpio->chip, REG_GPIO_INTSTATUS);
    if (irq_status == 0) {
        return IRQ_NONE;
    }
    for_each_set_bit(i, &irq_status, (u32)hgpio->chip.ngpio)
    {
        hisi_gpio_lock(&hgpio->lock, &flags);
        hisi_gpio_write_reg(&hgpio->chip, REG_GPIO_INTCLR, BIT(i));
        hisi_gpio_unlock(&hgpio->lock, &flags);
        /* desc->handle_irq  即挂接的handle_simple_irq --->action->handler
         --->最终调用到每个gpio，request_irq 挂接的处理函数 */
        (void)generic_handle_irq(irq_find_mapping(hgpio->domain, (irq_hw_number_t)i));
    }
    return IRQ_HANDLED;
}

static int hisi_gpio_irq_req_res(struct irq_data *d)
{
    struct hisi_gpio *hgpio = irq_data_get_irq_chip_data(d);
    int ret;

    ret = gpiochip_lock_as_irq(&hgpio->chip, (u32)irqd_to_hwirq(d));
    if (ret != 0) {
        dev_err(hgpio->dev, "[Error] unable to lock HW IRQ %lu for IRQ\n", irqd_to_hwirq(d));
        return ret;
    }
    return 0;
}

static void hisi_gpio_irq_rel_res(struct irq_data *d)
{
    struct hisi_gpio *hgpio = irq_data_get_irq_chip_data(d);
    gpiochip_unlock_as_irq(&hgpio->chip, (u32)irqd_to_hwirq(d));
}

static void hisi_gpio_init_irq(struct hisi_gpio *hgpio)
{
    hisi_gpio_write_reg(&hgpio->chip, REG_GPIO_INTMASK, 0xffffffff);
    /* Set hooks for irq_chip */
    hgpio->irq_chip.name = GPIO_DEV_NAME_KER;
    hgpio->irq_chip.irq_ack = hisi_gpio_set_ack;
    hgpio->irq_chip.irq_mask = hisi_gpio_irq_set_mask;
    hgpio->irq_chip.irq_unmask = hisi_gpio_irq_clr_mask;
    hgpio->irq_chip.irq_set_type = hisi_gpio_irq_set_type;
    hgpio->irq_chip.irq_enable = hisi_gpio_irq_enable;
    hgpio->irq_chip.irq_disable = hisi_gpio_irq_disable;
    hgpio->irq_chip.irq_request_resources = hisi_gpio_irq_req_res;
    hgpio->irq_chip.irq_release_resources = hisi_gpio_irq_rel_res;
}

static bool gpio_pin_num_invalid(u32 pin)
{
    if (comm_hibmc_get_chip_version() == CHIP_HI1711) {
        return (pin > IO_MAX_ID_V1) &&
               (pin != SPEC_GPIO_BIT30_PIN) &&
               (pin != SPEC_GPIO_BIT31_PIN);
    } else {
        return (pin > IO_MAX_ID_V2) ||
               (pin == GPIO_INVALID_SPEC_PIN) ||
               ((pin >= GPIO_INVALID_ST) && (pin <= GPIO_INVALID_END));
    }
}

static s32 io_cfg_reg_read_write_by_type(u32 reg_type, u32 off, u32 mask, u32 val)
{
    s32 ret;
    switch (reg_type) {
        case REG_TYPE_IOR:
            ret = io_config_r_reg_read_write(off, mask, val);
            break;
        case REG_TYPE_IOT:
            ret = io_config_t_reg_read_write(off, mask, val);
            break;
        case REG_TYPE_LP:
            ret = lp_subsys_reg_read_write(off, mask, val);
            break;
        case IOCFG_DRV_RW:
            ret = iocfg_reg_read_write(off, mask, val);
            break;
        default:
            ret = -EFAULT;
            pr_err("cfg reg type 0x%x err!", reg_type);
            break;
    }

    return ret;
}

static s32 io_cfg_reg_read_by_type(u32 reg_type, u32 off, u32 mask, u32 *val)
{
    s32 ret = 0;
    u32 tmp_val;
    switch (reg_type) {
        case REG_TYPE_IOR:
            ret = io_config_r_reg_read(off, &tmp_val);
            *val = mask & tmp_val;
            break;
        case REG_TYPE_IOT:
            ret = io_config_t_reg_read(off, &tmp_val);
            *val = mask & tmp_val;
            break;
        case REG_TYPE_LP:
            ret = lp_subsys_reg_read(off, &tmp_val);
            *val = mask & tmp_val;
            break;
        case IOCFG_DRV_RW:
            iocfg_reg_read(off, &tmp_val);
            *val = mask & tmp_val;
            break;
        default:
            ret = -EFAULT;
            pr_err("cfg reg type 0x%x err!", reg_type);
            break;
    }

    return ret;
}

static u32 gpio_is_spec_pin_skip_process(u32 pin)
{
    if (comm_hibmc_get_chip_version() == CHIP_HI1711) {
        if ((pin == SPEC_GPIO_BIT30_PIN) || (pin == SPEC_GPIO_BIT31_PIN)) {
            return 1;
        }
    }

    return 0;
}

static s32 io_cfg_get_func_index(gpio_func_set_s *pin_set, u32 func_type, u32 *func_index)
{
    u32 i;

    for (i = 0; i < pin_set->func_cnt; i++) {
        if (func_type == pin_set->func[i]) {
            break;
        }
    }

    if (pin_set->func_cnt == i) {
        pr_err("pin 0x%x func 0x%x not support cfg!", pin_set->pin, func_type);
        return -EFAULT;
    }

    *func_index = i;

    return 0;
}

static s32 gpio_get_reuse_by_pinfunc(u32 pin, u32 offset, u32 func_type)
{
    s32 ret;
    gpio_func_set_s *pin_set = NULL;
    u32 func_index = 0;

    if (gpio_is_spec_pin_skip_process(pin)) {
        return 0;
    }

    if (comm_hibmc_get_chip_version() == CHIP_HI1711) {
        pin_set = &g_io_func_set_3093[pin];
    } else {
        pin_set = &g_io_func_set_3095[pin];
    }

    if (pin_set->pin != pin) {
        pr_err("set is not order by pin,please check(pin 0x%x)!", pin);
        return -EINVAL;
    }

    ret = io_cfg_get_func_index(pin_set, func_type, &func_index);
    if (ret) {
        pr_err("pin 0x%x func 0x%x not support cfg!", pin, func_type);
        return -EFAULT;
    }

    ret = io_cfg_reg_read_by_type(pin_set->reg_type[func_index],
        pin_set->reg_off[func_index],
        pin_set->reg_mask[func_index],
        &g_ori_reuse_val[offset]);
    if (ret) {
        pr_err("pin 0x%x func 0x%x read cfg err!", pin, func_type);
        return ret;
    }

    return ret;
}

static s32 gpio_set_reuse_by_pinfunc(u32 pin, u32 offset, u32 func_type, bool is_reset)
{
    s32 ret;
    u32 val;
    gpio_func_set_s *pin_set = NULL;
    u32 func_index = 0;

    if (gpio_pin_num_invalid(pin)) {
        pr_err("gpio pin num(=%u) out of range", pin);
        return -EINVAL;
    }

    if (gpio_is_spec_pin_skip_process(pin)) {
        return 0;
    }

    if (comm_hibmc_get_chip_version() == CHIP_HI1711) {
        pin_set = &g_io_func_set_3093[pin];
    } else {
        pin_set = &g_io_func_set_3095[pin];
    }

    if (pin_set->pin != pin) {
        pr_err("set is not order by pin,please check(pin 0x%x)!", pin);
        return -EINVAL;
    }

    ret = io_cfg_get_func_index(pin_set, func_type, &func_index);
    if (ret) {
        pr_err("pin 0x%x func 0x%x not support cfg!", pin, func_type);
        return -EFAULT;
    }

    if (is_reset) {
        val = g_ori_reuse_val[offset];   // reset GPIO reuse
    } else {
        val = pin_set->reg_val[func_index];
    }

    ret = io_cfg_reg_read_write_by_type(pin_set->reg_type[func_index],
        pin_set->reg_off[func_index],
        pin_set->reg_mask[func_index],
        val);
    if (ret) {
        pr_err("pin 0x%x func 0x%x write cfg err!", pin, func_type);
        return ret;
    }

    return ret;
}

static void hisi_gpio_get_pdata(struct device *dev, struct hisi_gpio *hgpio)
{
    unsigned int data; /* data */
    struct platform_device *pdev = to_platform_device(dev);

    if (dev->of_node) {
        of_property_read_u32(dev->of_node, "host_id", &data);
        hgpio->group = data;
        of_property_read_u32(dev->of_node, "ngpios", &data);
        hgpio->line_num = data;

        hgpio->irq = platform_get_irq(pdev, 0);
    }
    dev_info(dev, "gpio[%d] pin num: %d, irq: %d\n", hgpio->group, hgpio->line_num, hgpio->irq);
}

static int hi309x_gpio_request(struct gpio_chip *chip, unsigned int offset)
{
    struct hisi_gpio *hgpio;
    s32 ret;

    if (gpio_pin_num_invalid(chip->base + offset)) {
        return -EINVAL;
    }

    hgpio = to_hisi_gpio(chip);

    ret = gpio_get_reuse_by_pinfunc(hgpio->group * GPIO_GROUP_MAX_PIN_NUM + offset, offset, FUNC_GPIO);
    if (ret) {
        pr_err("gpio get reuse error %d", ret);
        return ret;
    }

    ret = gpio_set_reuse_by_pinfunc(hgpio->group * GPIO_GROUP_MAX_PIN_NUM + offset, offset, FUNC_GPIO, false);
    if (ret) {
        pr_err("gpio set reuse error %d", ret);
        return ret;
    }

    return 0;
}

static void hi309x_gpio_free(struct gpio_chip *chip, unsigned int offset)
{
    struct hisi_gpio *hgpio;

    if (offset >= chip->ngpio) {
        return;
    }
    hgpio = to_hisi_gpio(chip);

    if (gpio_set_reuse_by_pinfunc(hgpio->group * GPIO_GROUP_MAX_PIN_NUM + offset, offset, FUNC_GPIO, true)) {
        pr_err("gpio reset reuse error");
    }

    return;
}

static int hi309x_gpio_direction_input(struct gpio_chip *chip, unsigned int offset)
{
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    gpio_set_reg_bit_val(chip, REG_GPIO_DIR, 1 << offset, GPIO_DIR_INPUT);
    hisi_gpio_unlock(&hgpio->lock, &flags);

    return 0;
}

static int hi309x_gpio_direction_output(struct gpio_chip *chip, unsigned int offset, int value)
{
    u32 reg_val;
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    reg_val = value ? GPIO_OUT_HIGH : GPIO_OUT_LOW;
    gpio_set_reg_bit_val(chip, REG_GPIO_DIR, 1 << offset, GPIO_DIR_OUTPUT);
    gpio_set_reg_bit_val(chip, REG_GPIO_OUTPUT, 1 << offset, reg_val);
    hisi_gpio_unlock(&hgpio->lock, &flags);

    return 0;
}

static void hi309x_gpio_set_value(struct gpio_chip *chip, unsigned int offset, int value)
{
    u32 dir;
    u32 reg_val;
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    dir = gpio_get_reg_bit_val(chip, REG_GPIO_DIR, 1 << offset);
    if (dir == 0) {
        pr_err("gpio pin num(=%u) direction is in", offset);
        hisi_gpio_unlock(&hgpio->lock, &flags);
        return;
    }

    reg_val = value ? GPIO_OUT_HIGH : GPIO_OUT_LOW;
    gpio_set_reg_bit_val(chip, REG_GPIO_OUTPUT, 1 << offset, reg_val);
    hisi_gpio_unlock(&hgpio->lock, &flags);
}

static int hi309x_gpio_get_value(struct gpio_chip *chip, unsigned int offset)
{
    u32 reg_val;
    u32 dir;
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    hisi_gpio_lock(&hgpio->lock, &flags);
    dir = gpio_get_reg_bit_val(chip, REG_GPIO_DIR, 1 << offset);
    if (dir == 1) {
        reg_val = gpio_get_reg_bit_val(chip, REG_GPIO_OUTPUT, 1 << offset);
    } else {
        reg_val = gpio_get_reg_bit_val(chip, REG_GPIO_INPUT, 1 << offset);
    }

    hisi_gpio_unlock(&hgpio->lock, &flags);
    return reg_val;
}

static int hi309x_gpio_get_direction(struct gpio_chip *chip, unsigned int offset)
{
    u32 dir;
    int ret;
    unsigned long flags = 0;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);
    hisi_gpio_lock(&hgpio->lock, &flags);
    dir = gpio_get_reg_bit_val(chip, REG_GPIO_DIR, 1 << offset);
    ret = (bool)((~dir) & 1);
    hisi_gpio_unlock(&hgpio->lock, &flags);

    return ret;
}

static int hi309x_gpio_to_irq(struct gpio_chip *chip, unsigned int offset)
{
    unsigned int irq;
    struct hisi_gpio *hgpio = to_hisi_gpio(chip);

    irq = irq_create_mapping(hgpio->domain, (irq_hw_number_t)offset);
    return (int)irq;
}

static void gpio_chip_init(struct hisi_gpio *hgpio)
{
    hgpio->chip.ngpio = hgpio->line_num;
    hgpio->chip.label = GPIO_DEV_NAME_KER;
    hgpio->chip.owner = THIS_MODULE;
    hgpio->chip.parent = hgpio->dev;

    hgpio->chip.request = hi309x_gpio_request;
    hgpio->chip.free = hi309x_gpio_free;
    hgpio->chip.direction_input = hi309x_gpio_direction_input;
    hgpio->chip.direction_output = hi309x_gpio_direction_output;
    hgpio->chip.set = hi309x_gpio_set_value;
    hgpio->chip.get = hi309x_gpio_get_value;
    hgpio->chip.get_direction = hi309x_gpio_get_direction;
    hgpio->chip.to_irq = hi309x_gpio_to_irq;
}

static int hisi_gpio_irq_domain_map(struct irq_domain *domain, unsigned int irq, irq_hw_number_t hwirq)
{
    struct hisi_gpio *hgpio = domain->host_data;

    pr_debug("[Debug] hisi_gpio_irq_domain_map: hw irq = %d, irq = %d\n", (int)hwirq, irq);
    irq_set_chip_and_handler(irq, &hgpio->irq_chip, handle_simple_irq);  // 设置 desc->handle_irq处理函数
    // 设置irq_data.chip_data = data, 就可以通过irq_data_get_irq_chip_data或者chip_data了
    irq_set_chip_data(irq, domain->host_data);

    irq_clear_status_flags(irq, IRQ_NOREQUEST);
    return 0;
}

static const struct irq_domain_ops hisi_gpio_irq_simple_ops = {
    .map = hisi_gpio_irq_domain_map,
};

static int hisi_gpio_config_irq(struct hisi_gpio *hgpio)
{
    int ret;

    hgpio->domain = irq_domain_add_simple(hgpio->dev->of_node, hgpio->chip.ngpio, 0, &hisi_gpio_irq_simple_ops, hgpio);
    if (!hgpio->domain) {
        pr_err("[Error] failed to request irq domain\n");
        return -ENODEV;
    }
    ret = devm_request_irq(hgpio->dev, (u32)hgpio->irq, hisi_gpio_irq_handler, IRQF_SHARED, "gpio", hgpio);
    if (ret != 0) {
        pr_err("[Error] failed to request gpio irq\n");
        return ret;
    }
    return 0;
}

static int hisi_gpio_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    struct hisi_gpio *hgpio;
    int ret;

    pr_debug("gpio init start\n");

    hgpio = devm_kzalloc(dev, sizeof(*hgpio), GFP_KERNEL);
    if (!hgpio)
        return -ENOMEM;

    hgpio->reg_base = of_iomap(dev->of_node, 0);
    if (IS_ERR(hgpio->reg_base)) {
        return PTR_ERR(hgpio->reg_base);
    }

    hisi_gpio_get_pdata(dev, hgpio);
    spin_lock_init(&hgpio->lock);
    platform_set_drvdata(pdev, hgpio);

    hgpio->dev = dev;
    gpio_chip_init(hgpio);

    hgpio->chip.set_config = hisi_gpio_set_config;
    hgpio->chip.ngpio = hgpio->line_num;
    hgpio->chip.bgpio_dir_unreadable = 1;

    if (hgpio->line_num > 0 && (hgpio->group > INT_MAX / hgpio->line_num)) {
        pr_err("GPIO base calculation overflow: group=%u, line_num=%u\n",
               hgpio->group, hgpio->line_num);
        return -EINVAL;
    }
    hgpio->chip.base = (int)(hgpio->group * hgpio->line_num);

    if (hgpio->irq > 0) {
        hisi_gpio_init_irq(hgpio);
    }

    /* 中断设置 */
    ret = hisi_gpio_config_irq(hgpio);
    if (ret < 0) {
        return ret;
    }

    ret = devm_gpiochip_add_data(dev, &hgpio->chip, hgpio);
    if (ret) {
        dev_err(dev, "failed to register gpiochip, ret = %d\n", ret);
        return ret;
    }
    pr_debug("gpio init success\n");
    return 0;
}

static s32 hisi_gpio_remove(struct platform_device *pdev)
{
    struct hisi_gpio *hgpio = (struct hisi_gpio *)platform_get_drvdata(pdev);

    if (hgpio->domain != NULL) {
        irq_domain_remove(hgpio->domain);
    }

    return 0;
}

static const struct of_device_id g_gpio_dt_ids[] = {
    {.compatible = "hisilicon, hisi-gpio"},
    {},
};

static struct platform_driver g_gpio_driver = {
    .driver =
        {
            .name = GPIO_DEV_NAME_KER,
            .of_match_table = g_gpio_dt_ids,
        },

    .probe = hisi_gpio_probe,
    .remove = hisi_gpio_remove,
};
module_platform_driver(g_gpio_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("gpio driver");