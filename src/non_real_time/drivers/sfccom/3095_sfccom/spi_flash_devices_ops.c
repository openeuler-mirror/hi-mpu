// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * flash diff opfunc
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"
#include "sfc_addr_define.h"
#include "sfc0_core.h"
#include "comm_knl_api.h"
#include "spi_flash_devices_ops.h"

#if SFC_SECTION("spi general devices callback")

s32 sfc_spi_general_wait_ready(hisfc_spi *spi, u8 is_lock)
{
    unsigned long regval;

    unsigned long deadline = jiffies + HISFC350_MAX_READY_WAIT_JIFFIES;
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    do {
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_RDSR);
        HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                    HISFC351_CMD_CONFIG_LOCK_FLASH(is_lock)
                    | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                    | HISFC351_CMD_CONFIG_DATA_EN
                    | HISFC351_CMD_CONFIG_RW_READ
                    | HISFC351_CMD_CONFIG_START);
        sfc_core_wait_cpu_finish(host);

        regval = HISFC_READ(host, SFC_CMD_DATABUF_0_OFFSET_ADDR);
        if (!(regval & SPI_CMD_SR_WIP)) {
            return 0;
        }

        usleep_range(1, 2); /* usleep 1~2 us */
    } while (!time_after_eq(jiffies, deadline));

    LOG(LOG_ERROR, "Wait spi flash ready timeout");

    return -1;
}

s32 sfc_spi_general_write_enable(hisfc_spi *spi)
{
    u32 regval;
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_WREN);
    regval = HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) | HISFC351_CMD_CONFIG_START;
    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR, regval);
    sfc_core_wait_cpu_finish(host);

    return 0;
}

/*
 * To switch the 4-byte address mode, switch the chip first, and then switch the flash memory.
 * If the flash configuration table is not supported, 0 is returned.
 */
static s32 sfc_spi_general_enex_4addr(hisfc_spi *spi, s32 enable, u32 en4b_cmd, u32 ex4b_cmd)
{
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    host->cfg_addr_cs = spi->chipselect;

    if (spi->addrcycle != SFC_4BYTE_ADDR) {
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
        return 0;
    }

    host->set_host_addr_mode(host, enable);

    if (enable) {
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, en4b_cmd);
    } else {
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, ex4b_cmd);
    }

    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) | HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);

    return 0;
}

s32 sfc_spi_general_entry_4addr(hisfc_spi *spi, s32 enable)
{
    return sfc_spi_general_enex_4addr(spi, enable, SPI_CMD_EN4B, SPI_CMD_EX4B);
}

s32 sfc_spi_issi_entry_4addr(hisfc_spi *spi, s32 enable)
{
    return sfc_spi_general_enex_4addr(spi, enable, SPI_CMD_EN4B, SPI_ISSI_CMD_EX4B);
}

s32 sfc_spi_general_bus_prepare(hisfc_spi *spi, s32 op)
{
    u32 regval = 0;
    u32 rw_cmd;
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    regval |= HISFC350_BUS_CONFIG1_WRITE_INS(spi->write->cmd);
    regval |= HISFC350_BUS_CONFIG1_WRITE_DUMMY_CNT(spi->write->dummy);
    regval |= HISFC350_BUS_CONFIG1_WRITE_IF_TYPE(spi->write->iftype);
    regval |= HISFC350_BUS_CONFIG1_READ_PREF_CNT(0);
    regval |= HISFC350_BUS_CONFIG1_READ_INS(spi->read->cmd);
    regval |= HISFC350_BUS_CONFIG1_READ_DUMMY_CNT(spi->read->dummy);
    regval |= HISFC350_BUS_CONFIG1_READ_IF_TYPE(spi->read->iftype);

    regval |= (0x2U << 30); /* mask 0x2 off 30 */
    HISFC_WRITE(host, SFC_BUS_CONFIG1_OFFSET_ADDR, regval);

    rw_cmd = (u32)((spi->write->cmd << 8) | (spi->read->cmd)); /* cmd off 8 */
    HISFC_WRITE(host, SFC_BUS_CONFIG3_OFFSET_ADDR, rw_cmd);

    if (op == SFC_SERACH_READ) {
        host->set_system_clock(host, spi->read, SFC_TRUE);
    } else if (op == SFC_SERACH_WRITE) {
        host->set_system_clock(host, spi->write, SFC_TRUE);
    }

    return 0;
}
#endif

