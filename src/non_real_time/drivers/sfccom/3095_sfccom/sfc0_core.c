// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc controler ops
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"
#include "sfc_addr_define.h"
#include "sfc_cfi.h"
#include "sfc0_core.h"

static void sfc_core_pp_fail_process(const hisfc_core_host *c_host)
{
    if (HISFC_READ((c_host), SFC_INT_RAW_STATUS_OFFSET_ADDR) & HISFC_INT_STA_PP_FAIL) {
        HISFC_WRITE((c_host), SFC_INT_CLEAR_OFFSET_ADDR, HISFC_INT_STA_PP_FAIL);
        LOG(LOG_ERROR, "sfc%u pp failed", (c_host)->bus);
    }

    return;
}

void sfc_core_wait_cpu_finish(const hisfc_core_host *c_host)
{
    ulong timeout = jiffies + usecs_to_jiffies(SFC_CPU_FINISH_MAX_CNT);

    while ((HISFC_READ((c_host), SFC_CMD_CONFIG_OFFSET_ADDR) & HISFC351_CMD_CONFIG_START)) {
        if (time_after(jiffies, timeout)) {
            LOG(LOG_ERROR, "cmd wait cpu finish timeout");
            break;
        }
    }
    sfc_core_pp_fail_process(c_host);

    return;
}

s32 sfc_core_release_spi_lock(hisfc_spi *spi)
{
    hisfc_core_host *host = NULL;

    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc_core_release_spi_lock spi is NULL");
        return -EINVAL;
    }

    host = (hisfc_core_host *)spi->host;

    /* Set bit0 and bit20 to 0. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR, HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_NOLOCK));

    return 0;
}

s32 sfc_core_read_reg_by_cmd(hisfc_spi *spi, u32 cmd, u8 iftype, u32 *value)
{
    hisfc_core_host *host = NULL;

    if (!spi || !value) {
        LOG(LOG_ERROR, "spi or value is NULL.");
        return -EINVAL;
    }

    host = (hisfc_core_host *)spi->host;
    if (!host) {
        LOG(LOG_ERROR, "spi->host is NULL.");
        return -EINVAL;
    }

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, cmd);

    /* Only one u8 data can be read. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_MEM_IF_TYPE(iftype) |
                HISFC351_CMD_CONFIG_DATA_EN |
                HISFC351_CMD_CONFIG_RW_READ |
                HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) |
                HISFC351_CMD_CONFIG_START);

    sfc_core_wait_cpu_finish(host);

    *value = HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR);

    return 0;
}

static s32 sfc_core_write_enable_and_judge(hisfc_spi *spi, u8 iftype)
{
    u32 status = 0;
    s32 ret;

    ret = spi->driver->write_enable(spi);
    if (ret) {
        LOG(LOG_ERROR, "write_enable failed");
        return ret;
    }

    /* Check whether the write function is enabled successfully. */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, iftype, &status);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash status register failed(%d)", ret);
        return ret;
    }

    if (!(SPI_CMD_SR_WEL & status)) {
        LOG(LOG_ERROR, "status(%u) is not right", status);
        return -EBUSY;
    }

    return 0;
}

s32 sfc_core_write_reg_by_cmd(hisfc_spi *spi, u8 cmd, u8 iftype, u8 len, u32 value)
{
    s32 ret;
    hisfc_core_host *host = NULL;

    if ((spi == NULL) || (spi->host == NULL)) {
        LOG(LOG_ERROR, "sfc_core_write_reg_by_cmd spi or spi->host is NULL");
        return -EINVAL;
    }
    host = (hisfc_core_host *)spi->host;

    if (len > REG_WR_CMD_LEN) {
        LOG(LOG_ERROR, "len(%u) is invalid", len);
        return -EINVAL;
    }
    ret = sfc_core_write_enable_and_judge(spi, iftype);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_write_enable_and_judge failed(%d)!", ret);
        return ret;
    }

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, cmd);
    /* The write line operation mode is used by default. */
    HISFC_WRITE(host, SFC_CMD_DATABUF_0_OFFSET_ADDR, value);
    /* Configure the CMD configuration register. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_MEM_IF_TYPE(iftype) |
                HISFC351_CMD_CONFIG_DATA_CNT(len) |
                HISFC351_CMD_CONFIG_DATA_EN |
                HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) |
                HISFC351_CMD_CONFIG_START);
    udelay(1);

    sfc_core_wait_cpu_finish(host);

    return 0;
}

s32 sfc_core_read_any_reg(hisfc_spi *spi, u32 reg_addr, u8 iftype, u8 *value, u8 is_lock)
{
    hisfc_core_host *host = NULL;

    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc_core_read_any_reg spi is NULL");
        return -EINVAL;
    }

    host = (hisfc_core_host *)spi->host;
    if ((!value) || (!host)) {
        LOG(LOG_ERROR, "input err value is NULL.");
        return -EINVAL;
    }

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_RDAR);
    HISFC_WRITE(host, SFC_CMD_ADDR_OFFSET_ADDR, reg_addr);
    /* Only one u8 data can be read. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(is_lock)
                | HISFC351_CMD_CONFIG_MEM_IF_TYPE(iftype)
                | HISFC351_CMD_CONFIG_DUMMY_CNT(1)
                | HISFC351_CMD_CONFIG_DATA_EN
                | HISFC351_CMD_CONFIG_ADDR_EN
                | HISFC351_CMD_CONFIG_RW_READ
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_START);

    sfc_core_wait_cpu_finish(host);

    *value = (u8)HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR);

    return 0;
}

s32 sfc_core_write_any_reg(hisfc_spi *spi, u8 iftype, u8 len, u32 value, u32 addr)
{
    hisfc_core_host *host = NULL;
    s32 ret;

    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc_core_write_any_reg spi is NULL");
        return -EINVAL;
    }

    ret = spi->driver->write_enable(spi);
    if (ret) {
        LOG(LOG_ERROR, "write_enable failed");
        return ret;
    }

    udelay(1);

    host = (hisfc_core_host *)spi->host;
    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_WRAR);
    HISFC_WRITE(host, SFC_CMD_ADDR_OFFSET_ADDR, addr);
    HISFC_WRITE(host, SFC_CMD_DATABUF_0_OFFSET_ADDR, value);
    /* Configure the CMD configuration register. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_MEM_IF_TYPE(iftype) |
                HISFC351_CMD_CONFIG_DATA_CNT(len) |
                HISFC351_CMD_CONFIG_DATA_EN |
                HISFC351_CMD_CONFIG_ADDR_EN |
                HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) |
                HISFC351_CMD_CONFIG_START);
    udelay(1);

    sfc_core_wait_cpu_finish(host);

    return 0;
}

s32 sfc_core_modify_any_reg(hisfc_spi *spi, u32 reg_addr, u8 mask, u8 val, u8 is_lock)
{
    s32 ret;
    u8 reg_val = 0;

    ret = sfc_core_read_any_reg(spi, reg_addr, 0, &reg_val, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read reg val failed(%d)", ret);
        return ret;
    }

    reg_val &= (~mask);
    reg_val |= (mask & val);

    ret = sfc_core_write_any_reg(spi, 0, 1, (u32)reg_val, reg_addr);
    if (ret) {
        LOG(LOG_ERROR, "set reg addr %u val %u failed", reg_addr, reg_val);
        return ret;
    }

    return ret;
}

#if SFC_SECTION("spansion flash interface")
static s32 sfc_core_fsxx_check_hybrid_sector_pos(hisfc_spi *spi, unsigned long addr_area, u8 is_lock, u8 *at_top)
{
    u8 cr1v = 0;
    s32 ret;

    ret = sfc_core_read_any_reg(spi, SPANSION_CR1V_REG_ADDR(addr_area), spi->read->iftype, &cr1v, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read cr1v failed(%d)", ret);
        return ret;
    }
    *at_top = (cr1v & SECTOR_POS_MASK);

    return 0;
}

static s32 sfc_core_fsxx_check_sector_arch(hisfc_spi *spi, unsigned long addr_area, u8 is_lock, u8 *is_uniform_sec)
{
    u8 cr3v = 0;
    s32 ret;

    ret = sfc_core_read_any_reg(spi, SPANSION_CR3V_REG_ADDR(addr_area), spi->read->iftype, &cr3v, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read cr3v failed(%d)", ret);
        return ret;
    }
    *is_uniform_sec = (cr3v & SECTOR_ARCH_MASK);

    return 0;
}

static s32 sfc_core_fs01gs_init_para_check(hisfc_core_host *host, u8 sec_arch, u8 sec_pos)
{
    if (host == NULL) {
        LOG(LOG_ERROR, "para host is NULL");
        return -EFAULT;
    }

    if ((sec_arch != UNIFORM_SECTOR_ARCH) && (sec_arch != HYBRID_SECTOR_ARCH)) {
        LOG(LOG_ERROR, "para host or arch type %u err", sec_arch);
        return -EINVAL;
    }

    if ((sec_pos != SECTOR_4KB_AT_TOP) && (sec_pos != SECTOR_4KB_AT_BOTTOM)) {
        LOG(LOG_ERROR, "para sec pos %u err", sec_pos);
        return -EINVAL;
    }

    return 0;
}

/*
 * The main Flash array is divided into erase units called physical sectors of 256 KBytes.
 * The FS01GS contains two FS512S devices stacked in a DDP. Both the lower and upper address FS512S devices
 * must be configured to define the overall sector map of the entire 1 Gbit (128 Mbyte) space selected by the CS#
 * for the DDP. The lower address FS512S may be configured for bottom parameter sectors or uniform sectors.
 * The upper address FS512S may be configured for top parameters or uniform sectors. When the lower address FS512S
 * is configured for bottom parameter sectors the upper address FS512S must be configured as uniform sectors. When
 * the upper address FS512S is configured for top parameter sectors the lower address FS512S must be configured
 * as uniform sectors. In this way, the overall address space of the DDP may have bottom, or top parameter sectors,
 * or uniform sectors. No other configurations are supported
 */
