/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <ctype.h>
#include "securec.h"
#include "write_dump_bin.h"
#include "bin_data_update.h"

// 安全获取获取 DMI 类型描述符表中的数据指针
static const Flashdmidata *Get_Desc_Data_Ptr(const DMITypeDescriptorTable *desc, int idx)
{
    if (desc == NULL || idx < 0 || idx >= desc->field_count) {
        return NULL;
    }
    return &desc->fields[idx];
}

// 字符串转数值并检查此数值是否超过限定长度
static bool Parse_Str_And_Limit_Len(const char *str, uint64_t max_val, uint64_t *out_val)
{
    if (str == NULL || *str == '\0') {
        return false;
    }

    const char *p = str;
    while (isspace((unsigned char)*p)) { // 跳过前导空白字符
        p++;
    }

    if (*p == '-') {        // 拒绝负数
        return false;
    }

    char *endptr = NULL;
    errno = 0;
    unsigned long long val = strtoull(p, &endptr, 0);
    if (endptr == p || *endptr != '\0' || errno == ERANGE || val > max_val) { // 检查转换错误和数值超过max_val情况
        return false;
    }

    if (out_val != NULL) {
        *out_val = (uint64_t)val;
    }

    return true;
}

// 从 DMI 表获取字段并转换为 u64，根据传入的限定长度max_val，处理flash数据输入错误打印
static bool Fetch_And_Parse_Data(const DMITypeDescriptorTable *desc, int idx, uint64_t max_val, uint64_t *out_val)
{
    const Flashdmidata *f = Get_Desc_Data_Ptr(desc, idx);
    if (f == NULL || f->flag != FLASH_FLAG_PRESENT) {
        return false;
    }
    if (Parse_Str_And_Limit_Len(f->value, max_val, out_val)) {
        return true;
    }
    printf("[update] bad input: %s\n", f->value);
    return false;
}

// 数据更新辅助函数，更新类型为u8
static inline void Update_Init_Date_U8(const DMITypeDescriptorTable *desc, int idx, uint8_t *dst)
{
    if (dst == NULL) {
        return;
    }

    uint64_t val = 0;
    if (Fetch_And_Parse_Data(desc, idx, UINT8_MAX, &val)) {
        *dst = (uint8_t)val;
    }
}

// 数据更新辅助函数，更新类型为u16
static inline void Update_Init_Date_U16(const DMITypeDescriptorTable *desc, int idx, uint16_t *dst)
{
    if (dst == NULL) {
        return;
    }

    uint64_t val = 0;
    if (Fetch_And_Parse_Data(desc, idx, UINT16_MAX, &val)) {
        *dst = (uint16_t)val;
    }
}

// 数据更新辅助函数，更新类型为u32
static inline void Update_Init_Date_U32(const DMITypeDescriptorTable *desc, int idx, uint32_t *dst)
{
    if (dst == NULL) {
        return;
    }

    uint64_t val = 0;
    if (Fetch_And_Parse_Data(desc, idx, UINT32_MAX, &val)) {
        *dst = (uint32_t)val;
    }
}

// 数据更新辅助函数，更新类型为64
static inline void Update_Init_Date_U64(const DMITypeDescriptorTable *desc, int idx, uint64_t *dst)
{
    if (dst == NULL) {
        return;
    }
    
    Fetch_And_Parse_Data(desc, idx, UINT64_MAX, dst);
}

// 数据更新辅助函数，更新类型为字符串
static void Update_Init_Date_Str(const DMITypeDescriptorTable *desc, int idx, char *dst)
{
    if (dst == NULL) {
        return;
    }

    int ret;
    const Flashdmidata *f = Get_Desc_Data_Ptr(desc, idx);
    if (f != NULL && f->flag == FLASH_FLAG_PRESENT) {
        ret = snprintf_s(dst, MAX_STR_LEN, MAX_STR_LEN, "%s", f->value);
        if (ret < 0) {
            printf("snprintf_s error\n");
        }
    }
}

