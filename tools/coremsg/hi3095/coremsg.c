// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * a coremsg tool
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <stdint.h>
#include <time.h>
#include <sys/stat.h>
#include <strings.h>  // for explicit_bzero

/* 常量定义 */
#define SEC_MODULE_DEVNAME "/dev/sec_module"
#define SEC_MODULE_IOC_MAGIC 's'
#define SEC_MODULE_CMD_TX_RX _IOWR(SEC_MODULE_IOC_MAGIC, 0x01, int)
#define CRC_HIGH_BYTE_SHIFT 8
#define BUFF_SIZE 4096
#define MSG_CMD_A55_SEC_FW 2
#define FW_MSG_SET_UPGRADE_FLAG 0x7
#define MSG_HANDLE_SUCCESS 0
#define MSG_ERR_RPMB_RW_FAILED 0x2001
#define ARGV_COMMAND_INDEX 1  // argv[1] - 命令参数索引
#define ARGV_FLAG_VALUE_INDEX 2  // argv[2] - flag值参数索引
#define ARGV_MIN_COUNT 3  // 最小参数数量（程序名 + 命令 + flag值）
#define NANOSECONDS_PER_SECOND 1000000000  // 1秒的纳秒数
#define MIN_RESPONSE_LENGTH (sizeof(msg_user_head_s) + sizeof(u16))

/* 基本数据类型 */
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

/* CRC 表定义 - 与原始代码完全一致 */
#define CRC_TABLE_SIZE 256
static const u8 g_crc_table_lo[CRC_TABLE_SIZE] = {
    0x0,  0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x81, 0x91, 0xA1, 0xB1, 0xC1, 0xD1, 0xE1, 0xF1,
    0x12, 0x2, 0x32, 0x22, 0x52, 0x42, 0x72, 0x62, 0x93, 0x83, 0xB3, 0xA3, 0xD3, 0xC3, 0xF3, 0xE3,
    0x24, 0x34, 0x4, 0x14, 0x64, 0x74, 0x44, 0x54, 0xA5, 0xB5, 0x85, 0x95, 0xE5, 0xF5, 0xC5, 0xD5,
    0x36, 0x26, 0x16, 0x6, 0x76, 0x66, 0x56, 0x46, 0xB7, 0xA7, 0x97, 0x87, 0xF7, 0xE7, 0xD7, 0xC7,
    0x48, 0x58, 0x68, 0x78, 0x8, 0x18, 0x28, 0x38, 0xC9, 0xD9, 0xE9, 0xF9, 0x89, 0x99, 0xA9, 0xB9,
    0x5A, 0x4A, 0x7A, 0x6A, 0x1A, 0xA, 0x3A, 0x2A, 0xDB, 0xCB, 0xFB, 0xEB, 0x9B, 0x8B, 0xBB, 0xAB,
    0x6C, 0x7C, 0x4C, 0x5C, 0x2C, 0x3C, 0xC, 0x1C, 0xED, 0xFD, 0xCD, 0xDD, 0xAD, 0xBD, 0x8D, 0x9D,
    0x7E, 0x6E, 0x5E, 0x4E, 0x3E, 0x2E, 0x1E, 0xE, 0xFF, 0xEF, 0xDF, 0xCF, 0xBF, 0xAF, 0x9F, 0x8F,
    0x91, 0x81, 0xB1, 0xA1, 0xD1, 0xC1, 0xF1, 0xE1, 0x10, 0x0, 0x30, 0x20, 0x50, 0x40, 0x70, 0x60,
    0x83, 0x93, 0xA3, 0xB3, 0xC3, 0xD3, 0xE3, 0xF3, 0x2, 0x12, 0x22, 0x32, 0x42, 0x52, 0x62, 0x72,
    0xB5, 0xA5, 0x95, 0x85, 0xF5, 0xE5, 0xD5, 0xC5, 0x34, 0x24, 0x14, 0x4, 0x74, 0x64, 0x54, 0x44,
    0xA7, 0xB7, 0x87, 0x97, 0xE7, 0xF7, 0xC7, 0xD7, 0x26, 0x36, 0x6, 0x16, 0x66, 0x76, 0x46, 0x56,
    0xD9, 0xC9, 0xF9, 0xE9, 0x99, 0x89, 0xB9, 0xA9, 0x58, 0x48, 0x78, 0x68, 0x18, 0x8, 0x38, 0x28,
    0xCB, 0xDB, 0xEB, 0xFB, 0x8B, 0x9B, 0xAB, 0xBB, 0x4A, 0x5A, 0x6A, 0x7A, 0xA, 0x1A, 0x2A, 0x3A,
    0xFD, 0xED, 0xDD, 0xCD, 0xBD, 0xAD, 0x9D, 0x8D, 0x7C, 0x6C, 0x5C, 0x4C, 0x3C, 0x2C, 0x1C, 0xC,
    0xEF, 0xFF, 0xCF, 0xDF, 0xAF, 0xBF, 0x8F, 0x9F, 0x6E, 0x7E, 0x4E, 0x5E, 0x2E, 0x3E, 0xE, 0x1E
};

