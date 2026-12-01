// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx hp gmac Driver interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_MISC_GMAC_H
#define DFX_MISC_GMAC_H

#include "dfx_core.h"

#define HP_GMAC_ECC_ERR_MASK GEN_MASK(27, 16) | GEN_MASK(11, 0)

typedef struct {
    const char *name;
    u32 offset;
} gmac_module_reg_info_s;

s32 dfx_misc_gmac_init(dfx_core_priv_s *priv);
void dfx_misc_gmac_free_irq(dfx_core_priv_s *priv);
void dfx_misc_gmac_exit(dfx_core_priv_s *priv);


#endif