static s32 sfc_core_fs01gs_init_flash_mem_by_addr(hisfc_spi *spi, unsigned long addr_area, u8 is_lock,
                                                  u8 sec_arch, u8 sec_pos)
{
    hisfc_core_host *host;
    u8 cr3v = 0;
    u8 cr1v = 0;
    s32 ret;

    host = (hisfc_core_host *)spi->host;
    ret = sfc_core_fs01gs_init_para_check(host, sec_arch, sec_pos);
    if (ret) {
        return ret;
    }

    ret = sfc_core_read_any_reg(spi, SPANSION_CR3V_REG_ADDR(addr_area), spi->read->iftype, &cr3v, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read cr3v failed(%d)", ret);
        return ret;
    }

    if (sec_arch == (cr3v & SECTOR_ARCH_MASK)) {
        if ((cr3v & SECTOR_ARCH_MASK) == UNIFORM_SECTOR_ARCH) {
            return 0;
        }
    } else {
        /* set arch */
        cr3v &= ~SECTOR_ARCH_MASK;
        cr3v |= (sec_arch & SECTOR_ARCH_MASK);
        ret = sfc_core_write_any_reg(spi, 0, 1, (u32)cr3v, SPANSION_CR3V_REG_ADDR(addr_area));
        if (ret) {
            LOG(LOG_ERROR, "set addr 0x%lx arch %u failed", addr_area, sec_arch);
            return ret;
        }
    }

    /* set sec pos */
    ret = sfc_core_read_any_reg(spi, SPANSION_CR1V_REG_ADDR(addr_area), spi->read->iftype, &cr1v, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read cr1v failed(%d)", ret);
        return ret;
    }

    if (sec_pos == (cr1v & SECTOR_POS_MASK)) {
        return 0;
    }

    /* set sec pos */
    cr1v &= ~SECTOR_POS_MASK;
    cr1v |= (sec_pos & SECTOR_POS_MASK);
    ret = sfc_core_write_any_reg(spi, 0, 1, (u32)cr1v, SPANSION_CR1V_REG_ADDR(addr_area));
    if (ret) {
        LOG(LOG_ERROR, "set addr 0x%lx sec pos %u failed", addr_area, sec_pos);
        return ret;
    }

    return ret;
}

/*
 * Initializes the flash memory of the S70fs01gs series. The current code supports only 256 KB and 4 KB address 0.
 */
s32 sfc_core_fs01gs_init_flash_mem(hisfc_spi *spi, u8 is_lock)
{
    s32 ret;

    if (spi == NULL) {
        LOG(LOG_ERROR, "fs01gs_init_flash_mem spi is NULL");
        return -EINVAL;
    }

    ret = sfc_core_fs01gs_init_flash_mem_by_addr(spi, SPANSION_S70FS01GS_FIRST_HALF_ADDR,
                                                 is_lock, HYBRID_SECTOR_ARCH, SECTOR_4KB_AT_BOTTOM);
    if (ret) {
        LOG(LOG_ERROR, "init first half failed(%d)", ret);
        return ret;
    }
    ret = sfc_core_fs01gs_init_flash_mem_by_addr(spi, SPANSION_S70FS01GS_SECOND_HALF_ADDR,
                                                 is_lock, UNIFORM_SECTOR_ARCH, SECTOR_4KB_AT_BOTTOM);
    if (ret) {
        LOG(LOG_ERROR, "init second half failed(%d)", ret);
        return ret;
    }

    return ret;
}

/*
 * Initializes the flash memory of the fs512s series. The current code supports only 256 KB and 4 KB address 0.
 */
s32 sfc_core_fs512s_init_flash_mem(hisfc_spi *spi, u8 is_lock)
{
    s32 ret;

    if (spi == NULL) {
        LOG(LOG_ERROR, "fs512s_init_flash_mem spi is NULL");
        return -EINVAL;
    }

    ret = sfc_core_fs01gs_init_flash_mem_by_addr(spi, SPANSION_S70FS01GS_FIRST_HALF_ADDR,
                                                 is_lock, UNIFORM_SECTOR_ARCH, SECTOR_4KB_AT_BOTTOM);
    if (ret) {
        LOG(LOG_ERROR, "init fs512s uniform sector failed(%d)", ret);
        return ret;
    }

    return ret;
}

static s32 sfc_core_4kb_subsector_erase(hisfc_core_host *host, hisfc_spi *spi, u32 addr, u32 len, u8 is_lock)
{
    s32 ret;

    if (spi->chipsize < (addr + len)) {
        LOG(LOG_ERROR, "Input para addr:%u and len:%u is beyond!", addr, len);
        return -EINVAL;
    }
    /* _4K align for input addr and len */
    if (((addr & (_4K - 1)) != 0) || ((len & (_4K - 1)) != 0)) {
        LOG(LOG_ERROR, "Do not _4k align for input addr or len !");
        return -EINVAL;
    }

    while (len) {
        ret = sfc_core_reg_erase_one_block(host, spi, addr, is_lock, SECTOR_TYPE_4KB);
        if (ret) {
            LOG(LOG_ERROR, "sfc erase _4k failed(%d)!", ret);
            return ret;
        }
        addr += _4K;
        len -= _4K;
    }

    return 0;
}

static s32 sfc_core_spansionfsxx_bottom_4k_erase(hisfc_core_host *host, hisfc_spi *spi,
                                                 u32 addr, u8 is_lock)
{
    u8 is_uniform_sec = 0;
    s32 ret;

    ret = sfc_core_fsxx_check_sector_arch(spi, addr, is_lock, &is_uniform_sec);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_fsxx_check_sector_arch failed(%d)", ret);
        return ret;
    }
    LOG(LOG_INFO, "is_uniform_sec = %u", is_uniform_sec);
    if (!is_uniform_sec) {
        ret = sfc_core_4kb_subsector_erase(host, spi, 0, (SECTOR_4KB_CNT * _4K), is_lock);
        if (ret) {
            LOG(LOG_ERROR, "sfc_core_4kb_subsector_erase failed(%d)", ret);
            return ret;
        }
    }

    return 0;
}

