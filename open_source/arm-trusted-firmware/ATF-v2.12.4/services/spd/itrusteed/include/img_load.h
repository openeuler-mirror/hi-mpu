/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: copy teeos image to ram
 * Author: MPU Team
 */
#ifndef ITRUSTEE_LOADER_IMG_LOAD_H
#define ITRUSTEE_LOADER_IMG_LOAD_H

#include <stdint.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#endif

#define KEY_INFO_MAX         8

struct asym_key_t {
    uint32_t key_magic;
    uint32_t key_offset;
    uint32_t key_size;
};

struct secure_img_header {
    uint32_t header_size;
    uint32_t kernel_load_addr;
    uint32_t kernel_size;
    uint32_t task_num;
    uint32_t task_total_size;
    uint32_t got_size;
    uint32_t image_load_addr;
    uint32_t task_offset;
    uint32_t kernel_offset;
    uint32_t sig_key_version;
    uint32_t sig_offset;
    struct asym_key_t teeos_key_info[KEY_INFO_MAX];
} __attribute__((packed));

/*
 * part_name: teeos partition name
 * part_size: part_name buffer size
 * maybe have other arguments
 */
int32_t load_teeos(uintptr_t buf_addr);

#endif
