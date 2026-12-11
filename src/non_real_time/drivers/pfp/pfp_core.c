// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */
#include <linux/module.h>

#ifdef CONFIG_POWER_FAIL_PROTECTION
#include <linux/delay.h>
#include <linux/platform_device.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/ioctl.h>
#include <linux/wait.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/cpu.h>
#include <linux/sched.h>
#include <linux/freezer.h>
#include <linux/interrupt.h>
#include <linux/gpio.h>
#include <linux/sched/task.h>

#include "pfp_data.h"
#include "pfp_usr_api.h"

#define PFP_DEVICE_NAME "pfp"
#define PFP_GPIO_NAME "pfp_gpio"

#define TIME_PARAM_NUM 3
static int g_save_info[TIME_PARAM_NUM];

#if defined(PFP_DEBUG) && (PFP_DEBUG == 1)
#define PFP_SAVED_OFFSET (PFP_DEVICE_SIZE - 512)  // note: user data need < 192 * 1024 - 512
#define PFP_DEBUG_LOG_SIZE 12
static ktime_t g_time_info[TIME_PARAM_NUM];  // 3 debug info: start, before save, save end
#endif

static void __iomem *g_mem_base;
static struct class *g_pfp_class;
static phys_addr_t g_ram_start, g_ram_end;
static unsigned int g_device_size;

static int g_pfp_flag, g_pfp_major;
static pfp_data_device_t *g_pfp_data_device_ops;

#define GPIO_DIR_OUT    0
#define GPIO_DIR_IN	    1
#define GPIO_GROUP_SIZE 32
static int g_pfp_gpio_switch;

static DECLARE_WAIT_QUEUE_HEAD(pfp_wait_queue);

static int pfp_interrupt_handler(int irq, void *args)
{
    if (g_pfp_flag == 0) {
        g_pfp_flag = 1;
        wake_up_interruptible(&pfp_wait_queue);
    }

    return 0;
}

static int pfp_enter_low_power_mode(void)
{
    int ret;
    int cpu_nums = num_online_cpus();
    /* step1: shutdown nonboot cpus */
    pr_info("step1: sutdown nonboot cpus...\n");
    for (int i = 1; i < cpu_nums; ++i) { /* start from cpu: 1 */
        if (remove_cpu(i)) {
            pr_err("remove cpu %d failed\n", i);
            return ret;
        }
    }

    /* step2: freeze user mode threads */
    pr_info("step2: freeze user mode threads...\n");
    ret = freeze_processes();
    if (ret) {
        pr_err("freeze_processes failed\n");
        return ret;
    }

    /* step3: suspend devices */
    pr_info("step3: suspend devices...\n");
    ret = dpm_suspend_start(PMSG_SUSPEND);
    if (ret) {
        pr_err("pm_suspend_devices failed\n");
        return ret;
    }
    return 0;
}

static struct task_struct *pfp_find_task_by_name(const char *name)
{
    struct task_struct *process, *task;

    read_lock(&tasklist_lock);
    for_each_process_thread(process, task)
    {
        if (!strncmp(task->comm, name, TASK_COMM_LEN)) {
            read_unlock(&tasklist_lock);
            return task;
        }
    }
    read_unlock(&tasklist_lock);

    return NULL;
}

static int pfp_set_no_freeze(unsigned long arg)
{
    int ret = 0;
    struct task_struct *target_task;
    struct task_struct *current_task = get_current();
    char task_name[TASK_COMM_LEN + 1] = { 0 };

    if ((char __user *)arg == NULL) {
        pr_info("set no freeze for current task = %s\n", current_task->comm);
        current_task->flags |= PF_NOFREEZE;
    } else {
        if (copy_from_user(task_name, (char __user *)arg, sizeof(task_name) - 1)) {
            pr_err("copy from user is error\n");
            ret = -EIO;
            return ret; // 直接返回错误，避免继续执行
        }
        // 确保字符串以'\0'结尾，防止缓冲区溢出
        task_name[TASK_COMM_LEN] = '\0';

        target_task = pfp_find_task_by_name(task_name);
        if (target_task) {
            pr_info("set no freeze for task = %s\n", task_name);
            target_task->flags |= PF_NOFREEZE;
        } else {
            pr_err("can not find target task = %s\n", task_name);
            ret = -EINVAL;
        }
    }
    return ret;
}

