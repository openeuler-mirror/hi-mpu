/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <string.h>
#include "securec.h"
#include "sec_usr_api.h"

#define SM4_KEY_LENGTH         16  /* SM4密钥长度 */
#define SM4_IV_LENGTH          16  /* SM4初始化向量长度 */
#define SM4_BLOCK_SIZE         16  /* SM4分组大小 */
#define SM4_MAX_DATA_LENGTH    32  /* 最大测试数据长度 */
#define SM4_BUFFER_LENGTH      64  /* 缓冲区长度 */

/* 辅助函数声明 */
static void print_hex(const char *title, const unsigned char *buf, unsigned int len);
static void print_hex_preview(const char *title, const unsigned char *buf, unsigned int len);

/* 测试函数声明 */
static void Test_Sm4_Crypt_Encrypt(void);
static void Test_Sm4_Crypt_Decrypt(void);
static void Test_Sm4_Crypt_Verify(const unsigned char *plain_text, const unsigned char *decrypted_text, unsigned int data_len);

/* 全局变量声明 */
static unsigned char g_cipher_text[SM4_BUFFER_LENGTH] = {0};
static unsigned int g_data_len = 0;
static const char *g_plain_text = "Standard 32-Bytes Plaintext Data";

static void Test_Sm4_Crypt_Case(void)
{
    printf("\n==== [TEST START] SM4 Crypt Case ====\n");
    Test_Sm4_Crypt_Encrypt();
    Test_Sm4_Crypt_Decrypt();
    printf("==== [TEST END] SM4 Crypt Case ====\n");
}

/* 测试场景 1：加密流程 */
static void Test_Sm4_Crypt_Encrypt(void)
{
    /* 1. 准备标准 SM4 16字节 IV */
    unsigned char sm4_iv[SM4_IV_LENGTH] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };

    /* 3. 准备待加密明文（需保证 16 字节对齐） */
    const char *plain_text = "Standard 32-Bytes Plaintext Data";
    unsigned int data_len = strlen(plain_text);

    /* 4. 执行【加密】流程 */
    SecInputDataS  enc_input  = { .data = (const unsigned char *)plain_text, .length = data_len };
    Sm4IvInfoS     enc_iv     = { .ivin = sm4_iv, .length = SM4_IV_LENGTH };
    SecOutputDataS enc_output = { .buf  = g_cipher_text, .buf_len = SM4_BUFFER_LENGTH };

    uint32_t ret = Sm4_Crypt_Encrypt(&enc_input, &enc_iv, SM4_CBC, &enc_output);
    if (ret == 0) {
        printf("SUCCESS: SM4 Encryption successfully completed.\n");
        print_hex("Cipher Text", g_cipher_text, data_len);
    } else {
        printf("ERROR: SM4 Encryption failed, ret = %u\n", ret);
        return;
    }

    /* 保存加密结果供后续解密使用 */
    g_data_len = data_len;
    g_plain_text = plain_text;
}

/* 测试场景 2：解密流程 */
static void Test_Sm4_Crypt_Decrypt(void)
{
    /* 1. 重新初始化硬件加解密上下文句柄 */
    unsigned char sm4_iv[SM4_IV_LENGTH] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };

    unsigned char decrypted_text[SM4_BUFFER_LENGTH] = {0};

    /* 2. 执行【解密】流程 */
    SecInputDataS  dec_input  = { .data = g_cipher_text, .length = g_data_len };
    Sm4IvInfoS     dec_iv     = { .ivin = sm4_iv, .length = SM4_IV_LENGTH };
    SecOutputDataS dec_output = { .buf  = decrypted_text, .buf_len = SM4_BUFFER_LENGTH };

    uint32_t ret = Sm4_Crypt_Decrypt(&dec_input, &dec_iv, SM4_CBC, &dec_output);
    if (ret == 0) {
        printf("SUCCESS: SM4 Decryption successfully completed.\n");
        /* 确保字符串正确结尾并打印 */
        decrypted_text[g_data_len] = '\0';
        printf("Decrypted Plaintext: \"%s\"\n", decrypted_text);
    } else {
        printf("ERROR: SM4 Decryption failed, ret = %u\n", ret);
    }

    /* 3. 校验还原出来的数据与最初的数据是否绝对一致 */
    Test_Sm4_Crypt_Verify((const unsigned char *)g_plain_text, decrypted_text, g_data_len);
}

/* 测试场景 3：校验流程 */
static void Test_Sm4_Crypt_Verify(const unsigned char *plain_text, const unsigned char *decrypted_text, unsigned int data_len)
{
    if (memcmp(plain_text, decrypted_text, data_len) == 0) {
        printf("VERIFICATION PASSED: Plaintext matches decrypted text perfectly.\n");
    } else {
        printf("VERIFICATION FAILED: Decrypted text does not match the original text.\n");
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
    if (len <= SM4_BLOCK_SIZE) {
        for (unsigned int i = 0; i < len; i++) {
            printf("%02X", buf[i]);
        }
    } else {
        for (unsigned int i = 0; i < SM4_BLOCK_SIZE; i++) {
            printf("%02X", buf[i]);
        }
        printf("...[OMIT]...");
        for (unsigned int i = len - SM4_BLOCK_SIZE; i < len; i++) {
            printf("%02X", buf[i]);
        }
    }
    printf("\n");
}

int main()
{
    Sec_Env_Init();
    Test_Sm4_Crypt_Case();
    Sec_Env_Deinit();
    return 0;
}