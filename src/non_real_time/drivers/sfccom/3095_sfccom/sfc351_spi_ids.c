// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi flash ids
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */


#include "sfc_osadp.h"
#include "sfc0_core.h"
#include "sfc_cfi.h"
#include "spi_flash_devices_ops.h"
#include "sfc_spi_ids.h"

static struct spi_driver g_spi_driver_general = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_general_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .read_process = NULL,
    .erase_process = NULL,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .write_any_reg = NULL,
    .read_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = NULL,
    },
};

static struct spi_driver g_spi_issi_driver_gen = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_issi_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .read_process = NULL,
    .erase_process = NULL,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .read_any_reg = NULL,
    .write_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = NULL,
    },
};

static struct spi_driver g_spi_driver_s25fl256s = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_s25fl256s_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .erase_process = NULL,
    .read_process = NULL,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .write_any_reg = NULL,
    .read_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = NULL,
    },
};

static struct spi_driver g_spi_driver_n25q256a = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_n25q256a_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .erase_process = NULL,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .read_process = NULL,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .write_any_reg = NULL,
    .read_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = sfc_spi_mt25quxxbb_protect_process,
    },
};

/* for MX */
static struct spi_driver g_spi_driver_mx66u = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_n25q256a_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .erase_process = NULL,
    .read_process = NULL,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .write_any_reg = NULL,
    .read_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = sfc_spi_mx66u_protect_process,
    },
};

/* s70fs01gs此flash不支持RDSR等命令 */
static struct spi_driver g_spi_driver_s70fs01gs = {
    .support_dma_bus_flag = (SUPPORT_DMA_RD | SUPPORT_BUS_RD | SUPPORT_REG_WR | SUPPORT_REG_RD),
    .wait_ready = sfc_spi_fs01gs_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_fs01gs_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .erase_process = sfc_core_spansionfsxx_erase,     /* 该款flash的擦除需要特殊处理 */
    .read_process = sfc_core_s70fs01gs_reg_read,      /* 该flash的读需做特殊处理 */
    .init_flash_mem = sfc_core_fs01gs_init_flash_mem, /* 该flash的读需做特殊初始化 */
    .spec_cfg = spi_flash_fs01gs_spec_cfg,            /* 依赖read write modify anreg */
    .write_any_reg = sfc_core_write_any_reg,
    .read_any_reg = sfc_core_read_any_reg,
    .modify_any_reg = sfc_core_modify_any_reg,
    .driver_test = {
        .protect_process = NULL,
    },
};

static struct spi_driver g_spi_driver_s25fs512s = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_fs512s_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .erase_process = sfc_core_spansionfsxx_erase, /* 该款flash的擦除需要特殊处理 */
    .read_process = NULL,
    .init_flash_mem = NULL,                /* 该flash的读需做特殊初始化 sfc_core_fs512s_init_flash_mem */
    .spec_cfg = spi_flash_fs512s_spec_cfg, /* 依赖read write modify anreg */
    .write_any_reg = sfc_core_write_any_reg,
    .read_any_reg = sfc_core_read_any_reg,
    .modify_any_reg = sfc_core_modify_any_reg,
    .driver_test = {
        .protect_process = NULL,
    },
};

/* spansion general driver ex.s25fs128s */
static struct spi_driver g_spi_driver_spansion_general = {
    .support_dma_bus_flag = SUPPORT_ALL_MOD,
    .wait_ready = sfc_spi_general_wait_ready,
    .write_enable = sfc_spi_general_write_enable,
    .entry_4addr = sfc_spi_general_entry_4addr,
    .bus_prepare = sfc_spi_general_bus_prepare,
    .spi_opr_finish_call = sfc_core_release_spi_lock,
    .read_process = NULL,
    .erase_process = sfc_core_spansionfsxx_erase,
    .init_flash_mem = NULL,
    .spec_cfg = NULL,
    .write_any_reg = NULL,
    .read_any_reg = NULL,
    .modify_any_reg = NULL,
    .driver_test = {
        .protect_process = NULL,
    },
};

