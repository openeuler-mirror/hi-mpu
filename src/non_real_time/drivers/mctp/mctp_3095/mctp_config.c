// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/device.h>

#include "comm_knl_api.h"
#include "../include/usr_api/mctp_usr_api.h"
#include "log_api.h"
#include "mctp_int.h"
#include "mctp_hw.h"
#include "mctp_reg_ctrl.h"
#include "mctp_priv.h"
#include "mctp_core.h"
#include "mctp_config.h"

s32 init_mctp_config(void *info)
{
    mctp_config_s *config_info = info;
    s32 i;

    if (!config_info) {
        LOG(LOG_ERROR, "init_mctp_config config_info is invalid!");
        return -EINVAL;
    }

    INIT_LIST_HEAD(&config_info->config_list);
    spin_lock_init(&config_info->lock);
    config_info->mode = INVALID_TYPE;
    (void)memset_s(&config_info->rx_queue, sizeof(config_info->rx_queue), 0, sizeof(config_info->rx_queue));
    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        spin_lock_init(&config_info->rx_queue[i].queue_lock);
    }
    (void)memset_s(config_info->process_info, sizeof(config_info->process_info),
                   0, sizeof(config_info->process_info));
    
    return 0;
}

static int judge_config_info(const mctp_config_info_s *config_data)
{
    unsigned char mctp_msg_type[MCTP_MSGTYPE_NUM] = {MCTP_CONTROL, MCTP_PLDM, MCTP_NCSI, MCTP_ETHERNET,
                                                     MCTP_NVME_MI, MCTP_PCI, MCTP_IANA};
    unsigned int i;

    if (config_data->pid != current->tgid) {
        printk(KERN_ERR "[JUDGE] PID MISMATCH: config pid(%d) != current tgid(%d)\n",
            config_data->pid, current->tgid);
        printk(KERN_ERR "mctp pid(%d) is invalid!\n", config_data->pid);
        return -EINVAL;
    }

    if (config_data->pid == 0 || config_data->process_tag == 0) {
        printk(KERN_ERR "[JUDGE] ZERO VALUE: pid(%d) or process_tag(%u) is zero\n",
            config_data->pid, config_data->process_tag);
        printk(KERN_ERR "mctp pid(%d) or process_tag(%u) is invalid!\n",
            config_data->pid, config_data->process_tag);
        return -EINVAL;
    }

    if (config_data->mode != MCTP_MSG_MATCH_TYPE && config_data->msg_type != MCTP_CONTROL &&
        config_data->eid < 0) {
        printk(KERN_ERR "[JUDGE] EID VALIDATION FAILED: eid(%d) < 0 with mode=%u, msg_type=0x%02x\n",
            config_data->eid, config_data->mode, config_data->msg_type);
        printk(KERN_ERR "mctp eid(%d) is invalid! msg_type(%u), mode(%u)\n", config_data->eid,
            config_data->msg_type, config_data->mode);
        return -EINVAL;
    }

    if (config_data->mode >= INVALID_TYPE) {
        printk(KERN_ERR "[JUDGE] MODE VALIDATION FAILED: mode(%u) >= INVALID_TYPE(%u)\n",
            config_data->mode, INVALID_TYPE);
        printk(KERN_ERR "config mode(%u) failed\n", config_data->mode);
        return -EINVAL;
    }

    // Print message type validation
    for (i = 0; i < MCTP_MSGTYPE_NUM; i++) {
        printk(KERN_INFO "[JUDGE]   Supported type[%u]=0x%02x\n", i, mctp_msg_type[i]);
        if (config_data->msg_type == mctp_msg_type[i]) {
            printk(KERN_INFO "[JUDGE] MSG_TYPE VALIDATION PASSED: found match at index %u\n", i);
            printk(KERN_INFO "[JUDGE] judge_config_info SUCCESS\n");
            return 0;
        }
    }

    return -EINVAL;
}

