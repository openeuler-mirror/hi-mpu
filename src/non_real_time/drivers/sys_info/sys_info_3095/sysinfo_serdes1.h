// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * system interface header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SYSINFO_SERDES1_H__
#define __SYSINFO_SERDES1_H__

#define ENABLE    1
#define DISABLE   0

#define PCIE_MISC_PF_OFF 0
#define PCIE_MISC_PF_ON  1

#define PCIE_MISC_PF_OFF_SHIFT        10
#define PCIE_MISC_PF_OFF_MASK         (1U << PCIE_MISC_PF_OFF_SHIFT)

#define GMAC_PHY0_STATUS            0x170
#define GMAC_PHY1_STATUS            0x174
#define GMAC_PHYSTAT_MASK           0xff
#define GMAC_PHYSTAT_SHIFT          0

#define DELY_TIME 10

s32 sys_info_cmd_set_misc_pf_off(u32 cmd, unsigned long arg);

#endif  // __SYSINFO_SERDES1_H__