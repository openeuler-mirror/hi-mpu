// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver API
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _HI_MCI_OPS_H_
#define _HI_MCI_OPS_H_

/* 内部DMA描述符 */
struct himci_des {
    u32 idmac_des_ctrl;
    u32 idmac_des_buf_size;
    u32 idmac_des_buf_addr;
    u32 idmac_des_next_addr;
};

void hi_mci_request(struct mmc_host *mmc, struct mmc_request *mrq);
const struct mmc_host_ops *hi_mci_get_ops(void);
#endif