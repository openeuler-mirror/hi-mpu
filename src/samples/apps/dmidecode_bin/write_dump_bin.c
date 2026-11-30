/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "securec.h"
#include "write_dump_bin.h"

// 辅助函数：设置字符串
static void Set_Dmi_Str(DMITypeDescriptorTable *desc, int idx, const char *val)
{
    if (idx >= 0 && idx < MAX_STR_PER_TYPE && val != NULL) {
        strncpy_s(desc->strings[idx], MAX_STR_LEN, val, MAX_STR_LEN - 1);
        desc->strings[idx][MAX_STR_LEN - 1] = '\0';
    }
}

// 初始化type0的各个成员并赋值
void Init_Hw_Info_Type0(DMITypeDescriptorTable *desc)
{
    struct Type0_BIOS *t0 = (struct Type0_BIOS *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);
    t0->header.type = TYPE0;
    t0->header.length = TYPE0_INDEX_TABLE_STRUCT_SIZE;
    t0->header.handle = HANDLE_ID_TYPE0;
    t0->vendor = STR_INDEX_1;
    t0->version = STR_INDEX_2;
    t0->address = BIOS_ADDRESS;
    t0->release_date = STR_INDEX_3;
    t0->rom_size = BIOS_ROM_SIZE_64K;
    t0->characteristics = BIOS_CHAR_RESERVED;
    t0->characteristics_ext_byte1 = BIOS_CHAR_EXT_2BYTES;
    t0->characteristics_ext_byte2 = BIOS_CHAR_EXT_2BYTES;
    t0->bios_revision_major = BIOS_VER_NOT_SPECIFIED;
    t0->bios_revision_minor = BIOS_VER_NOT_SPECIFIED;
    t0->firmware_revision_major = BIOS_VER_NOT_SPECIFIED;
    t0->firmware_revision_minor = BIOS_VER_NOT_SPECIFIED;

    Set_Dmi_Str(desc, ARR_INDEX_0, TYPE0_VENDOR);
    Set_Dmi_Str(desc, ARR_INDEX_1, TYPE0_VERSION);
    Set_Dmi_Str(desc, ARR_INDEX_2, TYPE0_RELEASE_DATA);
}

// 初始化type1的各个成员并赋值
void Init_Hw_Info_Type1(DMITypeDescriptorTable *desc)
{
    struct Type1_System *t1 = (struct Type1_System *)desc->fmt_storage;
    static const uint8_t sample_uuid[DMIDECODED_UUID_LEN] = {UUID_BYTES};

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t1->header.type = TYPE1;
    t1->header.length = TYPE1_INDEX_TABLE_STRUCT_SIZE;
    t1->header.handle = HANDLE_ID_TYPE1;
    t1->manufacturer = STR_INDEX_1;
    t1->product_name = STR_INDEX_2;
    t1->version = STR_INDEX_3;
    t1->serial_number = STR_INDEX_4;
    memcpy_s(t1->uuid, DMIDECODED_UUID_LEN, sample_uuid, DMIDECODED_UUID_LEN);
    t1->wake_up_type = WAKEUP_TYPE_UNKNOWN;

    Set_Dmi_Str(desc, ARR_INDEX_0, TYPE1_MANUFACTURER);
    Set_Dmi_Str(desc, ARR_INDEX_1, TYPE1_PRODUCT_NAME);
    Set_Dmi_Str(desc, ARR_INDEX_2, TYPE1_VERSION);
    Set_Dmi_Str(desc, ARR_INDEX_3, TYPE1_SERIAL_NUMBER);
}

