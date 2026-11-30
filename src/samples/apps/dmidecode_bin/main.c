/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "write_dump_bin.h"
#include "flash_data_read.h"
#include "flash_data_parser.h"
#include "bin_data_update.h"

// 各类声明type类型注册表
DMITypeDescriptorTable g_dmi_bin_registry[] = {
    {TYPE0, TYPE0_INDEX_TABLE_STRUCT_SIZE, TYPE0_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE0, Init_Hw_Info_Type0,
     Type0_Hw_Info_Update_Fun},
    {TYPE1, TYPE1_INDEX_TABLE_STRUCT_SIZE, TYPE1_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE1, Init_Hw_Info_Type1,
     Type1_Hw_Info_Update_Fun},
    {TYPE2, TYPE2_INDEX_TABLE_STRUCT_SIZE, TYPE2_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE2, Init_Hw_Info_Type2,
     Type2_Hw_Info_Update_Fun},
    {TYPE4, TYPE4_INDEX_TABLE_STRUCT_SIZE, TYPE4_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE4, Init_Hw_Info_Type4,
     Type4_Hw_Info_Update_Fun},
    {TYPE5, TYPE5_INDEX_TABLE_STRUCT_SIZE, TYPE5_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE5, Init_Hw_Info_Type5,
     Type5_Hw_Info_Update_Fun},
    {TYPE6, TYPE6_INDEX_TABLE_STRUCT_SIZE, TYPE6_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE6, Init_Hw_Info_Type6,
     Type6_Hw_Info_Update_Fun},
    {TYPE17, TYPE17_INDEX_TABLE_STRUCT_SIZE, TYPE17_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE17, Init_Hw_Info_Type17,
     Type17_Hw_Info_Update_Fun},
    {TYPE18, TYPE18_INDEX_TABLE_STRUCT_SIZE, TYPE18_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE18, Init_Hw_Info_Type18,
     Type18_Hw_Info_Update_Fun},
    {TYPE127, TYPE127_INDEX_TABLE_STRUCT_SIZE, TYPE127_HW_INFO_STR_TABLE_SIZE, HANDLE_ID_TYPE127, Init_Hw_Info_Type127,
     NULL},
};

// 计算注册表中type个数，供后续循环写入bin文件
const int g_dmi_type_count = (int)(sizeof(g_dmi_bin_registry) / sizeof(g_dmi_bin_registry[0]));

// 读取 Flash设备并解析获取到的数据，字段直接写入 g_dmi_bin_registry 中对应条目。
static int Parse_Flash_Data_To_Registry(void)
{
    FlashRawData flash = {0};
    int ret;

    ret = Flash_Data_Read_All(&flash);  // 读取 Flash全部数据
    if (ret != FLASH_OK) {
        fprintf(stderr, "flash_read_all failed: %d (using defaults)\n", ret);
        return 0;    // 获取flash数据失败，继续用默认值
    }

    ret = Flash_Data_Parse(&flash, g_dmi_bin_registry, g_dmi_type_count); // 解析Flash数据写入注册表
    if (ret == PARSE_ERR_BAD_MAGIC) {
        fprintf(stderr, "Flash magic invalid — using defaults\n");
        return 0;
    }
    if (ret != PARSE_OK) {
        fprintf(stderr, "flash parse failed: %d (using defaults)\n", ret);
        return 0;
    }

    Flash_Data_Malloc_Free(&flash); // 释放FlashRawData结构体申请的内存

    return 0;
}

// 遍历全局注册表获取所有type类型size的总和 供dmidecode入口点构筑使用
static void Calc_Dmi_Table_Info(uint16_t *total_size, uint16_t *max_fmt)
{
    uint16_t size = 0;      // 计算所有 Type 的总字节数
    uint16_t fmt  = 0;      //  计算最大的格式化结构尺寸
    int i;

    for (i = 0; i < g_dmi_type_count; i++) {    // 遍历 g_dmi_bin_registry 调用当前type的size然后累加到 size
        size += Type_Data_Calc_Or_Write(NULL, DMI_MODE_CALC, &g_dmi_bin_registry[i]);
        if (g_dmi_bin_registry[i].fmt_size > fmt) {
            fmt = g_dmi_bin_registry[i].fmt_size;
        }
    }

    *total_size = size;     // 返回计算结果
    *max_fmt    = fmt;
}


// 将 g_dmi_bin_registry 中所有 Type 字段写入指定路径文件
static void Write_All_Types_Dump(FILE *f)
{
    int i;

    for (i = 0; i < g_dmi_type_count; i++) {
        uint16_t entry_size = Type_Data_Calc_Or_Write(f, DMI_MODE_WRITE, &g_dmi_bin_registry[i]);
        printf("  write Type %-3u : %u bytes\n", g_dmi_bin_registry[i].type, entry_size);
    }
}

// 打开指定路径写入的bin文件名称
static FILE *Open_Dump_File(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        perror("fopen");
    }
    return f;
}

// 将声明的全部type类型数据写入bin文件
static int Dump_Type_Data_To_File(const char *path, const struct SMBIOS_EntryPoint *ep, uint16_t total_size)
{
    FILE *f;
    int ret;

    // 打开文件
    f = Open_Dump_File(path);
    if (f == NULL) {
        return DMI_FAILURE;
    }

    // 写dmidecode解析入口点
    ret = Write_Dmi_Entry_Point(f, ep);
    if (ret != DMI_SUCCESS) {
        fclose(f);
        return ret;
    }

    // 写入所有 Type 字段
    Write_All_Types_Dump(f);

    // 校验写入的bin文件大小
    ret = Verify_Dmi_File_Size(f, total_size);
    if (ret == DMI_SUCCESS) {
        printf("written to %s\n", path);
    }

    ret = fclose(f);
    if (ret != 0) {
        perror("fclose");
        return DMI_FAILURE;
    }

    return ret;
}

//  初始化入口点以及写type数据类型流程
static int Write_Dmi_Table_Dump(const char *path)
{
    struct SMBIOS_EntryPoint ep;    // dmidecode解析入口点结构体
    uint16_t total_size = 0;        //  入口点需要写入的DMI表尺寸
    uint16_t max_fmt    = 0;        //  入口点结构体最大格式化尺寸

    Calc_Dmi_Table_Info(&total_size, &max_fmt); // 计算DMI表尺寸和最大格式化尺寸
    printf("table_length = %u, max_fmt = %u\n", total_size, max_fmt);

    Build_Dmi_Entry_Point(&ep, total_size, max_fmt, EP_TABLE_ADDR_DEFAULT, (uint16_t)g_dmi_type_count);

    return Dump_Type_Data_To_File(path, &ep, total_size);   // 写入DMI表到指定路径文件
}

int main(void)
{
    int ret;

    Init_Dmi_Registry();                                    // 初始化DMI注册表
    Parse_Flash_Data_To_Registry();                         // 解析Flash数据
    Update_Dmi_Registry();                                  // 更新注册表
    ret = Write_Dmi_Table_Dump(DMIDECODED_BIN_PATH);        // 将DMI表写入指定路径文件
    if (ret != DMI_SUCCESS) {
        fprintf(stderr, "write failed\n");
        return 1;
    }

    printf("success\n");
    return 0;
}