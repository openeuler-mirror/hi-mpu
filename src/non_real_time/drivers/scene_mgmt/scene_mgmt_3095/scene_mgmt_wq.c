// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: scheduled task for scene_mgmt
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_wq.h"

static void scene_mgmt_service_task(struct work_struct *work)
{
    struct host_wq_priv *wq_priv = container_of(work, struct host_wq_priv, service_task.work);
    struct scene_mgmt_params *params = &wq_priv->priv->params;
    u8 i;

    for (i = 0; i < params->module_num; i++) {
        if (params->module_map_list[i].service_task_func == NULL) {
            continue;
        }

        if (scene_mgmt_is_bypass(wq_priv->priv, params->module_map_list[i].bypass_bit)) {
            continue;
        }

        /* 定时任务是1s一次， 但是由于调用子任务是同步调用，
         * 若子任务阻塞会导致主线程阻塞， 导致定时任务调用间隔变长
         * 因此不允许在子任务直接实现IO流程等耗时操作
         * 若有业务需要， 需要重构该代码， 能区分IO操作等定时任务， 放在子线程中调用， 不阻塞主线程
         */
        params->module_map_list[i].service_task_func(wq_priv->priv);
    }

    mod_delayed_work(wq_priv->workqueue, &wq_priv->service_task, round_jiffies_relative(HZ));
}

s32 host_wq_init(struct scene_mgmt_priv *priv)
{
    struct host_wq_priv *wq_priv = &priv->wq_priv;

    wq_priv->workqueue = alloc_workqueue("%s", WQ_UNBOUND, 0, DEV_SCENE_MGMT_KER_NAME);
    if (wq_priv->workqueue == NULL) {
        LOG(LOG_ERROR, "failed to create workqueue");
        return -ENOMEM;
    }

    wq_priv->priv = priv;
    INIT_DELAYED_WORK(&wq_priv->service_task, scene_mgmt_service_task);
    mod_delayed_work(wq_priv->workqueue, &wq_priv->service_task,
                     round_jiffies_relative(HZ));
    return 0;
}

void host_wq_exit(struct scene_mgmt_priv *priv)
{
    struct host_wq_priv *wq_priv = &priv->wq_priv;

    if (wq_priv->service_task.work.func != NULL) {
        cancel_delayed_work_sync(&wq_priv->service_task);
    }

    if (wq_priv->workqueue != NULL) {
        destroy_workqueue(wq_priv->workqueue);
    }

    wq_priv->workqueue = NULL;
}