#if SFC_SECTION("S25FL256S S70FS01GS")
/* for s25fl256s s70fs01gs callback */
#define SPI_BRWR 0x17
#define SPI_EN4B 0x80
#define SPI_EX4B 0x00

s32 sfc_spi_s25fl256s_entry_4addr(hisfc_spi *spi, s32 enable)
{
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    host->cfg_addr_cs = spi->chipselect;

    if (spi->addrcycle != SFC_4BYTE_ADDR) {
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
        return 0;
    }

    if (enable) {
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_BRWR);
        HISFC_WRITE(host, SFC_CMD_DATABUF_0_OFFSET_ADDR, SPI_EN4B);
    } else {
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_BRWR);
        HISFC_WRITE(host, SFC_CMD_DATABUF_0_OFFSET_ADDR, SPI_EX4B);
    }

    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_NOLOCK)
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_DATA_EN
                | HISFC351_CMD_CONFIG_START);

    sfc_core_wait_cpu_finish(host);

    host->set_host_addr_mode(host, enable);

    return 0;
}

/*
 * satrt spansion s70fs01gs, read status register using RDAR
 * The following register access commands are not supported in the FS01GS: WRR(01h), RDCR(35h), RDSR1(05h), RDSR2(07h),
 * PNVDLR (43h). The RDAR (65h) and WRAR (71h) commands must be used for reading and writing the registers so that the
 * command address directs the operation to the lower or upper FS512S device in the DDP.
 */
static s32 sfc_spi_fs01gs_wait_ready_by_addr(hisfc_spi *spi, unsigned long addr, u8 is_lock)
{
    s32 ret;
    unsigned long deadline = jiffies + HISFC350_MAX_READY_WAIT_JIFFIES;
    u8 sr1v = 0;

    do {
        ret = sfc_core_read_any_reg(spi, SPANSION_SR1V_REG_ADDR(addr), spi->read->iftype, &sr1v, is_lock);
        if (ret) {
            LOG(LOG_ERROR, "read_any_reg SPANSION_SR1V_REG_ADDR failed");
            return ret;
        }

        if (!(sr1v & SPI_CMD_SR_WIP)) {
            return 0;
        }

        usleep_range(1, 2); /* usleep 1~2 us */
    } while (!time_after_eq(jiffies, deadline));

    LOG(LOG_ERROR, "Wait spi flash ready addr 0x%lx timeout", addr);

    return -1;
}

s32 sfc_spi_fs01gs_wait_ready(hisfc_spi *spi, u8 is_lock)
{
    s32 ret;
    ret = sfc_spi_fs01gs_wait_ready_by_addr(spi, SPANSION_S70FS01GS_FIRST_HALF_ADDR, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "sfc_spi_fs01gs_wait_ready_by_addr first half failed");
        return ret;
    }
    ret = sfc_spi_fs01gs_wait_ready_by_addr(spi, SPANSION_S70FS01GS_SECOND_HALF_ADDR, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "sfc_spi_fs01gs_wait_ready_by_addr second half failed");
        return ret;
    }

    return ret;
}

s32 sfc_spi_fs01gs_entry_4addr(hisfc_spi *spi, s32 enable)
{
    s32 ret;
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    host->cfg_addr_cs = spi->chipselect;

    if (spi->addrcycle != SFC_4BYTE_ADDR) {
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
        return 0;
    }

    if (enable) {
        (void)spi->driver->write_enable(spi);
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_EN4B);
    } else {
        /* 0xe9 not support */
        ret = sfc_core_modify_any_reg(spi, SPANSION_CR2V_REG_ADDR(SPANSION_S70FS01GS_FIRST_HALF_ADDR), 0x80,
                                      0, SPI_OPR_LOCK);
        if (ret) {
            LOG(LOG_ERROR, "first modify_any_reg failed(%d)", ret);
            return ret;
        }
        ret = sfc_core_modify_any_reg(spi, SPANSION_CR2V_REG_ADDR(SPANSION_S70FS01GS_SECOND_HALF_ADDR),
                                      0x80, 0, SPI_OPR_LOCK);
        if (ret) {
            LOG(LOG_ERROR, "second modify_any_reg failed(%d)", ret);
            return ret;
        }
    }

    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_LOCK)
                | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect)
                | HISFC351_CMD_CONFIG_START);

    sfc_core_wait_cpu_finish(host);
    (void)spi->driver->spi_opr_finish_call(spi);
    host->set_host_addr_mode(host, enable);

    return 0;
}

