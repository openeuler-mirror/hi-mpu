// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __PFP_DATA_H__
#define __PFP_DATA_H__

#include <linux/types.h>

#define PFP_DEVICE_SIZE 0x30000 // 192KB
#define PFP_SAFE_OFFSET 0x200000 // 2MB
// 计算存储区域的起始和结束
#define PFP_STORAGE_START PFP_SAFE_OFFSET
#define PFP_STORAGE_END (PFP_SAFE_OFFSET + PFP_DEVICE_SIZE) // 2MB + 192KB

typedef struct {
    int (*params_check)(phys_addr_t ram_start, phys_addr_t ram_end);
    int (*get_device_size)(unsigned int *device_size);
    int (*device_init)(void);
    void (*device_deinit)(void);
    int (*device_erase)(unsigned int size, unsigned int offset);
    int (*device_write)(uintptr_t vir_addr, unsigned int size, unsigned int offset);
    int (*device_read)(uintptr_t vir_addr, unsigned int size, unsigned int offset);
} pfp_data_device_t;

pfp_data_device_t *pfp_data_get_ops(void);

#endif