// 判断是否为uuid所使用到的字符
static int Is_Hex_Char(char c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

// 单个uuid十六进制字符转对应数值（0~15）
static uint8_t Hex_Char_To_Val(char c)
{
    if (c >= '0' && c <= '9') {
        return (uint8_t)((int)c - (int)'0');
    }
    if (c >= 'a' && c <= 'f') {
        return (uint8_t)((int)c - (int)'a' + NUM10);
    }
    if (c >= 'A' && c <= 'F') {
        return (uint8_t)((int)c - (int)'A' + NUM10);
    }
    return 0;
}

// 解析 UUID 字符串为 16 字节原始数组（大端序/RFC4122 序）
static int Parse_Uuid_Str(const char *str, uint8_t raw[], size_t raw_len)
{
    char hex_uuid_buf[UUID_BUF_SIZE];    // 存储纯十六进制字符
    int hex_idx = 0;                     // 当前 hex_uuid_buf 的索引
    int i;                               // 循环变量
    int s_len;                           // 输入字符串的长度

    if (str == NULL || raw == NULL || raw_len != NUM16) {
        return -1;
    }
    s_len = (int)strlen(str);

    // 去除连字符，提取纯 hex 字符
    for (i = 0; i < s_len && hex_idx < NUM32; i++) {
        if (str[i] == '-') {
            continue;
        }
        if (!Is_Hex_Char(str[i])) {
            fprintf(stderr, "[uuid] invalid char '%c' at pos %d\n", str[i], i);
            return -1;
        }
        hex_uuid_buf[hex_idx++] = str[i];
    }

    if (hex_idx != NUM32) {
        fprintf(stderr, "[uuid] expected 32 hex chars, got %d\n", hex_idx);
        return -1;
    }

    // 每 2 个 hex 字符 → 1 个字节，存入 raw[]
    for (i = 0; i < NUM16; i++) {
        raw[i] = (uint8_t)((Hex_Char_To_Val(hex_uuid_buf[i * NUM2]) << NUM4) |

                           Hex_Char_To_Val(hex_uuid_buf[i * NUM2 + 1]));
    }

    return 0;
}

// 按 SMBIOS 规范调整 UUID 字节序
static void Uuid_Apply_Smbios_Order(uint8_t raw[], size_t raw_len, uint8_t dst[], size_t dst_len)
{
    if (raw == NULL || dst == NULL || raw_len != NUM16 || dst_len != NUM16) {
        return;
    }
    // time_low (4 bytes) — 小端，反转
    dst[ARR_INDEX_0] = raw[ARR_INDEX_3];
    dst[ARR_INDEX_1] = raw[ARR_INDEX_2];
    dst[ARR_INDEX_2] = raw[ARR_INDEX_1];
    dst[ARR_INDEX_3] = raw[ARR_INDEX_0];

    // time_mid (2 bytes) — 小端，反转
    dst[ARR_INDEX_4] = raw[ARR_INDEX_5];
    dst[ARR_INDEX_5] = raw[ARR_INDEX_4];

    // time_hi (2 bytes) — 小端，反转
    dst[ARR_INDEX_6] = raw[ARR_INDEX_7];
    dst[ARR_INDEX_7] = raw[ARR_INDEX_6];

    // clock_seq (2 bytes) — 大端，不变
    dst[ARR_INDEX_8] = raw[ARR_INDEX_8];
    dst[ARR_INDEX_9] = raw[ARR_INDEX_9];

    // node (6 bytes) — 大端，不变
    memcpy_s(dst + NUM10, NUM6, raw + NUM10, NUM6);
}

static void Updata_Init_Uuid(const DMITypeDescriptorTable *desc, int idx, uint8_t *dst)
{
    const Flashdmidata *f = Get_Desc_Data_Ptr(desc, idx);
    if (f == NULL || f->flag != FLASH_FLAG_PRESENT) {
        return;
    }

    uint8_t raw[16];
    if (Parse_Uuid_Str(f->value, raw, sizeof(raw)) != 0) {
        return;
    }

    Uuid_Apply_Smbios_Order(raw, sizeof(raw), dst, (size_t)NUM16);
    printf("[type1_uuid] override field[%d]: %s\n", idx, f->value);
}

void Type0_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type0_BIOS *t0 = (struct Type0_BIOS *)desc->fmt_storage;

    Update_Init_Date_Str(desc, GET_DESC_DATA0,  desc->strings[ARR_INDEX_0]);
    Update_Init_Date_Str(desc, GET_DESC_DATA1,  desc->strings[ARR_INDEX_1]);
    Update_Init_Date_U16(desc, GET_DESC_DATA2,  &t0->address);
    Update_Init_Date_Str(desc, GET_DESC_DATA3,  desc->strings[ARR_INDEX_2]);
    Update_Init_Date_U8(desc, GET_DESC_DATA4,   &t0->bios_revision_major);
    Update_Init_Date_U8(desc, GET_DESC_DATA5,   &t0->bios_revision_minor);
    Update_Init_Date_U8(desc, GET_DESC_DATA6,  &t0->firmware_revision_major);
    Update_Init_Date_U8(desc, GET_DESC_DATA7,  &t0->firmware_revision_minor);
}

void Type1_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type1_System *t1 = (struct Type1_System *)desc->fmt_storage;
    Update_Init_Date_Str(desc, GET_DESC_DATA0, desc->strings[ARR_INDEX_0]);
    Update_Init_Date_Str(desc, GET_DESC_DATA1, desc->strings[ARR_INDEX_1]);
    Update_Init_Date_Str(desc, GET_DESC_DATA2, desc->strings[ARR_INDEX_2]);
    Update_Init_Date_Str(desc, GET_DESC_DATA3, desc->strings[ARR_INDEX_3]);
    Updata_Init_Uuid(desc, GET_DESC_DATA4, t1->uuid);
    Update_Init_Date_U8(desc, GET_DESC_DATA5,  &t1->wake_up_type);
}

