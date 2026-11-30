/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include "flash_data_read.h"

//  打开flash映射的设备文件
static int Open_Flash_Device(int *out_fd)
{
    int fd;

    fd = open(FLASH_DEVICE_PATH, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "Error: cannot open %s: %s\n", FLASH_DEVICE_PATH, strerror(errno));
        return FLASH_ERR_OPEN;
    }

    *out_fd = fd;

    return FLASH_OK;
}

//  读取设备文件数据
static int Read_Flash_Data(int fd, size_t file_size, FlashRawData *out)
{
    ssize_t bytes_read;
    size_t total_read;

    out->buffer = (uint8_t *)malloc(file_size); //  分配内存，用于保存读取的数据
    if (out->buffer == NULL) {
        fprintf(stderr, "Error: malloc %zu bytes failed\n", file_size);
        return FLASH_ERR_ALLOC;
    }

    total_read = 0;
    while (total_read < file_size) {
        bytes_read = read(fd, out->buffer + total_read, file_size - total_read); // 循环读取文件中的数据
        if (bytes_read < 0) {
            if (errno == EINTR) {   // 被信号中断，继续读取
                continue;
            }
            fprintf(stderr, "Error: read failed: %s\n", strerror(errno));
            free(out->buffer);
            out->buffer = NULL;
            return FLASH_ERR_READ;
        }

        if (bytes_read == 0) {
            break;
        }
        total_read += (size_t)bytes_read;   //  读取成功，更新已读取的字节数
    }

    out->size = total_read;         //  返回实际读取的字节数
    out->capacity = file_size;      //  返回分配的总容量

    return FLASH_OK;
}

int Flash_Data_Read_All(FlashRawData *out)
{
    int fd = -1;
    int ret;
    size_t file_size = FLASH_MAX_SIZE;

    if (out == NULL) {
        return FLASH_ERR_ALLOC;
    }

    out->buffer = NULL;
    out->size = 0;
    out->capacity = 0;

    ret = Open_Flash_Device(&fd);   //  打开flash映射的设备文件
    if (ret != FLASH_OK) {
        return ret;
    }

    ret = Read_Flash_Data(fd, file_size, out);  //  读取设备文件数据
    if (ret != FLASH_OK) {
        return ret;
    }

    close(fd);
    printf("[flash_reader] read %zu / %zu bytes from %s\n", out->size, out->capacity, FLASH_DEVICE_PATH);

    return FLASH_OK;
}

void Flash_Data_Malloc_Free(FlashRawData *data)
{
    if (data == NULL) {
        return;
    }

    if (data->buffer != NULL) {
        free(data->buffer);
        data->buffer = NULL;
    }

    data->size = 0;
    data->capacity = 0;
}
