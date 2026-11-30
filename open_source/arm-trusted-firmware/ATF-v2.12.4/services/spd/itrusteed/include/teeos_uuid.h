/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: uuid defines
 * Author: MPU Team
 */
#ifndef TEEOS_UUID_H
#define TEEOS_UUID_H

#define TEE_SERVICE_SYSTEM                              \
{                                                      \
    0x00000000, 0x0000, 0x0000,                        \
    {                                                  \
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 \
    }                                                  \
}

#define TEE_SERVICE_ALL                                \
{                                                      \
    0xFFFFFFFF, 0xFFFF, 0xFFFF,                        \
    {                                                  \
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF \
    }                                                  \
}

#define NODE_LEN 8
typedef struct tee_uuid {
    uint32_t timeLow;
    uint16_t timeMid;
    uint16_t timeHiAndVersion;
    uint8_t clockSeqAndNode[NODE_LEN];
} TEE_UUID;

#endif
