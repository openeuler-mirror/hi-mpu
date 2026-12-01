/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/err.h>
#include <openssl/ec.h>
#include <openssl/rand.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

#define SM2_PRIVATE_KEY_PATH        "/etc/ssl/private/sm2_private.key"
#define SM2_PUBLIC_KEY_PATH         "/etc/ssl/private/sm2_public.key"
#define SM4_KEY_PATH                "/etc/ssl/private/sm4_key.bin"
#define SM4_IV_PATH                 "/etc/ssl/private/sm4_iv.bin"
#define AES_KEY_PATH                "/etc/ssl/private/aes_key.bin"
#define AES_IV_PATH                 "/etc/ssl/private/aes_iv.bin"
#define SM4_KEY_LENGTH              16
#define SM4_IV_LENGTH               16
#define AES_KEY_LENGTH              32  // AES-256
#define AES_IV_LENGTH               16
#define MAX_HEX_DISPLAY_LENGTH      32
#define DIRECTORY_PERMISSIONS       0700
#define SUCCESS                     1
#define FAILURE                     0
#define MIN_ARG_COUNT               5
#define ARG_ALGORITHM_INDEX         1
#define ARG_MODE_INDEX              2
#define ARG_INPUT_FILE_INDEX        3
#define ARG_OUTPUT_FILE_INDEX       4

static int handle_openssl_error(void)
{
    ERR_print_errors_fp(stderr);
    return FAILURE;
}

static int file_exists(const char *filename)
{
    return access(filename, F_OK) == 0;
}

static int create_directory(const char *path)
{
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        if (mkdir(path, DIRECTORY_PERMISSIONS) != 0) {
            fprintf(stderr, "无法创建目录: %s\n", path);
            return FAILURE;
        }
    }
    return SUCCESS;
}

static int save_private_key(EVP_PKEY *pkey, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "无法打开私钥文件进行写入: %s\n", filename);
        return FAILURE;
    }

    int result = PEM_write_PrivateKey(file, pkey, NULL, NULL, 0, NULL, NULL);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭私钥文件失败: %s\n", filename);
        return FAILURE;
    }

    if (result <= 0) {
        fprintf(stderr, "无法写入私钥\n");
        return FAILURE;
    }

    return SUCCESS;
}

static int save_public_key(EVP_PKEY *pkey, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "无法打开公钥文件进行写入: %s\n", filename);
        return FAILURE;
    }

    int result = PEM_write_PUBKEY(file, pkey);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭公钥文件失败: %s\n", filename);
        return FAILURE;
    }

    if (result <= 0) {
        fprintf(stderr, "无法写入公钥\n");
        return FAILURE;
    }

    return SUCCESS;
}

static int generate_sm2_keypair(EVP_PKEY **pkey)
{
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, NULL);
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_PKEY_keygen_init(ctx) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        return handle_openssl_error();
    }

    if (EVP_PKEY_CTX_set_ec_paramgen_curve_nid(ctx, NID_sm2) <= 0) {
        fprintf(stderr, "SM2曲线不可用\n");
        EVP_PKEY_CTX_free(ctx);
        return FAILURE;
    }

    if (EVP_PKEY_keygen(ctx, pkey) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        return handle_openssl_error();
    }

    EVP_PKEY_CTX_free(ctx);
    return SUCCESS;
}

static int generate_and_save_sm2_keypair(void)
{
    printf("生成新的SM2密钥对...\n");

    if (create_directory("/etc/ssl/private") != SUCCESS) {
        fprintf(stderr, "无法创建目录 /etc/ssl/private\n");
        return FAILURE;
    }

    EVP_PKEY *pkey = NULL;
    if (generate_sm2_keypair(&pkey) == FAILURE) {
        return FAILURE;
    }

    if (save_private_key(pkey, SM2_PRIVATE_KEY_PATH) == FAILURE) {
        EVP_PKEY_free(pkey);
        return FAILURE;
    }

    if (save_public_key(pkey, SM2_PUBLIC_KEY_PATH) == FAILURE) {
        EVP_PKEY_free(pkey);
        return FAILURE;
    }

    printf("SM2密钥对已生成并保存到:\n");
    printf(" 私钥: %s\n", SM2_PRIVATE_KEY_PATH);
    printf(" 公钥: %s\n", SM2_PUBLIC_KEY_PATH);

    EVP_PKEY_free(pkey);
    return SUCCESS;
}