static const u8 g_crc_table_hi[CRC_TABLE_SIZE] = {
    0x0, 0x21, 0x42, 0x63, 0x84, 0xA5, 0xC6, 0xE7, 0x8, 0x29, 0x4A, 0x6B, 0x8C, 0xAD, 0xCE, 0xEF,
    0x31, 0x10, 0x73, 0x52, 0xB5, 0x94, 0xF7, 0xD6, 0x39, 0x18, 0x7B, 0x5A, 0xBD, 0x9C, 0xFF, 0xDE,
    0x62, 0x43, 0x20, 0x1, 0xE6, 0xC7, 0xA4, 0x85, 0x6A, 0x4B, 0x28, 0x9, 0xEE, 0xCF, 0xAC, 0x8D,
    0x53, 0x72, 0x11, 0x30, 0xD7, 0xF6, 0x95, 0xB4, 0x5B, 0x7A, 0x19, 0x38, 0xDF, 0xFE, 0x9D, 0xBC,
    0xC4, 0xE5, 0x86, 0xA7, 0x40, 0x61, 0x2, 0x23, 0xCC, 0xED, 0x8E, 0xAF, 0x48, 0x69, 0xA, 0x2B,
    0xF5, 0xD4, 0xB7, 0x96, 0x71, 0x50, 0x33, 0x12, 0xFD, 0xDC, 0xBF, 0x9E, 0x79, 0x58, 0x3B, 0x1A,
    0xA6, 0x87, 0xE4, 0xC5, 0x22, 0x3, 0x60, 0x41, 0xAE, 0x8F, 0xEC, 0xCD, 0x2A, 0xB, 0x68, 0x49,
    0x97, 0xB6, 0xD5, 0xF4, 0x13, 0x32, 0x51, 0x70, 0x9F, 0xBE, 0xDD, 0xFC, 0x1B, 0x3A, 0x59, 0x78,
    0x88, 0xA9, 0xCA, 0xEB, 0xC, 0x2D, 0x4E, 0x6F, 0x80, 0xA1, 0xC2, 0xE3, 0x4, 0x25, 0x46, 0x67,
    0xB9, 0x98, 0xFB, 0xDA, 0x3D, 0x1C, 0x7F, 0x5E, 0xB1, 0x90, 0xF3, 0xD2, 0x35, 0x14, 0x77, 0x56,
    0xEA, 0xCB, 0xA8, 0x89, 0x6E, 0x4F, 0x2C, 0xD, 0xE2, 0xC3, 0xA0, 0x81, 0x66, 0x47, 0x24, 0x5,
    0xDB, 0xFA, 0x99, 0xB8, 0x5F, 0x7E, 0x1D, 0x3C, 0xD3, 0xF2, 0x91, 0xB0, 0x57, 0x76, 0x15, 0x34,
    0x4C, 0x6D, 0xE, 0x2F, 0xC8, 0xE9, 0x8A, 0xAB, 0x44, 0x65, 0x6, 0x27, 0xC0, 0xE1, 0x82, 0xA3,
    0x7D, 0x5C, 0x3F, 0x1E, 0xF9, 0xD8, 0xBB, 0x9A, 0x75, 0x54, 0x37, 0x16, 0xF1, 0xD0, 0xB3, 0x92,
    0x2E, 0xF, 0x6C, 0x4D, 0xAA, 0x8B, 0xE8, 0xC9, 0x26, 0x7, 0x64, 0x45, 0xA2, 0x83, 0xE0, 0xC1,
    0x1F, 0x3E, 0x5D, 0x7C, 0x9B, 0xBA, 0xD9, 0xF8, 0x17, 0x36, 0x55, 0x74, 0x93, 0xB2, 0xD1, 0xF0
};

