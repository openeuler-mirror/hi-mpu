/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#ifndef FLASH_DATA_READ_H
#define FLASH_DATA_READ_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include "write_dump_bin.h"

#define FLASH_DEVICE_PATH       "/dev/mtd3"                         // falsh路径
#define FLASH_MAX_SIZE          (4U * 1024U)                        // flash大小限制

#define FLASH_MAGIC_SIZE        4                                   // magic的大小
#define FLASH_MAGIC_VALUE       {0x5A, 0x5A, 0x5A, 0x5A}            // magic期望数值
#define FLASH_TOTAL_LEN_SIZE    2                                   // toatl len
#define FLASH_MAC_SIZE          8                                   // mac地址大小
#define FLASH_HEADER_SIZE       14                                  // magic + total len + mac

#define FLASH_ENTRY_TYPE_SIZE            1                // type的存储类型
#define FLASH_ENTRY_LEN_SIZE             1                // 存储的字节长度
#define FLASH_ENTRY_DATA_SIZE            128              // data的固定分配大小
#define FLASH_ENTRY_TOTAL_SIZE           130              // 单一type在flash中整个占据的字节数
#define FLASH_ENTRY_TOTAL_TYPE_SIZE      1040             // 8 * 130  目前type使用的总字节

#define BUF_INDEX_0             0
#define BUF_INDEX_1             1
#define BUF_INDEX_2             2
#define BUF_INDEX_3             3
#define BUF_INDEX_4             4
#define BUF_INDEX_5             5
#define BUF_INDEX_6             6
#define BUF_INDEX_7             7

// 自定义返回码
#define FLASH_OK                0
#define FLASH_ERR_OPEN         (-1)
#define FLASH_ERR_SEEK         (-2)
#define FLASH_ERR_READ         (-3)
#define FLASH_ERR_ALLOC        (-4)
#define FLASH_ERR_SIZE_ZERO    (-5)
#define FLASH_ERR_SIZE_EXCEED  (-6)

// 存储从flash中读取的数据
typedef struct {
    uint8_t *buffer;    // 读取的flash原始数据分配空间
    size_t   size;      //  字节数
    size_t   capacity;  //  保留的容积
} FlashRawData;

// 读取flash中的数据
int  Flash_Data_Read_All(FlashRawData *out);
// 释放使用FlashRawData结构体存储flash数据时申请的内存
void Flash_Data_Malloc_Free(FlashRawData *data);

#endif