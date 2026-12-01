// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi controller interface header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef SPI_API_H
#define SPI_API_H

extern s32 kernspi_init(dev_spi_ioctl_std_init *ioctl_init);
extern s32 kernspi_read_data(dev_spi_id *spi_id, u8 *cmd, u32 cmd_len, u8 *data, u32 data_len);
extern s32 kernspi_write_data(dev_spi_id *spi_id, u8 *cmd, u32 cmd_len);

#endif