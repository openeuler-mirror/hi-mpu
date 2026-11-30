// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: KCS hw file.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __HISI_KCS_HW__
#define __HISI_KCS_HW__

#include "hisi_kcs.h"

s32 kcs_ioctl_init(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg);
s32 kcs_ioctl_close(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg);
s32 kcs_ioctl_transfer(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg);
s32 kcs_ioctl_setatn(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg);
s32 kcs_ioctl_check(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg);
void kcs_init(kcs_dev_s *kcs_dev, u32 id);
void kcs_command(kcs_priv_s *priv_kcs);
void kcs_data(kcs_priv_s *priv_kcs, const u_kcs_status *pStatus);

#endif