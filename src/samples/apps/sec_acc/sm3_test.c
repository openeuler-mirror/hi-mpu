/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "securec.h"
#include "sec_usr_api.h"

#define SM3_DIGEST_LENGTH         32  /* SM3哈希长度 */
#define MAX_MESSAGE_LENGTH        128  /* 最大消息长度 */
#define PREVIEW_BYTES             8    /* 预览字节数 */
#define MAX_DISPLAY_BYTES         16   /* 最大显示字节数 */

/* 辅助函数声明 */
static void print_hex(const char *title, const unsigned char *buf, unsigned int len);
static void print_hex_preview(const char *title, const unsigned char *buf, unsigned int len);

/* 测试函数声明 */
static void Test_Sm3_Hmac_Normal(void);
static void Test_Sm3_Hmac_TamperedMac(void);
static void Test_Sm3_Hmac_TamperedData(void);

static void Test_Sm3_Hmac_Case(void)
{
    printf("\n==== [TEST START] SM3-HMAC Case ====\n");
    Test_Sm3_Hmac_Normal();
    Test_Sm3_Hmac_TamperedMac();
    Test_Sm3_Hmac_TamperedData();
    printf("==== [TEST END] SM3-HMAC Case ====\n");
}

/* 测试场景 1：正常的签名 (Sign) 与校验 (Verify) 闭环 */
static void Test_Sm3_Hmac_Normal(void)
{
    unsigned char hmac_key[] = "MySecretHmacKey123456";
    unsigned int key_len = sizeof(hmac_key) - 1;

    const char *msg = "Hello, Secure Hardware Accelerator! Packet 1.";
    unsigned char mac_buf[SM3_DIGEST_LENGTH] = {0};

    SecInputDataS  sign_input  = { .data = (const unsigned char *)msg, .length = strlen(msg) };
    SecOutputDataS sign_output = { .buf  = mac_buf, .buf_len = SM3_DIGEST_LENGTH };

    /* 调用最新的 Sm3_Hmac_Sign 函数 */
    int ret = Sm3_Hmac_Sign(&sign_input, &sign_output);
    if (ret == 0) {
        printf("SUCCESS: Sm3_Hmac_Sign executed successfully.\n");
    } else {
        printf("ERROR: Sm3_Hmac_Sign failed, ret = %u\n", ret);
        return;
    }

    print_hex("Input (Data)", sign_input.data, sign_input.length);
    print_hex("Result1 (HMAC)", sign_output.buf, sign_output.buf_len);

    /* 正常校验调用 */
    SecOutputDataS expected_mac_ctx = { .buf = mac_buf, .buf_len = SM3_DIGEST_LENGTH };
    ret = Sm3_Hmac_Verify(&sign_input, &expected_mac_ctx);
    if (ret == 0) {
        printf("SUCCESS: Sm3_Hmac_Verify passed!\n");
    } else {
        printf("ERROR: Sm3_Hmac_Verify failed!\n");
    }
}

/* 扩展场景 1.1：篡改校验 A —— 模拟网络传输中【HMAC 签名被篡改】 */
static void Test_Sm3_Hmac_TamperedMac(void)
{
    printf("\n[Antitamper Test A] Simulating Corrupted HMAC Tag...\n");

    unsigned char mac_buf[SM3_DIGEST_LENGTH] = {0};
    unsigned char tampered_mac[SM3_DIGEST_LENGTH] = {0};

    /* 模拟正确的签名 */
    (void)memcpy_s(tampered_mac, sizeof(tampered_mac), mac_buf, sizeof(mac_buf));
    tampered_mac[0] ^= 0xFF; /* 故意通过异或操作破坏第 1 个字节 */

    SecOutputDataS tampered_mac_ctx = { .buf = tampered_mac, .buf_len = SM3_DIGEST_LENGTH };

    /* 用原本正确的原文去校验被篡改的签名 */
    const char *msg = "Hello, Secure Hardware Accelerator! Packet 1.";
    SecInputDataS sign_input = { .data = (const unsigned char *)msg, .length = strlen(msg) };

    int ret = Sm3_Hmac_Verify(&sign_input, &tampered_mac_ctx);
    if (ret != 0) {
        printf("SUCCESS: Security alert triggered! Tampered HMAC successfully detected and rejected.\n");
    } else {
        printf("WARNING: Security loophole! The system accepted a tampered HMAC tag.\n");
    }
}

/* 扩展场景 1.2：篡改校验 B —— 模拟网络传输中【业务原文数据被篡改】 */
static void Test_Sm3_Hmac_TamperedData(void)
{
    printf("\n[Antitamper Test B] Simulating Altered Business Data...\n");

    /* 拷贝一份业务数据，但故意将其中的一个字符修改掉 */
    char tampered_msg[MAX_MESSAGE_LENGTH] = {0};
    (void)strcpy_s(tampered_msg, sizeof(tampered_msg), "Hello, Secure Hardware Accelerator! Packet 1.");
    tampered_msg[0] = 'h'; /* 把开头的 'H' 变成小写 'h' */

    SecInputDataS tampered_input = { .data = (const unsigned char *)tampered_msg, .length = strlen(tampered_msg) };

    /* 用被修改过的坏原文，配合最开始生成的、绝对正确的签名重新校验 */
    unsigned char mac_buf[SM3_DIGEST_LENGTH] = {0};
    SecOutputDataS expected_mac_ctx = { .buf = mac_buf, .buf_len = SM3_DIGEST_LENGTH };

    int ret = Sm3_Hmac_Verify(&tampered_input, &expected_mac_ctx);
    if (ret != 0) {
        printf("SUCCESS: Security alert triggered! Altered business data successfully detected and rejected.\n");
    } else {
        printf("WARNING: Security loophole! The system accepted altered business data.\n");
    }
}

/* 辅助函数：格式化打印十六进制数据 */
static void print_hex(const char *title, const unsigned char *buf, unsigned int len)
{
    printf("%s: ", title);
    for (unsigned int i = 0; i < len; i++) {
        printf("%02X", buf[i]);
    }
    printf("\n");
}

/* 辅助打印函数（大包时只打印前后几个字节，避免刷屏） */
static void print_hex_preview(const char *title, const unsigned char *buf, unsigned int len)
{
    printf("%s: ", title);
    if (len <= MAX_DISPLAY_BYTES) {
        for (unsigned int i = 0; i < len; i++) {
            printf("%02X", buf[i]);
        }
    } else {
        for (unsigned int i = 0; i < PREVIEW_BYTES; i++) {
            printf("%02X", buf[i]);
        }
        printf("...[OMIT]...");
        for (unsigned int i = len - PREVIEW_BYTES; i < len; i++) {
            printf("%02X", buf[i]);
        }
    }
    printf("\n");
}

int main()
{
    Sec_Env_Init();
    Test_Sm3_Hmac_Case();
    Sec_Env_Deinit();
    return 0;
}