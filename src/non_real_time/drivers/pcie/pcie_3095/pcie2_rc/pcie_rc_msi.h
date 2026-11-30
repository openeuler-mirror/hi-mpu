// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hibmc pcie rc msi header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __PCIE_RC_MSI_H__
#define __PCIE_RC_MSI_H__

#define IOB_RX_MSI_INT_EN_BIT       BIT(0)
#define IOB_RX_MSI_INT_PATH_BIT     BIT(1)

s32 pcie_rc_init_msi_irq(pcie_hibmc_rc_s *ctrl);
void pcie_rc_free_msi_data(pcie_hibmc_rc_s *ctrl);

#endif