/* 消息头结构 - 与原始代码完全一致 */
typedef struct {
    unsigned char cmd;
    unsigned char sub_cmd;
    unsigned char param1;
    unsigned char param2;
} __attribute__((packed)) msg_user_head_s;

/* 合作伙伴信息结构体（按原始代码精简） */
typedef struct {
    u32 preamble;
    u32 data_len;
} __attribute__((packed)) partner_info_s;

/* 合作伙伴修复证书结构体（按原始代码精简） */
typedef struct {
    u8 dieid[20];
    u8 repair_forbid;
    u8 reserved[3];
} __attribute__((packed)) partner_repair_info_s;

typedef struct {
    partner_repair_info_s info;
    u32 sign_alg;
    u8 sign[512];
} __attribute__((packed)) partner_repair_cert_s;

/* 参数结构体 - 与原始代码一致 */
typedef struct {
    char *first_name;
    char *second_name;
    FILE *fp;
    u8 *str_cmd;
    u32 temp_len;
    partner_info_s info;
    partner_repair_cert_s rcert;
} arg_parameter;

#define ARG_SIZE (sizeof(arg_parameter))

/* 操作函数结构体 */
typedef struct {
    u32 (*before_proc)(void *msg, u32 index, arg_parameter *priv);
    s32 (*after_proc)(void *msg_in, u32 loop_flag, arg_parameter *priv);
    s32 (*prepare_proc)(arg_parameter *priv);
    void (*clean_proc)(arg_parameter *priv);
    u8 cmd;
    u8 subcmd;
} fun_ops;

/* 升级标志请求结构体 - 与原始代码完全一致 */
typedef struct {
    msg_user_head_s hd;
    unsigned short flag;
    unsigned short crc_16;
} __attribute__((packed)) sec_set_upgrade_flag_req_s;

/* SEC_MODULE_CMD_S 结构体 - 修正对齐 */
typedef struct {
    unsigned char *s_buff;
    unsigned int s_len;
    unsigned char *r_buff;
    unsigned int r_len;
} __attribute__((aligned(8))) SEC_MODULE_CMD_S;

/* 原始CRC16计算函数 - 完全一致 */
void dal_cal_crc16(u8 *pData, u16 length, u16 *crc)
{
    u8 ucCRCHi = 0xFF;
    u8 ucCRCLo = 0xFF;
    u8 ucIndex = 0;
    u16 remaining = length;

    if ((pData == NULL) || (crc == NULL) || (length == 0)) {
        printf("CRC-16: parameter error.\n");
        return;
    }

    while (remaining--) {
        ucIndex = (u8)(ucCRCHi ^ (*pData++));
        ucCRCHi = (u8)(ucCRCLo ^ g_crc_table_lo[ucIndex]);
        ucCRCLo = g_crc_table_hi[ucIndex];
    }

    *crc = (u16)(ucCRCLo | ((u16)ucCRCHi << CRC_HIGH_BYTE_SHIFT));
    return;
}

/* 前置处理函数 - 与原始代码完全一致 */
u32 dfw_upgrade_set_update_flag_before_proc(void *msg, u32 index, arg_parameter *priv)
{
    sec_set_upgrade_flag_req_s *user_data_out = (sec_set_upgrade_flag_req_s *)msg;
    user_data_out->flag = (u16)index;
    return sizeof(user_data_out->flag);
}

/* 后置处理函数 - 简化版 */
s32 dfw_upgrade_set_update_flag_after_proc(void *msg_in, u32 loop_flag, arg_parameter *priv)
{
    msg_user_head_s *header = (msg_user_head_s *)msg_in;
    u16 *resp_code = (u16 *)((u8 *)msg_in + sizeof(msg_user_head_s));
    
    if (loop_flag == 0) {
        printf("msg_type:0x%x, sub_type:0x%x\n", header->cmd, header->sub_cmd);
        printf("resp_code:0x%x\n", *resp_code);
    }
    
    /* 0x0 表示成功 */
    if (*resp_code != MSG_HANDLE_SUCCESS) {
        return -1;
    }
    return 0;
}

