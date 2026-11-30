// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * watchdog module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include "watchdog_usr_api.h"
#include "wdg_csr_addr_define.h"
#include "wdg_c_union_define.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "../timer/timer.h"
#include "watchdog.h"

static int g_wdg_type = WDT_NO_A55_RESET;

static void watchdog_lock(struct wdg_priv_info_s *wdt, bool lock)
{
    /* Disabling WDG Register Write Access */
    if (lock) {
        iowrite32(0x0, wdt->base + WDG_LOCK_OFFSET);
    } else {
        /* Allows WDG register write access. */
        iowrite32(WDG_UNLOCK_CODE, wdt->base + WDG_LOCK_OFFSET);
    }

    return;
}

static s32 check_wdg_param(u32 wdt_id, wdt_info_s *wdt_priv)
{
    if (wdt_id != WDT_NO_A55_RESET) {
        LOG(LOG_ERROR, "wdt_id(%u) is invalid", wdt_id);
        return -EINVAL;
    }

    if (!wdt_priv) {
        LOG(LOG_ERROR, "watchdog enable set get wdt private info failed.");
        return -EINVAL;
    }

    if (!((wdt_priv->wdt[wdt_id]).feed_timer)) {
        LOG(LOG_ERROR, "watchdog(%u) timer is NULL", wdt_id);
        return -EINVAL;
    }

    return 0;
}

static void watchdog_clr_timer_isr(struct wdg_priv_info_s *wdt)
{
    LOG(LOG_INFO, "wdg%u rcv int", wdt->wdt_id);

    if (!wdt->feed_by_kernel || wdt->stop_feed) {
        return;
    }

    LOG(LOG_INFO, "wdg%u feed_by_kernel", wdt->wdt_id);

    watchdog_lock(wdt, false);

    /* Clear the interrupt and start counting again. */
    iowrite32(WDT_CLR_VALUE, wdt->base + WDG_INTCLR_OFFSET);

    watchdog_lock(wdt, true);

    return;
}

static void feed_timer_enable(struct hisi_timer *timer, bool is_enable)
{
    s32 ret;

    ret = is_enable ? timer->ops->start(timer) : timer->ops->stop(timer);
    if (ret) {
        LOG(LOG_WARN, "set timer is_enable=%d failed.", is_enable);
    }
}

