/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "../../../../platform/securec/include/securec.h"

#define SEC_MODULE_COPROCESSOR_DEVNAME   "/dev/sec_coprocessor_module"

#define SEC_MODULE_IOC_MAGIC            's'
#define SEC_MODULE_COPROCESSOR_CMD_TX_RX _IOWR(SEC_MODULE_IOC_MAGIC, 0x02, int)

#define SM4_KEY_SIZE            0x10
#define SM4_IV_SIZE             0xc
#define SM4_TAG_SIZE            0x10
#define SM4_PRESET_AAD_SIZE     0x8
#define SM4_PRESET_DATA_SIZE    0x40
#define SM4_PRESET_PLAIN_SIZE   (SM4_PRESET_AAD_SIZE + SM4_PRESET_DATA_SIZE)

#define BUF_SIZE            4096

#define SM2_KEY_SIZE            0x40
#define SM2_SIGN_SIZE           0x40
#define SM2_PRESET_SIZE         0x28

#define SM3_PRESET_SIZE         0x20

#define CMD_NUM3 3
#define CMD_NUM2 2

#define ARGU_MAXNUM 5
#define ARGU_FOUR 4
#define ARGU_THREE 3
#define ARGU_TWO 2

#define OFFSET 0x20

#define HASH_SIZE 32

#define USLEEP_TIME             15000000

static int g_sec_fd;
static unsigned char g_buf_out[BUF_SIZE] = {0};
static unsigned char g_buf_in[BUF_SIZE] = {0};

static unsigned int err_code_size = 4;
static unsigned short g_crc_code;

typedef unsigned short u16; /* unsigned short */

typedef unsigned char u8; /* unsigned char */

typedef struct sec_module_cmd_s {
    unsigned char *s_buff;  /* 发送命令的缓存区 */
    unsigned int  s_len;    /* 发送命令的缓存区大小 */
    unsigned char *r_buff;  /* 接收命令的缓存区 */
    unsigned int  r_len;    /* 接收命令的缓存区大小 */
} SEC_MODULE_CMD_S;

typedef struct {
    unsigned short cmd;
    unsigned short subcmd;
    unsigned int msg_addr;
    unsigned int msg_len;
    unsigned int key_addr;
    unsigned int sign_addr;
    unsigned int msg_offset;
    unsigned short crc_code;
} __attribute__((packed)) coremsg_sac_calc_sm2_req_s;

typedef struct {
    unsigned short cmd;
    unsigned short subcmd;
    unsigned int msg_addr;
    unsigned int msg_len;
    unsigned int result_addr;
    unsigned short crc_code;
} __attribute__((packed)) coremsg_sac_calc_sm3_req_s;

typedef struct {
    unsigned short cmd;
    unsigned short subcmd;
    unsigned int msg_addr;
    unsigned int msg_len;
    unsigned int aad_len;
    unsigned int key_addr;
    unsigned int iv_addr;
    unsigned int tag_addr;
    unsigned int result_addr;
    unsigned int result_len;
    unsigned short crc_code;
} __attribute__((packed)) coremsg_sac_calc_sm4_req_s;

typedef struct {
    unsigned char key[SM2_KEY_SIZE];
    unsigned char sign[SM2_SIGN_SIZE];
    unsigned char msg[SM2_PRESET_SIZE];
} sm2_msg;