/* 设备初始化和参数设置 */
static s32 setup_device_and_params(s32 *fd_out, arg_parameter *priv, fun_ops op)
{
    s32 fd = open(SEC_MODULE_DEVNAME, O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        printf("Open Dev %s Error! errno=%d (%s)\n", SEC_MODULE_DEVNAME, errno, strerror(errno));
        return -1;
    }

    /* 参数初始化 - 使用安全的内存清零函数 */
    explicit_bzero(priv, sizeof(arg_parameter));
    priv->first_name = "secfw";
    priv->second_name = "upgrade";

    /* 准备过程 */
    if (op.prepare_proc) {
        s32 ret = op.prepare_proc(priv);
        if (ret == -1) {
            close(fd);
            return -1;
        }
    }

    *fd_out = fd;
    return 0;
}

/* 消息准备和发送 */
static s32 prepare_and_send_message(msg_user_head_s *hd_out, SEC_MODULE_CMD_S *msg_data,
                                    arg_parameter *priv, fun_ops op, s32 fd, u32 index,
                                    struct timespec *ts_b, struct timespec *ts_e)
{
    u32 data_len = sizeof(msg_user_head_s);
    u16 cal_crc16;

    /* 设置消息头 */
    hd_out->cmd = op.cmd;
    hd_out->sub_cmd = op.subcmd;
    hd_out->param1 = 0;
    hd_out->param2 = 0;
    
    /* 前置处理 - 添加具体数据 */
    if (op.before_proc) {
        data_len += op.before_proc(hd_out, index, priv);
    }
    
    /* 计算CRC16 */
    dal_cal_crc16((u8 *)hd_out, (u16)data_len, &cal_crc16);
    
    /* 将CRC16添加到消息末尾 */
    *((u16 *)((u8 *)hd_out + data_len)) = cal_crc16;
    data_len += sizeof(u16);
    
    /* 设置ioctl参数 */
    msg_data->s_len = data_len;
    msg_data->s_buff = (unsigned char *)hd_out;
    msg_data->r_len = BUFF_SIZE;

    /* 调用ioctl */
    clock_gettime(CLOCK_MONOTONIC, ts_b);
    s32 ret = ioctl(fd, SEC_MODULE_CMD_TX_RX, msg_data);
    clock_gettime(CLOCK_MONOTONIC, ts_e);
    
    if (ret < 0) {
        perror("ioctl SEC_MODULE_CMD_TX_RX failed");
        printf("ioctl error: errno=%d (%s), cmd=0x%08X\n",
               errno, strerror(errno), SEC_MODULE_CMD_TX_RX);
        return -1;
    }
    
    return 0;
}

/* 响应验证和处理 */
static s32 validate_response(msg_user_head_s *hd_in, SEC_MODULE_CMD_S *msg_data,
                             arg_parameter *priv, fun_ops op, u32 loop_flag)
{
    u16 cal_crc16, msg_crc16;

    /* 验证响应长度 */
    if (msg_data->r_len < MIN_RESPONSE_LENGTH) {
        printf("ERROR: Response too short! r_len=%u\n", msg_data->r_len);
        return -1;
    }
    
    /* 验证CRC */
    dal_cal_crc16((u8 *)hd_in, (u16)(msg_data->r_len - sizeof(u16)), &cal_crc16);
    msg_crc16 = *((u16 *)((u8 *)hd_in + msg_data->r_len - sizeof(u16)));
    
    if (cal_crc16 != msg_crc16) {
        printf("CRC error, cal_crc16:0x%04x, msg_crc16:0x%04x, r_len:%u\n",
               cal_crc16, msg_crc16, msg_data->r_len);
        return -1;
    }
    
    /* 后置处理 */
    priv->temp_len = msg_data->r_len - sizeof(u16);
    if (op.after_proc) {
        s32 ret = op.after_proc(hd_in, loop_flag, priv);
        if (ret == -1) {
            return -1;
        }
    }
    
    return 0;
}

/* 打印时间统计 */
static void print_time_statistics(struct timespec *ts_b, struct timespec *ts_e, u32 loop_flag)
{
    if (loop_flag == 0) {
        struct timespec ts_diff;
        ts_diff.tv_sec = ts_e->tv_sec - ts_b->tv_sec;
        ts_diff.tv_nsec = ts_e->tv_nsec - ts_b->tv_nsec;
        if (ts_diff.tv_nsec < 0) {
            ts_diff.tv_sec--;
            ts_diff.tv_nsec += NANOSECONDS_PER_SECOND;
        }
        printf("cmd time elapse:%lu s, %lu ns\n", ts_diff.tv_sec, ts_diff.tv_nsec);
    }
}