static s32 watchdog_enable(struct wdg_priv_info_s *wdt, bool enable)
{
    struct hisi_timer *timer = NULL;
    u_wdg_control wdg_ctl;
    unsigned long flags;
    u32 bits;
    u32 mask;

    if (wdt->wdt_id != WDT_NO_A55_RESET) {
        LOG(LOG_ERROR, "wdt_id(%u) is invalid.", wdt->wdt_id);
        return -EINVAL;
    }

    timer = wdt->feed_timer;
    if (!timer) {
        LOG(LOG_ERROR, "watchdog(%u) timer is invalid.", wdt->wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    watchdog_lock(wdt, false);

    if (enable) {
        /*
         * WDT_OUT_EN: Output heartbeat signal when the WDG is suspended.
         * WDT_RST_UNSC_BMC: Configure the reset domain as a non-security domain.
         */
        bits = WDT_CTRL_VAL(wdt->wdt_id, WDT_OUT_EN | WDT_RST_UNSC_BMC);
        mask = WDT_CTRL_MASK(wdt->wdt_id);
        /*
         * Configure the reset domain, sets the delay reset time.
         * rst_dly_reg_val = seconds * (ref_frequency / 1000).
         */
        sysctrl_reg_read_write(SYSCTRL_CSR_WD_CTRL_REG_OFFSET_ADDR, mask, bits);

        sysctrl_reg_write(SYSCTRL_CSR_WD_DLY_CFG_OFFSET_ADDR, WDT_DELAY_RST_CFG);

        /* Configure wdg default timeout， wdg_feed_reg_val = seconds * (ref_frequency / 1000) */
        writel(WDT_TIMEOUT_CFG, wdt->base + WDG_LOAD_OFFSET);
    }

    /* enable wdg */
    wdg_ctl.val = readl(wdt->base + WDG_CONTROL_OFFSET);
    wdg_ctl.bits.inten = enable ? 1 : 0;
    wdg_ctl.bits.resen = enable ? 1 : 0;
    writel(wdg_ctl.val, wdt->base + WDG_CONTROL_OFFSET);

    wdt->wait_counter = 0;

    /* enable timer */
    feed_timer_enable(timer, enable);

    watchdog_lock(wdt, true);
    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}

static s32 watchdog_feed(struct wdg_priv_info_s *wdt, bool feed_by_kernel)
{
    struct hisi_timer *timer = NULL;
    unsigned long flags;

    timer = wdt->feed_timer;
    if (!timer) {
        LOG(LOG_ERROR, "watchdog(%u) timer is invalid.", wdt->wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    if (feed_by_kernel != wdt->feed_by_kernel) {
        wdt->feed_by_kernel = feed_by_kernel;
        wdt->wait_counter = 0;
    }

    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}

static s32 watchdog_clr(struct wdg_priv_info_s *wdt)
{
    unsigned long flags;

    if (wdt->stop_feed) {
        return 0;
    }

    if (!wdt->feed_timer) {
        LOG(LOG_ERROR, "watchdog(%u) timer is invalid.", wdt->wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    watchdog_lock(wdt, false);

    /* chear interrupt, start counting again. */
    writel(WDT_CLR_VALUE, wdt->base + WDG_INTCLR_OFFSET);

    watchdog_lock(wdt, true);

    wdt->wait_counter = 0;

    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}

static s32 watchdog_stop(struct wdg_priv_info_s *wdt)
{
    struct hisi_timer *timer = NULL;
    u_wdg_control wdg_ctl;
    unsigned long flags;
    u32 wdg_load;

    timer = wdt->feed_timer;
    if (!timer) {
        LOG(LOG_ERROR, "watchdog(%u) timer is invalid.", wdt->wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    feed_timer_enable(timer, false);

    wdt->stop_feed = true;
    wdt->wait_counter = WDG_APP_WAIT_COUNTER;

    watchdog_lock(wdt, false);

    /* step1: stop watchdog */
    wdg_ctl.val = readl(wdt->base + WDG_CONTROL_OFFSET);
    wdg_ctl.bits.inten = 0x0;
    wdg_ctl.bits.resen = 0x0;
    writel(wdg_ctl.val, wdt->base + WDG_CONTROL_OFFSET);

    /* step2: config watchdog timeout */
    /* wdg_load_val = seconds * (ref_frequency / 1000) */
    wdg_load = WDG_DELAY_RESET_TIME * (SYS_REF_CLOCK_FREQ / 1000);
    writel(wdg_load, wdt->base + WDG_LOAD_OFFSET);

    /* step3: enabel watchdog. */
    wdg_ctl.val = readl(wdt->base + WDG_CONTROL_OFFSET);
    wdg_ctl.bits.inten = 0x1;
    wdg_ctl.bits.resen = 0x1;
    writel(wdg_ctl.val, wdt->base + WDG_CONTROL_OFFSET);

    watchdog_lock(wdt, true);

    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}

static s32 watchdog_enable_set(wdt_info_s *wdt_priv, unsigned long arg)
{
    u32 tmp;
    wdg_enable_s wdt_enable_info;
    struct wdg_priv_info_s *wdt;
    u_wdg_control wdg_ctl;
    unsigned long flags;
    u32 wdt_id;

    tmp = copy_from_user(&wdt_enable_info, (void *)(uintptr_t)arg, sizeof(wdt_enable_info));
    if (tmp) {
        LOG(LOG_ERROR, "watchdog enable copy_from_user failed.");
        return -EFAULT;
    }

    wdt_id = wdt_enable_info.wdg_id;
    if (check_wdg_param(wdt_id, wdt_priv)) {
        return -EINVAL;
    }

    if (wdt_enable_info.enable > 1) {
        LOG(LOG_ERROR, "watchdog enable param err(%u).", wdt_enable_info.enable);
        return -EINVAL;
    }

    wdt = &wdt_priv->wdt[wdt_id];
    if (!wdt) {
        LOG(LOG_ERROR, "watchdog enable set get wdt(%u) private info failed.", wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    watchdog_lock(wdt, false);

    /* Configuring the WDG Function */
    wdg_ctl.val = ioread32(wdt->base + WDG_CONTROL_OFFSET);
    wdg_ctl.bits.inten = wdt_enable_info.enable;
    wdg_ctl.bits.resen = wdt_enable_info.enable;
    iowrite32(wdg_ctl.val, wdt->base + WDG_CONTROL_OFFSET);

    /* Clear historical interrupts and start counting again. */
    iowrite32(WDT_CLR_VALUE, wdt->base + WDG_INTCLR_OFFSET);

    watchdog_lock(wdt, true);

    /* Enable the timer. */
    feed_timer_enable(wdt->feed_timer, wdt_enable_info.enable);
    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}

static s32 watchdog_timeout_wait(wdt_info_s *wdt_priv, unsigned long arg)
{
    struct wdg_priv_info_s *wdt;
    u32 wdt_id;
    s32 ret;

    if (copy_from_user(&wdt_id, (void *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (check_wdg_param(wdt_id, wdt_priv)) {
        return -EINVAL;
    }

    wdt = &wdt_priv->wdt[wdt_id];

    ret = wait_event_interruptible(wdt->wait_queue, (wdt->wait_counter >= WDG_APP_WAIT_COUNTER));
    if (ret == -ERESTARTSYS) {
        LOG(LOG_ERROR, "ERESTARTSYS happen, watchdig(%u) wait fail(%d)!", wdt_id, ret);
        ret = -EINTR;
    }

    return ret;
}

static s32 watchdog_timeout(struct wdt_info *wdt_priv, unsigned long arg)
{
    u32 wdt_id;
    struct hisi_timer *timer = NULL;
    struct wdg_priv_info_s *wdt;
    unsigned long flags;

    if (copy_from_user(&wdt_id, (void *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (wdt_id >= WDG_MAX_NUM) {
        LOG(LOG_ERROR, "watchdog_timeout wdt_id(0x%x) is inval.\n", wdt_id);
        return -EINVAL;
    }

    wdt = &wdt_priv->wdt[wdt_id];
    if (!wdt) {
        LOG(LOG_ERROR, "watchdog enable set get wdt(%u) private info failed.", wdt_id);
        return -EINVAL;
    }

    timer = wdt->feed_timer;
    if (!timer) {
        LOG(LOG_ERROR, "watchdog(0x%x) timer is inval(NULL).\n", wdt_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&wdt->irq_lock, flags);

    wdt->stop_feed = 0x1;
    wdt->wait_counter = WDG_APP_WAIT_COUNTER;
    wake_up_interruptible(&wdt->wait_queue);

    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return 0;
}


static s32 watchdog_delay_reset(unsigned long arg)
{
    s32 ret;
    u32 delay_time;

    if (copy_from_user(&delay_time, (void *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "Copy_from_user failed!");
        return -EFAULT;
    }

    if (delay_time > WDT_MAX_DELAY_RST_TIME) {
        LOG(LOG_ERROR, "delay_time out of range!(0 ~ %lu).", WDT_MAX_DELAY_RST_TIME);
        return -EINVAL;
    }

    /* rst_dly_reg_val = seconds * (ref_frequency / 1000). */
    ret = sysctrl_reg_write(SYSCTRL_CSR_WD_DLY_CFG_OFFSET_ADDR, (delay_time * (SYS_APB_CLOCK_FREQ / 1000)));
    if (ret) {
        LOG(LOG_ERROR, "sysctrl reg write failed.");
        return ret;
    }

    return 0;
}

static void watchdog_timer_isr(struct hisi_timer *hitimer)
{
    struct wdg_priv_info_s *wdt = (struct wdg_priv_info_s *)hitimer->priv_data;
    unsigned long flags;

    spin_lock_irqsave(&wdt->irq_lock, flags);
    watchdog_clr_timer_isr(wdt);

    if (!wdt->feed_by_kernel) {
        wdt->wait_counter++;
        wake_up_interruptible(&wdt->wait_queue);
    }
    spin_unlock_irqrestore(&wdt->irq_lock, flags);

    return;
}

static void watchdog_timer_uninit(struct wdg_priv_info_s *wdt)
{
    struct hisi_timer *timer = wdt->feed_timer;

    if (timer) {
        /* Disabling the timer */
        feed_timer_enable(timer, false);

        /* Disabling timer interrupts */
        (void)timer->ops->disable_irq(timer);

        /* Release the timer. */
        hitimer_release(HISITIMER_NO_FEED_A55_WDG, "watchdog_timer");

        wdt->feed_timer = NULL;
    }

    return;
}

static s32 watchdog_timer_init(struct wdg_priv_info_s *wdt)
{
    struct hisi_timer *timer = NULL;
    u32 val_l;
    u32 val_h;
    u64 regval;
    
    timer = hitimer_request(HISITIMER_NO_FEED_A55_WDG, "watchdog_timer");
    if (!timer) {
        LOG(LOG_ERROR, "Failed to request hitimer\n");
        return -EFAULT;
    }

    /* Configuring the Watchdog Feeding Time, wdg_feed_reg_val = seconds * (ref_frequency / 1000) */
    regval = WDG_FEED_TIME * (SYS_APB_CLOCK_FREQ / 1000);
    val_h = (u32)(regval >> 32); /* get high 32 bits, right shift 32 */
    val_l = (u32)regval;
    (void)timer->ops->set_load_value(timer, val_l, val_h);

    /* Periodic timing */
    (void)timer->ops->set_timer_ctrl(timer, TIMER_PERIODIC, TIMER_NO_PREDIV, TIMER_CNT_64BIT);

    /* Registering the Interrupt Handling Function */
    (void)timer->ops->register_irq_handler(timer, watchdog_timer_isr, wdt);

    /* Disable debug printing. */
    (void)timer->ops->debug_on(timer, 0);

    /* Enable timer interrupt */
    (void)timer->ops->enable_irq(timer);

    feed_timer_enable(timer, true);

    init_waitqueue_head(&wdt->wait_queue);

    wdt->feed_timer = timer;

    return 0;
}

static s32 watchdog_ioctl_base_ctrl(wdt_info_s *wdt_priv, u32 cmd, unsigned long arg)
{
    struct wdg_priv_info_s *wdt;
    u32 wdt_id;
    s32 ret;
    
    if (copy_from_user(&wdt_id, (u32 *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "watchdog cmd(0x%x) copy_from_user failed.\n", cmd);
        return -EFAULT;
    }

    if (wdt_id != WDT_NO_A55_RESET) {
        LOG(LOG_ERROR, "watchdog ioctl base ctrl wdt_id(%u) is invalid.", wdt_id);
        return -EINVAL;
    }

    wdt = &wdt_priv->wdt[wdt_id];
    if (!wdt) {
        LOG(LOG_ERROR, "watchdog ioctl base ctrl get wdt private info failed.");
        return -EINVAL;
    }

    switch (cmd) {
        case WDG_CMD_FEED_BY_USER:
            ret = watchdog_feed(wdt, 0);
            break;

        case WDG_CMD_FEED_BY_KERNEL:
            ret = watchdog_feed(wdt, 1);
            break;

        case WDG_CMD_CLR:
            ret = watchdog_clr(wdt);
            break;

        case WDG_CMD_STOP:
            ret = watchdog_stop(wdt);
            break;

        default:
            LOG(LOG_ERROR, "watchdog cmd(%u) isn't support.", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

static s32 watchdog_ioctl_advance_ctrl(wdt_info_s *wdt_priv, u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case WDG_CMD_ENABLE:
            ret = watchdog_enable_set(wdt_priv, arg);
            break;

        case WDG_CMD_WAIT:
            ret = watchdog_timeout_wait(wdt_priv, arg);
            break;

        case WDG_CMD_TIMEOUT:
            ret = watchdog_timeout(wdt_priv, arg);
            break;

        case WDG_CMD_DELAY_RESET:
            ret = watchdog_delay_reset(arg);
            break;

        default:
            LOG(LOG_ERROR, "watchdog cmd(%u) isn't support.", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

static long watchdog_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    wdt_info_s *wdt_priv = container_of(pfile->private_data, wdt_info_s, miscdev);
    switch (cmd) {
        case WDG_CMD_FEED_BY_USER:
        case WDG_CMD_FEED_BY_KERNEL:
        case WDG_CMD_CLR:
        case WDG_CMD_STOP:
            return watchdog_ioctl_base_ctrl(wdt_priv, cmd, arg);
        case WDG_CMD_ENABLE:
        case WDG_CMD_WAIT:
        case WDG_CMD_TIMEOUT:
        case WDG_CMD_DELAY_RESET:
            return watchdog_ioctl_advance_ctrl(wdt_priv, cmd, arg);
        default:
            LOG(LOG_ERROR, "watchdog cmd(%u) isn't support.", cmd);
            return -EINVAL;
    }

    return 0;
}

static const struct file_operations g_watchdog_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = watchdog_ioctl,
};

static s32 watchdog_base_init(struct platform_device *pdev, struct wdt_info *wdt_priv)
{
    wdt_priv->wdt[g_wdg_type].base = devm_platform_ioremap_resource(pdev, g_wdg_type);
    if (IS_ERR(wdt_priv->wdt[g_wdg_type].base)) {
        LOG(LOG_ERROR, "watchdog%u ioremap failed.", g_wdg_type);
        return PTR_ERR(wdt_priv->wdt[g_wdg_type].base);
    }
    /* 初始化互斥锁 */
    spin_lock_init(&wdt_priv->wdt[g_wdg_type].irq_lock);

    /* 默认用户喂狗. */
    wdt_priv->wdt[g_wdg_type].feed_by_kernel = false;
    wdt_priv->wdt[g_wdg_type].stop_feed = false;
    wdt_priv->wdt[g_wdg_type].feed_timer = NULL;
    wdt_priv->wdt[g_wdg_type].wdt_id = (u32)g_wdg_type;

    return 0;
}

static s32 watchdog_probe(struct platform_device *pdev)
{
    wdt_info_s *wdt_priv = NULL;
    struct wdg_priv_info_s *wdt = NULL;
    s32 ret;

    if (g_wdg_type != WDT_NO_A55_RESET) {
        LOG(LOG_ERROR, "g_wdg_type:%d is invaild!", g_wdg_type);
        return -EINVAL;
    }

    wdt_priv = devm_kzalloc(&pdev->dev, sizeof(wdt_info_s), GFP_KERNEL);
    if (!wdt_priv) {
        LOG(LOG_ERROR, "fail to allocate wdt private info.");
        return -ENOMEM;
    }
    dev_set_drvdata(&pdev->dev, wdt_priv);

    ret =  watchdog_base_init(pdev, wdt_priv);
    if (ret) {
        LOG(LOG_ERROR, "watchdog base init failed(ret=%d)!", ret);
        return ret;
    }

    wdt = &wdt_priv->wdt[g_wdg_type];
    /* Initialize the watchdog timer. */
    ret = watchdog_timer_init(wdt);
    if (ret) {
        LOG(LOG_ERROR, "watchdog timer init err(ret=%d)!", ret);
        return ret;
    }

    ret = watchdog_enable(wdt, true);
    if (ret) {
        LOG(LOG_ERROR, "watchdog enable err(ret=%d)!", ret);
        goto err_exit;
    }

    wdt_priv->miscdev.minor = MISC_DYNAMIC_MINOR;
    wdt_priv->miscdev.fops = &g_watchdog_fops;
    wdt_priv->miscdev.name = DEV_WATCHDOG_NAME;
    wdt_priv->miscdev.parent = &pdev->dev;
    ret = misc_register(&wdt_priv->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "fail to register watchdog, ret(%d).", ret);
        goto err_exit1;
    }

    LOG(LOG_PRINT, "watchdog init ok!");

    return 0;

err_exit1:
    (void)watchdog_enable(wdt, false);
err_exit:
    (void)watchdog_timer_uninit(wdt);
    return ret;
}

static s32 watchdog_remove(struct platform_device *pdev)
{
    struct wdg_priv_info_s *wdt;
    wdt_info_s *wdt_priv;
    s32 ret;

    wdt_priv = dev_get_drvdata(&pdev->dev);
    if (!wdt_priv) {
        LOG(LOG_PRINT, "no wdog data need to be released.");
        return 0;
    }

    misc_deregister(&wdt_priv->miscdev);
    wdt = &wdt_priv->wdt[g_wdg_type];
    /* To enable the watchdog. */
    ret = watchdog_enable(wdt, false);
    if (ret) {
        LOG(LOG_ERROR, "watchdog enable failed(%d)!", ret);
        return ret;
    }

    /* Delete the watchdog timer. */
    watchdog_timer_uninit(wdt);

    return 0;
}

static const struct of_device_id g_watchdog_match[] = {
    { .compatible = "hisilicon, hisi-watchdog" }, {}
};

static struct platform_driver g_watchdog_driver = {
    .driver = {
        .name = DEV_WATCHDOG_NAME,
        .of_match_table = g_watchdog_match,
    },

    .probe = watchdog_probe,
    .remove = watchdog_remove,
};
module_platform_driver(g_watchdog_driver);
module_param(g_wdg_type, int, S_IRUGO);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("watchdog driver");