// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc ids
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __SFC_SPI_IDS_H__
#define __SFC_SPI_IDS_H__

#include "spi351_ids.h"

#define SET_READ_STD(_dummy_, _size_, _clk_)                          \
    static struct spi_operation read_std_##_dummy_##_size_##_clk_ = { \
        SPI_IF_READ_STD, SPI_CMD_READ, _dummy_, _size_, _clk_         \
    }

#define READ_STD(_dummy_, _size_, _clk_) read_std_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_READ_FAST(_dummy_, _size_, _clk_)                          \
    static struct spi_operation read_fast_##_dummy_##_size_##_clk_ = { \
        SPI_IF_READ_FAST, SPI_CMD_FAST_READ, _dummy_, _size_, _clk_    \
    }

#define READ_FAST(_dummy_, _size_, _clk_) read_fast_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_READ_DUAL(_dummy_, _size_, _clk_)                          \
    static struct spi_operation read_dual_##_dummy_##_size_##_clk_ = { \
        SPI_IF_READ_DUAL, SPI_CMD_READ_DUAL, _dummy_, _size_, _clk_    \
    }

#define READ_DUAL(_dummy_, _size_, _clk_) read_dual_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_READ_QUAD(_dummy_, _size_, _clk_)                          \
    static struct spi_operation read_quad_##_dummy_##_size_##_clk_ = { \
        SPI_IF_READ_QUAD, SPI_CMD_READ_QUAD, _dummy_, _size_, _clk_    \
    }

#define READ_QUAD(_dummy_, _size_, _clk_) read_quad_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_READ_DUAL_ADDR(_dummy_, _size_, _clk_)                            \
    static struct spi_operation read_dual_addr_##_dummy_##_size_##_clk_ = {   \
        SPI_IF_READ_DUAL_ADDR, SPI_CMD_READ_DUAL_ADDR, _dummy_, _size_, _clk_ \
    }

#define READ_DUAL_ADDR(_dummy_, _size_, _clk_) read_dual_addr_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_READ_QUAD_ADDR(_dummy_, _size_, _clk_)                            \
    static struct spi_operation read_quad_addr_##_dummy_##_size_##_clk_ = {   \
        SPI_IF_READ_QUAD_ADDR, SPI_CMD_READ_QUAD_ADDR, _dummy_, _size_, _clk_ \
    }

#define READ_QUAD_ADDR(_dummy_, _size_, _clk_) read_quad_addr_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_STD(_dummy_, _size_, _clk_)                          \
    static struct spi_operation write_std_##_dummy_##_size_##_clk_ = { \
        SPI_IF_WRITE_STD, SPI_CMD_PP, _dummy_, _size_, _clk_           \
    }

#define WRITE_STD(_dummy_, _size_, _clk_) write_std_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_DUAL(_dummy_, _size_, _clk_)                          \
    static struct spi_operation write_dual_##_dummy_##_size_##_clk_ = { \
        SPI_IF_WRITE_DUAL, SPI_CMD_WRITE_DUAL, _dummy_, _size_, _clk_   \
    }

#define WRITE_DUAL(_dummy_, _size_, _clk_) write_dual_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_QUAD(_dummy_, _size_, _clk_)                          \
    static struct spi_operation write_quad_##_dummy_##_size_##_clk_ = { \
        SPI_IF_WRITE_QUAD, SPI_CMD_WRITE_QUAD, _dummy_, _size_, _clk_   \
    }

#define WRITE_QUAD(_dummy_, _size_, _clk_) write_quad_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_DUAL_ADDR(_dummy_, _size_, _clk_)                             \
    static struct spi_operation write_dual_addr_##_dummy_##_size_##_clk_ = {    \
        SPI_IF_WRITE_DUAL_ADDR, SPI_CMD_WRITE_DUAL_ADDR, _dummy_, _size_, _clk_ \
    }