/* 核心消息发送函数 - 拆分后版本 */
s32 coremsg_send_msg(void *msg_out, void *msg_in, u32 loop_flag,
                     u32 index, fun_ops op, u32 sec_module_cmd)
{
    msg_user_head_s *hd_out = (msg_user_head_s *)msg_out;
    msg_user_head_s *hd_in = (msg_user_head_s *)msg_in;
    SEC_MODULE_CMD_S msg_data;
    struct timespec ts_b, ts_e;
    s32 fd = 0;
    s32 ret = 0;
    u8 private[ARG_SIZE] __attribute__((aligned(8)));
    arg_parameter *priv = (arg_parameter *)private;

    /* 1. 设备初始化和参数设置 */
    ret = setup_device_and_params(&fd, priv, op);
    if (ret < 0) {
        return -1;
    }

    do {
        /* 2. 消息准备和发送 */
        msg_data.r_buff = (unsigned char *)hd_in;  // 设置接收缓冲区
        ret = prepare_and_send_message(hd_out, &msg_data, priv, op, fd, index, &ts_b, &ts_e);
        if (ret < 0) {
            goto exit;
        }
        
        /* 3. 响应验证和处理 */
        ret = validate_response(hd_in, &msg_data, priv, op, loop_flag);
        if (ret < 0) {
            goto exit;
        }
        
        /* 4. 打印时间统计 */
        print_time_statistics(&ts_b, &ts_e, loop_flag);
    } while (loop_flag);

exit:
    /* 5. 清理 */
    if (op.clean_proc) {
        op.clean_proc(priv);
    }
    
    close(fd);
    return ret;
}

/* 设置升级标志函数 - 与原始代码接口一致 */
s32 fw_upgrade_set_update_flag(s32 flag, u32 loop_flag)
{
    u8 buf_out[BUFF_SIZE] __attribute__((aligned(64))) = {0};
    u8 buf_in[BUFF_SIZE] __attribute__((aligned(64))) = {0};
    fun_ops fuops = {
        .before_proc = dfw_upgrade_set_update_flag_before_proc,
        .after_proc = dfw_upgrade_set_update_flag_after_proc,
        .cmd = MSG_CMD_A55_SEC_FW,          // MSG_CMD_A55_SEC_FW
        .subcmd = FW_MSG_SET_UPGRADE_FLAG   // FW_MSG_SET_UPGRADE_FLAG
    };

    return coremsg_send_msg((void *)buf_out, (void *)buf_in, loop_flag,
                           flag, fuops, SEC_MODULE_CMD_TX_RX);
}

int main(int argc, char *argv[])
{
    s32 value;
    s32 ret = 0;

    if (argc != ARGV_MIN_COUNT) {
        fprintf(stderr, "Usage: %s updFlag <flag_value>\n", argv[0]);
        fprintf(stderr, "Example: %s updFlag 0xF\n", argv[0]);
        fprintf(stderr, "\n");
        fprintf(stderr, "  updFlag      - set upgrade flag\n");
        fprintf(stderr, "  <flag_value> - upgrade flag value (hex or decimal, 0x0000-0xFFFF)\n");
        return EXIT_FAILURE;
    }

    if (strcmp(argv[ARGV_COMMAND_INDEX], "updFlag") != 0) {
        fprintf(stderr, "Error: Only 'updFlag' command is supported\n");
        return EXIT_FAILURE;
    }

    char *endptr;
    value = (s32)strtoul(argv[ARGV_FLAG_VALUE_INDEX], &endptr, 0);
    if (*endptr != '\0' || value < 0 || value > 0xFFFF) {
        fprintf(stderr, "Error: Invalid flag value '%s'\n", argv[ARGV_FLAG_VALUE_INDEX]);
        fprintf(stderr, "Flag value must be between 0x0000 and 0xFFFF\n");
        return EXIT_FAILURE;
    }

    printf("=== Setting upgrade flag to: 0x%04X ===\n", value);
    
    ret = fw_upgrade_set_update_flag(value, 0);
    if (ret != 0) {
        fprintf(stderr, "Failed to set upd flag! Error: %d\n", ret);
        return EXIT_FAILURE;
    }

    printf("\nset upd flag success!\n");
    printf("Command execute success!\n");
    printf("emmc update success, please reboot your board...\n");
    
    return EXIT_SUCCESS;
}