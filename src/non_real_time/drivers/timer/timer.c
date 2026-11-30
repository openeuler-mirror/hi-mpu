// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * timer module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/io.h>
#include "comm_knl_api.h"
#include "timer_core.h"

static struct hisi_timer_mgr g_hitimer_mgr;

static s32 hisi_timer_mgr_init(u32 timer_id)
{
    struct hisi_timer *hitimer = NULL;

    if (timer_id >= HISI_TIMER_MAX_NUM) {
        LOG(LOG_ERROR, "timer_id(%u) is invalid.", timer_id);
        return -EINVAL;
    }

    hitimer = &g_hitimer_mgr.hitimer[timer_id];
    g_hitimer_mgr.init_flag[timer_id] = 1;
    return hitimer_init(hitimer, timer_id);
}

static void hisi_timer_mgr_deinit(u32 timer_id)
{
    struct hisi_timer *hitimer = NULL;

    if (timer_id >= HISI_TIMER_MAX_NUM) {
        return;
    }

    hitimer = &g_hitimer_mgr.hitimer[timer_id];
    g_hitimer_mgr.init_flag[timer_id] = 0;
    hitimer_deinit(hitimer);
}

struct hisi_timer *hitimer_request(u32 timer_id, const char *module_name)
{
    struct hisi_timer *hitimer = NULL;
    s32 ret;

    if (timer_id >= HISI_TIMER_MAX_NUM || !module_name) {
        LOG(LOG_ERROR, "inval parameter timer_id(%u)", timer_id);
        return NULL;
    }

    if (!g_hitimer_mgr.init_flag[timer_id]) {
        LOG(LOG_ERROR, "g_hitimer_mgr not ready!");
        return NULL;
    }

    hitimer = &g_hitimer_mgr.hitimer[timer_id];
    ret = hitimer_reference(hitimer, module_name);
    if (ret) {
        LOG(LOG_ERROR, "inc ref for hitimer %u error(%d)", timer_id, ret);
        return NULL;
    }

    return hitimer;
}
EXPORT_SYMBOL(hitimer_request);

void hitimer_release(u32 timer_id, const char *module_name)
{
    struct hisi_timer *hitimer = NULL;
    s32 ret;

    if (timer_id >= HISI_TIMER_MAX_NUM) {
        return;
    }

    if (!g_hitimer_mgr.init_flag[timer_id]) {
        /* hitimer mgr is not initialized */
        LOG(LOG_ERROR, "timer%u not ready!", timer_id);
        return;
    }

    hitimer = &g_hitimer_mgr.hitimer[timer_id];
    ret = hitimer_unreference(hitimer, module_name);
    if (ret) {
        LOG(LOG_ERROR, "hitimer_unreference for timer%u err(%d)", timer_id, ret);
        return;
    }

    hitimer->ops->unregister_irq_handler(hitimer);

    return;
}
EXPORT_SYMBOL(hitimer_release);

static s32 hisi_timer_mgr_parse_of_node(struct platform_device *pdev, struct hisi_timer_of_cfg *cfg)
{
    u32 timer_id;
    s32 ret;

    ret = device_property_read_u32(&pdev->dev, "ids", &timer_id);
    if (ret) {
        LOG(LOG_ERROR, "read timer_id err %d", ret);
        return ret;
    }

    if (timer_id >= HISI_TIMER_MAX_NUM) {
        LOG(LOG_ERROR, "invalid hitimer id(%u).", timer_id);
        return -EINVAL;
    }

    cfg->virt_base = devm_platform_ioremap_resource(pdev, 0);
    if (IS_ERR(cfg->virt_base)) {
        LOG(LOG_ERROR, "fail to remap timer(%u)'s virt address.", timer_id);
        return PTR_ERR(cfg->virt_base);
    }

    ret = device_property_read_u32(&pdev->dev, "clock-sel", &cfg->clk_sel);
    if (ret) {
        LOG(LOG_ERROR, "read clock_select err %d", ret);
        return ret;
    }

    cfg->v_irq = platform_get_irq(pdev, 0);
    if (cfg->v_irq < 0) {
        LOG(LOG_ERROR, "map hw_irq err");
        return -EINVAL;
    }

    cfg->timer_id = timer_id;

    return 0;
}

