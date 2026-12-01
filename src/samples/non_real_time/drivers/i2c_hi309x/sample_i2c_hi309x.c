/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2020-2023. All rights reserved.
 */

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#include "securec.h"

#define ADDR_BYTE_LENGTH 2   // 地址为2字节
#define ARG_LEN 6    // 入参数量
#define DECIMAL 10
#define HEXADECIMAL 16
#define MAX_NUM_1BIT 255
#define DEV_MAX_LEN 15

// 写数据到 设备
static int write_slave(int file, unsigned short addr, uint8_t *data, unsigned int len)
{
    int ret;
    unsigned int buf_len = len + ADDR_BYTE_LENGTH;
    uint8_t buf[buf_len];

    buf[0] = (uint8_t)(addr >> 8);   // 地址高8位字节
    buf[1] = (uint8_t)(addr & 0xFF);  // 地址低8位字节

    for (int j = 0; j < len; j++) {
        buf[ADDR_BYTE_LENGTH + j] = data[j];
    }

    if (write(file, buf, buf_len) != buf_len) {
        perror("Failed to write to slave");
        return -1;
    }

    return 0;
}

// 从 SLAVE 读取数据
static int read_slave(int file, unsigned short addr, uint8_t *data, unsigned int len)
{
    uint8_t addr_buf[ADDR_BYTE_LENGTH + 1];

    addr_buf[0] = (uint8_t)(addr >> 8);  // 地址高8位字节
    addr_buf[1] = (uint8_t)(addr & 0xFF); // 地址低8位字节

    // 向 SLAVE 发送要读取的地址（写操作）
    if (write(file, addr_buf, ADDR_BYTE_LENGTH) != ADDR_BYTE_LENGTH) {
        perror("Failed to set slave address");
        return -1;
    }

    if (read(file, data, len) != len) {
        perror("Failed to read from slave");
        return -1;
    }

    return 0;
}

// 初始化 I2C 设备
static int init_i2c_device(char *dev_path, int *file, unsigned short slave_addr)
{
    *file = open(dev_path, O_RDWR);
    if (*file < 0) {
        perror("Failed to open the i2c bus");
        return -1;
    }

    if (ioctl(*file, I2C_SLAVE, slave_addr) < 0) {
        perror("Failed to acquire bus access and/or talk to slave");
        close(*file);
        return -1;
    }

    return 0;
}

// 打印数据
static void print_data(const uint8_t *data, unsigned int len)
{
    for (int i = 0; i < len; i++) {
        printf("0x%02X ", data[i]);
        if ((i + 1) % 16 == 0 && i < len - 1) { // 16字节显示为1行
            printf("\n");
        }
    }
}

static int write_slave_data(unsigned long data_num, int file, unsigned short addr)
{
    uint8_t write_data[data_num];
    srand(time(NULL));

    for (int i = 0; i < data_num; i++) {
        write_data[i] = rand() % (MAX_NUM_1BIT + 1); // 随机产生写入数据
    }

    printf("Write data: \n");  // 打印数据
    print_data(write_data, data_num);
    printf("\n");

    // 写入数据
    if (write_slave(file, addr, write_data, data_num) != 0) {
        close(file);
        return -1;
    }

    return 0;
}

static int read_slave_data(unsigned long data_num, int file, unsigned short addr)
{
    uint8_t read_data[data_num];
    // 读取数据
    if (read_slave(file, addr, read_data, data_num) != 0) {
        close(file);
        return -1;
    }

    printf("Read data from slave: \n");
    print_data(read_data, sizeof(read_data)); // 打印读取的数据
    printf("\n");

    return 0;
}

int main(int argc, char *argv[])
{
    int file;
    char *endptr;
    int ret;

    if (argc != ARG_LEN) {
        printf("Usage: %s <length>\n", argv[0]);
        return 1;
    }

    char *dev;
    unsigned short slave_addr = strtoul(argv[1], &endptr, HEXADECIMAL);
    char *mode = argv[2];
    unsigned short dev_num = strtoul(argv[3], &endptr, DECIMAL);
    unsigned short addr = strtoul(argv[4], &endptr, HEXADECIMAL);
    unsigned long data_num = strtoul(argv[5], &endptr, DECIMAL);
    if (*endptr != '\0' || data_num == 0 || data_num > MAX_NUM_1BIT) {
        printf("Invalid length. Please provide a positive integer.\n");
        return 1;
    }

    dev = (char *)malloc(DEV_MAX_LEN * sizeof(char));
    if (dev == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    ret = snprintf_s(dev, DEV_MAX_LEN, DEV_MAX_LEN, "/dev/i2c-%u", dev_num);
    if (ret < 0 || ret < sizeof(dev)) {
        printf("Failed to create device path!\n");
        return 1;
    }

    if (init_i2c_device(dev, &file, slave_addr) < 0) {
        return -1;
    }

    if (strcmp(mode, "write") == 0) {
        write_slave_data(data_num, file, addr);
    } else if (strcmp(mode, "read") == 0) {
        read_slave_data(data_num, file, addr);
    } else {
        printf("Error attribute! Please enter a read or write attribute.\n");
    }

    free(dev);
    close(file);   // 关闭文件描述符
    return 0;
}