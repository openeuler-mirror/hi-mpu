/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed helpers defines
 * Author: MPU Team
 */
#ifndef ITRUSTEED_HELPERS_H
#define ITRUSTEED_HELPERS_H

#include <stdint.h>

uint64_t itrusteed_enter_sp(uint64_t *c_rt_ctx);
void __dead2 itrusteed_exit_sp(uint64_t c_rt_ctx, uint64_t ret);

#endif
