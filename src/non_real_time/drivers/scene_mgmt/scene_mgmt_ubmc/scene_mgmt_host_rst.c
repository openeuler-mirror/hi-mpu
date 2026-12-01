// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host 复位中断处理
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/of.h>
#include <linux/mutex.h>
#include <linux/of_platform.h>
#include "comm_knl_api.h"
#include "scene_mgmt_host_rst.h"

#define SCENE_MGMT_RST_DEVICE_MAX_COUNT 32

/* 与dts中名字一致 */
#define SCENE_MGMT_HOST0_RST_DEV    "host0_rst_dev"
#define SCENE_MGMT_HOST1_RST_DEV    "host1_rst_dev"

struct scene_mgmt_hrst_callback_s {
    int (*callback)(void *param);
    void *param;
    u32 times;
    u32 host_type;
};

static DEFINE_MUTEX(callback_mutex);

static struct scene_mgmt_hrst_callback_s g_hrst_callback_s[SCENE_MGMT_RST_DEVICE_MAX_COUNT] = {0};

static bool scene_mgmt_check_register_param(int (*callback)(void *), u32 times, u32 host_type)
{
    if (callback == NULL) {
        return false;
    }

    if ((times & (SCENE_MGMT_HRST_CALLBACK_ONCE | SCENE_MGMT_HRST_CALLBACK_MULTIPLE)) == 0) {
        return false;
    }

    if ((host_type & (SCENE_MGMT_HOST0 | SCENE_MGMT_HOST1)) == 0) {
        return false;
    }

    return true;
}

/* 解复位处理回调函数， 在定时任务中调用， 可以执行睡眠等操作, param允许为空 */
int scene_mgmt_hrst_callback_register(int (*callback)(void *), void *param, u32 times, u32 host_type)
{
    u32 i;

    if (!scene_mgmt_check_register_param(callback, times, host_type)) {
        return -EINVAL;
    }

    mutex_lock(&callback_mutex);
    for (i = 0; i < ARRAY_SIZE(g_hrst_callback_s); i++) {
        if (g_hrst_callback_s[i].callback == NULL) {
            g_hrst_callback_s[i].callback = callback;
            g_hrst_callback_s[i].param = param;
            g_hrst_callback_s[i].times = times;
            g_hrst_callback_s[i].host_type = host_type;

            LOG(LOG_PRINT, "register callback: %u", i);
            mutex_unlock(&callback_mutex);
            return 0;
        }
    }
    mutex_unlock(&callback_mutex);
    return -ENOSPC;
}
EXPORT_SYMBOL(scene_mgmt_hrst_callback_register);

/*      callback不可为空
 *      param_check不可为空，回调checkout完成资源释放
 *      param可为空
 */
void scene_mgmt_hrst_callback_unregister(int (*callback)(void *),
                                         bool (*param_check)(void *, const void *), const void *param)
{
    u32 i;

    if (!callback || !param_check) {
        LOG(LOG_ERROR, "unregister faild: first and second param can't be empty!");
        return;
    }

    mutex_lock(&callback_mutex);
    for (i = 0; i < ARRAY_SIZE(g_hrst_callback_s); i++) {
        if (g_hrst_callback_s[i].callback == NULL) {
            continue;
        }

        if (callback != g_hrst_callback_s[i].callback) {
            continue;
        }

        if (param_check(g_hrst_callback_s[i].param, param)) {
            g_hrst_callback_s[i].callback = NULL;
            g_hrst_callback_s[i].param = NULL;
            g_hrst_callback_s[i].times = 0;
            g_hrst_callback_s[i].host_type = 0;

            LOG(LOG_PRINT, "unregister callback: %u", i);
        }
    }
    mutex_unlock(&callback_mutex);
}
EXPORT_SYMBOL(scene_mgmt_hrst_callback_unregister);

static void scene_mgmt_hrst_callback_invoke(struct scene_mgmt_priv *priv, u32 host_type)
{
    u32 i;
    int ret;

    mutex_lock(&callback_mutex);
    for (i = 0; i < ARRAY_SIZE(g_hrst_callback_s); i++) {
        if (g_hrst_callback_s[i].callback == NULL || (g_hrst_callback_s[i].host_type & host_type) == 0) {
            continue;
        }

        ret = g_hrst_callback_s[i].callback(g_hrst_callback_s[i].param);
        if (ret != 0) {
            continue;
        }

        if (g_hrst_callback_s[i].times & SCENE_MGMT_HRST_CALLBACK_ONCE) {
            g_hrst_callback_s[i].callback = NULL;
            g_hrst_callback_s[i].param = NULL;
            g_hrst_callback_s[i].times = 0;
            g_hrst_callback_s[i].host_type = 0;
        }
    }
    mutex_unlock(&callback_mutex);
}