s32 sfc_core_spansionfsxx_erase(hisfc_spi *spi, unsigned long long addr, unsigned long long len, u8 is_lock)
{
    s32 ret;
    hisfc_core_host *host = NULL;
    u8 at_top = 0;

    if ((spi == NULL) || (spi->driver == NULL)) {
        LOG(LOG_ERROR, "sfc_core_spansionfsxx_erase spi or spi->driver is NULL");
        return -EINVAL;
    }
    host = (hisfc_core_host *)spi->host;

    /* Check the location of the sub-sector according to the default configuration. */
    if (((addr == 0) && (len >= spi->erasesize)) || ((u32)(spi->chipsize) - spi->erasesize == (u32)addr)) {
        ret = sfc_core_fsxx_check_hybrid_sector_pos(spi, 0, is_lock, &at_top);
        if (ret) {
            LOG(LOG_ERROR, "sfc_core_fsxx_check_hybrid_sector_pos failed(%d)", ret);
            return ret;
        }
        if (SECTOR_4KB_AT_TOP == at_top) {
            LOG(LOG_WARN, "warning: cr1v is modified");
        }
    }

    if ((addr == 0x0) && (len >= spi->erasesize)) {
        ret = sfc_core_spansionfsxx_bottom_4k_erase(host, spi, (u32)addr, is_lock);
        if (ret) {
            LOG(LOG_ERROR, "spi_flash_spansionfsxx_top_4k_erase failed(%d)", ret);
            return ret;
        }
    }

    ret = sfc_core_reg_erase(spi, addr, len);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_erase sector_erase failed(%d)", ret);
        return ret;
    }

    return 0;
}

#endif

s32 sfc_core_check_addr_len(hisfc_spi *spi, loff_t addr, size_t len, u8 is_erase)
{
    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc0_flash_check_addr_len spi is NULL");
        return -EINVAL;
    }

    if (((u64)addr > spi->chipsize) || ((u64)len > spi->chipsize) || (((u64)addr + (u64)len) > spi->chipsize)) {
        LOG(LOG_ERROR, "write or read data out of range. addr 0x%llx, len %u", addr, len);
        return -EINVAL;
    }

    if (!len) {
        LOG(LOG_ERROR, "write length is 0. addr = 0x%llx", addr);
        return SFC_RW_LEN_ZERO;
    }

    /* Check Address Alignment */
    if (is_erase) {
        if ((u32)addr & (spi->erasesize - 1)) {
            LOG(LOG_ERROR, "erase start address is not aligned");
            return -EINVAL;
        }

        if ((u32)len & (spi->erasesize - 1)) {
            LOG(LOG_ERROR, "erase length is not aligned");
            return -EINVAL;
        }
    }

    if (spi->erase->size == 0) {
        LOG(LOG_ERROR, "SFC erase sector size is wrong, size = %u\n", spi->erase->size);
        return -EINVAL;
    }

    return 0;
}

static void sfc_core_reg_read_buf(const hisfc_spi *spi, u32 spi_start_addr, u32 size, u8 *buffer, u8 is_lock)
{
    hisfc_core_host *host = NULL;
    u8 tmp[MIN_BUF_LEN];
    u8 *ptr = buffer;
    s32 index = 0;
    u32 numread;

    if (size > HISFC_REG_BUF_SIZE) {
        LOG(LOG_ERROR, "reg read out of reg range.");
        return ;
    }

    host = (hisfc_core_host *)spi->host;
    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, spi->read->cmd);
    HISFC_WRITE(host, SFC_CMD_ADDR_OFFSET_ADDR, (spi_start_addr & HISFC350_CMD_ADDR_MASK));
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(is_lock)
                | HISFC351_CMD_CONFIG_MEM_IF_TYPE(spi->read->iftype)
                | HISFC351_CMD_CONFIG_DATA_CNT(size)
                | HISFC351_CMD_CONFIG_RW_READ
                | HISFC351_CMD_CONFIG_DATA_EN
                | HISFC351_CMD_CONFIG_DUMMY_CNT(spi->read->dummy)
                | HISFC351_CMD_CONFIG_ADDR_EN
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);

    /* Read of data greater than or equal to four bytes */
    numread = (size & ~0x03);
    while (numread) {
        *(u32 *)ptr = HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR + index);
        ptr += BUF_READ_OFF;
        index += BUF_READ_OFF;
        numread -= BUF_READ_OFF;
    }
    /* Reads of less than four bytes of data */
    numread = (size & 0x03);
    if (numread) {
        *(u32 *)tmp = HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR + index);
        if (memcpy_s(ptr, sizeof(tmp), tmp, numread)) {
            LOG(LOG_ERROR, "read memcpy failed!");
        }
    }

    return;
}

s32 sfc_core_s70fs01gs_reg_read(hisfc_spi *spi, loff_t from, size_t len, size_t *retlen, u8 *buf)
{
    size_t temp_retlen_second = 0;
    size_t temp_retlen_first = 0;
    s32 ret;

    /* S70fs01gs Reads Across 64 MB Boundary */
    if (((u64)from < S70FS01GS_BOUND_ADDR) && ((u64)((u64)from + len) > S70FS01GS_BOUND_ADDR)) {
        ret = sfc_core_reg_read(spi, from, S70FS01GS_BOUND_ADDR - from, &temp_retlen_first, buf);
        if (ret) {
            *retlen = temp_retlen_first;
            LOG(LOG_ERROR, "sfc reg read first failed(%d), retlen1=%u", ret, (u32)temp_retlen_first);

            return ret;
        }

        ret = sfc_core_reg_read(spi, S70FS01GS_BOUND_ADDR, from + len - S70FS01GS_BOUND_ADDR,
                                &temp_retlen_second, buf + S70FS01GS_BOUND_ADDR - from);
        *retlen = temp_retlen_first + temp_retlen_second;
        if (ret) {
            LOG(LOG_ERROR, "sfc_core_reg_read second failed ret %d, retlen2=%u, retlen=%u",
                ret, (u32)temp_retlen_second, (u32)*retlen);
        }

        return ret;
    }

    ret = sfc_core_reg_read(spi, from, len, retlen, buf);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_read full failed ret %d, retlen=%u", ret, (u32)*retlen);
        return ret;
    }

    return ret;
}

static s32 sfc_core_reg_read_prepare_check(hisfc_spi *spi, loff_t from, size_t len, size_t *retlen)
{
    s32 ret;

    if ((spi == NULL) || (spi->driver == NULL)) {
        LOG(LOG_ERROR, "sfc_core_reg_read spi or spi->driver is NULL");
        return -EINVAL;
    }

    *retlen = 0;

    ret = sfc_core_check_addr_len(spi, from, len, 0);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_read sfc0_flash_check_addr_len failed %d", ret);
        if (ret == SFC_RW_LEN_ZERO) {
            return 0;
        }

        return ret;
    }

    return 0;
}

static void sfc_core_reg_read_data(hisfc_spi *spi, loff_t from, size_t len, size_t *retlen, u8 *buf)
{
    s32 num;
    u8 *ptr = buf;
    while (len > 0) {
        num = (s32)((((u64)from + (u64)len) >= spi->chipsize) ? (spi->chipsize - (u64)from) : len);
        while (num >= HISFC_REG_BUF_SIZE) {
            sfc_core_reg_read_buf(spi, (u32)from, HISFC_REG_BUF_SIZE, ptr, SPI_OPR_LOCK);
            ptr += HISFC_REG_BUF_SIZE;
            from += HISFC_REG_BUF_SIZE;
            len -= HISFC_REG_BUF_SIZE;
            num -= HISFC_REG_BUF_SIZE;
        }

        if (num > 0) {
            sfc_core_reg_read_buf(spi, (u32)from, (u32)num, ptr, SPI_OPR_LOCK);
            from += num;
            ptr += num;
            len = (len >= (u32)num) ? len - (u32)num : 0;
        }
    }

    *retlen = (size_t)(ptr - buf);
}