static unsigned char g_verify_sm2_msg[SM2_PRESET_SIZE] = {
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef,
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef,
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef,
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef,
    0x12, 0x34, 0x56, 0x78, 0x90, 0xab, 0xcd, 0xef
};
static unsigned char g_verify_sm2_key[SM2_KEY_SIZE] = {
    0x96, 0x88, 0x6f, 0xa1, 0xf2, 0xb4, 0x40, 0x6d,
    0x11, 0x60, 0x24, 0xf7, 0x4d, 0x0b, 0x32, 0xfa,
    0x97, 0xa9, 0x97, 0x3e, 0x61, 0xbb, 0x87, 0x9a,
    0x9e, 0xdd, 0x25, 0x1c, 0x50, 0x99, 0x3e, 0x95,
    0xde, 0xe3, 0xf7, 0x23, 0xae, 0x71, 0x02, 0x21,
    0xbb, 0x29, 0x13, 0xba, 0x5e, 0xd4, 0xe3, 0x24,
    0x85, 0x50, 0x2e, 0x6f, 0x78, 0x24, 0xa9, 0x75,
    0x66, 0x66, 0xe7, 0x50, 0x22, 0x38, 0xfb, 0xaf
};
static unsigned char g_verify_sm2_signature[SM2_SIGN_SIZE] = {
    0x7b, 0xce, 0x8d, 0x3a, 0x0a, 0x98, 0x4f, 0x95,
    0x98, 0xbe, 0x3b, 0x86, 0x88, 0x7a, 0xca, 0x23,
    0x64, 0x2a, 0xce, 0x55, 0x12, 0x2d, 0x52, 0xd9,
    0x7c, 0xde, 0x1b, 0x86, 0xec, 0x5f, 0x85, 0xd1,
    0x1c, 0xa9, 0x5a, 0x7b, 0x7d, 0xd3, 0x68, 0x7a,
    0x91, 0x4e, 0x4d, 0x5c, 0x4f, 0x52, 0x8a, 0xeb,
    0x36, 0xda, 0xa5, 0x72, 0x02, 0xa8, 0x12, 0xa8,
    0xe1, 0xc6, 0x82, 0x59, 0xf5, 0x9a, 0xd8, 0x4a
};

static unsigned char g_mac_sm3_message[SM3_PRESET_SIZE] = {
    0x1b, 0x06, 0xde, 0x5d, 0xa7, 0x16, 0xe7, 0x20,
    0x4d, 0xfa, 0xd8, 0xed, 0x6c, 0x17, 0xe1, 0xb1,
    0xaf, 0xf8, 0x63, 0x88, 0xe8, 0x88, 0x2e, 0x50,
    0xfc, 0xc7, 0xe6, 0xe5, 0x41, 0xc0, 0x11, 0xcf,
};
static unsigned char g_mac_sm3_mac[SM3_PRESET_SIZE] = {
    0x31, 0xe8, 0x54, 0x04, 0xc5, 0xa3, 0x83, 0xf5,
    0xbc, 0x5e, 0xc0, 0x9a, 0x4b, 0x2f, 0xfa, 0xb4,
    0xc4, 0x7c, 0xd0, 0xa6, 0xc3, 0x71, 0x22, 0x69,
    0x32, 0xd4, 0x93, 0x00, 0xcd, 0x8f, 0x2b, 0x84
};

static unsigned char g_cipher_sm4_gcm_data[SM4_PRESET_PLAIN_SIZE] = {
    0xef, 0x3b, 0x63, 0xb5, 0x35, 0xf9, 0x3e, 0xb9,
    0xa6, 0xef, 0x4b, 0x23, 0xc9, 0x95, 0x5e, 0x8f,
    0x78, 0xa1, 0x4a, 0x54, 0x83, 0xb4, 0x33, 0xf0,
    0xdd, 0x92, 0xba, 0xaa, 0x87, 0xa2, 0x1c, 0x84,
    0x0d, 0xa3, 0x93, 0x8f, 0x6d, 0x64, 0x01, 0x89,
    0x26, 0xd0, 0xec, 0xc8, 0x19, 0x76, 0x0f, 0xa0,
    0x89, 0x1f, 0x43, 0xb7, 0xd1, 0x0a, 0xca, 0xd4,
    0xe7, 0x25, 0x8a, 0xfc, 0xef, 0xef, 0xae, 0x41,
    0x0b, 0x5d, 0x0c, 0xd2, 0x93, 0x59, 0xc7, 0x57
};
static unsigned char g_cipher_sm4_gcm_key[SM4_KEY_SIZE] = {
    0x06, 0xc8, 0xee, 0x87, 0xa9, 0xda, 0x8e, 0x3d,
    0xcf, 0xa3, 0xd2, 0xa8, 0xd3, 0x9c, 0xce, 0xa0
};
static unsigned char g_cipher_sm4_gcm_iv[SM4_IV_SIZE] = {
    0xcd, 0xd6, 0x1c, 0x78, 0xf6, 0xd5, 0x5a, 0xb0,
    0x78, 0xed, 0x15, 0x67
};
static unsigned char g_cipher_sm4_gcm_tag[SM4_TAG_SIZE] = {
    0x72, 0xdd, 0x41, 0x2a, 0x48, 0x42, 0x39, 0x08,
    0x47, 0x6b, 0x59, 0xa7, 0xde, 0x22, 0x93, 0x9c
};