static void scene_mgmt_device_create(struct platform_device *pdev, const char *name)
{
    struct platform_device *dev;
    struct of_phandle_args args;
    s32 ret;
    u32 i;

    for (i = 0; i < SCENE_MGMT_RST_DEVICE_MAX_COUNT; i++) {
        ret = of_parse_phandle_with_args(pdev->dev.of_node, name, NULL, i, &args);
        if (ret) {
            break;
        }

        LOG(LOG_PRINT, "create device: %s(%u)", name, i);
        dev = of_platform_device_create(args.np, NULL, NULL);
        if (!dev) {
            LOG(LOG_ERROR, "failed to create device, %s(%u)", name, i);
        }
    }
}

static void scene_mgmt_device_destory(struct platform_device *pdev, const char *name)
{
    struct platform_device *dev;
    struct of_phandle_args args;
    s32 ret;
    u32 i;

    for (i = 0; i < SCENE_MGMT_RST_DEVICE_MAX_COUNT; i++) {
        ret = of_parse_phandle_with_args(pdev->dev.of_node, name, 0, i, &args);
        if (ret) {
            break;
        }

        dev = of_find_device_by_node(args.np);
        if (!dev) {
            LOG(LOG_ERROR, "failed to find device: %s(%u)", name, i);
            continue;
        }

        LOG(LOG_PRINT, "destory device: %s(%u)", name, i);
        ret = of_platform_device_destroy(&dev->dev, NULL);
        if (ret) {
            LOG(LOG_WARN, "failed to destory device: %s(%u)", name, i);
        }
    }
}

static bool scene_mgmt_host0_handle_host1_needed(u32 host_type)
{
    return host_type == SCENE_MGMT_HOST0 && scene_mgmt_is_single_host();
}

static void scene_mgmt_do_host_rst_task(struct host_x_reset_priv *hx_rst_priv, bool need_destory)
{
    struct host_x_reset_priv *host1_priv = &hx_rst_priv->hrst_priv->host1_priv;
    struct scene_mgmt_priv *priv = hx_rst_priv->hrst_priv->priv;

    if (need_destory) {
        if (!hx_rst_priv->destroyed) {
            /* 需要销毁usb设备, 且设备存在时执行销毁操作, 避免多次销毁 */
            scene_mgmt_device_destory(priv->pdev, hx_rst_priv->dev_name);
            hx_rst_priv->destroyed = true;
            if (scene_mgmt_host0_handle_host1_needed(hx_rst_priv->host_type)) {
                scene_mgmt_device_destory(priv->pdev, host1_priv->dev_name);
                host1_priv->destroyed = true;
            }
        } else {
            LOG(LOG_WARN, "%s has already been destroyed", hx_rst_priv->dev_name);
        }
    } else {
        if (hx_rst_priv->destroyed) {
            /* 需要创建usb设备, 且设备不存在时执行创建操作, 避免多次创建 */
            scene_mgmt_device_create(priv->pdev, hx_rst_priv->dev_name);
            hx_rst_priv->destroyed = false;
            if (scene_mgmt_host0_handle_host1_needed(hx_rst_priv->host_type)) {
                scene_mgmt_device_create(priv->pdev, host1_priv->dev_name);
                host1_priv->destroyed = false;
            }
            scene_mgmt_hrst_callback_invoke(hx_rst_priv->hrst_priv->priv, hx_rst_priv->host_type);
        } else {
            LOG(LOG_WARN, "%s has already been created", hx_rst_priv->dev_name);
        }
    }
}

static void scene_mgmt_host_rst_task(struct work_struct *work)
{
    struct host_x_reset_priv *hx_rst_priv = container_of(work, struct host_x_reset_priv, rst_work);

    scene_mgmt_do_host_rst_task(hx_rst_priv, true);
}

static void scene_mgmt_host_drst_task(struct work_struct *work)
{
    struct host_x_reset_priv *hx_rst_priv = container_of(work, struct host_x_reset_priv, drst_work);

    scene_mgmt_do_host_rst_task(hx_rst_priv, false);
}

static s32 scene_mgmt_pcie_rst_handler(unsigned long para)
{
    struct host_x_reset_priv *hx_rst_priv = (struct host_x_reset_priv *)(uintptr_t)para;

    if (hx_rst_priv->host_type == SCENE_MGMT_HOST1 && scene_mgmt_is_single_host()) {
        /* 单主机场景, 不存在host1相关中断,若出现告警处理 */
        LOG(LOG_WARN, "pcie1 rst/drst irq is not supported in single host scenarios");
        return 0;
    }

    queue_work(hx_rst_priv->hrst_priv->reset_wq, &hx_rst_priv->rst_work);

    return 0;
}

static s32 scene_mgmt_pcie_drst_handler(unsigned long para)
{
    struct host_x_reset_priv *hx_rst_priv = (struct host_x_reset_priv *)(uintptr_t)para;

    if (hx_rst_priv->host_type == SCENE_MGMT_HOST1 && scene_mgmt_is_single_host()) {
        /* 单主机场景, 不存在host1相关中断, 若出现告警处理 */
        LOG(LOG_WARN, "pcie1 rst/drst irq is not supported in single host scenarios");
        return 0;
    }

    queue_work(hx_rst_priv->hrst_priv->reset_wq, &hx_rst_priv->drst_work);

    return 0;
}

