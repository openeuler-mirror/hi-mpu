/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2026-2026. All rights reserved.
 * Create: 2026
 */
#ifndef BIN_DATA_UPDATE_H
#define BIN_DATA_UPDATE_H

#include "write_dump_bin.h"

#define NUM2    2
#define NUM4    4
#define NUM6    6
#define NUM10   10
#define NUM16   16
#define NUM32   32
#define UUID_BUF_SIZE    33

#define GET_DESC_DATA0     0
#define GET_DESC_DATA1     1
#define GET_DESC_DATA2     2
#define GET_DESC_DATA3     3
#define GET_DESC_DATA4     4
#define GET_DESC_DATA5     5
#define GET_DESC_DATA6     6
#define GET_DESC_DATA7     7
#define GET_DESC_DATA8     8

/**
 * @brief 更新 Type 0 DMI 硬件信息
 * @param desc 指向 DMI 类型描述符表的指针，不可为空
 */
void Type0_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type1_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type2_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type4_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type5_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type6_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type9_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type17_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);
void Type18_Hw_Info_Update_Fun(DMITypeDescriptorTable *desc);

// 遍历注册表，更新注册表中对应的type类型字段数据
void Update_Dmi_Registry(void);

#endif