s32 sfc_core_reg_read(hisfc_spi *spi, loff_t from, size_t len, size_t *retlen, u8 *buf)
{
    s32 ret;
    hisfc_core_host *host = NULL;

    ret = sfc_core_reg_read_prepare_check(spi, from, len, retlen);
    if (ret) {
        return ret;
    }

    ret = spi->driver->wait_ready(spi, SPI_OPR_LOCK);
    if (ret) {
        LOG(LOG_ERROR, "spi wait ready failed");
        goto fail;
    }

    host = (hisfc_core_host *)spi->host;
    host->set_system_clock(host, spi->read, SFC_TRUE);
    sfc_core_reg_read_data(spi, from, len, retlen, buf);
fail:
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

s32 sfc_core_reg_read_for_all(hisfc_spi *spi, loff_t from, size_t len, size_t *retlen, u8 *buf)
{
    s32 ret;

    if (spi->driver == NULL) {
        LOG(LOG_ERROR, "spi->driver is NULL");
        return -EINVAL;
    }

    if (spi->driver->read_process != NULL) {
        ret = spi->driver->read_process(spi, from, len, retlen, buf);
    } else {
        ret = sfc_core_reg_read(spi, from, len, retlen, buf);
    }

    return ret;
}

/*
 * Waiting for the completion of SFC erase, including the chip and flash memory
 */
static s32 sfc_core_wait_wip_finish(const hisfc_core_host *host, hisfc_spi *spi, u8 is_lock)
{
    s32 ret;

    sfc_core_wait_cpu_finish(host);

    udelay(1);
    ret = spi->driver->wait_ready(spi, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_wait_wip_finish sfc wait reay failed");
        return ret;
    }

    return ret;
}

static void sfc_core_memcpy_u8_to_u32(u32 *data_des, u8 *data, u32 len)
{
    u8 *pdata = NULL;
    u32 *pdata_des = NULL;
    u32 i;
    u32 tmp;
    u32 loop_num;
    u32 remain;

    if ((data == NULL) || (data_des == NULL)) {
        LOG(LOG_ERROR, "input err, data or data_des is NULL.");
        return;
    }

    if (len == 0) {
        LOG(LOG_ERROR, "input err, len = %u.", len);
        return;
    }

    pdata = data;
    pdata_des = data_des;
    /* Calculate the number of cycles shift 2 */
    loop_num = (u32)(len >> 2);
    remain = len & 0x3;

    for (i = 0; i < loop_num; i++) {
        tmp = *(u32 *)pdata;
        pdata += BUF_READ_OFF;
        *pdata_des = tmp;
        pdata_des++;
    }

    if (remain != 0) {
        if (memcpy_s((u8 *)&tmp, remain, pdata, (unsigned long)remain)) {
            LOG(LOG_ERROR, "memcpy_s remain failed");
        }
        *pdata_des = tmp;
    }

    return;
}

static s32 sfc_core_reg_write_buf(hisfc_spi *spi, u64 addr, u8 *data, u32 len, u8 is_lock)
{
    s32 ret;
    hisfc_core_host *host = NULL;

    if (data == NULL) {
        LOG(LOG_ERROR, "input err, data is NULL.");
        return -EINVAL;
    }

    if ((len > HISFC_REG_BUF_SIZE) || (len == 0)) {
        LOG(LOG_ERROR, "input err, len = %u, addr = 0x%llx.", len, addr);
        return -EINVAL;
    }

    ret = spi->driver->write_enable(spi);
    if (ret) {
        LOG(LOG_ERROR, "Write Enable failed(%d)!", ret);
        return ret;
    }

    /* Configure data based on the length of the write data. */
    host = (hisfc_core_host *)spi->host;
    sfc_core_memcpy_u8_to_u32((u32 *)(host->regbase + SFC_CMD_DATABUF_0_OFFSET_ADDR), data, len);

    /* Configuration address register */
    HISFC_WRITE(host, SFC_CMD_ADDR_OFFSET_ADDR, ((u32)addr));
    /* Configure the instruction register and write the instruction. */
    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, spi->write->cmd);
    /* Configure the CMD configuration register. */
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(is_lock)
                | HISFC351_CMD_CONFIG_MEM_IF_TYPE(spi->write->iftype)
                | HISFC351_CMD_CONFIG_DATA_CNT(len)
                | HISFC351_CMD_CONFIG_DATA_EN
                | HISFC351_CMD_CONFIG_DUMMY_CNT(spi->write->dummy)
                | HISFC351_CMD_CONFIG_ADDR_EN
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_START);

    ret = sfc_core_wait_wip_finish(host, spi, is_lock);

    return ret;
}

static s32 sfc_core_reg_write_data(hisfc_spi *spi, loff_t to, size_t len, size_t *retlen, const u8 *data)
{
    u8 *data_temp = NULL;
    u32 beyond_remain;
    u64 addr_temp;
    u32 page_bottom;
    s32 ret;

    data_temp = (u8 *)data;
    addr_temp = (u64)to;
    /* Distance from bottom of page */
    if (to >= 0 && to <= UINT_MAX) {
        page_bottom = SPI_FLASH_PAGE_SIZE - ((u64)to % SPI_FLASH_PAGE_SIZE);
    } else {
        page_bottom = 0;
    }
    /* Do not write the remainder in a spread. After that, the remainder can be divisible by 64. */
    beyond_remain = page_bottom % HISFC_REG_BUF_SIZE;

    if (len >= beyond_remain) {
        if (beyond_remain != 0) { /* Guaranteed not to spread */
            ret = sfc_core_reg_write_buf(spi, addr_temp, data_temp, beyond_remain, SPI_OPR_LOCK);
            if (ret != 0) {
                LOG(LOG_ERROR, "sfc reg write buf failed(%d)!", ret);
                return ret;
            }
            addr_temp += beyond_remain;
            data_temp += beyond_remain;
            len -= beyond_remain;
        }
    }

    while (len >= HISFC_REG_BUF_SIZE) {
        ret = sfc_core_reg_write_buf(spi, addr_temp, data_temp, HISFC_REG_BUF_SIZE, SPI_OPR_LOCK);
        if (ret != 0) {
            LOG(LOG_ERROR, "sfc reg write buf failed(%d)!", ret);
            return ret;
        }
        addr_temp += HISFC_REG_BUF_SIZE;
        data_temp += HISFC_REG_BUF_SIZE;
        len -= HISFC_REG_BUF_SIZE;
    }

    if (len) {
        ret = sfc_core_reg_write_buf(spi, addr_temp, data_temp, len, SPI_OPR_LOCK);
        if (ret != 0) {
            LOG(LOG_ERROR, "sfc reg write buf failed(%d)!", ret);
            return ret;
        }
        data_temp += len;
    }

    *retlen = (size_t)(data_temp - data);

    return 0;
}

s32 sfc_core_reg_write(hisfc_spi *spi, loff_t to, size_t len, size_t *retlen, const u8 *data)
{
    s32 ret;

    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc_core_reg_write spi is NULL");
        return -EINVAL;
    }

    *retlen = 0;
    ret = sfc_core_check_addr_len(spi, to, len, 0);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_write sfc_core_check_addr_len failed %d", ret);
        if (ret == SFC_RW_LEN_ZERO) {
            return 0;
        }

        return ret;
    }

    ret = spi->driver->wait_ready(spi, SPI_OPR_LOCK);
    if (ret) {
        LOG(LOG_ERROR, "sfc wait reay failed");
        goto exit;
    }

    ret = sfc_core_reg_write_data(spi, to, len, retlen, data);
    if (ret != 0) {
        goto exit;
    }

exit:
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

s32 sfc_core_reg_erase_one_block(hisfc_core_host *host, hisfc_spi *spi,
                                 u32 offset, u8 is_lock, u8 sector_type)
{
    u8 erase_cmd = spi->erase->cmd;
    if (spi->driver->wait_ready(spi, is_lock)) {
        return -EBUSY;
    }

    (void)spi->driver->write_enable(spi);
    host->set_system_clock(host, spi->erase, SFC_TRUE);

    if (SECTOR_TYPE_4KB == sector_type) {
        erase_cmd = SPI_CMD_SE_4K;
    }

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, erase_cmd);
    HISFC_WRITE(host, SFC_CMD_ADDR_OFFSET_ADDR, (offset & HISFC350_CMD_ADDR_MASK));
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(is_lock)
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_MEM_IF_TYPE(spi->erase->iftype)
                | HISFC351_CMD_CONFIG_DUMMY_CNT(0)
                | HISFC351_CMD_CONFIG_ADDR_EN
                | HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);

    return 0;
}