static int establish_queue_mapping(void *dev, mctp_msgtype_table_s *config_node, unsigned int mapping_mode)
{
    mctp_device_s *mctp_dev = dev;
    unsigned int i;

    /* MSG 队列映射 */
    if (mapping_mode == MCTP_MSG_MATCH_TYPE) {
        for (i = 0; i < MAX_QUEUE_COUNT; i++) {
            if (mctp_dev->config_info.process_info[i].pid == 0) {
                mctp_dev->config_info.process_info[i].pid = config_node->pid;
                config_node->count = i;

                return 0;
            }

            if (mctp_dev->config_info.process_info[i].pid == config_node->pid) {
                config_node->count = i;

                return 0;
            }
        }

        goto failed;
    }

    /* MSG_EID 队列映射 */
    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        /* 新增消息队列 */
        if (mctp_dev->config_info.process_info[i].process_tag == 0) {
            mctp_dev->config_info.process_info[i].process_tag = config_node->process_tag;
            config_node->count = i;

            return 0;
        }

        /* 复用已注册进程的消息队列 */
        if (mctp_dev->config_info.process_info[i].process_tag == config_node->process_tag) {
            config_node->count = i;

            return 0;
        }
    }

failed:
    LOG(LOG_ERROR, "mapped queue is full(4), can not map any more!");
    return -ENOMEM;
}

static bool judge_queue_source(void *dev, const unsigned int process_tag)
{
    mctp_device_s *mctp_dev = dev;
    unsigned int i;

    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        if ((mctp_dev->config_info.process_info[i].process_tag == 0) ||
            (mctp_dev->config_info.process_info[i].process_tag == process_tag)) {
                return true;
        }
    }

    LOG(LOG_ERROR, "there is no source to map queue");

    return false;
}

int match_mctp_msg(const unsigned char msg_type, const int eid,
                   const mctp_msgtype_table_s *msgtype_table)
{
    if (msgtype_table->msg_data.eid == DEFAULT_EID_VAL) {
        return (msgtype_table->msg_data.msg_type == msg_type) ? 1 : 0;
    } else {
        return ((msgtype_table->msg_data.msg_type == msg_type) && (msgtype_table->msg_data.eid == eid)) ? 1 : 0;
    }
}

static int change_mctp_msg_config(void *dev, const mctp_config_info_s *config_data,
                                  mctp_msgtype_table_s *already_config_node)
{
    mctp_device_s *mctp_dev = dev;

    if (already_config_node->process_tag == config_data->process_tag) {
        already_config_node->pid = config_data->pid;
        /* 更新映射队列的pid, 用于后面的消息分配 */
        mctp_dev->config_info.process_info[already_config_node->count].pid = config_data->pid;
        LOG(LOG_PRINT, "mctp table is configured again! pid(%d), process_tag(%u), msgtype(%u)",
            config_data->pid, config_data->process_tag, config_data->msg_type);
        return MCTP_UPDATE_PID;
    } else {
        /* 删除节点前需要判断是否有消息队列资源能够映射 */
        if (!judge_queue_source(mctp_dev, config_data->process_tag)) {
            return -ENOMEM;
        }
        list_del(&already_config_node->msg_type_list);
        kfree(already_config_node);
        return 0;
    }
}

/*****************************************************************************
函数名：traverse_and_change_config_table
功能描述：用于处理注册与注册表中相同消息的流程.
        对于msgtype + eid的注册流程：
        1、相同的消息被相同tag号的进程注册，为进程重启注册场景：
        仅更新pid,不再新增结点,使用原来进程的消息队列

        2、相同的消息被不同tag号的进程注册，为新进程注册消息场景：
        删除原有进程的注册结点，新增注册结点，对新注册结点进行队列映射

        对于msgtype的注册流程：
        1、老接口，默认同一个消息只会被同一个进程注册：
        process_tag为default值，仅更新pid

返回值：int(MCTP_UPDATE_PID: 不再新增注册结点  0:新增注册结点)
*****************************************************************************/
static int traverse_and_change_config_table(void *dev, const mctp_config_info_s *config_data)
{
    mctp_msgtype_table_s *already_config_node = NULL;
    mctp_msgtype_table_s *tmp_node = NULL;
    mctp_device_s *mctp_dev = dev;

    list_for_each_entry_safe(already_config_node, tmp_node, &mctp_dev->config_info.config_list, msg_type_list) {
        if (match_mctp_msg(config_data->msg_type, config_data->eid, already_config_node)) {
            return change_mctp_msg_config(mctp_dev, config_data, already_config_node);
        }
    }

    return 0;
}

