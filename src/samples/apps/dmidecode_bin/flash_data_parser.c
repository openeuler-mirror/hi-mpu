/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "securec.h"
#include "write_dump_bin.h"
#include "flash_data_parser.h"

// 校验 Flash 头部 magic 值,Flash 前 4 字节必须是 0x5A5A5A5A，否则认为数据无效。
static int Validate_Flash_Data_Magic(const uint8_t *buf, size_t size)
{
    static const uint8_t expected_magic[FLASH_MAGIC_SIZE] = FLASH_MAGIC_VALUE;

    if (size < FLASH_MAGIC_SIZE) {  // 打印magic长度不满足条件的错误信息并返回错误码
        fprintf(stderr, "[parse] data too small for magic (%zu < %u)\n", size, FLASH_MAGIC_SIZE);
        return PARSE_ERR_TOO_SMALL;
    }

    if (memcmp(buf, expected_magic, FLASH_MAGIC_SIZE) != 0) {  // 头部 magic 逐个字节比较
        fprintf(stderr,
                "[parse] magic mismatch: "
                "got 0x%02X%02X%02X%02X, expected 0x5A5A5A5A\n",
                buf[BUF_INDEX_0], buf[BUF_INDEX_1], buf[BUF_INDEX_2], buf[BUF_INDEX_3]);
        return PARSE_ERR_BAD_MAGIC;
    }

    printf("[parse] magic OK: 0x5A5A5A5A\n");
    return PARSE_OK;
}

// 校验写入 Flash 的数据
static int Validate_Flash_Data(const FlashRawData *raw)
{
    int ret;

    if (raw->size < FLASH_HEADER_SIZE) { // magic + total + mac 总长度，如果flah小于14字节打印错误信息并返回错误码
        fprintf(stderr, "[parse] data too small for header (%zu < %d)\n", raw->size, FLASH_HEADER_SIZE);
        return PARSE_ERR_TOO_SMALL;
    }

    ret = Validate_Flash_Data_Magic(raw->buffer, raw->size); // 校验flash中的magic
    if (ret != PARSE_OK) {
        return ret;
    }

    return PARSE_OK;
}

// 无效字符数组，判断flash输入的数据在数组中是否命中
static inline bool Is_Dmi_Invalid_Char(char c)
{
    static const bool invalid_str[256] = {
        ['x'] = true, ['~'] = true, ['!'] = true, ['@'] = true, ['#'] = true,
        ['$'] = true, ['%'] = true, ['^'] = true, ['&'] = true, ['*'] = true,
        ['('] = true, [')'] = true, ['-'] = true, ['_'] = true, ['+'] = true,
        ['='] = true, ['`'] = true, [' '] = true, ['\''] = true, ['"'] = true,
        ['|'] = true, [';'] = true, [':'] = true, [','] = true, ['<'] = true,
        ['.'] = true, ['>'] = true, ['?'] = true, ['/'] = true,
    };

    return invalid_str[(unsigned char)c];
}

// 每个type划分好的固定128字节提取对应成员 \0 作为单个成员的结束标志
static int Extract_Dmi_Data(DMITypeDescriptorTable *desc, const uint8_t *data, uint16_t data_len)
{
    size_t offset = 0;                      // 当前处理的偏移量
    uint8_t ch = 0;                         // 当前字符
    size_t copy_len = 0;                    // 需要复制的长度
    Flashdmidata *f = NULL;                 // 当前处理的字段指针
    desc->field_count = 0;                  // 初始化字段计数器
    size_t str_len = 0;                     // 当前字段的字符串长度
    bool has_valid_char = false;            // 标记字段是否包含有效字符

    while (offset < (size_t)data_len && data[offset] != '\0') {     // 遍历数据直到结束或遇到空字符
        if (desc->field_count >= DMI_FIELD_MAX) {                   // 检查字段数量是否超过最大限制
            fprintf(stderr, "[DMI] Type %u: field overflow (max %d)\n", desc->type, DMI_FIELD_MAX);
            return PARSE_ERR_FIELD_OVERFLOW;
        }

        str_len = 0;
        has_valid_char = false;

        // 计算当前字段的长度并检查有效性
        while (offset + str_len < (size_t)data_len && (ch = data[offset + str_len]) != '\0') {
            // 如果字段包含非无效字符，则标记为有效
            if (!has_valid_char && !Is_Dmi_Invalid_Char((char)ch)) {
                has_valid_char = true;
            }
            str_len++;
        }

        if (str_len >= (size_t)DMI_STRLEN_MAX) {  // 检查字符串长度是否超过最大限制并且打印错误输入
            fprintf(stderr, "[DMI] Type %u: offset %zu, string too long (%zu > %d): %.*s\n", desc->type, offset,
                    str_len, DMI_STRLEN_MAX, (int)str_len, data + offset);
            offset += str_len + 1;
            continue;
        }

        f = &desc->fields[desc->field_count]; // 获取当前字段的存储位置

        // 计算需要复制的长度，防止缓冲区溢出
        copy_len = (str_len < sizeof(f->value) - 1) ? str_len : sizeof(f->value) - 1;

        memcpy_s(f->value, sizeof(f->value), data + offset, copy_len);
        f->value[copy_len] = '\0';
        f->flag = has_valid_char ? FLASH_FLAG_PRESENT : FLASH_FLAG_INVALID; // 设置字段标志

        desc->field_count++; // 增加字段计数
        offset += str_len + 1; // 移动到下一个字段
    }

    return PARSE_OK;
}