s32 sfc_spi_fs512s_entry_4addr(hisfc_spi *spi, s32 enable)
{
    hisfc_core_host *host = (hisfc_core_host *)spi->host;
    s32 ret;

    host->cfg_addr_cs = spi->chipselect;

    if (spi->addrcycle != SFC_4BYTE_ADDR) {
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
        return 0;
    }

    if (enable) {
        (void)spi->driver->write_enable(spi);
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_EN4B);
    } else {
        /* 0xe9 not support */
        ret = sfc_core_modify_any_reg(spi, SPANSION_CR2V_REG_ADDR(SPANSION_FS512S_FIRST_HALF_ADDR),
                                      0x80, 0, SPI_OPR_LOCK);
        if (ret) {
            LOG(LOG_ERROR, "first modify_any_reg failed(%d)", ret);
            return ret;
        }
    }

    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_LOCK) | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) |
                HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);
    (void)spi->driver->spi_opr_finish_call(spi);
    host->set_host_addr_mode(host, enable);

    return 0;
}

#define SPANSION_RESET_ENABLE_MASK 0x20

static s32 spi_flash_fsxxs_reset_cfg(hisfc_spi *spi, u8 is_lock, u32 reg_area)
{
    u32 cr2nv_addr = SPANSION_CR2NV_REG_ADDR(reg_area);
    u32 cr2v_addr = SPANSION_CR2V_REG_ADDR(reg_area);
    u8 reg_val = 0;
    s32 ret;
    
    if (!(spi && spi->driver && spi->driver->modify_any_reg &&
        spi->driver->write_any_reg && spi->driver->read_any_reg)) {
        LOG(LOG_ERROR, "spi_flash_fs512s_spec_cfg para is NULL");
        return -1;
    }

    ret = spi->driver->read_any_reg(spi, cr2nv_addr, 0, &reg_val, is_lock);
    if (ret) {
        LOG(LOG_ERROR, "read cr2nv val failed(%d)", ret);
        return ret;
    }
    if (reg_val & SPANSION_RESET_ENABLE_MASK) {
        return 0;
    }

    reg_val |= SPANSION_RESET_ENABLE_MASK;
    ret = spi->driver->write_any_reg(spi, 0, 1, (u32)reg_val, cr2nv_addr);
    if (ret) {
        LOG(LOG_ERROR, "set reg addr%u val %u failed", cr2nv_addr, reg_val);
        return ret;
    }

    ret = spi->driver->modify_any_reg(spi, cr2v_addr, SPANSION_RESET_ENABLE_MASK,
                                      SPANSION_RESET_ENABLE_MASK, SPI_OPR_NOLOCK);
    if (ret) {
        LOG(LOG_ERROR, "modify_any_reg cr2v failed");
    }

    return ret;
}

s32 spi_flash_fs512s_spec_cfg(hisfc_spi *spi, u8 is_lock)
{
    return spi_flash_fsxxs_reset_cfg(spi, is_lock, 0);
}

s32 spi_flash_fs01gs_spec_cfg(hisfc_spi *spi, u8 is_lock)
{
    s32 ret;

    ret = spi_flash_fsxxs_reset_cfg(spi, is_lock, SPANSION_S70FS01GS_FIRST_HALF_ADDR);
    if (ret) {
        LOG(LOG_ERROR, "spi_flash_fsxxs_reset_cfg first half failed");
        return ret;
    }
    ret = spi_flash_fsxxs_reset_cfg(spi, is_lock, SPANSION_S70FS01GS_SECOND_HALF_ADDR);
    if (ret) {
        LOG(LOG_ERROR, "spi_flash_fsxxs_reset_cfg second half failed");
        return ret;
    }

    return ret;
}

#endif