static int judge_mctp_config_mode(void *dev, const unsigned int mode)
{
    mctp_device_s *mctp_dev = dev;

    /* 第一次注册场景 */
    if (mctp_dev->config_info.mode == INVALID_TYPE) {
        return 0;
    }

    if (mctp_dev->config_info.mode != mode) {
        LOG(LOG_ERROR, "config mode conflicted. configed mode:%u, config mode:%u",
            mctp_dev->config_info.mode, mode);
        return -EINVAL;
    }

    return 0;
}
/*
 * 实现接收的配置表项设置
 * 小于0为错误，其他表示读取到的字节数
 */
static int config_table(void *dev, const mctp_config_info_s *config_data)
{
    mctp_msgtype_table_s *config_node = NULL;
    mctp_device_s *mctp_dev = dev;
    unsigned long flags = 0;
    int ret = 0;

    config_node = (mctp_msgtype_table_s *)kzalloc(sizeof(mctp_msgtype_table_s), GFP_KERNEL);
    if (config_node == NULL) {
        LOG(LOG_ERROR, "config_node kzalloc err!!!");
        return -ENOMEM;
    }

    config_node->process_tag = config_data->process_tag;
    config_node->pid = config_data->pid;

    spin_lock_irqsave(&mctp_dev->config_info.lock, flags);

    ret = judge_mctp_config_mode(mctp_dev, config_data->mode);
    if (ret) {
        goto exit;
    }

    ret = traverse_and_change_config_table(mctp_dev, config_data);
    if (ret) {
        ret = (ret == MCTP_UPDATE_PID) ? 0 : ret;
        goto exit;
    }

    ret = establish_queue_mapping(mctp_dev, config_node, config_data->mode);
    if (ret) {
        goto exit;
    }

    config_node->msg_data.msg_type = config_data->msg_type;
    config_node->msg_data.eid = config_data->eid;
    list_add(&config_node->msg_type_list, &mctp_dev->config_info.config_list);
    mctp_dev->config_info.mode = config_data->mode;

    spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);

    return ret;

exit:
    kfree(config_node);
    spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);
    return ret;
}

static int mctp_config_table(void *dev, mctp_config_info_s *config_data)
{
    mctp_device_s *mctp_dev = dev;
    int ret;

    printk(KERN_INFO "[CONFIG-TABLE] ENTRY - config_data=%p\n", config_data);
    printk(KERN_INFO "[CONFIG-TABLE] Input data: pid=%d, msg_type=0x%02x, process_tag=%u, mode=%u, eid=%d\n",
        config_data->pid,
        config_data->msg_type,
        config_data->process_tag,
        config_data->mode,
        config_data->eid);

    ret = judge_config_info(config_data);
    if (ret) {
        printk(KERN_ERR "[CONFIG-TABLE] judge_config_info FAILED (ret=%d)\n", ret);
        return ret;
    }

    printk(KERN_INFO "[CONFIG-TABLE] judge_config_info PASSED, calling config_table\n");
    ret = config_table(mctp_dev, config_data);
    
    printk(KERN_INFO "[CONFIG-TABLE] EXIT - ret=%d\n", ret);
    return ret;
}

