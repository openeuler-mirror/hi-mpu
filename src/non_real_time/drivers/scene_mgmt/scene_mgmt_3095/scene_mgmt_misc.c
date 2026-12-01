// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: misc init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scmi.h"
#include "msg_scm3_user_api.h"
#include "msg_mailbox.h"
#include "scene_mgmt_comm.h"
#include "scene_mgmt_gpu.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_misc.h"

static long scene_mgmt_misc_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    struct host_misc_priv *misc_priv = container_of(pfile->private_data, struct host_misc_priv, miscdev);
    struct scene_mgmt_priv *priv = misc_priv->priv;
    scene_mgmt_cmd_gpu_s  scene_mgmt_gpu = {0};
    msg_user_head_s msg = {0};
    s32 ret;

    if (copy_from_user(&scene_mgmt_gpu, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_cmd_gpu_s))) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    msg.cmd = 0x2;
    msg.sub_cmd = 0x25;
    // 确保赋值时转换为0或1
    msg.param1 = (scene_mgmt_gpu.gpu_num != 0) ? 1 : 0;
    msg.param2 = (scene_mgmt_gpu.mode != 0) ? 1 : 0;

    switch (cmd) {
        case SCENE_MGMT_CMD_GPU:
            /* 若GPU被bypass掉， 不支持相关命令 */
            if (scene_mgmt_is_bypass(priv, SCENE_MGMT_BYPASS_GPU)) {
                LOG(LOG_ERROR, "scene_mgmt cmd(%u) isn't support!", _IOC_NR(cmd));
                ret = -EINVAL;
                break;
            }

            ret = scene_mgmt_cmd_gpu(arg, &priv->gpu_priv);
            break;
        default:
            LOG(LOG_ERROR, "scene_mgmt cmd(%u) isn't support!", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

static const struct file_operations scene_mgmt_misc_ops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = scene_mgmt_misc_ioctl,
};

s32 host_misc_init(struct scene_mgmt_priv *priv)
{
    struct host_misc_priv *misc_priv = &priv->misc_priv;
    s32 ret;

    misc_priv->miscdev.minor = MISC_DYNAMIC_MINOR;
    misc_priv->miscdev.fops = &scene_mgmt_misc_ops;
    misc_priv->miscdev.name = DEV_SCENE_MGMT_KER_NAME;
    misc_priv->miscdev.parent = &priv->pdev->dev;
    misc_priv->priv = priv;

    ret = misc_register(&misc_priv->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "misc register scene_mgmt failed, ret(%d)!", ret);
        return ret;
    }

    misc_priv->misc_registered = 1;
    return 0;
}

void host_misc_exit(struct scene_mgmt_priv *priv)
{
    struct host_misc_priv *misc_priv = &priv->misc_priv;

    if (misc_priv->misc_registered) {
        misc_deregister(&misc_priv->miscdev);
    }
}