#if SFC_SECTION("MT25QUxxBB")
/* for MT25QUxxBB id0=0x20 callback */
static s32 sfc_spi_mt25qu_block_sta_pro(hisfc_spi *spi, u32 obj_pow)
{
    s32 ret;
    u32 status_old = 0;
    u32 status_new;
    u32 bp4val;

    /* Check whether the write function is enabled successfully. */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, HISFC350_IFCYCLE_STD, &status_old);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash status register failed(%d)!", ret);
        return ret;
    }
    LOG(LOG_ERROR, "status_old %u", status_old);

    if (!(MT_SR_TB & status_old)) {
        LOG(LOG_ERROR, "warning : tb is modifyed");
    }

    bp4val = obj_pow + 1;
    /* bp bits clear */
    status_new = status_old & (~SPI_FLASH_MT25QU_BP_MASK);
    /* bp2-0 */
    status_new |= ((bp4val & 0x7) << 2UL);
    /* bp3 */
    status_new |= ((bp4val & 0x8) << 6UL);

    status_new |= MT_SR_TB;
    LOG(LOG_ERROR, "status_new %u", status_new);

    /* Only modify protection if it will not unlock other areas */
    if ((status_new & (MT_SR_BP3 | MT_SR_BP2 | MT_SR_BP1 | MT_SR_BP0))
        > (status_old & (MT_SR_BP3 | MT_SR_BP2 | MT_SR_BP1 | MT_SR_BP0))) {
        ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_MT25_WRSR, HISFC350_IFCYCLE_STD, 1, status_new);
        if (ret) {
            LOG(LOG_ERROR, "mt block write_reg_by_cmd failed(%d)", ret);
            return ret;
        }
    }

    return ret;
}

static s32 sfc_spi_mt25qu_block_lock(hisfc_spi *spi, mode_block *pro_sec)
{
    s32 ret;
    u32 obj_pow = 0;
    u32 pow_i;
    u32 max_sec_pow = 0xf;
    u32 temp_sec_cnt;
    u32 max_sec;

    if ((!spi) || (!pro_sec)) {
        LOG(LOG_ERROR, "sfc_spi_mt25qu_block_lock para is NULL");
        return -EINVAL;
    }

    max_sec = spi->chipsize / _64K;
    if (pro_sec->pro_sec_cnt > max_sec) {
        LOG(LOG_ERROR, "pro_sec_cnt too long err cnt %u", pro_sec->pro_sec_cnt);
        return -EINVAL;
    }

    for (pow_i = 0; pow_i < max_sec_pow; pow_i++) {
        /* POW2 */
        temp_sec_cnt = (1UL << (pow_i));
        if (temp_sec_cnt == pro_sec->pro_sec_cnt) {
            obj_pow = pow_i;
            break;
        }
        if (temp_sec_cnt > pro_sec->pro_sec_cnt) {
            LOG(LOG_ERROR, "pro_sec_cnt err cnt %u", pro_sec->pro_sec_cnt);
            return -EINVAL;
        }
    }

    ret = sfc_spi_mt25qu_block_sta_pro(spi, obj_pow);
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

static s32 sfc_spi_mt25quxxbb_all_chip_lock(hisfc_spi *spi, protect_para *p_protect)
{
    s32 ret;
    u32 status = 0;
    hisfc_core_host *host = NULL;

    host = (hisfc_core_host *)spi->host;
    if (!host) {
        LOG(LOG_ERROR, "host is NULL");
        return -EINVAL;
    }

    ret = spi->driver->wait_ready(spi, SPI_OPR_LOCK);
    if (ret) {
        LOG(LOG_ERROR, "mt25quxxbb_protect_process failed(%d)", ret);
        goto fail;
    }

    /* Check whether the write function is enabled successfully. */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, HISFC350_IFCYCLE_STD, &status);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash status register failed(%d)!", ret);
        goto fail;
    }
    LOG(LOG_ERROR, "status:%u", status);
    if ((status & 0x80) != 0) {
        if (sfc_core_is_wpen(host)) {
            LOG(LOG_ERROR, "wr sr disable");
        }
    }

    if (p_protect->enable) {
        status = 0xde;
    } else {
        status = (status & (~SPI_FLASH_MT25QU_BP_MASK)) & 0xFF; /* Clear protected areas */
        status = status | BIT(1);                             /* Write enable */
        status = status & 0x7f;
    }

    ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_MT25_WRSR, HISFC350_IFCYCLE_STD, 1, status);
    if (ret) {
        LOG(LOG_ERROR, "mt sfc_core_write_reg_by_cmd failed.(%d)", ret);
        goto fail;
    }
fail:
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