static void scene_mgmt_host_x_uninit(struct host_x_reset_priv *hx_rst_priv)
{
    u32 subsys = (hx_rst_priv->host_type == SCENE_MGMT_HOST0) ? SUBSYS_RST_PCIE0 : SUBSYS_RST_PCIE1;
    subsys_rst_callbacks_s rst_handle = { NULL };

    subsys_rst_callback_register(subsys, CB_SCENE_MGMT, &rst_handle, 0);

    cancel_work_sync(&hx_rst_priv->rst_work);
    cancel_work_sync(&hx_rst_priv->drst_work);
}

static s32 sceme_mgmt_host_x_init(struct host_reset_priv *hrst_priv, u32 host_type,
                                  struct host_x_reset_priv *hx_rst_priv)
{
    u32 subsys = (host_type == SCENE_MGMT_HOST0) ? SUBSYS_RST_PCIE0 : SUBSYS_RST_PCIE1;
    subsys_rst_callbacks_s rst_handle = { NULL };
    s32 ret;

    hx_rst_priv->dev_name = (host_type == SCENE_MGMT_HOST0) ? SCENE_MGMT_HOST0_RST_DEV :
                                                              SCENE_MGMT_HOST1_RST_DEV;
    hx_rst_priv->hrst_priv = hrst_priv;
    hx_rst_priv->host_type = host_type;

    /*
     * host复位解复位只会在非工控模式下进行，请看host_rst_init的实现.
     * host没有解复位时，需执行一次销毁USB设备操作，避免加载USB驱动挂死.
     * 此操作要放在中断注册之前, 避免和中断处理函数并发.
     */
    if (!scene_mgmt_get_host_reset_done(hx_rst_priv->host_type) &&
        (scene_mgmt_is_dual_host() ||
         (scene_mgmt_is_single_host() && host_type == SCENE_MGMT_HOST0))) {
        scene_mgmt_host_rst_task(&hx_rst_priv->rst_work);
    }

    INIT_WORK(&hx_rst_priv->rst_work, scene_mgmt_host_rst_task);
    INIT_WORK(&hx_rst_priv->drst_work, scene_mgmt_host_drst_task);

    rst_handle.raise_handle = scene_mgmt_pcie_drst_handler;
    rst_handle.fall_handle = scene_mgmt_pcie_rst_handler;
    ret = subsys_rst_callback_register(subsys, CB_SCENE_MGMT, &rst_handle, (uintptr_t)hx_rst_priv);
    if (ret) {
        LOG(LOG_ERROR, "failed to register host%d rst callback", host_type == SCENE_MGMT_HOST0 ? 0 : 1);
        cancel_work_sync(&hx_rst_priv->rst_work);
        cancel_work_sync(&hx_rst_priv->drst_work);
    }

    return ret;
}

s32 host_rst_init(struct scene_mgmt_priv *priv)
{
    struct host_reset_priv *hrst_priv = &priv->host_rst_priv;
    s32 ret;

    /* 工控场景不使用scene_mgmt的host复位解复位功能. */
    if (scene_mgmt_is_ic_scenario()) {
        return 0;
    }

    (void)memset_s(g_hrst_callback_s, sizeof(g_hrst_callback_s), 0, sizeof(g_hrst_callback_s));

    hrst_priv->reset_wq = alloc_ordered_workqueue("scene_mgmt_reset_task", WQ_HIGHPRI | WQ_MEM_RECLAIM);
    if (!hrst_priv->reset_wq) {
        LOG(LOG_ERROR, "failed to alloc ordered workqueue");
        return -EIO;
    }

    hrst_priv->priv = priv;
    /*
     * First initialize host1 because scene_mgmt_host_rst_task in host0 may use
     * host1 information.
     */
    ret = sceme_mgmt_host_x_init(hrst_priv, SCENE_MGMT_HOST1, &hrst_priv->host1_priv);
    if (ret) {
        goto destroy_wq;
    }
    ret = sceme_mgmt_host_x_init(hrst_priv, SCENE_MGMT_HOST0, &hrst_priv->host0_priv);
    if (ret) {
        scene_mgmt_host_x_uninit(&hrst_priv->host1_priv);
        goto destroy_wq;
    }

    return 0;

destroy_wq:
    destroy_workqueue(hrst_priv->reset_wq);
    hrst_priv->reset_wq = NULL;
    hrst_priv->priv = NULL;
    return ret;
}

void host_rst_exit(struct scene_mgmt_priv *priv)
{
    if (scene_mgmt_is_ic_scenario()) {
        return;
    }

    if (!priv->host_rst_priv.reset_wq) {
        return;
    }

    scene_mgmt_host_x_uninit(&priv->host_rst_priv.host0_priv);
    scene_mgmt_host_x_uninit(&priv->host_rst_priv.host1_priv);
    destroy_workqueue(priv->host_rst_priv.reset_wq);
    priv->host_rst_priv.reset_wq = NULL;
}