// 创建目录
static int create_private_directory(void)
{
    if (create_directory("/etc/ssl/private") != SUCCESS) {
        fprintf(stderr, "无法创建目录 /etc/ssl/private\n");
        return FAILURE;
    }
    return SUCCESS;
}

// 生成SM4密钥
static int generate_sm4_key(unsigned char *key, int len)
{
    if (RAND_bytes(key, len) <= 0) {
        fprintf(stderr, "无法生成SM4密钥\n");
        return FAILURE;
    }
    return SUCCESS;
}

// 生成SM4 IV
static int generate_sm4_iv(unsigned char *iv, int len)
{
    if (RAND_bytes(iv, len) <= 0) {
        fprintf(stderr, "无法生成SM4 IV\n");
        return FAILURE;
    }
    return SUCCESS;
}

// 生成AES密钥
static int generate_aes_key(unsigned char *key, int len)
{
    if (RAND_bytes(key, len) <= 0) {
        fprintf(stderr, "无法生成AES密钥\n");
        return FAILURE;
    }
    return SUCCESS;
}

// 生成AES IV
static int generate_aes_iv(unsigned char *iv, int len)
{
    if (RAND_bytes(iv, len) <= 0) {
        fprintf(stderr, "无法生成AES IV\n");
        return FAILURE;
    }
    return SUCCESS;
}

// 保存密钥到文件
static int save_key_to_file(const char *file_path, const unsigned char *key, int key_len)
{
    FILE *file = fopen(file_path, "wb");
    if (file == NULL) {
        fprintf(stderr, "无法打开文件进行写入: %s\n", file_path);
        return FAILURE;
    }

    if (fwrite(key, 1, key_len, file) != (size_t)key_len) {
        fprintf(stderr, "无法写入密钥到文件: %s\n", file_path);
        fclose(file);
        return FAILURE;
    }

    if (fclose(file) != 0) {
        fprintf(stderr, "关闭文件失败: %s\n", file_path);
        return FAILURE;
    }

    return SUCCESS;
}

// 保存SM4密钥到文件
static int save_sm4_key_to_file(const char *file_path, const unsigned char *key)
{
    return save_key_to_file(file_path, key, SM4_KEY_LENGTH);
}

// 保存SM4 IV到文件
static int save_sm4_iv_to_file(const char *file_path, const unsigned char *iv)
{
    return save_key_to_file(file_path, iv, SM4_IV_LENGTH);
}

// 保存AES密钥到文件
static int save_aes_key_to_file(const char *file_path, const unsigned char *key)
{
    return save_key_to_file(file_path, key, AES_KEY_LENGTH);
}

// 保存AES IV到文件
static int save_aes_iv_to_file(const char *file_path, const unsigned char *iv)
{
    return save_key_to_file(file_path, iv, AES_IV_LENGTH);
}

static int generate_and_save_sm4_key_iv(void)
{
    printf("生成新的SM4密钥和IV...\n");

    if (create_private_directory() != SUCCESS) {
        return FAILURE;
    }

    unsigned char sm4_key[SM4_KEY_LENGTH];
    if (generate_sm4_key(sm4_key, SM4_KEY_LENGTH) != SUCCESS) {
        return FAILURE;
    }

    unsigned char sm4_iv[SM4_IV_LENGTH];
    if (generate_sm4_iv(sm4_iv, SM4_IV_LENGTH) != SUCCESS) {
        return FAILURE;
    }

    if (save_sm4_key_to_file(SM4_KEY_PATH, sm4_key) != SUCCESS) {
        return FAILURE;
    }

    if (save_sm4_iv_to_file(SM4_IV_PATH, sm4_iv) != SUCCESS) {
        return FAILURE;
    }

    printf("SM4密钥和IV已生成并保存到:\n");
    printf(" 密钥: %s\n", SM4_KEY_PATH);
    printf(" IV: %s\n", SM4_IV_PATH);
    return SUCCESS;
}

// 生成并保存AES密钥和IV
static int generate_and_save_aes_key_iv(void)
{
    printf("生成新的AES密钥和IV...\n");

    if (create_private_directory() != SUCCESS) {
        return FAILURE;
    }

    unsigned char aes_key[AES_KEY_LENGTH];
    if (generate_aes_key(aes_key, AES_KEY_LENGTH) != SUCCESS) {
        return FAILURE;
    }

    unsigned char aes_iv[AES_IV_LENGTH];
    if (generate_aes_iv(aes_iv, AES_IV_LENGTH) != SUCCESS) {
        return FAILURE;
    }

    if (save_aes_key_to_file(AES_KEY_PATH, aes_key) != SUCCESS) {
        return FAILURE;
    }

    if (save_aes_iv_to_file(AES_IV_PATH, aes_iv) != SUCCESS) {
        return FAILURE;
    }

    printf("AES密钥和IV已生成并保存到:\n");
    printf(" 密钥: %s\n", AES_KEY_PATH);
    printf(" IV: %s\n", AES_IV_PATH);
    return SUCCESS;
}

