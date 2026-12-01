/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#ifndef FLASH_DATA_PARSER_H
#define FLASH_DATA_PARSER_H

#include "flash_data_read.h"

// 自定义解析返回码
#define PARSE_OK                0
#define PARSE_ERR_NULL_INPUT     (-1)
#define PARSE_ERR_TOO_SMALL      (-2)
#define PARSE_ERR_LEN_MISMATCH   (-3)
#define PARSE_ERR_TRUNCATED      (-4)
#define PARSE_ERR_FIELD_OVERFLOW (-5)
#define PARSE_ERR_BAD_MAGIC      (-6)
#define PARSE_ERR_TOTAL_LEN      (-7)

// Flashdmidata —— 从 Flash 解析出的单个type字段对应宏
#define DMI_FIELD_MAX           64      //  单个type类型最大成员个数
#define DMI_STRLEN_MAX          38      //  单个字符串的限定最大长度

/**
 * @brief  解析 Flash 原始数据
 * @param  raw       Flash 原始数据
 * @param  registry  注册表数组
 * @param  count     注册表条目数
 * @return PARSE_OK 成功，负数失败
 */
int Flash_Data_Parse(const FlashRawData *raw, struct DMITypeDescriptorTable *registry, int count);

#endif