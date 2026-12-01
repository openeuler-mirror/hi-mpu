// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * msg_scm3 user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __MSG_SCM3_USER_API_H__
#define __MSG_SCM3_USER_API_H__

#define SEC_MODULE_DEVNAME               "/dev/sec_module"
#define SEC_MODULE_COPROCESSOR_DEVNAME   "/dev/sec_coprocessor_module"
#define SEC_MODULE_SCMI_MAILBOX_DEVNAME  "/dev/sec_scmi_mailbox_module"

/* 使用标准的ioctl命令 */
#define SEC_MODULE_IOC_MAGIC            's'
#define SEC_MODULE_CMD_TX_RX            _IOWR(SEC_MODULE_IOC_MAGIC, 0x01, int)
#define SEC_MODULE_COPRO_CMD_TX_RX      _IOWR(SEC_MODULE_IOC_MAGIC, 0x02, int)
#define SEC_MODULE_COPRO_CMD_MSG_READ   _IOWR(SEC_MODULE_IOC_MAGIC, 0x03, int)
/* Slice and Reassemble Inter-Processor Communication, for over 2K message */
#define SEC_MODULE_CMD_SAR_TX_RX        _IOWR(SEC_MODULE_IOC_MAGIC, 0x04, int)

/* user add cmd type here */
typedef enum {
    MSG_CMD_A55_DICE = 1,
    MSG_CMD_A55_SEC_FW,
    MSG_CMD_A55_EFUSE,
    MSG_CMD_A55_SAR,
    MSG_CMD_A55_MAX_NUM
}MSG_TYPE_A55_E;

/* 通用消息结构 */
typedef struct {
    unsigned char cmd;
    unsigned char sub_cmd;
    unsigned char param1;
    unsigned char param2;
} msg_user_head_s;

#define MSG_USER_HEAD_LENGTH            (sizeof(msg_user_head_s))

typedef struct {
    msg_user_head_s hd;
    unsigned short resp_code;
    unsigned short crc_16;
}__attribute__((packed)) sec_common_msg_resp_s;

typedef struct tag_sec_module_cmd_s {
    unsigned char *s_buff;  /* 发送命令的缓存区 */
    unsigned int  s_len;    /* 发送命令的缓存区大小 */
    unsigned char *r_buff;  /* 接收命令的缓存区 */
    unsigned int  r_len;    /* 接收命令的缓存区大小 */
} SEC_MODULE_CMD_S;

#define SCMI_CMD_TOTAL_LENGTH 512
#define SCMI_CMD_BASE_LENGTH 16
#define SCMI_MAX_DATA_LEN (SCMI_CMD_TOTAL_LENGTH - SCMI_CMD_BASE_LENGTH)

#define MAILBOX_MAX_SLICE_NUM 2
#define MAILBOX_MAX_SLICE_DATA_SIZE 2048
/* 当前支持2048 * 2字节的切片重组核间通信(SAR：Slice and Reassemble)，
   单片(hd(4) + data_len(2) + data(2048) + rsvd(4) + crc_16(2) = 2060)字节
   当前单次核间通信最大支持2480字节，满足当前核间通信大小 */
#define MAILBOX_MAX_SAR_BUF_SIZE (MAILBOX_MAX_SLICE_NUM * MAILBOX_MAX_SLICE_DATA_SIZE)
/* req: hd(4) + data_len(2) + data(2048 * 2) + rsvd(4) + crc_16(2) = 4108 */
/* rsp: hd(4) + resp_code(2) + data_len(2) + data(2048 * 2) + rsvd(2) + crc_16(2) = 4108 */
#define MAILBOX_MAX_SAR_STRUCT_SIZE (MAILBOX_MAX_SAR_BUF_SIZE + 12)

typedef struct {
    u8 buf[SCMI_MAX_DATA_LEN];
    u32 buf_len;
} msg_scmi_comm_s;

typedef struct {
    unsigned short cmd;
    unsigned short subcmd;
    unsigned short param1;
    unsigned short param2;
} coremsg_req_s;

typedef struct {
    unsigned short cmd;
    unsigned short subcmd;
    unsigned short param1;
    unsigned short param2;
    unsigned short err_code;
    unsigned short crc;
} coremsg_resp_s;

typedef struct {
    msg_user_head_s hd;
    u16 data_len;
    u8 data[MAILBOX_MAX_SAR_BUF_SIZE]; /* 4096 byte */
    u32 rsvd; /* 预留4字节通用字段，如需扩展，可修改 */
    u16 crc_16;
} __attribute__((packed)) sec_common_sar_msg_req_s;

typedef struct {
    msg_user_head_s hd;
    u16 resp_code;
    u16 data_len;
    u8 data[MAILBOX_MAX_SAR_BUF_SIZE]; /* 4096 byte */
    u16 rsvd; /* 预留2字节通用字段，如需扩展，可修改 */
    u16 crc_16;
} __attribute__((packed)) sec_common_sar_msg_resp_s;

#endif