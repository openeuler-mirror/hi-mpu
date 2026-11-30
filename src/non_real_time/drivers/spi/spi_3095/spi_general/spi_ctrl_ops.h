// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi controller ops header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2025. All rights reserved.
 */

#ifndef __SPI_CTRL_OPS_H__
#define __SPI_CTRL_OPS_H__

#include <linux/spi/spi.h>
#include <linux/spi/spi-mem.h>
#include "spi_hi3095.h"

#define SPI_TX_NO_FULL(v)        ((v) < 14)
#define SPI_RX_NO_EMPLY(v)        ((v) != 0)
#define SPI_NO_BUSY(v)        (!((v) & SPI_BUSY_STATUS_MASK))

void hispi_disable(void __iomem *base_addr);
void hispi_enable(void __iomem *base_addr);

void hi3095_spi_set_cs(struct spi_device *spi, bool enable);
s32 hi3095_spi_setup(struct spi_device *spidev);
void hi3095_spi_handle_err(struct spi_controller *ctlr, struct spi_message *msg);
s32 hi3095_spi_transfer_one(struct spi_controller *ctlr,
                            struct spi_device *spi,
                            struct spi_transfer *xfer);

#endif