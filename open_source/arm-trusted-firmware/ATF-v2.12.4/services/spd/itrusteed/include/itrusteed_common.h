/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed common defines
 * Author: MPU Team
 */
#ifndef ITRUSTEED_COMMON_H
#define ITRUSTEED_COMMON_H

#include <itrusteed_private.h>

void itrusteed_init_itrustee_ep_state(struct entry_point_info *itrustee_entry_point,
				      uint32_t rw,
				      uintptr_t pc,
				      itrustee_context_t *itrustee_ctx);

uint64_t itrusteed_synchronous_sp_entry(itrustee_context_t *itrustee_ctx);

void __dead2 itrusteed_synchronous_sp_exit(itrustee_context_t *itrustee_ctx, uint64_t ret);

#endif