s32 sfc_core_reg_erase(hisfc_spi *spi, unsigned long long addr, unsigned long long len)
{
    s32 ret;
    hisfc_core_host *host = NULL;
    unsigned long long temp_addr = addr;
    unsigned long long temp_len = len;

    if (spi == NULL) {
        LOG(LOG_ERROR, "sfc_core_reg_read spi is NULL");
        return -EINVAL;
    }

    host = (hisfc_core_host *)spi->host;

    ret = sfc_core_check_addr_len(spi, temp_addr, temp_len, 1);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_read sfc0_flash_check_addr_len failed %d", ret);
        if (ret == SFC_RW_LEN_ZERO) {
            return 0;
        }

        return ret;
    }

    while (temp_len) {
        ret = sfc_core_reg_erase_one_block(host, spi, (u32)temp_addr, SPI_OPR_LOCK, SECTOR_TYPE_DEFAULT);
        if (ret != 0) {
            LOG(LOG_ERROR, "erase offset is 0x%llx, length is 0x%llx, ret %d", temp_addr, len, ret);
            goto FAIL;
        }

        temp_addr += spi->erase->size;
        temp_len -= spi->erase->size;
    }
    /* Ensure that the last erase operation is complete. Otherwise, data read errors may occur
     * if the flash memory does not complete the operation after the last erase command is issued. */
    ret = sfc_core_wait_wip_finish(host, spi, SPI_OPR_LOCK);

FAIL:
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

s32 sfc_core_bus_addr_align_detect(loff_t addr)
{
    if ((u32)addr & BUS_ADDR_ALIGN_MASK) {
        LOG(LOG_ERROR, "bus rw addr is not aligned.");
        return -EINVAL;
    }

    return 0;
}

void sfc_core_read_ids(hisfc_core_host *host, u32 cs, u8 *buffer)
{
    s32 regindex = 0;
    u32 numread = 8; /* 8: The flash ID contains a maximum of eight bytes. */
    u32 *ptr = (u32 *)buffer;

    if (host->set_host_addr_mode) {
        host->cfg_addr_cs = cs;
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
    }

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_RDID);
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_NOLOCK)
                | HISFC351_CMD_CONFIG_SEL_CS(cs)
                | HISFC351_CMD_CONFIG_RW_READ
                | HISFC351_CMD_CONFIG_DATA_EN
                | HISFC351_CMD_CONFIG_DATA_CNT(numread)
                | HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);

    while (numread) {
        *ptr = HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR + regindex);
        ptr += 1;
        regindex += BUF_READ_OFF;
        numread -= BUF_READ_OFF;
    }

    memcpy_s(&host->flash_id[cs][0], SFC_MAX_ID_LEN, buffer, SFC_MAX_ID_LEN);
    return;
}

s32 sfc_core_iftype_check(u32 iftype, u32 is_write)
{
    u32 i;
    const s32 iftype_read[] = {
        SPI_IF_READ_STD,
        SPI_IF_READ_FAST,
        SPI_IF_READ_DUAL,
        SPI_IF_READ_DUAL_ADDR,
        SPI_IF_READ_QUAD,
        SPI_IF_READ_QUAD_ADDR,
        0,
    };

    const s32 iftype_write[] = {
        SPI_IF_WRITE_STD,
        SPI_IF_WRITE_DUAL,
        SPI_IF_WRITE_DUAL_ADDR,
        SPI_IF_WRITE_QUAD,
        SPI_IF_WRITE_QUAD_ADDR,
        0,
    };

    if (is_write) {
        for (i = 0; iftype_write[i]; i++) {
            if (iftype == iftype_write[i]) {
                return 0;
            }
        }
    } else {
        for (i = 0; iftype_read[i]; i++) {
            if (iftype == iftype_read[i]) {
                return 0;
            }
        }
    }

    LOG(LOG_ERROR, "sfc_core_iftype_check failed");

    return -EINVAL;
}

static void sfc_core_update_iftype_and_clock(hisfc_spi *spi, u32 is_write)
{
    s32 ix;
    s32 iftype_read[] = {
        SPI_IF_READ_STD, HISFC350_IFCYCLE_STD, SPI_IF_READ_FAST, HISFC350_IFCYCLE_STD,
        SPI_IF_READ_DUAL, HISFC350_IFCYCLE_DUAL, SPI_IF_READ_DUAL_ADDR, HISFC350_IFCYCLE_DUAL_ADDR,
        SPI_IF_READ_QUAD, HISFC350_IFCYCLE_QUAD, SPI_IF_READ_QUAD_ADDR, HISFC350_IFCYCLE_QUAD_ADDR,
        0, 0,
    };
    s32 iftype_write[] = {
        SPI_IF_WRITE_STD, HISFC350_IFCYCLE_STD, SPI_IF_WRITE_DUAL, HISFC350_IFCYCLE_DUAL,
        SPI_IF_WRITE_DUAL_ADDR, HISFC350_IFCYCLE_DUAL_ADDR, SPI_IF_WRITE_QUAD, HISFC350_IFCYCLE_QUAD,
        SPI_IF_WRITE_QUAD_ADDR, HISFC350_IFCYCLE_QUAD_ADDR, 0, 0,
    };

    if (is_write) {
        for (ix = 0; iftype_write[ix]; ix += 2) { // offset 2
            if (spi->write->iftype == iftype_write[ix]) {
                spi->write->iftype = (u8)iftype_write[ix + 1];
                break;
            }
        }
        hisfc351_get_best_clock(&spi->write->clock);
    } else {
        for (ix = 0; iftype_read[ix]; ix += 2) { // offset 2
            if (spi->read->iftype == iftype_read[ix]) {
                spi->read->iftype = (u8)iftype_read[ix + 1];
                break;
            }
        }
        hisfc351_get_best_clock(&spi->read->clock);
    }

    return;
}

static s32 sfc_core_macronix_quad_enable(hisfc_spi *spi, s32 enable)
{
    s32 ret;
    u32 val = 0;

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, 0, &val);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_read_reg_by_cmd error %d", ret);
        return ret;
    }

    LOG(LOG_PRINT, "sta %u", val);
    (void)spi->driver->write_enable(spi);
    val = (enable) ? (val | SR_QUAD_EN_MX) : (val & (~SR_QUAD_EN_MX));
    ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_MT25_WRSR, 0, 1, val);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_write_reg_by_cmd failed");
        return ret;
    }

    ret = spi->driver->wait_ready(spi, 0);
    if (ret) {
        LOG(LOG_ERROR, "Macronix wait_ready failed");
        return ret;
    }
    val = 0;
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, 0, &val);
    if (ret) {
        LOG(LOG_ERROR, "Macronix Quad bit not set ret %d", ret);
        return -EINVAL;
    }

    if (enable) {
        if (!(val & SR_QUAD_EN_MX)) {
            LOG(LOG_ERROR, "Macronix Quad bit not set val %u", val);
            return -EINVAL;
        }
    } else {
        if (val & SR_QUAD_EN_MX) {
            LOG(LOG_ERROR, "Macronix Quad bit not clr val %u", val);
            return -EINVAL;
        }
    }

    return 0;
}

static s32 sfc_core_micron_quad_enable(hisfc_spi *spi, s32 enable)
{
    s32 ret;
    u32 val;

    ret = sfc_core_read_reg_by_cmd(spi, SPINOR_OP_RD_EVCR, 0, &val);
    if (ret) {
        LOG(LOG_ERROR, "reading EVCR error %d ", ret);
        return ret;
    }

    (void)spi->driver->write_enable(spi);
    /* set EVCR, enable quad I/O */
    val = (enable) ? (val & ~EVCR_QUAD_EN_MICRON) : (val | EVCR_QUAD_EN_MICRON);
    ret = sfc_core_write_reg_by_cmd(spi, SPINOR_OP_WD_EVCR, 0, 1, val);
    if (ret) {
        LOG(LOG_ERROR, "writing EVCR register error %d", ret);
        return ret;
    }

    ret = spi->driver->wait_ready(spi, 0);
    if (ret) {
        LOG(LOG_ERROR, "micronix wait_ready failed");
        return ret;
    }

    val = 0;
    /* read EVCR and check it */
    ret = sfc_core_read_reg_by_cmd(spi, SPINOR_OP_RD_EVCR, 0, &val);
    if (ret) {
        LOG(LOG_ERROR, "reading EVCR error %d", ret);
        return ret;
    }

    if (enable) {
        if (val & EVCR_QUAD_EN_MICRON) {
            LOG(LOG_ERROR, "Micron EVCR Quad bit not clear");
            return -EINVAL;
        }
    } else {
        if (!(val & EVCR_QUAD_EN_MICRON)) {
            LOG(LOG_ERROR, "Micron EVCR Quad bit not set");
            return -EINVAL;
        }
    }

    return 0;
}

