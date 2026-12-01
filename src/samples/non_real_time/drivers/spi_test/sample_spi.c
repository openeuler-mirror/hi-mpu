/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>

#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

#include "securec.h"

#define ARGV_MODE_INDEX 1
#define ARGV_RW_MODE_INDEX 2
#define ARGV_BITS_PER_WORD_INDEX 3
#define ARGV_DATA_START_INDEX 4

#define HEXADECIMAL 16
#define DECIMAL 10
#define MAX_MODE 3

#define SPI_SPEED 11520
#define FRAME_LENGTH_8_BIT 8
#define FRAME_LENGTH_16_BIT 16
#define FRAME_LENGTH_32_BIT 32

// 解析命令行参数
static int parse_arguments(size_t argc, char *argv[], long *mode,
                           char **rw_mode, long *bits_per_word, size_t *data_count)
{
    if (argc < ARGV_DATA_START_INDEX + 1) {
        fprintf(stderr, "Usage: %s <mode> <read|write> <bits_per_word> <data1> <data2> ...\n", argv[0]);
        return -1;
    }

    // 解析模式
    *mode = strtol(argv[ARGV_MODE_INDEX], NULL, DECIMAL);
    if (*mode > MAX_MODE) {
        fprintf(stderr, "Invalid mode: %d. It should be 0, 1, 2, or 3.\n", *mode);
        return -1;
    }

    // 解析读写模式
    *rw_mode = argv[ARGV_RW_MODE_INDEX];
    if (*rw_mode == NULL || (strcmp(*rw_mode, "read") != 0 && strcmp(*rw_mode, "write") != 0)) {
        fprintf(stderr, "Invalid rw_mode. Use 'read' or 'write'.\n");
        return -1;
    }

    // 解析 bits_per_word
    *bits_per_word = strtol(argv[ARGV_BITS_PER_WORD_INDEX], NULL, DECIMAL);
    if (*bits_per_word != FRAME_LENGTH_8_BIT &&
        *bits_per_word != FRAME_LENGTH_16_BIT &&
        *bits_per_word != FRAME_LENGTH_32_BIT) {
        fprintf(stderr, "Invalid bits_per_word: %d. It should be 8, 16, or 32.\n", *bits_per_word);
        return -1;
    }

    // 计算数据项数
    *data_count = argc - ARGV_DATA_START_INDEX;
    return 0;
}

// 将输入数据转换为二进制数据
static void convert_data(char *argv[], size_t data_count, int bits_per_word, uint8_t *tx)
{
    for (size_t i = 0; i < data_count; i++) {
        long value = strtol(argv[i], NULL, HEXADECIMAL);
        if (bits_per_word == FRAME_LENGTH_8_BIT) {
            tx[i] = (uint8_t)value;
        } else if (bits_per_word == FRAME_LENGTH_16_BIT) {
            *((uint16_t *)(&tx[i * 2])) = (uint16_t)value;  // 16位数据，2个字节
        } else if (bits_per_word == FRAME_LENGTH_32_BIT) {
            *((uint32_t *)(&tx[i * 4])) = (uint32_t)value; // 32位数据，4个字节
        }
    }
}

// 打印发送数据
static void print_tx_data(const uint8_t *tx, size_t data_count, int bits_per_word)
{
    if (tx == NULL) {
        printf("ERROR: TX data pointer is NULL\n");
        return;
    }

    printf("TX data: ");
    for (size_t i = 0; i < data_count; i++) {
        if (bits_per_word == FRAME_LENGTH_8_BIT) {
            printf("%02x ", tx[i]);
        } else if (bits_per_word == FRAME_LENGTH_16_BIT) {
            printf("%04x ", *((uint16_t *)(&tx[i * 2])));  // 16位数据，2个字节
        } else if (bits_per_word == FRAME_LENGTH_32_BIT) {
            printf("%08x ", *((uint32_t *)(&tx[i * 4])));  // 32位数据，4个字节
        }
    }
    printf("\n");
}

// 执行 SPI 传输
static int spi_transfer(int fd, const uint8_t *tx, uint8_t *rx, size_t len, int bits_per_word, const char *rw_mode)
{
    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)(uintptr_t)(void *)tx,
        .len = len,
        .speed_hz = SPI_SPEED,
        .bits_per_word = bits_per_word,
    };

    if (strcmp(rw_mode, "write") == 0) {
        tr.rx_buf = 0;
    } else if (strcmp(rw_mode, "read") == 0) {
        tr.rx_buf = (unsigned long)(uintptr_t)(void *)rx;
    }

    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 1) {
        perror("ioctl failed");
        return -1;
    }
    return 0;
}

// 打印接收数据
static void print_rx_data(const uint8_t *rx, size_t data_count, int bits_per_word)
{
    if (rx == NULL) {
        printf("Error: rx pointer is NULL, invalid operation.\n");
        return;
    }

    printf("Received: ");
    for (size_t i = 0; i < data_count; i++) {
        if (bits_per_word == FRAME_LENGTH_8_BIT) {
            printf("%02x ", rx[i]);
        } else if (bits_per_word == FRAME_LENGTH_16_BIT) {
            printf("%04x ", *((uint16_t *)(&rx[i * 2])));  // 16位数据，2个字节
        } else if (bits_per_word == FRAME_LENGTH_32_BIT) {
            printf("%08x ", *((uint32_t *)(&rx[i * 4])));  // 32位数据，4个字节
        }
    }
    printf("\n");
}

static int tx_rx_array_init(uint8_t **tx, uint8_t **rx, size_t buf_len)
{
    *tx = (uint8_t *)malloc(buf_len);
    if (*tx == NULL) {
        printf("Memory allocation failed for tx");
        return -1;
    }

    *rx = (uint8_t *)malloc(buf_len);
    if (*rx == NULL) {
        printf("Memory allocation failed for rx");
        return -1;
    }
    if (memset_s(*rx, buf_len, 0, buf_len) != 0) {
        printf("Initialization failed for rx");
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    long mode;
    char *rw_mode = NULL;
    size_t bits_per_word, data_count;
    uint8_t *tx, *rx;
    int fd = -1;

    if (parse_arguments(argc, argv, &mode, &rw_mode, &bits_per_word, &data_count) != 0) {
        return -1;
    }

    size_t data_size = bits_per_word / 8;
    size_t buf_len = data_count * data_size;
    if (tx_rx_array_init(&tx, &rx, buf_len) != 0) {
        goto cleanup;
    }

    convert_data(argv + ARGV_DATA_START_INDEX, data_count, bits_per_word, tx);
    print_tx_data(tx, data_count, bits_per_word);

    fd = open("/dev/spidev0.0", O_RDWR);
    if (fd < 0) {
        printf("Failed to open device");
        goto cleanup;
    }

    if (ioctl(fd, SPI_IOC_WR_MODE, &mode) < 0) {
        printf("Failed to set SPI mode");
        goto cleanup;
    }
    if (spi_transfer(fd, tx, rx, data_count * data_size, bits_per_word, rw_mode) != 0) {
        goto cleanup;
    }

    if (strcmp(rw_mode, "read") == 0) {
        print_rx_data(rx, data_count, bits_per_word);
    }

cleanup:
    if (fd >= 0) {
        close(fd);
    }
    if (rx != NULL) {
        free(rx);
    }
    if (tx != NULL) {
        free(tx);
    }
    return 0;
}