/*****************************************************************************/
struct spi_info g_hisfc_spi_info_table[SFC_MAX_TABLE_NUM] = {
    {
        "EN25QH256", { 0x1C, 0x70, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 50),
            &READ_DUAL(1, INFINITE, 54),
            &READ_DUAL_ADDR(1, INFINITE, 54), 0
        },
        {   &WRITE_STD(0, 256, 104), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "N25Q128", { 0x20, 0xba, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 54),
            &READ_FAST(1, INFINITE, 108),
            &READ_DUAL(1, INFINITE, 108),
            &READ_QUAD(1, INFINITE, 108),
            &READ_DUAL_ADDR(2, INFINITE, 108),
            &READ_QUAD_ADDR(5, INFINITE, 108),
            0
        },
        {   &WRITE_STD(0, 256, 108),
            &WRITE_DUAL(0, 256, 108),
            &WRITE_QUAD(0, 256, 108),
            &WRITE_DUAL_ADDR(0, 256, 108),
            &WRITE_QUAD_ADDR(0, 256, 108), 0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_general,
    },
    {
        /* 171x */
        /* BEGIN: Modified by 2016/11/23 V5 BIOS need 4K align */
        "N25Q256A", { 0x20, 0xba, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 54),
            &READ_FAST(1, INFINITE, 108),
            &READ_DUAL(1, INFINITE, 108),
            &READ_QUAD(1, INFINITE, 108),
            &READ_DUAL_ADDR(2, INFINITE, 108),
            &READ_QUAD_ADDR(5, INFINITE, 108), 0
        },
        {   &WRITE_STD(0, 256, 108),
            &WRITE_DUAL(0, 256, 108),
            &WRITE_QUAD(0, 256, 108),
            &WRITE_DUAL_ADDR(0, 256, 108),
            &WRITE_QUAD_ADDR(0, 256, 108),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        "MT25QU128AB", { 0x20, 0xbb, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 66),
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 133), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        "MT25QU512ABB", { 0x20, 0xbb, 0x20 }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 80),
            0
        },
        {   &WRITE_STD(0, 256, 166),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 166), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        "MT25Q_QLKT_L_512_ABB_0", { 0x20, 0xba, 0x20 }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 80), 0 },
        {   &WRITE_STD(0, 256, 166), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 166), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        "MT25QU01GBBB", { 0x20, 0xbb, 0x21 }, 3, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 90),
            &READ_FAST(1, INFINITE, 166), /* 0x0B 1-1-1 iftype 0x2  ok */
            &READ_DUAL(1, INFINITE, 152), /* 0x3B 1-1-2 iftype 0x4 okok */
            &READ_DUAL_ADDR(2, INFINITE, 134), /* 0xBB 1-2-2 iftype 0x8  ok */
            0
        },
        {   &WRITE_STD(0, 256, 166),
            &WRITE_DUAL(0, 256, 90), /* 0xA2 1-1-2 iftype 0x2   ok */
            &WRITE_DUAL_ADDR(0, 256, 90), /* 0xD2 1-2-2 iftype 0x4  ok */
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 166), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        /* 旺宏 默认只搜索标准模式 只支持测试工具接口设置接口模式，
         * 若需自动识别还需将切换模式加在探测流程中，且需考虑bmc复位flash不复位的场景是否可正常探测
         */
        "mx66u51235f", { 0xc2, 0x25, 0x3a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B 1-1-1  iftype 查到 0x2  验证 三种模式验证 ok */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B 1-1-2  iftype 0x4 查到  三种模式(寄存器总线dma)验证 ok */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B 1-1-4  iftype 0x10 查到 三种模式验证 ok  内核使用的 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB 1-4-4  iftype 0x20--已修改dummy验证ok */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB 1-2-2  iftype 0x8  已修改dummy验证ok */
            0
        },
        {   &WRITE_STD(0, 256, 108),
            /* 从手册来看  貌似不支持双线的写命令 */
            &WRITE_QUAD(0, 256, 90),            /* 0x32 1-1-4 iftype 0x8---三种验证ok */
            &WRITE_QUAD_ADDR_144(0, 256, 90), 0 /* 0x38 1-4-4 iftype 0x10--三种验证ok ok */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "mx66u1g45g", { 0xc2, 0x25, 0x3b }, 3, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B 1-1-1  iftype 0x2 */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B 1-1-2  iftype 0x4 */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B 1-1-4  iftype 0x10 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB 1-4-4  iftype 0x20 */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB 1-2-2  iftype 0x8 */
            0
        },
        {   &WRITE_STD(0, 256, 108),
            &WRITE_QUAD_ADDR_144(0, 256, 90), 0 /* 0x38 1-4-4 iftype 0x10 */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "mx66u2g45g", { 0xc2, 0x25, 0x3c }, 3, _256M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108),
            0
        },
        {   &WRITE_STD(0, 256, 108),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "mx25u12835f", { 0xc2, 0x25, 0x38 }, 3, _16M, _64K, 3,
       {    &READ_STD(0, INFINITE, 108),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B 1-1-1  iftype 0x2 */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B 1-1-2  iftype 0x4 */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B 1-1-4  iftype 0x10 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB 1-4-4  iftype 0x20 */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB 1-2-2  iftype 0x8 */
            0 },
        {   &WRITE_STD(0, 256, 108),
            &WRITE_QUAD_ADDR_144(0, 256, 90),  /* 0x38 1-4-4 iftype 0x10 */
            0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "mx25l51245g", { 0xc2, 0x20, 0x1a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B 1-1-1 iftype 0x2 */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B 1-1-2 iftype 0x4 */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB 1-2-2 iftype 0x8 */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B 1-1-4 iftype 0x10 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB 1-4-4 iftype 0x20 */
            0
        },
        {   &WRITE_STD(0, 256, 108),
            &WRITE_QUAD_ADDR_144(0, 256, 90),  /* 0x38 1-4-4 iftype 0x10 */
            &WRITE_QUAD(0, 256, 90), 0         /* 0x32 1-1-4 iftype 0x8 */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "mx66l1g45g", { 0xc2, 0x20, 0x1b }, 3, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 source 0xc2 0x25 0x3a */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B  1-1-2 iftype 0x4 */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB  1-2-2 iftype 0x8 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B  1-1-4 iftype 0x10 */
            0
        },
        {   &WRITE_STD(0, 256, 108), &WRITE_QUAD(0, 256, 90), &WRITE_QUAD_ADDR_144(0, 256, 90), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        /* spansion */
        "s70fs01gs", { 0x01, 0x02, 0x21, 0x4d, 0x00, 0x81 }, SPANSION_ID_LEN, _128M, _256K, 4,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 ok */
            &READ_DUAL_ADDR(3, INFINITE, 0),   /* 0xBB  1-2-2 iftype 0x8 ok */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 */
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_256K(0, _256K, 133), 0 },
        &g_spi_driver_s70fs01gs,
    },
    {
        /* C+ */
        "IS25WP128F", { 0x9D, 0x70, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_issi_driver_gen,
    },
    {
        "IS25WP256E", { 0x9D, 0x70, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_issi_driver_gen,
    },
    {
        "IS25LP512M", { 0x9D, 0x60, 0x1a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_issi_driver_gen,
    },
    /* The follow  chips W25Q64C and W25Q64FVSIG have the same chipid, but command have some difference */
    {
        "W25Q128BV", { 0xEF, 0x40, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 33),
            &READ_FAST(1, INFINITE, 104),
            &READ_DUAL(1, INFINITE, 104),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    /* BEGIN: Modified by 2016/9/3 RM201607229430 */
    {
        "W25Q256FV", { 0xEF, 0x40, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 33),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    /* END:   Modified by 2016/9/3 */
    {
        "W25Q256JW",
        { 0xEF, 0x60, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 33),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "EN25Q128", { 0x1c, 0x30, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 80),
            &READ_DUAL(1, INFINITE, 64),
            &READ_DUAL_ADDR(1, INFINITE, 64),
            0
        },
        {   &WRITE_STD(0, 256, 80),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 80), 0 },
        &g_spi_driver_general,
    },
    {
        "S25FL256S", { 0x01, 0x02, 0x19, 0x4D, 0x01, 0x80 }, 6, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50),
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 133), 0 },
        &g_spi_driver_s25fl256s,
    },
    {
        "S25FL128S", { 0x01, 0x20, 0x18, 0x4D, 0x01, 0x80 }, 6, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 133),
            &READ_DUAL(1, INFINITE, 133),
            &READ_DUAL_ADDR(1, INFINITE, 133),
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 133), 0 },
        &g_spi_driver_general,
    },
    {
        /* 171x */
        "S25FL512S", { 0x01, 0x02, 0x20, 0x4d, 0x00, 0x80 }, 6, _64M, _256K, 4,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 104),
            &READ_DUAL(1, INFINITE, 104),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_S25_256K(0, _256K, 133), 0 },
        &g_spi_driver_s25fl256s,
    },
    {
        "S25FS512S", { 0x01, 0x02, 0x20, 0x4d, 0x00, 0x81 }, 6, _64M, _256K, 4,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 133),
            &READ_DUAL(1, INFINITE, 133),
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_S25_256K(0, _256K, 133), 0 },
        &g_spi_driver_s25fs512s,
    },
    {
        "S25FS128S", { 0x01, 0x20, 0x18, 0x4d, 0x01, 0x81 }, 6, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 133),
            &READ_DUAL(1, INFINITE, 133),
            0
        },
        {   &WRITE_STD(0, 256, 133),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 133), 0 },
        &g_spi_driver_spansion_general,
    },
    /* Spansion */
    {
        "S25FL128P-0", { 0x01, 0x20, 0x18, 0x03, 0x00 }, 5, _16M, _256K, 3,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 104),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_256K(0, _256K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "S25FL128P-1", { 0x01, 0x20, 0x18, 0x03, 0x01 }, 5, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 104),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "S25FL129P0", { 0x01, 0x20, 0x18, 0x4d, 0x00 }, 5, _16M, _256K, 3,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 104),
            &READ_DUAL(1, INFINITE, 80),
            &READ_QUAD(1, INFINITE, 80),
            &READ_DUAL_ADDR(0, INFINITE, 80),
            &READ_QUAD_ADDR(2, INFINITE, 80),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            &WRITE_QUAD(0, 256, 80),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "S25FL129P1", { 0x01, 0x20, 0x18, 0x4d, 0x01 }, 5, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 104),
            &READ_DUAL(1, INFINITE, 64),
            0
        },
        {   &WRITE_STD(0, 256, 104),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 104), 0 },
        &g_spi_driver_general,
    },
    {
        "MX25L128", { 0xc2, 0x20, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 50),
            &READ_FAST(1, INFINITE, 108),
            0
        },
        {   &WRITE_STD(0, 256, 108),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 75), 0 },
        &g_spi_driver_general,
    },
    {
        /* 171x */
        "MX25L25645G", { 0xc2, 0x20, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 64),
            &READ_DUAL_ADDR(1, INFINITE, 80),
            0
        },
        {   &WRITE_STD(0, 256, 64),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 80), 0 },
        &g_spi_driver_general,
    },
    {
        "MX25U25645G", { 0xc2, 0x25, 0x39 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 64),
            &READ_DUAL_ADDR(1, INFINITE, 80),
            0
        },
        {   &WRITE_STD(0, 256, 64),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 80), 0 },
        &g_spi_driver_general,
    },
    {
        "MX25U12832F", { 0xc2, 0x25, 0x38 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40),
            0
        },
        {   &WRITE_STD(0, 256, 64),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 80), 0 },
        &g_spi_driver_general,
    },
    {
        "M25P128", { 0x20, 0x20, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 20),
            &READ_FAST(1, INFINITE, 50),
            0
        },
        {   &WRITE_STD(0, 256, 50),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 50), 0 },
        &g_spi_driver_general,
    },
    {
        "mx25l12855e", { 0xc2, 0x26, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 0),
            0
        },
        {   &WRITE_STD(0, 256, 0),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD25LE128E", { 0xc8, 0x60, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 0),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B  1-1-2 iftype 0x4 */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB  1-2-2 iftype 0x8 */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B  1-1-4 iftype 0x10 */
            0
        },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90),            /* 0x32 1-1-4 iftype 0x8 */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD25Q256DFFRY", { 0xc8, 0x40, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD25Q127CSFGY", { 0xc8, 0x40, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD55B512ME", { 0xc8, 0x40, 0x1a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 ok */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B  1-1-2 iftype 0x4 ok */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB  1-2-2 iftype 0x8 ok */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 ok */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B  1-1-4 iftype 0x10 ok */
            0 },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90),           /* 0x32 1-1-4 iftype 0x8 ok */
            0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD25LB256E", { 0xc8, 0x67, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD25LB512ME", { 0xc8, 0x67, 0x1A }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 166),           /* 0x0B 1-1-1  iftype 0x2 */
            &READ_QUAD(1, INFINITE, 134),           /* 0x6B 1-1-4  iftype 0x10 */
            &READ_QUAD_ADDR(3, INFINITE, 125), 0    /* 0xEB 1-4-4  iftype 0x20 */
        },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90), 0              /* 0x32 1-1-4 iftype 0x8 */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "GD55LB01GE", { 0xc8, 0x67, 0x1b, 0xff }, 4, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B 1-1-1  iftype 0x2 ok */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B 1-1-4  iftype 0x10 ok */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB 1-4-4  iftype 0x20 ok */
            0
        },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90),            /* 0x32 1-1-4 iftype 0x8 ok */
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "XT25W512B", { 0x0b, 0x65, 0x1a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 ok */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B  1-1-2 iftype 0x4 ok */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB  1-2-2 iftype 0x8 ok */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 ok */
            &READ_QUAD(1, INFINITE, 134),      /* 0x6B  1-1-4 iftype 0x10 ok */
            0 },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90),           /* 0x32 1-1-4 iftype 0x8 ok */
            0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "XT25W1GB", { 0x0b, 0x65, 0x1b }, 3, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            &READ_FAST(1, INFINITE, 166),      /* 0x0B  1-1-1 iftype 0x2 ok */
            &READ_DUAL(1, INFINITE, 152),      /* 0x3B  1-1-2 iftype 0x4 ok */
            &READ_DUAL_ADDR(1, INFINITE, 134), /* 0xBB  1-2-2 iftype 0x8 ok */
            &READ_QUAD_ADDR(3, INFINITE, 125), /* 0xEB  1-4-4 iftype 0x20 ok */
            &READ_QUAD(1, INFINITE, 134), 0    /* 0x6B  1-1-4 iftype 0x10 ok */
        },
        {   &WRITE_STD(0, 256, 0),
            &WRITE_QUAD(0, 256, 90), 0         /* 0x32 1-1-4 iftype 0x8 ok */
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "XT25F256B", { 0x0b, 0x40, 0x19 }, 3, _32M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "XT25F128B", { 0x0b, 0x40, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "MICRON default", { CFI_MFR_MICRON }, 1, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 80), 0 },
        {   &WRITE_STD(0, 256, 166), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 166), 0 },
        &g_spi_driver_n25q256a,
    },
    {
        "MACRONIX default", { CFI_MFR_MACRONIX }, 1, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108), 0 },
        {   &WRITE_STD(0, 256, 108), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        "Spansion256 default", { CFI_MFR_SPANSION, CFI_PSA_256KB_SPANSION_VAL }, SPANSION_SPEC_ID_LEN, _128M, _256K, 4,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_S25_256K(0, _256K, 133), 0 },
        &g_spi_driver_s25fs512s,
    },
    {
        "Spansion64 default", { CFI_MFR_SPANSION, CFI_PSA_64KB_SPANSION_VAL }, SPANSION_SPEC_ID_LEN, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 133), 0 },
        &g_spi_driver_spansion_general,
    },
    {
        "ISSI default", { CFI_MFR_ISSI }, 1, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 50), 0 },
        {   &WRITE_STD(0, 256, 133), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_issi_driver_gen,
    },
    {
        "XT25Q128F", { 0x0b, 0x60, 0x18 }, 3, _16M, _64K, 3,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    {
        "HUYANG073", { 0x0b, 0x65, 0x1a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40), 0 },
        {   &WRITE_STD(0, 256, 0), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    /* MX66U51235F 与 MX25U51245G 厂家id一致，不再单独适配 */
    {
        "MX66U51235F", { 0xc2, 0x25, 0x3a }, 3, _64M, _64K, 4,
        {   &READ_STD(0, INFINITE, 40),
            0
        },
        {   &WRITE_STD(0, 256, 0),
            0
        },
        {   &ERASE_SECTOR_64K(0, _64K, 0), 0 },
        &g_spi_driver_general,
    },
    /* 必须放到最后一个, 匹配到这个还没找到就直接赋值 */
    {
        "default default", { 0xff }, 1, _128M, _64K, 4,
        {   &READ_STD(0, INFINITE, 108), 0 },
        {   &WRITE_STD(0, 256, 108), 0 },
        {   &ERASE_SECTOR_64K(0, _64K, 108), 0 },
        &g_spi_driver_mx66u,
    },
    {
        0, { 0 }, 0, 0, 0, 0, { 0 }, { 0 }, { 0 },
    },
};