#define WRITE_DUAL_ADDR(_dummy_, _size_, _clk_) write_dual_addr_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_QUAD_ADDR(_dummy_, _size_, _clk_)                             \
    static struct spi_operation write_quad_addr_##_dummy_##_size_##_clk_ = {    \
        SPI_IF_WRITE_QUAD_ADDR, SPI_CMD_WRITE_QUAD_ADDR, _dummy_, _size_, _clk_ \
    }

#define WRITE_QUAD_ADDR(_dummy_, _size_, _clk_) write_quad_addr_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_WRITE_QUAD_ADDR_144(_dummy_, _size_, _clk_)                             \
    static struct spi_operation write_quad_addr_144_##_dummy_##_size_##_clk_ = {    \
        SPI_IF_WRITE_QUAD_ADDR, SPI_CMD_WRITE_QUAD_ADDR_144, _dummy_, _size_, _clk_ \
    }

#define WRITE_QUAD_ADDR_144(_dummy_, _size_, _clk_) write_quad_addr_144_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#define SET_ERASE_SECTOR_4K(_dummy_, _size_, _clk_)                          \
    static struct spi_operation erase_sector_4k_##_dummy_##_size_##_clk_ = { \
        SPI_IF_ERASE_SECTOR_4K, SPI_CMD_SE_4K, _dummy_, _size_, _clk_        \
    }

#define ERASE_SECTOR_4K(_dummy_, _size_, _clk_) erase_sector_4k_##_dummy_##_size_##_clk_
// -----------------------------------------------------------------------------
#ifdef SFC_32K_ERASE_SECTOR_SUPPORT
#define SET_ERASE_SECTOR_32K(_dummy_, _size_, _clk_)                          \
    static struct spi_operation erase_sector_32k_##_dummy_##_size_##_clk_ = { \
        SPI_IF_ERASE_SECTOR_32K, SPI_CMD_SE_32K, _dummy_, _size_, _clk_       \
    }

#define ERASE_SECTOR_32K(_dummy_, _size_, _clk_) erase_sector_32k_##_dummy_##_size_##_clk_
#endif
// -----------------------------------------------------------------------------
#define SET_ERASE_SECTOR_64K(_dummy_, _size_, _clk_)                    \
    struct spi_operation erase_sector_64k_##_dummy_##_size_##_clk_ = {  \
        SPI_IF_ERASE_SECTOR_64K, SPI_CMD_SE_64K, _dummy_, _size_, _clk_ \
    }

#define ERASE_SECTOR_64K(_dummy_, _size_, _clk_) erase_sector_64k_##_dummy_##_size_##_clk_

// -----------------------------------------------------------------------------
#define SET_ERASE_SECTOR_256K(_dummy_, _size_, _clk_)                          \
    static struct spi_operation erase_sector_256k_##_dummy_##_size_##_clk_ = { \
        SPI_IF_ERASE_SECTOR_256K, SPI_CMD_SE_256K, _dummy_, _size_, _clk_      \
    }

#define ERASE_SECTOR_256K(_dummy_, _size_, _clk_) erase_sector_256k_##_dummy_##_size_##_clk_

#define SET_ERASE_SECTOR_S25_256K(_dummy_, _size_, _clk_)                          \
    static struct spi_operation erase_sector_s25_256k_##_dummy_##_size_##_clk_ = { \
        SPI_IF_ERASE_SECTOR_S25_256K, SPI_CMD_SE_256K, _dummy_, _size_, _clk_      \
    }

#define ERASE_SECTOR_S25_256K(_dummy_, _size_, _clk_) erase_sector_s25_256k_##_dummy_##_size_##_clk_

/*****************************************************************************/
SET_READ_STD(0, INFINITE, 0);
SET_READ_STD(0, INFINITE, 20);
SET_READ_STD(0, INFINITE, 33);
SET_READ_STD(0, INFINITE, 40);
SET_READ_STD(0, INFINITE, 50);
SET_READ_STD(0, INFINITE, 54);
SET_READ_STD(0, INFINITE, 66);
SET_READ_STD(0, INFINITE, 80);
SET_READ_STD(0, INFINITE, 90);
SET_READ_STD(0, INFINITE, 108);