static unsigned char g_cipher_sm4_gcm_cipher[SM4_PRESET_PLAIN_SIZE] = {
    0xef, 0x3b, 0x63, 0xb5, 0x35, 0xf9, 0x3e, 0xb9,
    0x30, 0x72, 0xea, 0x76, 0x6f, 0x2c, 0x5e, 0x71,
    0x92, 0x8d, 0x39, 0xfb, 0x75, 0x92, 0x79, 0x16,
    0xc9, 0x14, 0x5a, 0x12, 0x2a, 0xaa, 0x3f, 0x67,
    0x7c, 0xc7, 0x58, 0xdc, 0xa2, 0x22, 0x33, 0x69,
    0x8c, 0x3a, 0x5d, 0xc2, 0x3e, 0xb6, 0x5e, 0x8e,
    0x1b, 0xe4, 0xe7, 0xfa, 0xd6, 0x4c, 0xc6, 0x96,
    0x59, 0xa4, 0xcb, 0xe6, 0x2b, 0x2b, 0x47, 0xbf,
    0x86, 0x41, 0x74, 0xb8, 0x74, 0xb3, 0xd5, 0x6f
};

/* Table of CRC constants - implements x^16+x^12+x^5+1 */
static const u8 g_crc_table_lo[256] = { /* 256 for array size */
    0x0,  0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x81, 0x91, 0xA1, 0xB1, 0xC1, 0xD1, 0xE1, 0xF1,
    0x12,  0x2, 0x32, 0x22, 0x52, 0x42, 0x72, 0x62, 0x93, 0x83, 0xB3, 0xA3, 0xD3, 0xC3, 0xF3, 0xE3,
    0x24, 0x34,  0x4, 0x14, 0x64, 0x74, 0x44, 0x54, 0xA5, 0xB5, 0x85, 0x95, 0xE5, 0xF5, 0xC5, 0xD5,
    0x36, 0x26, 0x16,  0x6, 0x76, 0x66, 0x56, 0x46, 0xB7, 0xA7, 0x97, 0x87, 0xF7, 0xE7, 0xD7, 0xC7,
    0x48, 0x58, 0x68, 0x78,  0x8, 0x18, 0x28, 0x38, 0xC9, 0xD9, 0xE9, 0xF9, 0x89, 0x99, 0xA9, 0xB9,
    0x5A, 0x4A, 0x7A, 0x6A, 0x1A,  0xA, 0x3A, 0x2A, 0xDB, 0xCB, 0xFB, 0xEB, 0x9B, 0x8B, 0xBB, 0xAB,
    0x6C, 0x7C, 0x4C, 0x5C, 0x2C, 0x3C,  0xC, 0x1C, 0xED, 0xFD, 0xCD, 0xDD, 0xAD, 0xBD, 0x8D, 0x9D,
    0x7E, 0x6E, 0x5E, 0x4E, 0x3E, 0x2E, 0x1E,  0xE, 0xFF, 0xEF, 0xDF, 0xCF, 0xBF, 0xAF, 0x9F, 0x8F,
    0x91, 0x81, 0xB1, 0xA1, 0xD1, 0xC1, 0xF1, 0xE1, 0x10,  0x0, 0x30, 0x20, 0x50, 0x40, 0x70, 0x60,
    0x83, 0x93, 0xA3, 0xB3, 0xC3, 0xD3, 0xE3, 0xF3,  0x2, 0x12, 0x22, 0x32, 0x42, 0x52, 0x62, 0x72,
    0xB5, 0xA5, 0x95, 0x85, 0xF5, 0xE5, 0xD5, 0xC5, 0x34, 0x24, 0x14,  0x4, 0x74, 0x64, 0x54, 0x44,
    0xA7, 0xB7, 0x87, 0x97, 0xE7, 0xF7, 0xC7, 0xD7, 0x26, 0x36,  0x6, 0x16, 0x66, 0x76, 0x46, 0x56,
    0xD9, 0xC9, 0xF9, 0xE9, 0x99, 0x89, 0xB9, 0xA9, 0x58, 0x48, 0x78, 0x68, 0x18,  0x8, 0x38, 0x28,
    0xCB, 0xDB, 0xEB, 0xFB, 0x8B, 0x9B, 0xAB, 0xBB, 0x4A, 0x5A, 0x6A, 0x7A,  0xA, 0x1A, 0x2A, 0x3A,
    0xFD, 0xED, 0xDD, 0xCD, 0xBD, 0xAD, 0x9D, 0x8D, 0x7C, 0x6C, 0x5C, 0x4C, 0x3C, 0x2C, 0x1C,  0xC,
    0xEF, 0xFF, 0xCF, 0xDF, 0xAF, 0xBF, 0x8F, 0x9F, 0x6E, 0x7E, 0x4E, 0x5E, 0x2E, 0x3E,  0xE, 0x1E
};

