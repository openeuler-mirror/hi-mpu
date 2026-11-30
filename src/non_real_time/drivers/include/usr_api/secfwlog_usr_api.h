// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SECFWLOG_USR_API_H__
#define __SECFWLOG_USR_API_H__

#define DEV_SECFWLOG_NAME "secfwlog"
#define SECFWLOG_IOC_MAGIC     'l'
#define SECFWLOG_READ                _IOWR(SECFWLOG_IOC_MAGIC, 0x0, secfwlog_read_info_s)
#define SECFWLOG_ALARM               _IOW(SECFWLOG_IOC_MAGIC, 0x1, secfwlog_alarm_info_s)

#define LOG_FILE_NUM     2

typedef struct {
    char* log_buf[LOG_FILE_NUM];
    u32 log_buf_len[LOG_FILE_NUM];
    u32 log_len[LOG_FILE_NUM];
} secfwlog_read_info_s;

#define SECFWLOG_ALARM_RSVD     3
typedef struct {
    s32 efd;
    u8 enable;
    u8 rsvd[SECFWLOG_ALARM_RSVD];
} secfwlog_alarm_info_s;

#endif // __SECFWLOG_USR_API_H__