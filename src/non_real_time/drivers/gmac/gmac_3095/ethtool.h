// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __GMAC_ETHTOOL_H__
#define __GMAC_ETHTOOL_H__

#include "gmac.h"

struct gmac_ethtool_stats *gmac_ethtool_get_estats(gmac_private_s *gmac_priv);
void gmac_set_ethtool_ops(struct net_device *net_dev);

#endif  // __ETHTOOL_H__
