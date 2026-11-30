// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx hp gmac Driver interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_MISC_VCE_H
#define DFX_MISC_VCE_H

#define VCE_REG_SIZE                        0x4000
#define VCE_REG_BASE                        0x22010000
#define ENVC_FRM_ERR_TYPE_ADDR              0x311c

s32 dfx_misc_vce_init(void);

#endif