// 查询全局注册表中对应的type类型
static DMITypeDescriptorTable *Registry_Type_Find(DMITypeDescriptorTable *registry, int count, uint8_t type)
{
    int i;

    if (registry == NULL) {
        return NULL;
    }

    for (i = 0; i < count; i++) {     // 循环查找对应的type编号
        if (registry[i].type == type) {
            return &registry[i];
        }
    }

    return NULL;
}

// 解析单个dmidecode type类型所划分的130字节（1 + 1 + 128）
static int Parse_Single_Dmi_Entry_Data(const uint8_t *entry_buf, DMITypeDescriptorTable *registry, int count)
{
    uint8_t cur_type;
    uint8_t cur_len;
    DMITypeDescriptorTable *desc;
    int ret;

    cur_type = entry_buf[0];  // 读取 type 字段
    cur_len  = entry_buf[1];  // 读取 len 字段

    // 当前的type len 为 0 视为无效/空槽位
    if (cur_len == 0 || cur_len > FLASH_ENTRY_DATA_SIZE) {
        printf("[parse] skip invalid slot: type=%u, len=%u\n", cur_type, cur_len);
        return PARSE_OK;
    }

    // 在注册表中查询对应的条目
    desc = Registry_Type_Find(registry, count, cur_type);
    if (desc == NULL) {
        printf("[parse] skip unknown Type %u\n", cur_type);
        return PARSE_OK;
    }

    // 防护：防止重复解析覆盖 如果该 Type 已经被成功解析过（field_count > 0），跳过后续重复的
    if (desc->field_count > 0) {
        printf("[parse] skip duplicate Type %u (already parsed, fields=%d)\n", cur_type, desc->field_count);
        return PARSE_OK;
    }

    // 提取对应字段到 DMITypeDescriptorTable 结构体中存放
    ret = Extract_Dmi_Data(desc, entry_buf + FLASH_ENTRY_TYPE_SIZE + FLASH_ENTRY_LEN_SIZE, FLASH_ENTRY_DATA_SIZE);
    if (ret != PARSE_OK) {
        fprintf(stderr, "[parse] Type %u: extract failed (%d)\n", cur_type, ret);
        return ret;
    }

    printf("[parse] Type %-3u  fields=%d\n", cur_type, desc->field_count);

    return PARSE_OK;
}

// 解析flash写入的全部 type 字段数据
static int Parse_All_Dmi_Entry_Data(const uint8_t *entry_start, size_t entry_region_size,
                                    DMITypeDescriptorTable *registry, int count)
{
    size_t offset = 0;              // flash dmi data偏移量初始化为0
    size_t dmi_entry_count = 0;     // 写入的type类型条目 计数器初始化为0
    int ret;

    printf("[parse] entry region: offset=%d, size=%zu, max_entries=%zu\n", FLASH_HEADER_SIZE, entry_region_size,
           entry_region_size / FLASH_ENTRY_TOTAL_SIZE);

    while (offset + FLASH_ENTRY_TOTAL_SIZE <= entry_region_size) {      // 偏移 + 130 单个type字节小于输入的总字节开始循环
        ret = Parse_Single_Dmi_Entry_Data(entry_start + offset, registry, count);    // 单个130字节数据调用此函数进行解析
        if (ret != PARSE_OK) {
            return ret;
        }
        dmi_entry_count++;
        offset += FLASH_ENTRY_TOTAL_SIZE;
    }

    printf("[parse] done. processed %zu entries\n", dmi_entry_count);

    return PARSE_OK;
}

int Flash_Data_Parse(const FlashRawData *raw, DMITypeDescriptorTable *registry, int count)
{
    size_t dmiEntryAllSize;       // 除去mac地址的dmidecode数据长度
    int ret;

    // 参数校验
    if (raw == NULL || registry == NULL) {
        return PARSE_ERR_NULL_INPUT;
    }
    
    if (raw->buffer == NULL || raw->size == 0) {
        fprintf(stderr, "[parse] empty data\n");
        return PARSE_ERR_NULL_INPUT;
    }

   // 校验 flash data
    ret = Validate_Flash_Data(raw);
    if (ret != PARSE_OK) {
        return ret;
    }

    // 设置dmidecode数据长度
    dmiEntryAllSize = FLASH_ENTRY_TOTAL_TYPE_SIZE;

    return Parse_All_Dmi_Entry_Data(raw->buffer + FLASH_HEADER_SIZE, dmiEntryAllSize, registry, count);
}