static const u8 g_crc_table_hi[256] = { /* 256 for array size */
    0x0,  0x21, 0x42, 0x63, 0x84, 0xA5, 0xC6, 0xE7,  0x8, 0x29, 0x4A, 0x6B, 0x8C, 0xAD, 0xCE, 0xEF,
    0x31, 0x10, 0x73, 0x52, 0xB5, 0x94, 0xF7, 0xD6, 0x39, 0x18, 0x7B, 0x5A, 0xBD, 0x9C, 0xFF, 0xDE,
    0x62, 0x43, 0x20,  0x1, 0xE6, 0xC7, 0xA4, 0x85, 0x6A, 0x4B, 0x28,  0x9, 0xEE, 0xCF, 0xAC, 0x8D,
    0x53, 0x72, 0x11, 0x30, 0xD7, 0xF6, 0x95, 0xB4, 0x5B, 0x7A, 0x19, 0x38, 0xDF, 0xFE, 0x9D, 0xBC,
    0xC4, 0xE5, 0x86, 0xA7, 0x40, 0x61,  0x2, 0x23, 0xCC, 0xED, 0x8E, 0xAF, 0x48, 0x69,  0xA, 0x2B,
    0xF5, 0xD4, 0xB7, 0x96, 0x71, 0x50, 0x33, 0x12, 0xFD, 0xDC, 0xBF, 0x9E, 0x79, 0x58, 0x3B, 0x1A,
    0xA6, 0x87, 0xE4, 0xC5, 0x22,  0x3, 0x60, 0x41, 0xAE, 0x8F, 0xEC, 0xCD, 0x2A,  0xB, 0x68, 0x49,
    0x97, 0xB6, 0xD5, 0xF4, 0x13, 0x32, 0x51, 0x70, 0x9F, 0xBE, 0xDD, 0xFC, 0x1B, 0x3A, 0x59, 0x78,
    0x88, 0xA9, 0xCA, 0xEB,  0xC, 0x2D, 0x4E, 0x6F, 0x80, 0xA1, 0xC2, 0xE3,  0x4, 0x25, 0x46, 0x67,
    0xB9, 0x98, 0xFB, 0xDA, 0x3D, 0x1C, 0x7F, 0x5E, 0xB1, 0x90, 0xF3, 0xD2, 0x35, 0x14, 0x77, 0x56,
    0xEA, 0xCB, 0xA8, 0x89, 0x6E, 0x4F, 0x2C,  0xD, 0xE2, 0xC3, 0xA0, 0x81, 0x66, 0x47, 0x24,  0x5,
    0xDB, 0xFA, 0x99, 0xB8, 0x5F, 0x7E, 0x1D, 0x3C, 0xD3, 0xF2, 0x91, 0xB0, 0x57, 0x76, 0x15, 0x34,
    0x4C, 0x6D,  0xE, 0x2F, 0xC8, 0xE9, 0x8A, 0xAB, 0x44, 0x65,  0x6, 0x27, 0xC0, 0xE1, 0x82, 0xA3,
    0x7D, 0x5C, 0x3F, 0x1E, 0xF9, 0xD8, 0xBB, 0x9A, 0x75, 0x54, 0x37, 0x16, 0xF1, 0xD0, 0xB3, 0x92,
    0x2E,  0xF, 0x6C, 0x4D, 0xAA, 0x8B, 0xE8, 0xC9, 0x26,  0x7, 0x64, 0x45, 0xA2, 0x83, 0xE0, 0xC1,
    0x1F, 0x3E, 0x5D, 0x7C, 0x9B, 0xBA, 0xD9, 0xF8, 0x17, 0x36, 0x55, 0x74, 0x93, 0xB2, 0xD1, 0xF0
};