static int pfp_wait_power_fail(unsigned long arg)
{
    int ret = -1;
    g_pfp_flag = 0;
    /* erase data save area in mtd device */
    ret = g_pfp_data_device_ops->device_erase(g_device_size, 0);
    if (ret) {
        return ret;
    }
    /* wait power down */
    while (g_pfp_flag != 1) {
#ifdef PFP_DEBUG
        if (g_pfp_gpio_switch) {
            break;
        }
#endif
        if (signal_pending(current)) {
            pr_info("Signal detected! Breaking pfp waiting loop\n");
            return -ERESTARTSYS;
        }
        ret = wait_event_interruptible(pfp_wait_queue, g_pfp_flag == 1);
    }
    g_pfp_flag = 1;
    msleep(10000); // 10000ms delay
    pr_info("wake up thread\n");
#ifdef PFP_DEBUG
    g_time_info[0] = ktime_get();  // 0 means start
#endif
    /* wake up by pfp */
    if (ret == 0) {
        pfp_enter_low_power_mode();
    }

    /* pfp or signal both need copy flag to user */
    if (copy_to_user((int __user *)arg, &g_pfp_flag, sizeof(unsigned int))) {
        g_pfp_flag = 0;
        return -EFAULT;
    }
    g_pfp_flag = 0;
    return 0;
}

static int pfp_store_data(unsigned long arg)
{
    int ret = 0;
    unsigned int w_size = 0;
    if (copy_from_user(&w_size, (unsigned int __user *)arg, sizeof(unsigned int))) {
        return -EFAULT;
    }
    pr_info("pfp store data\n");
#ifdef PFP_DEBUG
    g_time_info[1] = ktime_get();  // 1: means before save
#endif
    ret = g_pfp_data_device_ops->device_write((uintptr_t)g_mem_base, w_size, 0);
    if (ret) {
        pr_err("pfp store data failed\n");
        return ret;
    }
#ifdef PFP_DEBUG
    g_time_info[2] = ktime_get();                                                 // 2: means save end
    g_save_info[0] = (int)(ktime_to_ns(g_time_info[1] - g_time_info[0]) / 1000);  // 1000: to us,0-1: start--before save
    g_save_info[1] = (int)(ktime_to_ns(g_time_info[2] - g_time_info[1]) / 1000);  // 1000: to us,2-1: before save--end
    g_save_info[2] = (int)w_size;                                                 // 2: saved size
    for (int i = 0; i < TIME_PARAM_NUM; i++) {
        *((int *)((uint64_t)g_mem_base + PFP_SAVED_OFFSET + 4 * i)) = g_save_info[i];  // 4 bytes
    }

    ret = g_pfp_data_device_ops->device_write((uintptr_t)g_mem_base + PFP_SAVED_OFFSET,
        PFP_DEBUG_LOG_SIZE, PFP_SAVED_OFFSET);
#endif
    return ret;
}

static int pfp_upload_time_info(unsigned long arg)
{
    if (copy_to_user((int __user *)arg, g_save_info, sizeof(g_save_info))) {
        return -EFAULT;
    }
    return 0;
}

static int pfp_restore_data(unsigned long arg)
{
#ifdef PFP_DEBUG
    int *info;
#endif
    int ret = 0;
    unsigned int r_size;
    if (copy_from_user(&r_size, (unsigned int __user *)arg, sizeof(unsigned int))) {
        return -EFAULT;
    }
    ret = g_pfp_data_device_ops->device_read((uintptr_t)g_mem_base, r_size, 0);
    if (ret) {
        pr_err("pfp restore data failed\n");
        return ret;
    }
#ifdef PFP_DEBUG
    pr_info("PFP_DEBUG, start to read debug info!");
    g_pfp_data_device_ops->device_read((uintptr_t)g_mem_base + PFP_SAVED_OFFSET, PFP_DEBUG_LOG_SIZE, PFP_SAVED_OFFSET);
    info = (int *)((uint64_t)g_mem_base + PFP_SAVED_OFFSET);
    /* 0: start--pre save: 1, pre save--end: 2, save size: 3 */
    pr_info("start--pre save: %d us, pre save--end: %d us, save size: %d\n", info[0], info[1], info[2]);
#endif
    return ret;
}