static const struct file_operations g_timer_test_ops = {
    .owner = THIS_MODULE,
};

static s32 hisi_timer_of_probe(struct platform_device *pdev)
{
    struct hisi_timer_of_cfg cfg = {0};
    struct hisi_timer *hitimer = NULL;
    s32 ret;

    ret = hisi_timer_mgr_parse_of_node(pdev, &cfg);
    if (ret) {
        LOG(LOG_ERROR, "hisi_timer_mgr_parse_of err(%d)", ret);
        return -ENODEV;
    }

    if (cfg.timer_id >= HISI_TIMER_MAX_NUM) {
        LOG(LOG_ERROR, "timer_id %u from DTS is wrong", cfg.timer_id);
        return -EINVAL;
    }

    hitimer = &g_hitimer_mgr.hitimer[cfg.timer_id];
    ret = hisi_timer_mgr_init(cfg.timer_id);
    if (ret) {
        LOG(LOG_ERROR, "hisi_timer_mgr_init of timer %u err %d", cfg.timer_id, ret);
        return ret;
    }

    ret = hitimer_setup_device(pdev, hitimer, &cfg);
    if (ret) {
        LOG(LOG_ERROR, "setup hitimer %u failed %d", hitimer->id, ret);
        goto err_mgr_deinit;
    }

    LOG(LOG_PRINT, "timer(%u) probe success!", hitimer->id);

    return 0;

err_mgr_deinit:
    hisi_timer_mgr_deinit(cfg.timer_id);

    return ret;
}

static s32 hisi_timer_of_remove(struct platform_device *pdev)
{
    char held_module[MODULE_NAME_LEN] = {0};
    struct hisi_timer *hitimer = NULL;
    bool is_held = 0;
    u32 timer_id;
    s32 ret;

    ret = device_property_read_u32(&pdev->dev, "ids", &timer_id);
    if (ret) {
        LOG(LOG_ERROR, "read timer_id err %d", ret);
        return ret;
    }

    if (timer_id >= HISI_TIMER_MAX_NUM) {
        LOG(LOG_ERROR, "invalid hitimer id(%u).", timer_id);
        return -EINVAL;
    }

    hitimer = &g_hitimer_mgr.hitimer[timer_id];
    spin_lock(&hitimer->lock);
    ret = hitimer_query_reference(hitimer, &is_held, held_module, MODULE_NAME_LEN);
    if (ret) {
        LOG(LOG_WARN, "query timer%u reference module failed(ret=%d) ", timer_id, ret);
    }
    if (is_held) {
        LOG(LOG_ERROR, "timer%u was referenced by module(name=%s).", timer_id, held_module);
        spin_unlock(&hitimer->lock);
        return -EBUSY;
    }
    /* avoid other modules to reference the timer while removing */
    hitimer->held = 1;
    spin_unlock(&hitimer->lock);

    /* close device failed just go on */
    ret = hitimer_close_device(hitimer);
    if (ret) {
        LOG(LOG_WARN, "closed timer%u device failed(ret=%d), try to go on!", timer_id, ret);
    }

    hisi_timer_mgr_deinit(timer_id);

    LOG(LOG_PRINT, "timer(%u) remove success!", timer_id);

    return ret;
}

static const struct of_device_id g_hisi_timer_of_match[] = {
    { .compatible = "hisilicon,hisi-timer" }, {}
};

static struct platform_driver g_hisilicon_timer_driver = {
    .driver = {
        .name = "hisi-timer",
        .of_match_table = g_hisi_timer_of_match,
    },
    .probe = hisi_timer_of_probe,
    .remove = hisi_timer_of_remove,
};

module_platform_driver(g_hisilicon_timer_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("timer driver");