void dal_cal_crc16(u8 *p_data, u16 length, u16 *crc)
{
    u8 uc_crc_hi = 0xFF; /* CRC 高字节的初始化 */
    u8 uc_crc_lo = 0xFF; /* CRC 低字节的初始化 */
    u8 uc_index;        /* CRC 查找表的指针 */
    u16 len = length;

    if (p_data == NULL || crc == NULL || length == 0) {
        return;
    }

    while (len--) {
        uc_index = (u8)(uc_crc_hi ^ (*p_data++));
        /* 计算CRC */
        uc_crc_hi = (u8)(uc_crc_lo ^ g_crc_table_lo[uc_index]);
        uc_crc_lo = g_crc_table_hi[uc_index];
    }
    *crc = (u16)(uc_crc_lo | ((u16)uc_crc_hi << 8)); /* ucCRCHi占高8位 */
    return;
}

static void hex_dump(const unsigned char *buf, unsigned int len)
{
    unsigned int i;

    for (i = 0; i < len; i++) {
        /* 每16个字节换行 */
        if ((i != 0) && (i % 16 == 0)) {
                printf("\n");
        }
        printf("0x%02x ", buf[i]);
    }
    printf("\n");
}

static int data_write_to_file(char file_name[], unsigned char data[], unsigned int data_size)
{
    FILE* fp;
    int ret = 0;
    int status;

    fp = fopen(file_name, "wb");
    if (NULL == fp) {
        printf("fopen error\n");
        return -1;
    }

    if (NULL == data) {
        printf("data size is null\n");
        ret = -1;
        goto file_close;
    }

    size_t written = fwrite(data, data_size, 1, fp);
    if (written != 1) {
        printf("fwrite error\n");
        ret = -1;
    }

file_close:
    status = fclose(fp);
    if (status != 0) {
        printf("Error closing file.\n");
    }

    return ret;
}

static int sm2_test(int argc, char* argv[], int fd)
{
    SEC_MODULE_CMD_S msg_data = { 0 };
    coremsg_sac_calc_sm2_req_s req_msg  = { 0 };
    int ret;
    int err_code = -1;

    req_msg.cmd = CMD_NUM3;
    req_msg.subcmd = 0;
    req_msg.msg_offset = OFFSET;

    req_msg.msg_len = SM2_PRESET_SIZE;
    unsigned char *data = (unsigned char *)g_buf_out;
    (void)memcpy_s((unsigned char *)data, SM2_KEY_SIZE, g_verify_sm2_key, SM2_KEY_SIZE);
    (void)memcpy_s((unsigned char *)(data + 0x40), SM2_SIGN_SIZE, g_verify_sm2_signature, SM2_SIGN_SIZE);
    (void)memcpy_s((unsigned char *)(data + (0x80 + req_msg.msg_offset)), SM2_PRESET_SIZE, g_verify_sm2_msg,
        SM2_PRESET_SIZE);

    dal_cal_crc16((u8 *)&req_msg, (u16)(sizeof(coremsg_sac_calc_sm2_req_s) -  sizeof(u16)), &g_crc_code);
    req_msg.crc_code = g_crc_code;

    // 将数据填充至映射的物理内存
    ssize_t bytes = write(fd, g_buf_out, 0xa0 + req_msg.msg_len);
    if (bytes < 0) {
        printf("Write failed\n");
        return -1;
    }

    msg_data.s_len = sizeof(coremsg_sac_calc_sm2_req_s);
    msg_data.s_buff = (unsigned char *)&req_msg;
    msg_data.r_buff = (unsigned char *)g_buf_in;
    msg_data.r_len = BUF_SIZE;

    ret = ioctl(g_sec_fd, SEC_MODULE_COPROCESSOR_CMD_TX_RX, &msg_data);
    usleep(USLEEP_TIME);
    bytes = read(fd, g_buf_in, err_code_size);
    if (bytes < 0) {
        printf("timeout! please try again\n");
        return -1;
    }

    memcpy_s(&err_code, err_code_size, g_buf_in, err_code_size);

    if (err_code != 0) {
        if (ret < 0) {
            printf("timeout! please try again\n");
            return -1;
        }
        printf("sm2 verify failed\n");
    } else {
        printf("sm2 verify success\n");
    }

    ret =  err_code;

    return ret;
}