SET_READ_FAST(1, INFINITE, 50);
SET_READ_FAST(1, INFINITE, 64);
SET_READ_FAST(1, INFINITE, 80);
SET_READ_FAST(1, INFINITE, 104);
SET_READ_FAST(1, INFINITE, 108);
SET_READ_FAST(1, INFINITE, 133);
SET_READ_FAST(1, INFINITE, 166);

SET_READ_DUAL(1, INFINITE, 54);
SET_READ_DUAL(1, INFINITE, 64);
SET_READ_DUAL(1, INFINITE, 80);
SET_READ_DUAL(1, INFINITE, 104);
SET_READ_DUAL(1, INFINITE, 108);
SET_READ_DUAL(1, INFINITE, 133);
SET_READ_DUAL(1, INFINITE, 152);

SET_READ_QUAD(1, INFINITE, 80);
SET_READ_QUAD(1, INFINITE, 108);
SET_READ_QUAD(1, INFINITE, 134);

SET_READ_DUAL_ADDR(1, INFINITE, 54);
SET_READ_DUAL_ADDR(1, INFINITE, 64);
SET_READ_DUAL_ADDR(0, INFINITE, 80);
SET_READ_DUAL_ADDR(1, INFINITE, 80);
SET_READ_DUAL_ADDR(2, INFINITE, 108);
SET_READ_DUAL_ADDR(1, INFINITE, 133);
SET_READ_DUAL_ADDR(2, INFINITE, 134);
SET_READ_DUAL_ADDR(1, INFINITE, 134);
SET_READ_DUAL_ADDR(3, INFINITE, 0);

SET_READ_QUAD_ADDR(2, INFINITE, 80);
SET_READ_QUAD_ADDR(5, INFINITE, 108);
SET_READ_QUAD_ADDR(3, INFINITE, 125);

// -----------------------------------------------------------------------------
SET_WRITE_STD(0, 256, 0);
SET_WRITE_STD(0, 256, 50);
SET_WRITE_STD(0, 256, 64);
SET_WRITE_STD(0, 256, 80);
SET_WRITE_STD(0, 256, 104);
SET_WRITE_STD(0, 256, 108);
SET_WRITE_STD(0, 256, 133);
SET_WRITE_STD(0, 256, 166);

SET_WRITE_DUAL(0, 256, 108);
SET_WRITE_DUAL(0, 256, 90);

SET_WRITE_QUAD(0, 256, 80);
SET_WRITE_QUAD(0, 256, 108);
SET_WRITE_QUAD(0, 256, 90);

SET_WRITE_DUAL_ADDR(0, 256, 108);
SET_WRITE_DUAL_ADDR(0, 256, 90);

SET_WRITE_QUAD_ADDR(0, 256, 108);
SET_WRITE_QUAD_ADDR_144(0, 256, 90);

SET_ERASE_SECTOR_64K(0, _64K, 0);
SET_ERASE_SECTOR_64K(0, _64K, 50);
SET_ERASE_SECTOR_64K(0, _64K, 64);
SET_ERASE_SECTOR_64K(0, _64K, 66);
SET_ERASE_SECTOR_64K(0, _64K, 75);
SET_ERASE_SECTOR_64K(0, _64K, 80);
SET_ERASE_SECTOR_64K(0, _64K, 86);
SET_ERASE_SECTOR_64K(0, _64K, 104);
SET_ERASE_SECTOR_64K(0, _64K, 108);
SET_ERASE_SECTOR_64K(0, _64K, 133);
SET_ERASE_SECTOR_64K(0, _64K, 166);

SET_ERASE_SECTOR_256K(0, _256K, 133);
SET_ERASE_SECTOR_256K(0, _256K, 104);
SET_ERASE_SECTOR_S25_256K(0, _256K, 133);

#endif