s32 mctp_cmd_config_table(void *dev, unsigned long arg)
{
    mctp_config_info_s config_info = {0};
    msgtype_data_s msgtype_data = {0};
    mctp_device_s *mctp_dev = dev;
    int ret;

    if (copy_from_user(&msgtype_data, (const void __user*)(uintptr_t)arg, sizeof(msgtype_data_s))) {
        LOG(LOG_ERROR, "Msgtype config copy from user fail!!!");
        return -EFAULT;
    }

    config_info.pid = msgtype_data.pid;
    config_info.msg_type = msgtype_data.msg_type;
    config_info.process_tag = DEFAULT_PROCEE_TAG_VAL;
    config_info.mode = MCTP_MSG_MATCH_TYPE;
    config_info.eid = DEFAULT_EID_VAL;

    ret = mctp_config_table(mctp_dev, &config_info);
    if (ret) {
        LOG(LOG_ERROR, "config table fail!!");
    }

    return ret;
}

s32 mctp_cmd_config_eid_table(void *dev, unsigned long arg)
{
    msgtype_eid_data_s msgtype_eid_data = {0};
    mctp_config_info_s config_eid_info = {0};
    mctp_device_s *mctp_dev = dev;
    int ret;

    if (copy_from_user(&msgtype_eid_data, (const void __user *)(uintptr_t)arg, sizeof(msgtype_eid_data_s))) {
        LOG(LOG_ERROR, "Msgtype + eid config copy from user fail!!!");
        return -EFAULT;
    }

    config_eid_info.pid = msgtype_eid_data.p_info.pid;
    config_eid_info.msg_type = msgtype_eid_data.msg_type;
    config_eid_info.process_tag = msgtype_eid_data.p_info.process_tag;
    config_eid_info.mode = MCTP_MSG_EID_MATCH_TYPE;
    if (msgtype_eid_data.msg_type == MCTP_CONTROL) {
        config_eid_info.eid = DEFAULT_EID_VAL;
    } else {
        config_eid_info.eid = msgtype_eid_data.eid;
    }

    ret = mctp_config_table(mctp_dev, &config_eid_info);
    if (ret) {
        LOG(LOG_ERROR, "config eid table fail");
    }

    return ret;
}

s32 mctp_cmd_read_config_info(void *dev, unsigned long arg)
{
    mctp_msgtype_table_s *msgtype_table = NULL;
    mctp_msgtype_table_s *tmp_node = NULL;
    query_config_info_s query_info = {0};
    mctp_device_s *mctp_dev = dev;
    unsigned long flags = 0;
    int ret = 0;

    query_info.count = 0;

    spin_lock_irqsave(&mctp_dev->config_info.lock, flags);

    list_for_each_entry_safe(msgtype_table, tmp_node, &mctp_dev->config_info.config_list, msg_type_list) {
        if (query_info.count >= MCTP_MAX_QUERY_NUM) {
            LOG(LOG_ERROR, "the number of configed nodes is larger than or equal to MAX(%u)", MCTP_MAX_QUERY_NUM);
            goto exit;
        }

        query_info.config_info[query_info.count].pid = (unsigned int)msgtype_table->pid;
        query_info.config_info[query_info.count].process_tag = msgtype_table->process_tag;
        query_info.config_info[query_info.count].msg_type = msgtype_table->msg_data.msg_type;
        query_info.config_info[query_info.count].eid = msgtype_table->msg_data.eid;
        query_info.config_info[query_info.count].queue_cnt = msgtype_table->count;
        query_info.count++;
    }

exit:
    spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);

    if (copy_to_user((void*)(uintptr_t)arg, &query_info, sizeof(query_config_info_s))) {
        LOG(LOG_ERROR, "Copy file to user fail!!!");
        ret = -EFAULT;
    }

    return ret;
}

void mctp_delete_config_list(void *dev)
{
    mctp_msgtype_table_s *msgtype_table = NULL;
    mctp_msgtype_table_s *tmp_node = NULL;
    mctp_device_s *mctp_dev = dev;
    unsigned long flags = 0;

    spin_lock_irqsave(&mctp_dev->config_info.lock, flags);
    list_for_each_entry_safe(msgtype_table, tmp_node, &mctp_dev->config_info.config_list, msg_type_list) {
        list_del(&msgtype_table->msg_type_list);
        kfree(msgtype_table);
    }
    spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);
}