s32 sfc_spi_mt25quxxbb_protect_process(hisfc_spi *spi, protect_para *p_protect)
{
    s32 ret;

    if ((!spi) || (!p_protect) || !(spi->host)) {
        LOG(LOG_ERROR, "spi or protect or spi host para is NULL");
        return -EINVAL;
    }

    if (p_protect->pro_op_mode == SFC_PRO_MODE_ALL) {
        /* Writing the nv bit of the Wpen protection status register for full-block protection */
        ret = sfc_spi_mt25quxxbb_all_chip_lock(spi, p_protect);
    } else if (p_protect->pro_op_mode == SFC_PRO_MODE_SEC) {
        if (!p_protect->enable) {
            LOG(LOG_ERROR, "this mode %u only support block protect, unlcok please use mode 0",
                p_protect->pro_op_mode);
            return -EINVAL;
        }
        ret = sfc_spi_mt25qu_block_lock(spi, &p_protect->pro_config.block);
    } else {
        LOG(LOG_ERROR, "pro_op_mode %u not support", p_protect->pro_op_mode);
        return -EINVAL;
    }

    if (ret) {
        LOG(LOG_ERROR, "pro_op_mode %u opteartion err ,enable %u", p_protect->pro_op_mode, p_protect->enable);
        return -EINVAL;
    }

    return ret;
}
#endif

#if SFC_SECTION("mx66u51235f")
static s32 sfc_spi_mx66u_block_sta_pro(hisfc_spi *spi, u32 obj_pow)
{
    u32 status_old = 0;
    u32 status_new;
    u32 cfg = 0;
    u32 bp4val; /* bp3-0 */
    s32 ret;

    /* Check whether enable success */
    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, HISFC350_IFCYCLE_STD, &status_old);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash status register failed(%d)!", ret);
        return ret;
    }
    LOG(LOG_ERROR, "status_old %u", status_old);

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_MX66U_RDCR, HISFC350_IFCYCLE_STD, &cfg);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash cfg register failed(%d)!", ret);
        return ret;
    }
    LOG(LOG_ERROR, "cfg %u", cfg);
    if (MX_CR_TB & cfg) {
        LOG(LOG_ERROR, "warning : tb is modifyed");
    }

    bp4val = obj_pow + 1;
    /* bp bits clear */
    status_new = status_old & (~MX_SR_BP0_3_SET);
    /* bp3-0 */
    status_new |= ((bp4val & 0xf) << 2UL);
    /* WEL set */
    status_new |= MX_SR_WEL_SET;

    LOG(LOG_ERROR, "status_new %u", status_new);

    /* Only modify protection if it will not unlock other areas */
    if ((status_new & MX_SR_BP0_3_SET) > (status_old & MX_SR_BP0_3_SET)) {
        ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_MT25_WRSR, HISFC350_IFCYCLE_STD, 1, status_new);
        if (ret) {
            LOG(LOG_ERROR, "mt block write_reg_by_cmd failed(%d)", ret);
            return ret;
        }
    }

    return ret;
}