static void preset_sm3_data(coremsg_sac_calc_sm3_req_s* req_msg)
{
    printf("preset sm3 message\n");
    req_msg->msg_len = SM3_PRESET_SIZE;
    unsigned char *data = (unsigned char *)g_buf_out;
    (void)memcpy_s((unsigned char *)data, SM3_PRESET_SIZE, g_mac_sm3_message, SM3_PRESET_SIZE);

    printf("req_msg->msg_len: %d\n", req_msg->msg_len);
    if (req_msg->msg_len > 0) {
        hex_dump(g_buf_out, req_msg->msg_len);
    }
}

static void show_sm3_result(void)
{
    printf("get sm3 preset hash:\n");
    hex_dump(g_mac_sm3_mac, SM3_PRESET_SIZE);
    printf("get sm3 result hash:\n");
    hex_dump((unsigned char*)g_buf_in, SM3_PRESET_SIZE);
}

static int sm3_test(int argc, char* argv[], int fd)
{
    coremsg_sac_calc_sm3_req_s req_msg  = { 0 };
    SEC_MODULE_CMD_S msg_data = { 0 };
    int ret;
    int err_code = -1;

    req_msg.cmd = CMD_NUM3;
    req_msg.subcmd = 1;

    preset_sm3_data(&req_msg);

    dal_cal_crc16((u8 *)&req_msg, (u16)(sizeof(coremsg_sac_calc_sm3_req_s) -  sizeof(u16)), &g_crc_code);
    req_msg.crc_code = g_crc_code;

    // 将数据填充至映射的物理内存
    ssize_t bytes = write(fd, g_buf_out, req_msg.msg_len);
    if (bytes < 0) {
        printf("Write failed\n");
        return -1;
    }

    msg_data.s_len = sizeof(coremsg_sac_calc_sm3_req_s);
    msg_data.s_buff = (unsigned char *)&req_msg;
    msg_data.r_buff = (unsigned char *)g_buf_in;
    msg_data.r_len = BUF_SIZE;

    ret = ioctl(g_sec_fd, SEC_MODULE_COPROCESSOR_CMD_TX_RX, &msg_data);
    usleep(USLEEP_TIME);

    bytes = read(fd, g_buf_in, HASH_SIZE + err_code_size);
    if (bytes < 0) {
        printf("read failed");
        return -1;
    }

    memcpy_s(&err_code, err_code_size, g_buf_in + HASH_SIZE, err_code_size);

    if (err_code != 0) {
        if (ret < 0) {
            printf("timeout! please try again\n");
        } else {
            printf("sm3 exec failed!\n");
        }

        return err_code;
    }

    show_sm3_result();

    char *outputFile = argv[ARGU_FOUR];
    ret = data_write_to_file(outputFile, g_buf_in, HASH_SIZE);
    if (ret != 0) {
        printf("write outputFile(%s) fail!\n", outputFile);
        return -1;
    }

    return 0;
}

static void sm4_sac_test_preset_data(int argc, char* argv[])
{
    unsigned char *data = (unsigned char *)g_buf_out;
    (void)memcpy_s((unsigned char *)data, SM4_KEY_SIZE, g_cipher_sm4_gcm_key, SM4_KEY_SIZE);
    (void)memcpy_s((unsigned char *)(data + 0x10), SM4_IV_SIZE, g_cipher_sm4_gcm_iv, SM4_IV_SIZE);
    int ret = strcmp(argv[ARGU_TWO], "enc");
    if (!ret) {
        (void)memcpy_s(data + 0x30, SM4_PRESET_PLAIN_SIZE, g_cipher_sm4_gcm_data, SM4_PRESET_PLAIN_SIZE);
    } else {
        (void)memcpy_s((unsigned char *)(data + 0x20), SM4_TAG_SIZE, g_cipher_sm4_gcm_tag, SM4_TAG_SIZE);
        (void)memcpy_s(data + 0x30, SM4_PRESET_PLAIN_SIZE, g_cipher_sm4_gcm_cipher, SM4_PRESET_PLAIN_SIZE);
    }

    printf("sm4 req_msg:\n");
    hex_dump((unsigned char *)(data + 0x30), SM4_PRESET_PLAIN_SIZE);
}

