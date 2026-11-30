// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Chip module reset driver header fil
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _M_RESET_H_
#define _M_RESET_H_

#define RESET_REG_NUM 5

#define RESET_REG_MIN_OFFSET ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? 0x1F4:0x4)
#define RESET_REG_MAX_OFFSET ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? 0x224:0xc)

#define RESET_REG_GROUP_NUM ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? 3:1)

/* m_reset module initialization */
s32 m_reset_init(void);

/* m_reset module deinitializtion */
s32 m_reset_exit(void);
s32 m_hp_reset(u32 reg_offset, u32 mask);
s32 subsys_sft_reset(u8 rst_zone);
s32 m_reset_handle(u32 reg_offset, u32 mask);

#endif /* _M_RESET_H_ */