static s32 sfc_spi_mx66u_block_lock(hisfc_spi *spi, mode_block *pro_sec)
{
    u32 max_sec_pow = 0xf;
    u32 obj_pow = 0;
    u32 max_sec;
    u32 sec_cnt;
    u32 pow_i;
    s32 ret;

    if ((!spi) || (!pro_sec)) {
        LOG(LOG_ERROR, "sfc_spi_mx66u_block_lock para is NULL");
        return -EINVAL;
    }

    max_sec = spi->chipsize / _64K;
    if (pro_sec->pro_sec_cnt > max_sec) {
        LOG(LOG_ERROR, "pro_sec_cnt too long err cnt %u, max %u", pro_sec->pro_sec_cnt, max_sec);
        return -EINVAL;
    }

    for (pow_i = 0; pow_i < max_sec_pow; pow_i++) {
        sec_cnt = (1UL << (pow_i));
        if (sec_cnt == pro_sec->pro_sec_cnt) {
            obj_pow = pow_i;
            break;
        }
        if (sec_cnt > pro_sec->pro_sec_cnt) {
            LOG(LOG_ERROR, "pro_sec_cnt err cnt %u, sec_cnt %u", pro_sec->pro_sec_cnt, sec_cnt);
            return -EINVAL;
        }
    }

    ret = sfc_spi_mx66u_block_sta_pro(spi, obj_pow);
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

static s32 sfc_spi_mx66u_all_chip_lock(hisfc_spi *spi, protect_para *p_protect)
{
    hisfc_core_host *host = (hisfc_core_host *)spi->host;
    u32 status = 0;
    s32 ret;

    if (!host) {
        LOG(LOG_ERROR, "host is NULL");
        return -EINVAL;
    }

    ret = spi->driver->wait_ready(spi, SPI_OPR_LOCK);
    if (ret) {
        LOG(LOG_ERROR, "mx66u_protect_process failed(%d)", ret);
        goto fail;
    }

    ret = sfc_core_read_reg_by_cmd(spi, SPI_CMD_RDSR, HISFC350_IFCYCLE_STD, &status);
    if (ret) {
        LOG(LOG_ERROR, "read spi flash status register failed(%d)!", ret);
        goto fail;
    }
    LOG(LOG_ERROR, "status: %u", status);
    if ((status & MX_SR_SRWD_SET) != 0) {
        if (sfc_core_is_wpen(host)) {
            LOG(LOG_ERROR, "wr sr disable");
        }
    }

    if (p_protect->enable) {
        status |= MX_SR_BP0_3_SET;                      /* BP0-BP3 All 1 */
        status |= MX_SR_SRWD_SET;                       /* SRWD disable */
        status |= MX_SR_WEL_SET;                        /* W enable  */
    } else {
        status = (status & (~MX_SR_BP0_3_SET)) & 0xFF;  /* clear protect area */
        status |= MX_SR_WEL_SET;                        /* W enable */
        status &= (~MX_SR_SRWD_SET);                    /* SRWD enable */
    }

    ret = sfc_core_write_reg_by_cmd(spi, SPI_CMD_MX66U_WRSR, HISFC350_IFCYCLE_STD, 1, status);
    if (ret) {
        LOG(LOG_ERROR, "mt sfc_core_write_reg_by_cmd failed.(%d)", ret);
        goto fail;
    }

fail:
    (void)spi->driver->spi_opr_finish_call(spi);

    return ret;
}

s32 sfc_spi_mx66u_protect_process(hisfc_spi *spi, protect_para *p_protect)
{
    s32 ret;

    if ((!spi) || (!p_protect) || !(spi->host)) {
        LOG(LOG_ERROR, "spi or protect or spi host para is NULL");
        return -EINVAL;
    }

    if (p_protect->pro_op_mode == SFC_PRO_MODE_ALL) {
        ret = sfc_spi_mx66u_all_chip_lock(spi, p_protect);
    } else if (p_protect->pro_op_mode == SFC_PRO_MODE_SEC) {
        /* Unprotected Use Mode 0 */
        if (!p_protect->enable) {
            LOG(LOG_ERROR, "this mode %u only support block protect, unlcok please use mode 0",
                p_protect->pro_op_mode);
            return -EINVAL;
        }
        ret = sfc_spi_mx66u_block_lock(spi, &p_protect->pro_config.block);
    } else {
        LOG(LOG_ERROR, "pro_op_mode = %u not support", p_protect->pro_op_mode);
        return -EINVAL;
    }

    if (ret) {
        LOG(LOG_ERROR, "pro_op_mode = %u opteartion err ,enable: %u", p_protect->pro_op_mode, p_protect->enable);
    }

    return ret;
}
#endif

#if SFC_SECTION("N25Q256A")
/* for N25Q256A callback */
s32 sfc_spi_n25q256a_entry_4addr(hisfc_spi *spi, s32 enable)
{
    hisfc_core_host *host = (hisfc_core_host *)spi->host;

    host->cfg_addr_cs = spi->chipselect;

    if (spi->addrcycle != SFC_4BYTE_ADDR) {
        host->set_host_addr_mode(host, SFC_4BYTE_DISABLE);
        return 0;
    }

    if (enable) {
        (void)spi->driver->write_enable(spi);
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_EN4B);
    } else {
        (void)spi->driver->write_enable(spi);
        HISFC_WRITE(host, SFC_CMD_INS_OFFSET_ADDR, SPI_CMD_EX4B);
    }

    HISFC_WRITE(host, SFC_CMD_CONFIG_OFFSET_ADDR,
                HISFC351_CMD_CONFIG_LOCK_FLASH(SPI_OPR_LOCK) | HISFC351_CMD_CONFIG_SEL_CS(spi->chipselect) |
                HISFC351_CMD_CONFIG_START);
    sfc_core_wait_cpu_finish(host);
    (void)spi->driver->spi_opr_finish_call(spi);
    host->set_host_addr_mode(host, enable);

    return 0;
}

#endif