static long pfp_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    /* parameter check */
    if (_IOC_TYPE(cmd) != PFP_MAGIC || _IOC_NR(cmd) > IOC_MAXNR) {
        return -EINVAL;
    }

    switch (cmd) {
        case PFP_WAIT_POWER_FAIL_CMD: {
            if (pfp_wait_power_fail(arg) < 0) {
                return -EFAULT;
            }
            break;
        }
        case PFP_STORE_DATA_CMD: {
            if (pfp_store_data(arg) < 0) {
                return -EFAULT;
            }
            break;
        }
        case PFP_RESTORE_DATA_CMD: {
            if (pfp_restore_data(arg) < 0) {
                return -EFAULT;
            }
            break;
        }
        case PFP_SET_NO_FREEZE_CMD: {
            return pfp_set_no_freeze(arg);
        }
        case PFP_GET_TIME_CMD: {
            return pfp_upload_time_info(arg);
        }
        default:
            pr_err("IOC param invalid(0x%x)\n", cmd);
            return -EINVAL;
    }
    return 0;
}

static const struct file_operations pfp_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = pfp_ioctl,
};

static int pfp_gpio_init(void)
{
    int ret;
    int irq_num;
    int direction;
    int gpio_pin = PFP_GPIO_PIN;
    struct gpio_chip *chip = gpio_to_chip(gpio_pin);

    ret = gpio_request(gpio_pin, "my_gpio_80");
    if (ret < 0) {
        pr_err("Couldn't request GPIO %d\n", gpio_pin);
        return -1;
    }

    direction = chip->get_direction(chip, gpio_pin % GPIO_GROUP_SIZE);
    pr_info("pfp_gpio_init: gpio %d direction is %d\n", gpio_pin, direction);
    g_pfp_gpio_switch = direction == GPIO_DIR_OUT ? gpio_get_value(gpio_pin) : 0;
    pr_info("pfp_gpio_init: actual g_pfp_gpio_switch is %d\n", g_pfp_gpio_switch);
    if (g_pfp_gpio_switch < 0) {
        pr_err("Couldn't get value for GPIO %d\n", gpio_pin);
        goto err_free_gpio;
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

    ret = irq_set_irq_type(irq_num, IRQ_TYPE_EDGE_FALLING);
    if (ret) {
        pr_err("Couldn't set GPIO interrupt type\n");
        goto err_free_gpio;
    }

    ret = request_irq(irq_num, (irq_handler_t)(uintptr_t)pfp_interrupt_handler, 0, PFP_GPIO_NAME, chip);
    if (ret) {
        pr_err("Couldn't request IRQ for GPIO %d\n", gpio_pin);
        goto err_free_gpio;
    }

    return 0;

err_free_gpio:
    gpio_free(gpio_pin);
    return -1;
}

static int pfp_gpio_deinit(void)
{
    int gpio_pin = PFP_GPIO_PIN;
    free_irq(gpio_to_irq(gpio_pin), gpio_to_chip(gpio_pin));
    gpio_free(gpio_pin);
    return 0;
}

static int pfp_reserved_mem_init(void)
{
    int len, naddr, nsize;
    struct resource *res;
    struct device_node *nd;
    const __be32 *prop;

    nd = of_find_compatible_node(NULL, NULL, "pfp_mem");
    if (nd == NULL) {
        return -ENODEV;
    }

    naddr = of_n_addr_cells(nd);
    nsize = of_n_size_cells(nd);

    prop = of_get_property(nd, "reg", &len);
    of_node_put(nd);
    if (!prop) {
        return -ENOENT;
    }

    if (len && len != ((naddr + nsize) * sizeof(__be32) * 2)) { /* 2 regions */
        return -EINVAL;
    }

    g_ram_start = of_read_number(prop, naddr);
    g_ram_end = g_ram_start + of_read_number(prop + naddr, nsize);

    if (g_pfp_data_device_ops->get_device_size(&g_device_size) < 0) {
        return -EINVAL;
    }

    if (g_pfp_data_device_ops->params_check(g_ram_start, g_ram_end) < 0) {
        return -EINVAL;
    }

    res = request_mem_region(g_ram_start, g_ram_end - g_ram_start, "pfp");
    if (res == NULL) {
        pr_err("Unable to request region\n");
        return -ENOMEM;
    }

    g_mem_base = ioremap(g_ram_start, g_ram_end - g_ram_start);
    if (!g_mem_base) {
        release_mem_region(g_ram_start, g_ram_end - g_ram_start);
        pr_err("Unable to map physical memory\n");
        return -ENOMEM;
    }

    return 0;
}

static int pfp_register_dev(void)
{
    int ret;
    struct device *pfp_dev;

    g_pfp_major = register_chrdev(0, PFP_DEVICE_NAME, &pfp_fops);
    if (g_pfp_major < 0) {
        ret = g_pfp_major;
        pr_err("pfp register_chrdev failed (%d)\n", ret);
        goto err;
    }

    g_pfp_class = class_create(PFP_DEVICE_NAME);
    if (IS_ERR(g_pfp_class)) {
        ret = PTR_ERR(g_pfp_class);
        pr_err("pfp class_create failed (%d)\n", ret);
        goto err_class;
    }

    pfp_dev = device_create(g_pfp_class, NULL, MKDEV(g_pfp_major, 0), NULL, PFP_DEVICE_NAME);
    if (IS_ERR(pfp_dev)) {
        ret = PTR_ERR(pfp_dev);
        pr_err("pfp device_create failed (%d)\n", ret);
        goto err_device;
    }

    return 0;

err_device:
    class_destroy(g_pfp_class);
err_class:
    unregister_chrdev(g_pfp_major, PFP_DEVICE_NAME);
err:
    return ret;
}

static void pfp_unregister_dev(void)
{
    device_destroy(g_pfp_class, MKDEV(g_pfp_major, 0));
    class_destroy(g_pfp_class);
    unregister_chrdev(g_pfp_major, PFP_DEVICE_NAME);
}

static int __init pfp_init(void)
{
    int ret;
    g_pfp_data_device_ops = pfp_data_get_ops();
    if (g_pfp_data_device_ops == NULL) {
        pr_err("pfp get data device ops failed\n");
        return -1;
    }

    ret = pfp_gpio_init();
    if (ret) {
        pr_err("pfp gpio init failed\n");
        return ret;
    }

    ret = pfp_reserved_mem_init();
    if (ret) {
        pr_err("pfp reserved mem init failed\n");
        goto reserved_mem_init_fail;
    }

    ret = g_pfp_data_device_ops->device_init();
    if (ret) {
        pr_err("pfp data device init failed\n");
        goto data_device_init_fail;
    }

    ret = pfp_register_dev();
    if (ret) {
        pr_err("pfp register dev failed\n");
        goto register_dev_fail;
    }
    pr_err("loading module success\n");
    return 0;

register_dev_fail:
    g_pfp_data_device_ops->device_deinit();
data_device_init_fail:
    iounmap(g_mem_base);
    release_mem_region(g_ram_start, g_ram_end - g_ram_start);
reserved_mem_init_fail:
    pfp_gpio_deinit();
    return ret;
}

static void __exit pfp_exit(void)
{
    pr_err("unloading module\n");
    pfp_unregister_dev();
    pfp_gpio_deinit();
    g_pfp_data_device_ops->device_deinit();
    iounmap(g_mem_base);
    release_mem_region(g_ram_start, g_ram_end - g_ram_start);
}

module_init(pfp_init);
module_exit(pfp_exit);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_DESCRIPTION("pfp driver");
#endif

MODULE_LICENSE("GPL v2");