/* gd25le128e 4线待验证 */
static s32 sfc_core_gd25le128e_quad_enable(hisfc_spi *spi, s32 enable)
{
    u32 val, val1, val2;
    s32 ret;

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_GD_RDSR1, 0, &val1);
    LOG(LOG_PRINT, "val1: 0x%x", val1);
    if (ret) {
        LOG(LOG_ERROR, "reading RDSR1 error %d", ret);
        return ret;
    }

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_GD_RDSR2, 0, &val2);
    LOG(LOG_PRINT, "val2: 0x%x", val2);
    if (ret) {
        LOG(LOG_ERROR, "reading RDSR2 error %d", ret);
        return ret;
    }

    (void)spi->driver->write_enable(spi);
    /* set RDSR2, enable quad I/O */
    val2 = (enable) ? (val2 | GD_QUAD_EN) : (val2 & (~GD_QUAD_EN));
    val = ((val2 & 0xff) << 0x8) | (val1 & 0xff);
    LOG(LOG_PRINT, "val: 0x%x", val);
    ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_GD_RDSR1_2_SET, 0, GD_RDSR1_2_SET_DATA_LEN, val);
    if (ret) {
        LOG(LOG_ERROR, "writing EVCR register error %d", ret);
        return ret;
    }

    ret = spi->driver->wait_ready(spi, 0);
    if (ret) {
        LOG(LOG_ERROR, "micronix wait_ready failed");
        return ret;
    }

    val2 = 0;
    /* read EVCR and check it */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_GD_RDSR2, 0, &val2);
    LOG(LOG_PRINT, "val2: 0x%x", val2);
    if (ret) {
        LOG(LOG_ERROR, "reading RDSR2 error %d", ret);
        return ret;
    }

    if (enable) {
        if (!(val2 & GD_QUAD_EN)) {
            LOG(LOG_ERROR, "GD Quad bit not clear");
            return -EINVAL;
        }
    } else {
        if (val2 & GD_QUAD_EN) {
            LOG(LOG_ERROR, "GD Quad bit not set");
            return -EINVAL;
        }
    }

    return 0;
}

static s32 sfc_core_gd_quad_enable(hisfc_spi *spi, s32 enable, struct spi_info *spiinfo)
{
    s32 ret = 0;

    if (!strncmp(spiinfo->name, "GD25LE128E", strlen("GD25LE128E"))) {
        ret = sfc_core_gd25le128e_quad_enable(spi, enable);
    }

    return ret;
}

static s32 sfc_core_25w512b_quad_enable(hisfc_spi *spi, s32 enable)
{
    u32 val = 0;
    s32 ret;

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_HY_RDSR2, 0, &val);
    LOG(LOG_PRINT, "val: 0x%x", val);
    if (ret) {
        LOG(LOG_ERROR, "reading RDSR2 error %d", ret);
        return ret;
    }

    (void)spi->driver->write_enable(spi);
    /* set RDSR2, enable quad I/O */
    val = (enable) ? (val | HY_QUAD_EN) : (val & (~HY_QUAD_EN));
    LOG(LOG_PRINT, "val: 0x%x", val);

    ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_HY_RDSR2_SET, 0, 1, val);
    if (ret) {
        LOG(LOG_ERROR, "writing EVCR register error %d", ret);
        return ret;
    }

    ret = spi->driver->wait_ready(spi, 0);
    if (ret) {
        LOG(LOG_ERROR, "micronix wait_ready failed");
        return ret;
    }

    val = 0;
    /* read EVCR and check it */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_GD_RDSR2, 0, &val);
    LOG(LOG_PRINT, "val: 0x%x", val);
    if (ret) {
        LOG(LOG_ERROR, "reading RDSR2 error %d", ret);
        return ret;
    }

    if (enable) {
        if (!(val & HY_QUAD_EN)) {
            LOG(LOG_ERROR, "HY Quad bit not clear");
            return -EINVAL;
        }
    } else {
        if (val & HY_QUAD_EN) {
            LOG(LOG_ERROR, "HY Quad bit not set");
            return -EINVAL;
        }
    }

    return 0;
}

static s32 sfc_core_set_quad_mode(hisfc_spi *spi, s32 enable, struct spi_info *spiinfo)
{
    s32 ret = 0;

    switch (JEDEC_MFR(spiinfo)) {
        case CFI_MFR_MACRONIX:
            ret = sfc_core_macronix_quad_enable(spi, enable);
            if (ret) {
                LOG(LOG_ERROR, "Macronix quad-read not enabled %d", ret);
                return -EINVAL;
            }
            break;
        case CFI_MFR_MICRON:
            ret = sfc_core_micron_quad_enable(spi, enable);
            if (ret) {
                LOG(LOG_ERROR, "Micron quad-read not enabled");
                return -EINVAL;
            }
            break;
        case CFI_MFR_GD:
            ret = sfc_core_gd_quad_enable(spi, enable, spiinfo);
            if (ret) {
                LOG(LOG_ERROR, "GD quad-read not enabled");
                return -EINVAL;
            }
            break;
        case CFI_MFR_HY:
            ret = sfc_core_25w512b_quad_enable(spi, enable);
            if (ret) {
                LOG(LOG_ERROR, "HY quad-read not enabled");
                return -EINVAL;
            }
            break;
        case CFI_MFR_CYPRESS:
            break;
        default:
            LOG(LOG_ERROR, "Spansion or other quad-read not enabled");
            return -EINVAL;
    }

    return ret;
}


s32 sfc_core_spi_iftype_update(hisfc_core_host *host, u32 chipselect, u32 is_write, u32 iftype)
{
    u8 ids[SFC_MAX_ID_LEN] = {0};
    u8 *pids = &ids[0];
    struct spi_info *spiinfo = NULL;
    hisfc_spi *spi = NULL;
    struct spi_operation temp[1] = { 0 };
    s32 ret;
    u8 sup_quad_write;
    u8 sup_quad_read;
    s32 en_quad;

    spi = &(host->spi[chipselect]);

    sfc_core_read_ids(host, chipselect, pids);
    spiinfo = sfc_spi_serach_ids(g_hisfc_spi_info_table, pids);
    if (!spiinfo) {
        LOG(LOG_ERROR, "Spi(cs%u): find unrecognized spi flash.", chipselect);
        return -EINVAL;
    }

    sfc_spi_search_rw(spiinfo, temp, iftype, HISFC_SUPPORT_MAX_DUMMY,
                      (is_write ? (SFC_SERACH_WRITE) : (SFC_SERACH_READ)));
    if (!(temp[0].iftype & iftype)) {
        LOG(LOG_ERROR, "Spi(cs%u): iftype %u not support", chipselect, iftype);
        return -EINVAL;
    }

    if (is_write) {
        (void)memcpy_s(spi->write, sizeof(struct spi_operation), temp, sizeof(struct spi_operation));
    } else {
        (void)memcpy_s(spi->read, sizeof(struct spi_operation), temp, sizeof(struct spi_operation));
    }
    LOG(LOG_PRINT, "Spi(cs%u): switch rw %u in iftype %u, out iftype %u",
        chipselect, is_write, iftype, temp[0].iftype);
    sfc_core_update_iftype_and_clock(spi, is_write);

    sup_quad_write = is_write && ((temp[0].iftype & SPI_IF_WRITE_QUAD) || (temp[0].iftype & SPI_IF_WRITE_QUAD_ADDR));
    sup_quad_read = !is_write && ((temp[0].iftype & SPI_IF_READ_QUAD) || (temp[0].iftype & SPI_IF_READ_QUAD_ADDR));
    LOG(LOG_PRINT, "cs%u:is_write%u, iftype%u quad disable", chipselect, is_write, temp[0].iftype);
    en_quad = (sup_quad_write || sup_quad_read) ? 1 : 0;
    ret = sfc_core_set_quad_mode(spi, en_quad, spiinfo);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_micron_quad_enable err");
        return ret;
    }

    LOG(LOG_PRINT, "read iftype:%u,cmd %u, write:iftype %u,cmd %u",
        spi->read->iftype, spi->read->cmd, spi->write->iftype, spi->write->cmd);
    LOG(LOG_PRINT, "dummy %u: dummy write %u", spi->read[0].dummy,
        spi->write[0].dummy);

    return ret;
}

