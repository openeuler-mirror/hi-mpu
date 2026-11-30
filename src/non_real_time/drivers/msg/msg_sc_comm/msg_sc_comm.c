// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure r52 coreMessage driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "msg_sc_comm.h"

typedef struct {
    cdev_st *msg_dev; /* 设备结构体指针 */
    const s8 *msg_dev_name; /* 设备名称 */
} comm_msg_device_info_s;

static comm_msg_device_info_s g_comm_msg_dev_info = {
    .msg_dev = NULL,
    .msg_dev_name = SEC_MODULE_DEVNAME,
};

/*****************************************************************************
 函 数 名  : msg_sc_comm_ioctl
 功能描述  : 设备控制函数
 输入参数  : struct file *file: file structure pointer
             u32 cmd: ioctrl command
             unsigned long buf: buffer addr
 输出参数  : 无
 返 回 值  : long

 修改历史      :
  1.日    期   : 2019年4月24日
    作    者   : lijian
    修改内容   : 新生成函数

*****************************************************************************/
static long msg_sc_comm_ioctl(struct file *file, u32 cmd, unsigned long buf)
{
    s32 ret;

    switch (cmd) {
        case SEC_MODULE_CMD_TX_RX:
            ret = msg_sec_module_cmd_handle(buf);
            if (ret) {
                LOG(LOG_ERROR, "msg cmd(0x%x-0x%x) handle error(%d)!", cmd, _IOC_NR(cmd), ret);
                return ret;
            }
            break;
        case SEC_MODULE_CMD_SAR_TX_RX:
            ret = msg_sec_module_sar_cmd_handle(buf);
            if (ret) {
                LOG(LOG_ERROR, "msg sar cmd(0x%x-0x%x) handle error(%d)!", cmd, _IOC_NR(cmd), ret);
                return ret;
            }
            break;
        default:
            LOG(LOG_ERROR, "msg cmd(0x%x-0x%x) isn't support!",  cmd, _IOC_NR(cmd));
            return -MSG_IO_CMD_NOT_SUPPORT;
    }

    return 0;
}

static const struct file_operations g_msg_sc_comm_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = msg_sc_comm_ioctl,
};

/*****************************************************************************
 函 数 名  : msg_sc_comm_probe
 功能描述  : msg_sc_comm设备驱动入口
 输入参数  : struct platform_device *pdev: platform device pointer
 输出参数  : 无
 返 回 值  : static s32

 修改历史      :
  1.日    期   : 2019年4月24日
    作    者   : lijian
    修改内容   : 新生成函数

*****************************************************************************/
static s32 msg_sc_comm_probe(struct platform_device *pdev)
{
    s32 ret;

    g_comm_msg_dev_info.msg_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_comm_msg_dev_info.msg_dev == NULL) {
        LOG(LOG_ERROR, "g_comm_msg_dev_info kzalloc err!");
        return -ENOMEM;
    }

    ret = comm_init_dev(g_comm_msg_dev_info.msg_dev, &g_msg_sc_comm_fops, g_comm_msg_dev_info.msg_dev_name);
    if (ret != 0) {
        LOG(LOG_ERROR, "g_comm_msg_dev_info comm_init failed(%d)!", ret);
        goto dev_init_err;
    }

    return 0;
dev_init_err:
    kfree(g_comm_msg_dev_info.msg_dev);
    g_comm_msg_dev_info.msg_dev = NULL;

    return ret;
}

/*****************************************************************************
 函 数 名  : msg_sc_comm_remove
 功能描述  : msg_sc_comm设备驱动卸载
 输入参数  : struct platform_device *pdev: platform device pointer
 输出参数  : 无
 返 回 值  : static int

 修改历史      :
  1.日    期   : 2019年4月24日
    作    者   : lijian
    修改内容   : 新生成函数

*****************************************************************************/
static int msg_sc_comm_remove(struct platform_device *pdev)
{
    if (g_comm_msg_dev_info.msg_dev != NULL) {
        comm_cleanup_dev(g_comm_msg_dev_info.msg_dev);
        kfree(g_comm_msg_dev_info.msg_dev);
        g_comm_msg_dev_info.msg_dev = NULL;
    }

    return 0;
}

static const struct of_device_id g_msg_sc_comm_match[] = {
    { .compatible = "hisilicon, hisi-msg_sc_comm" }, {}
};

static struct platform_driver g_msg_sc_comm_driver = {
    .driver = {
        .name = SEC_MODULE_DEVNAME,
        .of_match_table = g_msg_sc_comm_match,
    },

    .probe = msg_sc_comm_probe,
    .remove = msg_sc_comm_remove,
};
module_platform_driver(g_msg_sc_comm_driver);

MODULE_AUTHOR("ZC");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("msg sc common driver");