void Type2_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    Update_Init_Date_Str(desc, GET_DESC_DATA0, desc->strings[ARR_INDEX_0]);
    Update_Init_Date_Str(desc, GET_DESC_DATA1, desc->strings[ARR_INDEX_1]);
    Update_Init_Date_Str(desc, GET_DESC_DATA2, desc->strings[ARR_INDEX_2]);
    Update_Init_Date_Str(desc, GET_DESC_DATA3, desc->strings[ARR_INDEX_3]);
    Update_Init_Date_Str(desc, GET_DESC_DATA4, desc->strings[ARR_INDEX_4]);
}

void Type4_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type4_Processor *t4 = (struct Type4_Processor *)desc->fmt_storage;

    Update_Init_Date_U8(desc, GET_DESC_DATA0,   &t4->processor_type);
    Update_Init_Date_U8(desc, GET_DESC_DATA1,   &t4->processor_family);
    Update_Init_Date_Str(desc, GET_DESC_DATA2,  desc->strings[ARR_INDEX_1]);
    Update_Init_Date_U64(desc, GET_DESC_DATA3,  &t4->processor_id);
    Update_Init_Date_Str(desc, GET_DESC_DATA4,  desc->strings[ARR_INDEX_2]);
    Update_Init_Date_U8(desc, GET_DESC_DATA5,   &t4->voltage);
    Update_Init_Date_U16(desc, GET_DESC_DATA6,  &t4->max_speed);
    Update_Init_Date_U16(desc, GET_DESC_DATA7,  &t4->current_speed);
    Update_Init_Date_U16(desc, GET_DESC_DATA8,   &t4->processor_family_2);
}
void Type5_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type5_MemoryController *t5 =
        (struct Type5_MemoryController *)desc->fmt_storage;

    Update_Init_Date_U8(desc, GET_DESC_DATA0,  &t5->error_detecting_method);
    Update_Init_Date_U8(desc, GET_DESC_DATA1,  &t5->maximum_memory_module_size);
    Update_Init_Date_U16(desc, GET_DESC_DATA2, &t5->supported_speeds);
    Update_Init_Date_U16(desc, GET_DESC_DATA3, &t5->supported_memory_types);
    Update_Init_Date_U8(desc, GET_DESC_DATA4,  &t5->memory_module_voltage);
}

void Type6_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type6_MemoryModule *t6 =
        (struct Type6_MemoryModule *)desc->fmt_storage;

    Update_Init_Date_U8(desc, GET_DESC_DATA0,  &t6->current_speed);
    Update_Init_Date_U16(desc, GET_DESC_DATA1, &t6->current_memory_type);
    Update_Init_Date_U8(desc, GET_DESC_DATA2,  &t6->installed_size);
    Update_Init_Date_U8(desc, GET_DESC_DATA3,  &t6->enabled_size);
}

void Type17_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type17_MemoryDevice *t17 =
        (struct Type17_MemoryDevice *)desc->fmt_storage;

    Update_Init_Date_U16(desc, GET_DESC_DATA0,  &t17->total_width);
    Update_Init_Date_U16(desc, GET_DESC_DATA1,  &t17->data_width);
    Update_Init_Date_U16(desc, GET_DESC_DATA2,  &t17->size);
    Update_Init_Date_Str(desc, GET_DESC_DATA3,  desc->strings[ARR_INDEX_3]);
    Update_Init_Date_U8(desc, GET_DESC_DATA4,  &t17->rank);
    Update_Init_Date_U16(desc, GET_DESC_DATA5, &t17->configured_memory_speed);
    Update_Init_Date_U16(desc, GET_DESC_DATA6, &t17->minimum_voltage);
    Update_Init_Date_U16(desc, GET_DESC_DATA7, &t17->maximum_voltage);
    Update_Init_Date_U16(desc, GET_DESC_DATA8, &t17->configured_voltage);
}

void Type18_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc)
{
    struct Type18_MemoryError32 *t18 =
        (struct Type18_MemoryError32 *)desc->fmt_storage;

    Update_Init_Date_U8(desc, GET_DESC_DATA0,  &t18->error_type);
    Update_Init_Date_U32(desc, GET_DESC_DATA1, &t18->device_addr);
}

void Update_Dmi_Registry(void)
{
    int i;

    for (i = 0; i < g_dmi_type_count; i++) {
        if (g_dmi_bin_registry[i].type_hw_info_update_fun != NULL && g_dmi_bin_registry[i].field_count > 0) {
            g_dmi_bin_registry[i].type_hw_info_update_fun(&g_dmi_bin_registry[i]);
            printf("  updata Type %u (%d fields)\n", g_dmi_bin_registry[i].type, g_dmi_bin_registry[i].field_count);
        }
    }
}