static int handle_sm4_result(char* argv[], coremsg_sac_calc_sm4_req_s* req_msg, int ret)
{
    int err_code = 0;
    int cnt = strcmp(argv[ARGU_TWO], "enc");
    if (!cnt) {
        memcpy_s(&err_code, err_code_size, g_buf_in + (req_msg->result_len + SM4_TAG_SIZE), err_code_size);
    } else {
        memcpy_s(&err_code, err_code_size, g_buf_in + req_msg->result_len, err_code_size);
    }

    if (err_code != 0) {
        if (ret < 0) {
            printf("timeout! please try again\n");
        } else {
            printf("sm4 exec failed!\n");
        }
        
        return err_code;
    }

    if (!cnt) {
        printf("sm4 tag:\n");
        hex_dump(g_buf_in + req_msg->result_len, SM4_TAG_SIZE);
        memcpy_s(g_cipher_sm4_gcm_tag, SM4_TAG_SIZE, g_buf_in + req_msg->result_len, SM4_TAG_SIZE);
    }

    return 0;
}

static int sm4_test(int argc, char* argv[], int fd)
{
    coremsg_sac_calc_sm4_req_s req_msg  = { 0 };
    SEC_MODULE_CMD_S msg_data = { 0 };
    int ret;

    req_msg.cmd = CMD_NUM3;
    int ret2 = strcmp(argv[ARGU_TWO], "enc");
    int ret3 = strcmp(argv[ARGU_TWO], "dec");
    if (!ret2) {
        req_msg.subcmd = CMD_NUM2;
    } else if (!ret3) {
        req_msg.subcmd = CMD_NUM3;
    } else {
        printf("subcmd error \n");
        return -1;
    }

    req_msg.msg_len = SM4_PRESET_DATA_SIZE;
    req_msg.aad_len = SM4_PRESET_AAD_SIZE;
    sm4_sac_test_preset_data(argc, argv);

    req_msg.result_len = req_msg.msg_len + req_msg.aad_len;

    dal_cal_crc16((u8 *)&req_msg, (u16)(sizeof(coremsg_sac_calc_sm4_req_s) -  sizeof(u16)), &g_crc_code);
    req_msg.crc_code = g_crc_code;

    ssize_t bytes = write(fd, g_buf_out, (SM4_PRESET_PLAIN_SIZE + 0x30));
    if (bytes < 0) {
        printf("Write failed\n");
        return -1;
    }

    msg_data.s_len = sizeof(coremsg_sac_calc_sm4_req_s);
    msg_data.s_buff = (unsigned char *)&req_msg;
    msg_data.r_buff = (unsigned char *)g_buf_in;
    msg_data.r_len = BUF_SIZE;

    ret = ioctl(g_sec_fd, SEC_MODULE_COPROCESSOR_CMD_TX_RX, &msg_data);
    usleep(USLEEP_TIME);

    bytes = read(fd, g_buf_in, req_msg.result_len + SM4_TAG_SIZE + err_code_size);
    if (bytes < 0) {
        return -1;
    }

    if (handle_sm4_result(argv, &req_msg, ret) != 0) {
        return -1;
    }

    char *outputFile = argv[ARGU_FOUR];
    ret = data_write_to_file(outputFile, g_buf_in, req_msg.result_len);
    if (ret != 0) {
        printf("write outputFile(%s) fail!\n", outputFile);
        return -1;
    }

    return 0;
}

int main(int argc, char* argv[])
{
    int ret;

    if (argc < ARGU_MAXNUM) {
        printf("input argc less than 5!\n");
        return -1;
    }

    g_sec_fd = open(SEC_MODULE_COPROCESSOR_DEVNAME, O_RDWR);
    if (g_sec_fd < 0) {
        printf("Open Dev sec_module Error!\n");
        return -1;
    }

    int fd = open("/dev/sac_mem", O_RDWR);
    if (fd < 0) {
        printf("Open Dev sac_mem Error!\n");
        ret = -1;
        goto release_g_sec_fd;
    }

    int ret2 = strcmp(argv[1], "sm2");
    int ret3 = strcmp(argv[1], "sm3");
    int ret4 = strcmp(argv[1], "sm4");
    if (!ret2) {
        ret = sm2_test(argc, argv, fd);
    } else if (!ret3) {
        ret = sm3_test(argc, argv, fd);
    } else if (!ret4) {
        ret = sm4_test(argc, argv, fd);
    } else {
        printf("input cmd invalid!\n");
        ret = -1;
        goto release_all;
    }

release_all:
    close(fd);
release_g_sec_fd:
    close(g_sec_fd);
    g_sec_fd = -1;
    return ret;
}