static EVP_PKEY *load_private_key(void)
{
    FILE *file = fopen(SM2_PRIVATE_KEY_PATH, "r");
    if (file == NULL) {
        fprintf(stderr, "无法打开私钥文件: %s\n", SM2_PRIVATE_KEY_PATH);
        return NULL;
    }

    EVP_PKEY *pkey = PEM_read_PrivateKey(file, NULL, NULL, NULL);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭私钥文件失败: %s\n", SM2_PRIVATE_KEY_PATH);
        if (pkey != NULL) {
            EVP_PKEY_free(pkey);
        }
        return NULL;
    }

    if (pkey == NULL) {
        fprintf(stderr, "无法读取私钥\n");
        return NULL;
    }

    return pkey;
}

static EVP_PKEY *load_public_key(void)
{
    FILE *file = fopen(SM2_PUBLIC_KEY_PATH, "r");
    if (file == NULL) {
        fprintf(stderr, "无法打开公钥文件: %s\n", SM2_PUBLIC_KEY_PATH);
        return NULL;
    }

    EVP_PKEY *pkey = PEM_read_PUBKEY(file, NULL, NULL, NULL);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭公钥文件失败: %s\n", SM2_PUBLIC_KEY_PATH);
        if (pkey != NULL) {
            EVP_PKEY_free(pkey);
        }
        return NULL;
    }

    if (pkey == NULL) {
        fprintf(stderr, "无法读取公钥\n");
        return NULL;
    }

    return pkey;
}

// 从文件加载密钥
static int load_key_from_file(const char *file_path, unsigned char *key, size_t key_len)
{
    FILE *file = fopen(file_path, "rb");
    if (file == NULL) {
        fprintf(stderr, "无法打开密钥文件: %s\n", file_path);
        return FAILURE;
    }

    size_t bytes_read = fread(key, 1, key_len, file);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭密钥文件失败: %s\n", file_path);
        return FAILURE;
    }

    if (bytes_read != key_len) {
        fprintf(stderr, "密钥文件大小不正确: %s\n", file_path);
        return FAILURE;
    }

    return SUCCESS;
}

static int load_sm4_key(unsigned char *key, size_t key_len)
{
    return load_key_from_file(SM4_KEY_PATH, key, key_len);
}

static int load_sm4_iv(unsigned char *iv, size_t iv_len)
{
    return load_key_from_file(SM4_IV_PATH, iv, iv_len);
}

// 加载AES密钥
static int load_aes_key(unsigned char *key, size_t key_len)
{
    return load_key_from_file(AES_KEY_PATH, key, key_len);
}

// 加载AES IV
static int load_aes_iv(unsigned char *iv, size_t iv_len)
{
    return load_key_from_file(AES_IV_PATH, iv, iv_len);
}

static unsigned char *read_file(const char *filename, size_t *length)
{
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "无法打开文件: %s\n", filename);
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "无法定位到文件末尾: %s\n", filename);
        fclose(file);
        return NULL;
    }

    long file_size = ftell(file);
    if (file_size < 0) {
        fprintf(stderr, "无法获取文件大小: %s\n", filename);
        fclose(file);
        return NULL;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "无法定位到文件开头: %s\n", filename);
        fclose(file);
        return NULL;
    }

    if (file_size == 0) {
        fclose(file);
        fprintf(stderr, "文件为空: %s\n", filename);
        return NULL;
    }

    unsigned char *buffer = (unsigned char *)malloc(file_size);
    if (buffer == NULL) {
        fclose(file);
        fprintf(stderr, "内存分配失败\n");
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);
    if (fclose(file) != 0) {
        fprintf(stderr, "关闭文件失败: %s\n", filename);
        free(buffer);
        return NULL;
    }

    if (bytes_read != (size_t)file_size) {
        free(buffer);
        fprintf(stderr, "文件读取不完整: %s\n", filename);
        return NULL;
    }

    *length = bytes_read;
    return buffer;
}