static void sfc_core_map_iftype_and_clock(hisfc_spi *spi)
{
    sfc_core_update_iftype_and_clock(spi, 1);
    sfc_core_update_iftype_and_clock(spi, 0);

    hisfc351_get_best_clock(&spi->erase->clock);
    spi->erase->iftype = HISFC350_IFCYCLE_STD;

    return;
}

u32 sfc_core_map_chipsize(unsigned long long chipsize)
{
    u32 shift = 0;
    unsigned long long size = chipsize;

    size >>= (19 - 3); // 19: 512kb; 3: bytes->bit, is equal to div 512kbits
    while (size) {
        size >>= 1;
        shift++;
    }

    return shift;
}

static void sfc_core_controller_spi_init(const hisfc_spi *spi, s32 offset, u32 bus)
{
    u32 regval;
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    regval = HISFC_READ(host, SFC_BUS_FLASH_SIZE_OFFSET_ADDR);
    /* cs bit field indication 3 */
    regval &= ~((u32)HISFC350_BUS_FLASH_SIZE_CS0_MASK << ((u32)spi->chipselect << 3));
    /* cs bit field indication 3 */
    regval |= (sfc_core_map_chipsize(spi->chipsize) << ((u32)spi->chipselect << 3));
    HISFC_WRITE(host, SFC_BUS_FLASH_SIZE_OFFSET_ADDR, regval);
    /* cs bit field indication 2 */
    HISFC_WRITE(host, (SFC_BUS_BASE_ADDR_CS0_OFFSET_ADDR + ((u32)spi->chipselect << 2)),
                (SFC0_CS0_MEM_ADDR + bus * (SFC1_CS0_MEM_ADDR - SFC0_CS0_MEM_ADDR) + offset));

    return;
}

#ifdef CONFIG_HISFC351_SHOW_CYCLE_TIMING
static s8 *sfc_core_get_ifcycle_str(s32 ifcycle)
{
    static s8 *ifcycle_str[] = {
        "single",
        "dual",
        "dual-addr",
        "dual-cmd",
        "reserve",
        "quad",
        "quad-addr",
        "quad-cmd",
    };

    return ifcycle_str[(ifcycle & 0x07)];
}
#endif

static void sfc_core_show_spi(const hisfc_spi *spi)
{
#ifdef CONFIG_HISFC351_SHOW_CYCLE_TIMING
    if (spi->addrcycle == SFC_4BYTE_ADDR) {
        LOG(LOG_ERROR, "4 addrcycle ");
    }

    LOG(LOG_ERROR, "read:%s,%02X,%s ",
        sfc_core_get_ifcycle_str(spi->read->iftype),
        spi->read->cmd,
        hisfc351_get_clock_str(spi->read->clock));
    LOG(LOG_ERROR, "write:%s,%02X,%s ",
        sfc_core_get_ifcycle_str(spi->write->iftype),
        spi->write->cmd,
        hisfc351_get_clock_str(spi->write->clock));
    LOG(LOG_ERROR, "erase:%s,%02X,%s",
        sfc_core_get_ifcycle_str(spi->erase->iftype),
        spi->erase->cmd,
        hisfc351_get_clock_str(spi->erase->clock));
#endif /* CONFIG_HISFC351_SHOW_CYCLE_TIMING */

    return;
}

void sfc_core_timing_cfg(const hisfc_core_host *c_host)
{
    HISFC_WRITE(c_host, SFC_TIMING_OFFSET_ADDR,
                HISFC350_TIMING_TCSS(0x6)
                | HISFC350_TIMING_TCSH(0x6)
                | HISFC350_TIMING_TSHSL(0xf));

    return;
}

void sfc_core_suspend_shutdown_com_process(hisfc_core_host *c_host, u32 is_suspend)
{
    u32 ix;
    hisfc_spi *spi = NULL;

    if (!c_host) {
        LOG(LOG_ERROR, "shutdown sus drv_host is bull is_suspend %u", is_suspend);
        return;
    }

    if (sfc_core_bus_is_used(c_host->bus, c_host->cfg_use_cs)) {
        for (ix = 0; ix < SFC_CS_CNT; ix++) {
            if (sfc_core_cs_is_used(c_host->bus, ix, c_host->cfg_use_cs) == 0) {
                return;
            }
            spi = &c_host->spi[ix];
            if (spi == NULL) {
                LOG(LOG_ERROR, "shutdown spi is NULL");
                continue;
            }
            if (spi->driver == NULL) {
                LOG(LOG_ERROR, "shutdown spi->driver is NULL,may be not match");
                continue;
            }
            (void)spi->driver->wait_ready(spi, SPI_OPR_NOLOCK);
            (void)spi->driver->entry_4addr(spi, SFC_FALSE);
            if (is_suspend) {
                c_host->set_system_clock(c_host, spi->read, SFC_FALSE);
            }
        }
    }

    return;
}

s32 sfc_core_resume(hisfc_core_host *c_host)
{
    s32 ix;
    hisfc_spi *spi = NULL;
    unsigned long regval;

    if (c_host == NULL) {
        return -EFAULT;
    }

    spi = c_host->spi;
    hisfc351_set_system_clock(c_host, NULL, SFC_TRUE);
    sfc_core_timing_cfg(c_host);

    for (ix = 0; ix < SFC_CS_CNT; spi++, ix++) {
        if (spi == NULL) {
            LOG(LOG_ERROR, "resume spi is NULL");
            break;
        }
        if (!sfc_core_cs_is_used(c_host->bus, ix, c_host->cfg_use_cs)) {
            continue;
        }
        if (spi->driver == NULL) {
            LOG(LOG_ERROR, "resume spi->driver is NULL,may be not match");
            continue;
        }

        regval = HISFC_READ(c_host, SFC_BUS_FLASH_SIZE_OFFSET_ADDR);
        /* bit off 3 */
        regval &= ~((u32)HISFC350_BUS_FLASH_SIZE_CS0_MASK << ((u32)spi->chipselect << 3));
        /* bit off 3 */
        regval |= (sfc_core_map_chipsize(spi->chipsize) << ((u32)spi->chipselect << 3));
        HISFC_WRITE(c_host, SFC_BUS_FLASH_SIZE_OFFSET_ADDR, regval);
        /* bit off 2 */
        HISFC_WRITE(c_host, (SFC_BUS_BASE_ADDR_CS0_OFFSET_ADDR + ((u32)spi->chipselect << 2)),
                    (SFC1_CS0_MEM_ADDR + (unsigned long)((s8 *)spi->iobase - (s8 *)(&c_host->iobase))));
        if (spi->addrcycle == SFC_4BYTE_ADDR) {
            (void)spi->driver->entry_4addr(spi, SFC_TRUE);
        }
    }

    return 0;
}

void sfc_core_set_host_addr_mode(hisfc_core_host *host_s, s32 enable)
{
    u32 regval;

    regval = HISFC_READ(host_s, SFC_GLOBAL_CONFIG_OFFSET_ADDR);
    if (host_s->cfg_addr_cs == SFC_CSID1) {
        if (enable) {
            regval |= HISFC350_GLOBAL_CONFIG_CS1_ADDR_MODE_4B;
        } else {
            regval &= ~HISFC350_GLOBAL_CONFIG_CS1_ADDR_MODE_4B;
        }
    } else {
        if (enable) {
            regval |= HISFC350_GLOBAL_CONFIG_CS0_ADDR_MODE_4B;
        } else {
            regval &= ~HISFC350_GLOBAL_CONFIG_CS0_ADDR_MODE_4B;
        }
    }
    
    HISFC_WRITE(host_s, SFC_GLOBAL_CONFIG_OFFSET_ADDR, regval);
}