// 初始化type2的各个成员并赋值
void Init_Hw_Info_Type2(DMITypeDescriptorTable *desc)
{
    struct Type2_Baseboard *t2 = (struct Type2_Baseboard *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t2->header.type = TYPE2;
    t2->header.length = TYPE2_INDEX_TABLE_STRUCT_SIZE;
    t2->header.handle = HANDLE_ID_TYPE2;
    t2->manufacturer = STR_INDEX_1;
    t2->product_name = STR_INDEX_2;
    t2->version = STR_INDEX_3;
    t2->serial_number = STR_INDEX_4;
    t2->asset_tag = STR_INDEX_5;

    Set_Dmi_Str(desc, ARR_INDEX_0, TYPE2_MANUFACTURER);
    Set_Dmi_Str(desc, ARR_INDEX_1, TYPE2_PRODUCT_NAME);
    Set_Dmi_Str(desc, ARR_INDEX_2, TYPE2_VERSION);
    Set_Dmi_Str(desc, ARR_INDEX_3, TYPE2_SERIAL_NUMBER);
    Set_Dmi_Str(desc, ARR_INDEX_4, TYPE2_ASSET_TAG);
}

// 初始化type4的各个成员并赋值
void Init_Hw_Info_Type4(DMITypeDescriptorTable *desc)
{
    struct Type4_Processor *t4 = (struct Type4_Processor *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t4->header.type = TYPE4;
    t4->header.length = TYPE4_INDEX_TABLE_STRUCT_SIZE;
    t4->header.handle = HANDLE_ID_TYPE4;
    t4->socket_designation = STR_INDEX_1;
    t4->processor_type = PROC_TYPE_UNKNOWN;
    t4->processor_family = PROC_FAMILY_ARMV8;
    t4->processor_manufacturer = STR_INDEX_2;
    t4->processor_id = PROC_ID;
    t4->processor_version = STR_INDEX_3;
    t4->voltage = PROC_VOLTAGE;
    t4->external_clock = PROC_EXT_CLK;
    t4->max_speed = PROC_SPEED_UNKNOWN;
    t4->current_speed = PROC_SPEED_UNKNOWN;
    t4->status = PROC_STATUS_UNKNOWN;
    t4->processor_upgrade = PROC_UPGRADE_UNKNOWN;
    t4->l1_cache_handle = PROC_CACHE_NOT_PROVIDED;
    t4->l2_cache_handle = PROC_CACHE_NOT_PROVIDED;
    t4->l3_cache_handle = PROC_CACHE_NOT_PROVIDED;
    t4->serial_number = STR_INDEX_4;
    t4->asset_tag = STR_INDEX_5;
    t4->part_number = STR_INDEX_6;
    t4->core_count = PROC_CORE_COUNT_UNKNOWN;
    t4->core_enabled = PROC_CORE_ENABLED_UNKNOWN;
    t4->thread_count = PROC_THREAD_COUNT_UNKNOWN;
    t4->processor_characteristics = PROC_CHAR_UNKNOWN;
    t4->processor_family_2 = PROC_FAMILY2_ARMV8;

    Set_Dmi_Str(desc, ARR_INDEX_0, TYPE4_SOCKET_DESIGNATION);
    Set_Dmi_Str(desc, ARR_INDEX_1, TYPE4_PROCESSOR_MANUFACTURER);
    Set_Dmi_Str(desc, ARR_INDEX_2, TYPE4_PROCESSOR_VERSION);
    Set_Dmi_Str(desc, ARR_INDEX_3, TYPE4_SERIAL_NUMBER);
    Set_Dmi_Str(desc, ARR_INDEX_4, TYPE4_ASSET_TAG);
    Set_Dmi_Str(desc, ARR_INDEX_5, TYPE4_PART_NUMBER);
}

// 初始化type5的各个成员并赋值
void Init_Hw_Info_Type5(DMITypeDescriptorTable *desc)
{
    struct Type5_MemoryController *t5 = (struct Type5_MemoryController *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t5->header.type = TYPE5;
    t5->header.length = TYPE5_INDEX_TABLE_STRUCT_SIZE;
    t5->header.handle = HANDLE_ID_TYPE5;
    t5->error_detecting_method = MEM_CTRL_ERR_DETECT_UNKNOWN;
    t5->error_correcting_capability = MEM_CTRL_ERR_CORRECT_UNKNOWN;
    t5->supported_interleave = MEM_CTRL_INTERLEAVE_UNKNOWN;
    t5->current_interleave = MEM_CTRL_INTERLEAVE_UNKNOWN;
    t5->maximum_memory_module_size = MEM_CTRL_MAX_MODULE_16G;
    t5->supported_speeds = MEM_CTRL_SPEED_SUPPORTED;
    t5->supported_memory_types = MEM_CTRL_TYPE_SUPPORTED;
    t5->memory_module_voltage = MEM_CTRL_VOLTAGE_5V;
    t5->num_associated_slots = NUM_ASSOCIATED_SLOTS;
}

// 初始化type6的各个成员并赋值
void Init_Hw_Info_Type6(DMITypeDescriptorTable *desc)
{
    struct Type6_MemoryModule *t6 = (struct Type6_MemoryModule *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t6->header.type = TYPE6;
    t6->header.length = TYPE6_INDEX_TABLE_STRUCT_SIZE;
    t6->header.handle = HANDLE_ID_TYPE6;
    t6->socket_designation = STR_INDEX_1;
    t6->bank_connections = MEM_MOD_BANK_NONE;
    t6->current_speed = MEM_MOD_SPD_ENABLED_UNKNOWN;
    t6->current_memory_type = MEM_MOD_TYPE_UNKNOWN;
    t6->installed_size = MEM_MOD_SIZE_256MB;
    t6->enabled_size = MEM_MOD_SIZE_256MB;
    t6->error_status = MEM_ERR_STATUS;

    Set_Dmi_Str(desc, 0, TYPE6_socket_designation);
}

// 初始化type17的各个成员并赋值
void Init_Hw_Info_Type17(DMITypeDescriptorTable *desc)
{
    struct Type17_MemoryDevice *t17 = (struct Type17_MemoryDevice *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t17->header.type = TYPE17;
    t17->header.length = TYPE17_INDEX_TABLE_STRUCT_SIZE;
    t17->header.handle = HANDLE_ID_TYPE17;
    t17->memory_array_handle = MEM_ARRAY_HANDLE_DEFAULT;
    t17->memory_error_info_handle = MEM_ERR_INFO_NONE;
    t17->total_width = MEM_TOTAL_WIDTH_16;
    t17->data_width = MEM_WIDTH_16;
    t17->size = MEM_SIZE_32GB;
    t17->form_factor = MEM_FORM_FACTOR_UNKNOWN;
    t17->device_set = MEM_DEVICE_SET_NONE;
    t17->Locator = STR_INDEX_1;
    t17->bank_locator = STR_INDEX_2;
    t17->memory_type = MEM_TYPE_UNKNOWN;
    t17->type_detail = MEM_TYPE_DETAIL_UNKNOWN;
    t17->speed = MEM_SPEED_3200;
    t17->manufacturer = STR_INDEX_3;
    t17->serial_number = STR_INDEX_4;
    t17->asset_tag = STR_INDEX_5;
    t17->part_number = STR_INDEX_6;
    t17->rank = MEM_ATTR_RANK_1;
    t17->extended_size = MEM_EXTENDED_SIZE_NONE;
    t17->configured_memory_speed = MEM_SPEED_3200;
    t17->minimum_voltage = MEM_VOLTAGE_0;
    t17->maximum_voltage = MEM_VOLTAGE_0;
    t17->configured_voltage = MEM_VOLTAGE_0;

    Set_Dmi_Str(desc, ARR_INDEX_0, TYPE17_Locator);
    Set_Dmi_Str(desc, ARR_INDEX_1, TYPE17_bank_locator);
    Set_Dmi_Str(desc, ARR_INDEX_2, TYPE17_MANUFACTURER_STR);
    Set_Dmi_Str(desc, ARR_INDEX_3, TYPE17_SERIAL_NUMBER_STR);
    Set_Dmi_Str(desc, ARR_INDEX_4, TYPE17_ASSET_TAG_STR);
    Set_Dmi_Str(desc, ARR_INDEX_5, TYPE17_PART_NUMBER_STR);
}

// 初始化type18的各个成员并赋值
void Init_Hw_Info_Type18(DMITypeDescriptorTable *desc)
{
    struct Type18_MemoryError32 *t18 = (struct Type18_MemoryError32 *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t18->header.type = TYPE18;
    t18->header.length = TYPE18_INDEX_TABLE_STRUCT_SIZE;
    t18->header.handle = HANDLE_ID_TYPE18;
    t18->error_type = MEM_ERR_TYPE_UNKNOWN;
    t18->error_granularity = MEM_ERR_GRAN_UNKNOWN;
    t18->error_operation = MEM_ERR_OP_UNKNOWN;
    t18->syndrome = MEM_ERR_UNKNOWN;
    t18->memory_array_addr = MEMORY_ARRAY_ERROR_ADDR;
    t18->device_addr = DEVICE_ERROR_ADDR;
    t18->resolution = ERROR_RESOLUTION;
}

// 初始化type127，这是整个表的结束type标志
void Init_Hw_Info_Type127(DMITypeDescriptorTable *desc)
{
    struct Type127_End *t127 = (struct Type127_End *)desc->fmt_storage;

    memset_s(desc->fmt_storage, MAX_FMT_STORAGE, 0, MAX_FMT_STORAGE);

    t127->header.type = TYPE127;
    t127->header.length = TYPE127_INDEX_TABLE_STRUCT_SIZE;
    t127->header.handle = HANDLE_ID_TYPE127;
}

void Init_Dmi_Registry(void)
{
    int i;

    for (i = 0; i < g_dmi_type_count; i++) {
        if (g_dmi_bin_registry[i].Init_Hw_Info_Type != NULL) {
            g_dmi_bin_registry[i].Init_Hw_Info_Type(&g_dmi_bin_registry[i]);
        }
        printf("init Type %u\n", g_dmi_bin_registry[i].type);
    }
}

uint16_t Type_Data_Calc_Or_Write(FILE *f, int mode, const DMITypeDescriptorTable *desc)
{
    uint16_t size;            //  记录数据总长
    int i;                    //  循环变量
    uint16_t slen;            //  记录字符串长度
    const char *str;          //  字符串指针

    if (desc == NULL) {
        return 0;
    }

    size = desc->fmt_size;      //  fmt_size 记录了结构体中各个type类型的size总和

    if ((mode == DMI_MODE_WRITE) && (f != NULL)) {      //  标志位为1 且文件指针不为空时，将fmt_storage中的数据先写入文件
        fwrite(desc->fmt_storage, 1, desc->fmt_size, f);
    }

    if (desc->str_count > 0) {
        for (i = 0; i < desc->str_count; i++) { //  循环计算字符串长度并累加
            str = desc->strings[i];
            slen = (uint16_t)(strlen(str) + 1);
            size += slen;
            if ((mode == DMI_MODE_WRITE) && (f != NULL)) {  //  标志位为1时，将strings中的字符串写入文件
                fwrite(str, 1, slen, f);
            }
        }
        size += FINALOFSTR;     // 添加字符串终止标记
        if ((mode == DMI_MODE_WRITE) && (f != NULL)) {
            fputc(SMBIOS_STR_TERMINATOR, f);    //  写入字符串终止标记 \0
        }
    } else {
        size += FINALOFTYPE;    //  如果没有字符串，添加类型终止标记
        if ((mode == DMI_MODE_WRITE) && (f != NULL)) {
            fputc(SMBIOS_STR_TERMINATOR, f);    //  写入类型终止标记 \0\0
            fputc(SMBIOS_STR_TERMINATOR, f);
        }
    }

    return size;
}

// 入口点校验和计算函数
static uint8_t Dmi_Calc_Checksum(const uint8_t *data, int start, int end)
{
    uint8_t sum = 0;
    int i;

    for (i = start; i <= end; i++) {
        sum += data[i];
    }
    
    return (uint8_t)(0 - sum);  // 累加计算并返回补码
}

void Build_Dmi_Entry_Point(struct SMBIOS_EntryPoint *ep, uint16_t table_length, uint16_t max_structure_size,
                           uint32_t table_address, uint16_t num_structures)
{
    uint8_t *p;                                    //  计算校验和指针
    memset_s(ep, sizeof(*ep), 0, sizeof(*ep));     //  清空入口点结构体

    memcpy_s(ep->anchor_string, DMI_EP_STR_LEN, DMI_EP_STR, DMI_EP_STR_LEN);   //  设置入口点结构体开头的锚点字符串
   
    //  设置入口点长度、版本信息和最大结构大小
    ep->entry_point_length = (uint8_t)sizeof(*ep);
    ep->major_version = VERSION_MAJOR;
    ep->minor_version = VERSION_MINOR;
    ep->max_structure_size = max_structure_size;
    ep->entry_point_revision = EP_REVISION_DEFAULT;

    memcpy_s(ep->dmi_anchor_string, DMI_EP_MIN_LEN, DMI_EP_MIN_STR, DMI_EP_MIN_LEN);   // 设置入口点结构体中间的DMI 锚点字符串
    
    //  设置表长度、表地址、结构数量和BCD版本
    ep->table_length = table_length;
    ep->table_address = table_address;
    ep->number_of_structures = num_structures;
    ep->smbios_bcd_revision = VERSION_BCD;

    p = (uint8_t *)ep;
    ep->intermediate_checksum = Dmi_Calc_Checksum(p, EP_INTER_CHECKSUM_START, EP_INTER_CHECKSUM_END); // 计算并设置中间校验和
    ep->entry_point_checksum = Dmi_Calc_Checksum(p, EP_ENTRY_CHECKSUM_START, EP_ENTRY_CHECKSUM_END); // 计算并设置入口点校验和
}

int Write_Dmi_Entry_Point(FILE *f, const struct SMBIOS_EntryPoint *ep)
{
    size_t written;
    written = fwrite(ep, 1, sizeof(*ep), f);
    if (written != sizeof(*ep)) {
        fprintf(stderr, "Error: failed to write entry point\n");
        return DMI_FAILURE;
    }
    return DMI_SUCCESS;
}

int Verify_Dmi_File_Size(FILE *f, uint16_t declared_table_length)
{
    long expected;          //  预期文件大小
    long actual;            //  实际文件大小
    long diff;              //  大小差值
    int seek_ret;           //  fseek 返回值

    seek_ret = fseek(f, 0, SEEK_END);   // 移动文件指针到末尾
    if (seek_ret != 0) {
        perror("fseek");
        return DMI_FAILURE;
    }

    actual = ftell(f);          //  获取文件实际大小
    if (actual < 0) {
        perror("ftell");
        return DMI_FAILURE;
    }

    expected = (long)ENTER_SIZE + declared_table_length;    //  计算预期文件大小

    //  打印相关信息
    printf("Declared table_length : %u\n", declared_table_length);
    printf("Expected file size    : %ld (EP %d + table %u)\n", expected, ENTER_SIZE, declared_table_length);
    printf("Actual file size      : %ld\n", actual);

    if (actual != expected) {
        diff = actual - expected;
        fprintf(stderr, "ERROR: File size mismatch! diff=%ld\n", diff); // 计算差值大小并打印
        return DMI_FAILURE;
    }

    return DMI_SUCCESS;
}