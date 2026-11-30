// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: efuse map driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <linux/init.h>
#include <linux/string.h>
#include <linux/printk.h>
#include "efuse_map.h"

struct efuse_field_s g_efuse_map[] = {
    /*         id                off  len    mask  burnStage */
    {               EM_NS_FORBID,  35,  1, 0xffffffff,  LFDM},
    {               EM_HISS_JTAG,  36,  1,        0x1,  LFDM},
    {        EM_HISS_DFT_DISABLE,  36,  1,        0x2,  LFDM},
    {       EM_TRNG_DRBG_DISABLE,  36,  1,        0x8,  LFDM},
    {             EM_SM2_DISABLE,  36,  1,       0x80,  LFDM},
    {             EM_SM3_DISABLE,  36,  1,      0x100,  LFDM},
    {             EM_SM4_DISABLE,  36,  1,      0x200,  LFDM},
    {         EM_RSA1024_DISABLE,  36,  1,      0x400,  LFDM},
    {         EM_RSA2048_DISABLE,  36,  1,      0x800,  LFDM},
    {          EM_RSA768_DISABLE,  36,  1,     0x1000,  LFDM},
    {         EM_RSA1536_DISABLE,  36,  1,     0x2000,  LFDM},
    {       EM_BOOT_UART_CONTROL,  36,  1,     0xc000,  LFDM},
    {             EM_DICE_ENABLE,  36,  1,    0x10000,  LFDM},
    {             EM_ECB_DISABLE,  36,  1,    0x20000,  LFDM},
    {        EM_SJ2TDRE_FORBID_A,  36,  1,    0x40000,  LFDM},
    {         EM_MISR_DBG_FORBID,  36,  1,    0x80000,  LFDM},
    {       EM_ECDSA_NIST_ENABLE,  36,  1,   0x100000,  LFDM},
    {  EM_ACTIVE_SHIELD_ALARM_EN,  36,  1,   0x200000,  LFDM},
    {       EM_DFX_DEBUG_DISABLE,  36,  1,   0x400000,  LFDM},
    {          EM_BOOT_GM_FORBID,  36,  1,   0x800000,  LFDM},
    {                EM_DET_TRIM,  37,  1,      0x3ff,  LFRO},
    /* sec_efuse1_map */
    {  EM_HW_RVK_SUBKEY_ID_MASK0,   1,  1, 0xffffffff,  LFSD},
    {  EM_HW_RVK_SUBKEY_ID_MASK1,   2,  1, 0xffffffff,  LFSD},
    { EM_CSM_RVK_SUBKEY_ID_MASK0,   5,  1, 0xffffffff,  LFSD},
    { EM_CSM_RVK_SUBKEY_ID_MASK1,   6,  1, 0xffffffff,  LFSD},
    {               EM_LIFECYCLE,   9,  1, 0xffffffff,  LFSD},
    {          EM_CUSTOMER_ROTPK,  10, 16, 0xffffffff,  LFSD},
    {             EM_CUSTOMER_ID,  26,  2, 0xffffffff,  LFSD},
    {    EM_CUST_SUBKEY_CATEGORY,  28,  1, 0xffffffff,  LFSD},
    {         EM_SUBKEY_CATEGORY,  29,  1, 0xffffffff,  LFDM},
    {                   EM_ROTPK,  30, 16, 0xffffffff,  LFDM},
    {               EM_ROTPK_CRC,  46,  1,     0xffff,  LFDM},
    {             EM_DRSB_ENABLE,  46,  1,    0x10000,  LFSD},
    {             EM_SWSB_ENABLE,  46,  1,    0x20000,  LFSD},
    {       EM_HBOOT_SWSB_ENABLE,  46,  1,    0x40000,  LFSD},
    {    EM_HW_ROOT_KEY_FORBID_0,  57,  1,       0xff,  LFSD},
    {    EM_HW_ROOT_KEY_FORBID_1,  57,  1,     0xff00,  LFSD},
    {   EM_CSM_ROOT_KEY_FORBID_0,  58,  1,       0xff,  LFSD},
    {   EM_CSM_ROOT_KEY_FORBID_1,  58,  1,     0xff00,  LFSD},
    {          EM_DSENSOR_TH_CFG,  62,  1, 0xffffffff,  LFRO},
    {     EM_ALG_SELFTEST_ENABLE,  63,  1,        0x1,  LFDM},
    {   EM_BSBC_TRNG_POSTALG_SEL,  63,  1,        0x4,  LFDM},
    {          EM_DSENSOR_ENABLE,  63,  1,        0x8,  LFRO},
    {       EM_DSENSOR_THRESHOLD,  63,  1,       0xf0,  LFRO},
    {        EM_ACTIVE_SHIELD_TH,  63,  1,      0xf00,  LFRO},
    {    EM_ACTIVE_SHIELD_INT_EN,  63,  1,     0x1000,  LFRO},
    /* a55_efuse_map */
    {                     EM_LCS,   8,  1, 0xffffffff,  LFSD},
    {        EM_SJ2TDRE_FORBID_B,  11,  1,        0x1,  LFDM},
    {          EM_ALLSCAN_FORBID,  11,  1,        0x2,  LFDM},
    {            EM_J2DJS_FORBID,  11,  1,        0x4,  LFDM},
    {             EM_JTAG_FORBID,  11,  1,       0x38,  LFDM},
    {          EM_J2DJ_ID_FORBID,  11,  1,       0x40,  LFDM},
    {                    EM_SDBG,  11,  1,     0x1e00,  LFDM},
    {      EM_DICE_ECC_CURVE_SEL,  12,  1,        0x3,  LFDM},
    {           EM_DICE_HASH_ALG,  12,  1,        0xc,  LFDM},
    {          EM_PARTNER_ENABLE,  12,  1,       0x10,  LFDM},
    {                  EM_TCM_EN,  12,  1,     0x2000,  LFDM},
    {                 EM_LINX_EN,  12,  1,     0xc000,  LFDM},
    {         EM_PKCS1_5_DISABLE,  12,  1,    0xf0000,  LFDM},
    {        EM_BIOS_SEC_BOOT_EN,  35,  1, 0xf0000000,  LFDM},
    {    EM_BIOS_SUBKEY_CATEGORY,  36,  1, 0xffffffff,  LFDM},
    {   EM_LINXCORE_DJTAG_FORBID,  76,  1,        0x1,  LFDM},
    {         EM_DDR_JTAG_FORBID,  76,  1,        0x2,  LFDM},
    {     EM_HBOOT_OFFSET_ENABLE,  85,  1,        0x1,  LFDM},
    {       EM_HBOOT_MAIN_OFFSET,  85,  1,      0x1fe,  LFDM},
    {        EM_HBOOT_BAK_OFFSET,  85,  1,    0x1fe00,  LFDM},
    {     EM_DUAL_EMMC_BOOT_MODE,  85,  1,    0x20000,  LFDM},
    {           EM_NV_COUNT_MODE,  85,  1,    0x40000,  LFDM},
    {  EM_DUAL_EMMC_HANOVER_TIME,  85,  1,   0x180000,  LFDM},
    {        EM_EMMC_PHY_USE_SEL,  85,  1,   0x200000,  LFDM},
    {           EM_EMMC_PHY_DLY1,  85,  1, 0xffc00000,  LFDM},
    {           EM_EMMC_PHY_DLY2,  86,  1,      0x7ff,  LFDM},
    {     EM_EMMC_COMPAT_MODE_EN,  86,  1,      0x800,  LFDM},
    {       EM_EMMC_PHY_EXT_CTRL,  86,  1,     0xf000,  LFDM},
    {       EM_CUSTOM_CMS_ROTKEY, 120,  8, 0xffffffff,  LFSD},
    {       EM_EFUSE_FIELD_MAX,     0,  0,        0x0,     0}
};

void efuse_map_show(void)
{
    struct efuse_field_s *map = g_efuse_map;

    printk(" EfuseId\tword_off word_len\tmask\tburn_stage\n");
    while (map->id < EM_EFUSE_FIELD_MAX) {
        printk("\t%3u\t%3u\t%u\t0x%08x\t0x%08x\n", map->id,
               map->word_offset, map->word_len, map->word_mask, map->burn_stage);
        map++;
    }
}

struct efuse_field_s *efuse_map_get_field_by_id(u32 domain_id)
{
    struct efuse_field_s *map = g_efuse_map;

    while (map->id < EFUSE_DOMAIN_MAX) {
        if (map->id == domain_id) {
            return map;
        }
        map++;
    }

    return NULL;
}
