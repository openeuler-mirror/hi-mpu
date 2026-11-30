// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef MCTP_CONFIG_H
#define MCTP_CONFIG_H

#define MCTP_MAX_RQ_NUM          2048

#define MAX_QUEUE_COUNT          4
#define MCTP_MAX_RX_BUFF_SIZE    (MCTP_MAX_RQ_NUM * MCTP_MAX_PACKET_SIZE)

#define MCTP_MSGTYPE_NUM 7
#define DEFAULT_EID_VAL (-1)
#define DEFAULT_PROCEE_TAG_VAL   0xffffffff
#define MCTP_UPDATE_PID          1

enum {
    MCTP_MSG_MATCH_TYPE,
    MCTP_MSG_EID_MATCH_TYPE,
    INVALID_TYPE,
};

typedef struct {
    unsigned char msg_type;
    int eid;
} mctp_msg_data_s;

typedef struct {
    pid_t pid;                          // 进程id值
    unsigned int process_tag;	               // 新增字段，用于真正确认进程的唯一性
    mctp_msg_data_s msg_data;             // 对应进程所需的mctp报文
    struct list_head msg_type_list;            // 表项存放的链表
    unsigned int count;
} mctp_msgtype_table_s;

typedef struct {
    pid_t pid;
    unsigned char msg_type;
    int eid;
    unsigned int process_tag;
    unsigned int mode;
} mctp_config_info_s;

typedef struct {
    u8 buf[MCTP_MAX_RQ_NUM][MCTP_MAX_PACKET_SIZE];
    volatile u32 head;
    volatile u32 tail;
    spinlock_t queue_lock;
} mctp_int_rx_queue_s;

typedef struct {
    struct list_head config_list;
    unsigned int mode;
    mctp_int_rx_queue_s rx_queue[MAX_QUEUE_COUNT];
    process_info_s process_info[MAX_QUEUE_COUNT];
    spinlock_t lock; // 注册信息锁
} mctp_config_s;

s32 init_mctp_config(void *info);
int match_mctp_msg(const unsigned char msg_type, const int eid,
                   const mctp_msgtype_table_s *msgtype_table);
s32 mctp_cmd_config_table(void *dev, unsigned long arg);
s32 mctp_cmd_config_eid_table(void *dev, unsigned long arg);
s32 mctp_cmd_read_config_info(void *dev, unsigned long arg);
void mctp_delete_config_list(void *dev);

#endif