static int write_file(const char *filename, const unsigned char *data, size_t length)
{
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "无法打开文件进行写入: %s\n", filename);
        return FAILURE;
    }

    size_t bytes_written = fwrite(data, 1, length, file);
    if (bytes_written != length) {
        fprintf(stderr, "文件写入不完整: %s\n", filename);
        fclose(file);
        return FAILURE;
    }

    if (fclose(file) != 0) {
        fprintf(stderr, "关闭文件失败: %s\n", filename);
        return FAILURE;
    }

    return SUCCESS;
}

static int sm2_sign(EVP_PKEY *priv_key, const unsigned char *message, size_t message_len, unsigned char **signature,
    size_t *signature_len)
{
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_DigestSignInit(ctx, NULL, EVP_sm3(), NULL, priv_key) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    size_t sig_len = 0;
    if (EVP_DigestSign(ctx, NULL, &sig_len, message, message_len) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    *signature = (unsigned char *)malloc(sig_len);
    if (*signature == NULL) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    if (EVP_DigestSign(ctx, *signature, &sig_len, message, message_len) <= 0) {
        free(*signature);
        *signature = NULL;
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    *signature_len = sig_len;
    EVP_MD_CTX_free(ctx);
    return SUCCESS;
}

static int sm2_verify(EVP_PKEY *pub_key, const unsigned char *message, size_t message_len,
    const unsigned char *signature, size_t signature_len)
{
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_DigestVerifyInit(ctx, NULL, EVP_sm3(), NULL, pub_key) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    int ret = EVP_DigestVerify(ctx, signature, signature_len, message, message_len);
    EVP_MD_CTX_free(ctx);

    if (ret == 1) {
        printf("SM2签名验证成功!\n");
        return SUCCESS;
    } else if (ret == 0) {
        printf("SM2签名验证失败!\n");
        return FAILURE;
    } else {
        printf("SM2验证过程中发生错误\n");
        return FAILURE;
    }
}

static int sm3_hash(const unsigned char *message, size_t message_len, unsigned char *hash, size_t *hash_len)
{
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_DigestInit_ex(ctx, EVP_sm3(), NULL) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    if (EVP_DigestUpdate(ctx, message, message_len) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    unsigned int len = 0;
    if (EVP_DigestFinal_ex(ctx, hash, &len) <= 0) {
        EVP_MD_CTX_free(ctx);
        return FAILURE;
    }

    *hash_len = len;
    EVP_MD_CTX_free(ctx);
    return SUCCESS;
}

static int sm4_encrypt(const unsigned char *plaintext, size_t plaintext_len, const unsigned char *key,
    const unsigned char *iv, unsigned char **ciphertext, size_t *ciphertext_len)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_EncryptInit_ex(ctx, EVP_sm4_cbc(), NULL, key, iv) <= 0) {
        fprintf(stderr, "SM4 CBC模式不可用，请检查OpenSSL版本\n");
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int block_size = EVP_CIPHER_CTX_block_size(ctx);
    *ciphertext = (unsigned char *)malloc(plaintext_len + block_size);
    if (*ciphertext == NULL) {
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int len = 0;
    int ciphertext_length = 0;

    if (EVP_EncryptUpdate(ctx, *ciphertext, &len, plaintext, plaintext_len) <= 0) {
        free(*ciphertext);
        *ciphertext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    ciphertext_length = len;

    if (EVP_EncryptFinal_ex(ctx, *ciphertext + len, &len) <= 0) {
        free(*ciphertext);
        *ciphertext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    ciphertext_length += len;

    *ciphertext_len = ciphertext_length;
    EVP_CIPHER_CTX_free(ctx);
    return SUCCESS;
}

static int sm4_decrypt(const unsigned char *ciphertext, size_t ciphertext_len, const unsigned char *key,
    const unsigned char *iv, unsigned char **plaintext, size_t *plaintext_len)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_DecryptInit_ex(ctx, EVP_sm4_cbc(), NULL, key, iv) <= 0) {
        fprintf(stderr, "SM4 CBC模式不可用，请检查OpenSSL版本\n");
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    *plaintext = (unsigned char *)malloc(ciphertext_len);
    if (*plaintext == NULL) {
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int len = 0;
    int plaintext_length = 0;

    if (EVP_DecryptUpdate(ctx, *plaintext, &len, ciphertext, ciphertext_len) <= 0) {
        free(*plaintext);
        *plaintext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    plaintext_length = len;

    if (EVP_DecryptFinal_ex(ctx, *plaintext + len, &len) <= 0) {
        free(*plaintext);
        *plaintext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    plaintext_length += len;

    *plaintext_len = plaintext_length;
    EVP_CIPHER_CTX_free(ctx);
    return SUCCESS;
}

// AES加密函数
static int aes_encrypt(const unsigned char *plaintext, size_t plaintext_len, const unsigned char *key,
    const unsigned char *iv, unsigned char **ciphertext, size_t *ciphertext_len)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) <= 0) {
        fprintf(stderr, "AES CBC模式不可用\n");
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int block_size = EVP_CIPHER_CTX_block_size(ctx);
    *ciphertext = (unsigned char *)malloc(plaintext_len + block_size);
    if (*ciphertext == NULL) {
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int len = 0;
    int ciphertext_length = 0;

    if (EVP_EncryptUpdate(ctx, *ciphertext, &len, plaintext, plaintext_len) <= 0) {
        free(*ciphertext);
        *ciphertext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    ciphertext_length = len;

    if (EVP_EncryptFinal_ex(ctx, *ciphertext + len, &len) <= 0) {
        free(*ciphertext);
        *ciphertext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    ciphertext_length += len;

    *ciphertext_len = ciphertext_length;
    EVP_CIPHER_CTX_free(ctx);
    return SUCCESS;
}

// AES解密函数
static int aes_decrypt(const unsigned char *ciphertext, size_t ciphertext_len, const unsigned char *key,
    const unsigned char *iv, unsigned char **plaintext, size_t *plaintext_len)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        return handle_openssl_error();
    }

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) <= 0) {
        fprintf(stderr, "AES CBC模式不可用\n");
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    *plaintext = (unsigned char *)malloc(ciphertext_len);
    if (*plaintext == NULL) {
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }

    int len = 0;
    int plaintext_length = 0;

    if (EVP_DecryptUpdate(ctx, *plaintext, &len, ciphertext, ciphertext_len) <= 0) {
        free(*plaintext);
        *plaintext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    plaintext_length = len;

    if (EVP_DecryptFinal_ex(ctx, *plaintext + len, &len) <= 0) {
        free(*plaintext);
        *plaintext = NULL;
        EVP_CIPHER_CTX_free(ctx);
        return FAILURE;
    }
    plaintext_length += len;

    *plaintext_len = plaintext_length;
    EVP_CIPHER_CTX_free(ctx);
    return SUCCESS;
}

static void print_hex(const char *label, const unsigned char *data, size_t len)
{
    printf("%s (%zu bytes): ", label, len);
    for (size_t i = 0; i < len && i < MAX_HEX_DISPLAY_LENGTH; i++) {
        printf("%02x", data[i]);
    }
    if (len > MAX_HEX_DISPLAY_LENGTH) {
        printf("...");
    }
    printf("\n");
}

static void print_usage(const char *program_name)
{
    printf("用法:\n");
    printf(" %s sm2 sign <message_file> <signature_file>\n", program_name);
    printf(" %s sm2 verify <message_file> <signature_file>\n", program_name);
    printf(" %s sm3 hash <message_file> <hash_file>\n", program_name);
    printf(" %s sm4 enc <plaintext_file> <ciphertext_file>\n", program_name);
    printf(" %s sm4 dec <ciphertext_file> <plaintext_file>\n", program_name);
    printf(" %s aes enc <plaintext_file> <ciphertext_file>\n", program_name);
    printf(" %s aes dec <ciphertext_file> <plaintext_file>\n", program_name);
    printf("\n说明:\n");
    printf(" 如果相应的密钥文件不存在，程序会自动生成\n");
    printf(" SM2密钥保存在: %s 和 %s\n", SM2_PRIVATE_KEY_PATH, SM2_PUBLIC_KEY_PATH);
    printf(" SM4密钥和IV保存在: %s 和 %s\n", SM4_KEY_PATH, SM4_IV_PATH);
    printf(" AES密钥和IV保存在: %s 和 %s\n", AES_KEY_PATH, AES_IV_PATH);
    printf("\n注意: 需要OpenSSL 1.1.1或更高版本支持国密算法\n");
}

static int check_gm_support(void)
{
    int supported = SUCCESS;

    const EVP_MD *sm3_md = EVP_sm3();
    if (sm3_md == NULL) {
        fprintf(stderr, "警告: SM3算法不可用\n");
        supported = FAILURE;
    }

    const EVP_CIPHER *sm4_cipher = EVP_sm4_cbc();
    if (sm4_cipher == NULL) {
        fprintf(stderr, "警告: SM4算法不可用\n");
        supported = FAILURE;
    }

    return supported;
}

static int process_sm2_sign(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    if (!file_exists(SM2_PRIVATE_KEY_PATH) || !file_exists(SM2_PUBLIC_KEY_PATH)) {
        printf("未找到现有的SM2密钥对\n");
        if (generate_and_save_sm2_keypair() == FAILURE) {
            fprintf(stderr, "SM2密钥对生成失败!\n");
            return FAILURE;
        }
    } else {
        printf("使用现有的SM2密钥对\n");
    }

    EVP_PKEY *priv_key = load_private_key();
    if (priv_key == NULL) {
        fprintf(stderr, "无法加载私钥\n");
        return FAILURE;
    }

    unsigned char *signature = NULL;
    size_t signature_len = 0;

    printf("正在对消息进行SM2签名...\n");
    if (sm2_sign(priv_key, input_data, input_len, &signature, &signature_len) == FAILURE) {
        fprintf(stderr, "SM2签名失败!\n");
        EVP_PKEY_free(priv_key);
        return FAILURE;
    }

    printf("SM2签名生成成功! 签名长度: %zu 字节\n", signature_len);
    print_hex("签名", signature, signature_len);

    if (write_file(output_file, signature, signature_len) == FAILURE) {
        fprintf(stderr, "无法保存签名文件: %s\n", output_file);
        EVP_PKEY_free(priv_key);
        free(signature);
        return FAILURE;
    }

    printf("SM2签名已保存到: %s\n", output_file);

    printf("\n验证生成的SM2签名...\n");
    EVP_PKEY *pub_key = load_public_key();
    if (pub_key != NULL) {
        if (sm2_verify(pub_key, input_data, input_len, signature, signature_len) == FAILURE) {
            fprintf(stderr, "签名验证失败!\n");
        }
        EVP_PKEY_free(pub_key);
    } else {
        fprintf(stderr, "无法加载公钥进行验证\n");
    }

    EVP_PKEY_free(priv_key);
    free(signature);
    return SUCCESS;
}

static int process_sm2_verify(const unsigned char *input_data, size_t input_len, const char *signature_file)
{
    EVP_PKEY *pub_key = load_public_key();
    if (pub_key == NULL) {
        fprintf(stderr, "无法加载公钥\n");
        return FAILURE;
    }

    size_t signature_len;
    unsigned char *signature = read_file(signature_file, &signature_len);
    if (signature == NULL) {
        fprintf(stderr, "无法读取签名文件: %s\n", signature_file);
        EVP_PKEY_free(pub_key);
        return FAILURE;
    }

    printf("正在验证SM2签名...\n");
    int result = sm2_verify(pub_key, input_data, input_len, signature, signature_len);

    EVP_PKEY_free(pub_key);
    free(signature);
    return result;
}

static int process_sm3_hash(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    unsigned char hash[EVP_MAX_MD_SIZE];
    size_t hash_len = 0;

    printf("正在计算SM3哈希...\n");
    if (sm3_hash(input_data, input_len, hash, &hash_len) == FAILURE) {
        fprintf(stderr, "SM3哈希计算失败!\n");
        return FAILURE;
    }

    printf("SM3哈希计算成功! 哈希长度: %zu 字节\n", hash_len);
    print_hex("哈希", hash, hash_len);

    if (write_file(output_file, hash, hash_len) == FAILURE) {
        fprintf(stderr, "无法保存哈希文件: %s\n", output_file);
        return FAILURE;
    }

    printf("SM3哈希已保存到: %s\n", output_file);
    return SUCCESS;
}

static int process_sm4_encrypt(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    if (!file_exists(SM4_KEY_PATH) || !file_exists(SM4_IV_PATH)) {
        printf("未找到现有的SM4密钥和IV\n");
        if (generate_and_save_sm4_key_iv() == FAILURE) {
            fprintf(stderr, "SM4密钥和IV生成失败!\n");
            return FAILURE;
        }
    } else {
        printf("使用现有的SM4密钥和IV\n");
    }

    unsigned char sm4_key[SM4_KEY_LENGTH];
    unsigned char sm4_iv[SM4_IV_LENGTH];

    if (load_sm4_key(sm4_key, sizeof(sm4_key)) == FAILURE) {
        fprintf(stderr, "无法加载SM4密钥\n");
        return FAILURE;
    }

    if (load_sm4_iv(sm4_iv, sizeof(sm4_iv)) == FAILURE) {
        fprintf(stderr, "无法加载SM4 IV\n");
        return FAILURE;
    }

    unsigned char *ciphertext = NULL;
    size_t ciphertext_len = 0;

    printf("正在使用SM4加密数据...\n");
    if (sm4_encrypt(input_data, input_len, sm4_key, sm4_iv, &ciphertext, &ciphertext_len) == FAILURE) {
        fprintf(stderr, "SM4加密失败!\n");
        return FAILURE;
    }

    printf("SM4加密成功! 密文长度: %zu 字节\n", ciphertext_len);
    print_hex("密文", ciphertext, ciphertext_len);

    if (write_file(output_file, ciphertext, ciphertext_len) == FAILURE) {
        fprintf(stderr, "无法保存密文文件: %s\n", output_file);
        free(ciphertext);
        return FAILURE;
    }

    printf("SM4密文已保存到: %s\n", output_file);
    free(ciphertext);
    return SUCCESS;
}

static int process_sm4_decrypt(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    unsigned char sm4_key[SM4_KEY_LENGTH];
    unsigned char sm4_iv[SM4_IV_LENGTH];

    if (load_sm4_key(sm4_key, sizeof(sm4_key)) == FAILURE) {
        fprintf(stderr, "无法加载SM4密钥\n");
        return FAILURE;
    }

    if (load_sm4_iv(sm4_iv, sizeof(sm4_iv)) == FAILURE) {
        fprintf(stderr, "无法加载SM4 IV\n");
        return FAILURE;
    }

    unsigned char *plaintext = NULL;
    size_t plaintext_len = 0;

    printf("正在使用SM4解密数据...\n");
    if (sm4_decrypt(input_data, input_len, sm4_key, sm4_iv, &plaintext, &plaintext_len) == FAILURE) {
        fprintf(stderr, "SM4解密失败!\n");
        return FAILURE;
    }

    printf("SM4解密成功! 明文长度: %zu 字节\n", plaintext_len);
    print_hex("明文", plaintext, plaintext_len);

    if (write_file(output_file, plaintext, plaintext_len) == FAILURE) {
        fprintf(stderr, "无法保存明文文件: %s\n", output_file);
        free(plaintext);
        return FAILURE;
    }

    printf("SM4明文已保存到: %s\n", output_file);
    free(plaintext);
    return SUCCESS;
}

// AES加密处理函数
static int process_aes_encrypt(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    if (!file_exists(AES_KEY_PATH) || !file_exists(AES_IV_PATH)) {
        printf("未找到现有的AES密钥和IV\n");
        if (generate_and_save_aes_key_iv() == FAILURE) {
            fprintf(stderr, "AES密钥和IV生成失败!\n");
            return FAILURE;
        }
    } else {
        printf("使用现有的AES密钥和IV\n");
    }

    unsigned char aes_key[AES_KEY_LENGTH];
    unsigned char aes_iv[AES_IV_LENGTH];

    if (load_aes_key(aes_key, sizeof(aes_key)) == FAILURE) {
        fprintf(stderr, "无法加载AES密钥\n");
        return FAILURE;
    }

    if (load_aes_iv(aes_iv, sizeof(aes_iv)) == FAILURE) {
        fprintf(stderr, "无法加载AES IV\n");
        return FAILURE;
    }

    unsigned char *ciphertext = NULL;
    size_t ciphertext_len = 0;

    printf("正在使用AES加密数据...\n");
    if (aes_encrypt(input_data, input_len, aes_key, aes_iv, &ciphertext, &ciphertext_len) == FAILURE) {
        fprintf(stderr, "AES加密失败!\n");
        return FAILURE;
    }

    printf("AES加密成功! 密文长度: %zu 字节\n", ciphertext_len);
    print_hex("密文", ciphertext, ciphertext_len);

    if (write_file(output_file, ciphertext, ciphertext_len) == FAILURE) {
        fprintf(stderr, "无法保存密文文件: %s\n", output_file);
        free(ciphertext);
        return FAILURE;
    }

    printf("AES密文已保存到: %s\n", output_file);
    free(ciphertext);
    return SUCCESS;
}

// AES解密处理函数
static int process_aes_decrypt(const unsigned char *input_data, size_t input_len, const char *output_file)
{
    unsigned char aes_key[AES_KEY_LENGTH];
    unsigned char aes_iv[AES_IV_LENGTH];

    if (load_aes_key(aes_key, sizeof(aes_key)) == FAILURE) {
        fprintf(stderr, "无法加载AES密钥\n");
        return FAILURE;
    }

    if (load_aes_iv(aes_iv, sizeof(aes_iv)) == FAILURE) {
        fprintf(stderr, "无法加载AES IV\n");
        return FAILURE;
    }

    unsigned char *plaintext = NULL;
    size_t plaintext_len = 0;

    printf("正在使用AES解密数据...\n");
    if (aes_decrypt(input_data, input_len, aes_key, aes_iv, &plaintext, &plaintext_len) == FAILURE) {
        fprintf(stderr, "AES解密失败!\n");
        return FAILURE;
    }

    printf("AES解密成功! 明文长度: %zu 字节\n", plaintext_len);
    print_hex("明文", plaintext, plaintext_len);

    if (write_file(output_file, plaintext, plaintext_len) == FAILURE) {
        fprintf(stderr, "无法保存明文文件: %s\n", output_file);
        free(plaintext);
        return FAILURE;
    }

    printf("AES明文已保存到: %s\n", output_file);
    free(plaintext);
    return SUCCESS;
}

static void initialize_openssl()
{
    OpenSSL_add_all_algorithms();
    ERR_load_crypto_strings();
}

static int check_support_gm()
{
    if (check_gm_support() == FAILURE) {
        fprintf(stderr, "错误: 当前OpenSSL版本不支持国密算法\n");
        fprintf(stderr, "请确保使用OpenSSL 1.1.1或更高版本，并且编译时启用了国密算法支持\n");
        return FAILURE;
    }

    return SUCCESS;
}

static int execute_algorithm(const char *algorithm, const char *mode, unsigned char *input_data, size_t input_len,
    const char *output_file)
{
    int result = FAILURE;

    if (strcmp(algorithm, "sm2") == 0) {
        if (strcmp(mode, "sign") == 0) {
            result = process_sm2_sign(input_data, input_len, output_file);
        } else if (strcmp(mode, "verify") == 0) {
            result = process_sm2_verify(input_data, input_len, output_file);
        } else {
            fprintf(stderr, "无效的SM2模式: %s (支持: sign, verify)\n", mode);
        }
    } else if (strcmp(algorithm, "sm3") == 0) {
        if (strcmp(mode, "hash") == 0) {
            result = process_sm3_hash(input_data, input_len, output_file);
        } else {
            fprintf(stderr, "无效的SM3模式: %s (支持: hash)\n", mode);
        }
    } else if (strcmp(algorithm, "sm4") == 0) {
        if (strcmp(mode, "enc") == 0) {
            result = process_sm4_encrypt(input_data, input_len, output_file);
        } else if (strcmp(mode, "dec") == 0) {
            result = process_sm4_decrypt(input_data, input_len, output_file);
        } else {
            fprintf(stderr, "无效的SM4模式: %s (支持: enc, dec)\n", mode);
        }
    } else if (strcmp(algorithm, "aes") == 0) {
        if (strcmp(mode, "enc") == 0) {
            result = process_aes_encrypt(input_data, input_len, output_file);
        } else if (strcmp(mode, "dec") == 0) {
            result = process_aes_decrypt(input_data, input_len, output_file);
        } else {
            fprintf(stderr, "无效的AES模式: %s (支持: enc, dec)\n", mode);
        }
    } else {
        fprintf(stderr, "无效的算法: %s (支持: sm2, sm3, sm4, aes)\n", algorithm);
    }

    return result;
}

int main(int argc, char *argv[])
{
    if (argc < MIN_ARG_COUNT) {
        print_usage(argv[0]);
        return FAILURE;
    }

    initialize_openssl();

    if (check_support_gm() == FAILURE) {
        return FAILURE;
    }

    const char *algorithm = argv[ARG_ALGORITHM_INDEX];
    const char *mode = argv[ARG_MODE_INDEX];
    const char *input_file = argv[ARG_INPUT_FILE_INDEX];
    const char *output_file = argv[ARG_OUTPUT_FILE_INDEX];

    printf("=== 国密算法工具 (使用EVP接口) ===\n");
    printf("算法: %s, 模式: %s\n", algorithm, mode);
    printf("输入文件: %s\n", input_file);
    printf("输出文件: %s\n", output_file);

    size_t input_len;
    unsigned char *input_data = read_file(input_file, &input_len);
    if (input_data == NULL) {
        fprintf(stderr, "无法读取输入文件\n");
        return FAILURE;
    }

    int result = execute_algorithm(algorithm, mode, input_data, input_len, output_file);

    free(input_data);

    EVP_cleanup();
    ERR_free_strings();

    return (result == SUCCESS) ? 0 : 1;
}