/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: copy keys to teeos sharedmem
 * Author: MPU Team
 */
#ifndef TEEOS_IMG_HANDLE_H
#define TEEOS_IMG_HANDLE_H

#include <stdint.h>

#define OEMKEY_SIZE 16

int32_t load_teeos_key_info(void *image);
int32_t trans_oemkey(uint8_t *oemkey, uint32_t oemkey_size);

#endif