s32 sfc_core_com_para_check(sfc_com_info *com_para)
{
    s32 ret = 0;
    if ((com_para->addr_cycle != SFC_3BYTE_ADDR) && (com_para->addr_cycle != SFC_4BYTE_ADDR)) {
        LOG(LOG_ERROR, "sfc com para err addr mode = %u", com_para->addr_cycle);
        return -EINVAL;
    }

    if ((com_para->bus >= SFC_CTRL_CNT) || (com_para->cs >= SFC_CS_CNT)) {
        LOG(LOG_ERROR, "sfc com para err bus = %u, cs = %u", com_para->bus, com_para->cs);
        ret = -EINVAL;
    }

    return ret;
}

u32 sfc_core_cs_is_used(u32 bus, u32 cs, u32 dts_cfg)
{
    u32 use_mask;

    if ((bus >= SFC_CTRL_CNT) || (cs >= SFC_CS_CNT)) {
        LOG(LOG_ERROR, "sfc com para err bus = %u, cs = %u", bus, cs);
        return 0;
    }

    use_mask = (1UL << cs);
    if ((dts_cfg & use_mask) == use_mask) {
        return 1;
    }

    return 0;
}

u32 sfc_core_bus_is_used(u32 bus, u32 dts_cfg)
{
    return (u32)(sfc_core_cs_is_used(bus, 0, dts_cfg) || sfc_core_cs_is_used(bus, 1, dts_cfg));
}

void sfc_core_addr_mode_set(hisfc_spi *spi)
{
    if ((spi == NULL) || (spi->driver == NULL)) {
        return;
    }

    if (spi->addrcycle == SFC_4BYTE_ADDR) {
        (void)spi->driver->entry_4addr(spi, SFC_TRUE);
    } else {
        (void)spi->driver->entry_4addr(spi, SFC_FALSE);
    }

    return;
}

void sfc_core_bus_write_enable(const hisfc_core_host *host, u32 enable)
{
    u32 regval;

    regval = HISFC_READ(host, SFC_BUS_CONFIG1_OFFSET_ADDR);
    if (enable) {
        regval |= HISFC350_BUS_CONFIG1_WRITE_EN;
    } else {
        regval &= (~HISFC350_BUS_CONFIG1_WRITE_EN);
    }
    HISFC_WRITE(host, SFC_BUS_CONFIG1_OFFSET_ADDR, regval);

    return;
}

u32 sfc_core_is_wpen(const hisfc_core_host *host)
{
    u32 regval;

    regval = HISFC_READ(host, SFC_GLOBAL_CONFIG_OFFSET_ADDR);

    return (regval & SFC_WP_EN);
}

static s32 sfc_core_spec_cfg_in_probe(hisfc_spi *spi)
{
    s32 ret = 0;

    /* The parameter has been guaranteed by the upper layer. */
    if (spi->driver->init_flash_mem) {
        LOG(LOG_ERROR, "Spi(cs%u) init flash mem array", spi->chipselect);
        ret = spi->driver->init_flash_mem(spi, SPI_OPR_NOLOCK);
        if (ret) {
            LOG(LOG_ERROR, "Spi(cs%u): spi_flash_init_flash_mem failed.", spi->chipselect);
            return ret;
        }
    }

    /* Default configuration for spansion reset. */
    if (spi->driver->spec_cfg) {
        LOG(LOG_ERROR, "Spi(cs%u) spec_cfg", spi->chipselect);
        ret = spi->driver->spec_cfg(spi, SPI_OPR_NOLOCK);
        if (ret) {
            LOG(LOG_ERROR, "Spi(cs%u): spec_cfg failed.", spi->chipselect);
            return ret;
        }
    }

    return ret;
}

static void sfc_core_base_spi_info_copy(hisfc_spi *spi_dest, struct spi_info *spi_src, u32 cur_cs)
{
    spi_dest->name = spi_src->name;
    spi_dest->chipselect = cur_cs;
    spi_dest->mtd_device_regis = 0;
    spi_dest->chipsize = spi_src->chipsize;
    spi_dest->erasesize = spi_src->erasesize;
    spi_dest->addrcycle = spi_src->addrcycle;
    spi_dest->original_addrcycle = spi_src->addrcycle;
    spi_dest->driver = spi_src->driver;

    return;
}

static s32 sfc_core_entry_4addr(hisfc_spi *spi)
{
    s32 ret;

    if ((spi == NULL) || (spi->driver == NULL)) {
        return -EINVAL;
    }

    if (spi->addrcycle == SFC_4BYTE_ADDR) {
        ret = spi->driver->entry_4addr(spi, SFC_TRUE);
    } else {
        ret = spi->driver->entry_4addr(spi, SFC_FALSE);
    }

    return ret;
}

static void sfc_core_bus_read_prepare(hisfc_spi *spi)
{
    s32 ret;

    if (!spi || !spi->driver) {
        LOG(LOG_ERROR, "input err, spi or spi driver is NULL");
        return;
    }

    if (sfc_core_entry_4addr(spi)) {
        LOG(LOG_WARN, "sfc_core_entry_4addr failed");
    }
    ret = spi->driver->wait_ready(spi, SPI_OPR_NOLOCK);
    if (ret) {
        LOG(LOG_ERROR, "SPIFlash is WIP!");
        return;
    }

    (void)spi->driver->bus_prepare(spi, SFC_SERACH_READ);

    return;
}

static struct spi_info *sfc_core_spi_serach_ids(hisfc_core_host *host, u32 cs, u8 *ids)
{
    sfc_core_read_ids(host, cs, ids);

    /* id index 0 1 2 */
    if (!(ids[0] | ids[1] | ids[2]) || ((ids[0] & ids[1] & ids[2]) == 0xFF)) {
        LOG(LOG_ERROR, "Spi(cs%u): RDID not right!", cs);
        return NULL;
    }

    return sfc_spi_serach_ids(g_hisfc_spi_info_table, ids);
}

static void sfc_core_spi_operation_copy(hisfc_spi *spi, struct spi_info *spiinfo)
{
    sfc_spi_search_rw(spiinfo, spi->read, HISFC351_SUPPORT_READ, HISFC_SUPPORT_MAX_DUMMY, SFC_SERACH_READ);
    sfc_spi_search_rw(spiinfo, spi->write, HISFC351_SUPPORT_WRITE, HISFC_SUPPORT_MAX_DUMMY, SFC_SERACH_WRITE);
    sfc_spi_get_erase(spiinfo, spi->erase);

    sfc_core_map_iftype_and_clock(spi);
}

s32 sfc_core_spi_probe(hisfc_core_host *host)
{
    s32 ret;
    u32 total;
    u8 ids[SFC_MAX_ID_LEN];
    u8 *pids = NULL;
    struct spi_info *spiinfo = NULL;
    hisfc_spi *spi[SFC_CS_CNT];
    u32 cs;

    pids = &ids[0];
    host->num_chip = 0;

    for (cs = 0; cs < SFC_CS_CNT; cs++) {
        spi[cs] = &(host->spi[cs]);
        if (!sfc_core_cs_is_used(host->bus, cs, host->cfg_use_cs)) {
            continue;
        }

        spiinfo = sfc_core_spi_serach_ids(host, cs, pids);
        if (!spiinfo) {
            LOG(LOG_ERROR, "Spi(cs%u): find unrecognized spi flash.", cs);
            continue;
        }

        sfc_core_base_spi_info_copy(spi[cs], spiinfo, cs);
        spi[cs]->host = host;

        sfc_core_spi_operation_copy(spi[cs], spiinfo);

        total = (cs == 1) ? SFC_CS_SIZE : 0;
        spi[cs]->iobase = (s8 *)host->iobase + total;
        sfc_core_controller_spi_init(spi[cs], (s32)total, host->bus);
        sfc_core_bus_read_prepare(spi[cs]);
        ret = sfc_core_spec_cfg_in_probe(spi[cs]);
        if (ret) {
            LOG(LOG_ERROR, "Spi(cs%u): sfc_core_spec_cfg_in_probe failed.", cs);
            continue;
        }

        sfc_core_show_spi(spi[cs]);
        host->num_chip++;
    }

    return host->num_chip;
}
