// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: efuse map driver header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __EFUSE_MAP_H__
#define __EFUSE_MAP_H__

#include <linux/types.h>

/* life stage bit mask */
#define LFRO     (0x1)          /* read only */
#define LFDM     (0x3)          /* DEVICE_MANUFATURE */
#define LFSD     (0x7)          /* SECURE_DEPLOY_DEBUG_CTL */

#define EFUSE_FIELD_NAME_MAX_LEN         64  /* file name's max length, for now, max length is 20 */

#define WORD_BIT_NUM 32

struct efuse_field_s {
    unsigned int id;
    unsigned int word_offset;
    unsigned int word_len;
    unsigned int word_mask;
    unsigned int burn_stage;
};

enum efuse_type {
    EFUSE_HISS0 = 0,
    EFUSE_HISS1,
    EFUSE_A55,
    EFUSE_TYPE_MAX
};

typedef enum {
    /* sec efuse 0 */
    EM_NS_FORBID,
    EM_HISS_JTAG,
    EM_HISS_DFT_DISABLE,
    EM_TRNG_DRBG_DISABLE,
    EM_SM2_DISABLE,
    EM_SM3_DISABLE,
    EM_SM4_DISABLE,
    EM_RSA1024_DISABLE,
    EM_RSA2048_DISABLE,
    EM_RSA768_DISABLE,
    EM_RSA1536_DISABLE,
    EM_BOOT_UART_CONTROL,
    EM_DICE_ENABLE,
    EM_ECB_DISABLE,
    EM_SJ2TDRE_FORBID_A,
    EM_MISR_DBG_FORBID,
    EM_ECDSA_NIST_ENABLE, /* 0x10 */
    EM_ACTIVE_SHIELD_ALARM_EN,
    EM_DFX_DEBUG_DISABLE,
    EM_BOOT_GM_FORBID,
    EM_DET_TRIM,
    /* sec efuse 1 */
    EM_HW_RVK_SUBKEY_ID_MASK0,
    EM_HW_RVK_SUBKEY_ID_MASK1,
    EM_CSM_RVK_SUBKEY_ID_MASK0,
    EM_CSM_RVK_SUBKEY_ID_MASK1,
    EM_LIFECYCLE,
    EM_CUSTOMER_ROTPK,
    EM_CUSTOMER_ID,
    EM_CUST_SUBKEY_CATEGORY,
    EM_SUBKEY_CATEGORY,
    EM_ROTPK,
    EM_ROTPK_CRC,
    EM_DRSB_ENABLE, /* 0x20 */
    EM_SWSB_ENABLE,
    EM_HBOOT_SWSB_ENABLE,
    EM_HW_ROOT_KEY_FORBID_0,
    EM_HW_ROOT_KEY_FORBID_1,
    EM_CSM_ROOT_KEY_FORBID_0,
    EM_CSM_ROOT_KEY_FORBID_1,
    EM_DSENSOR_TH_CFG,
    EM_ALG_SELFTEST_ENABLE,
    EM_BSBC_TRNG_POSTALG_SEL,
    EM_DSENSOR_ENABLE,
    EM_DSENSOR_THRESHOLD,
    EM_ACTIVE_SHIELD_TH,
    EM_ACTIVE_SHIELD_INT_EN,
    /* unsec efuse */
    EM_LCS,
    EM_SJ2TDRE_FORBID_B,
    EM_ALLSCAN_FORBID, /* 0x30 */
    EM_J2DJS_FORBID,
    EM_JTAG_FORBID,
    EM_J2DJ_ID_FORBID,
    EM_SDBG,
    EM_DICE_ECC_CURVE_SEL,
    EM_DICE_HASH_ALG,
    EM_PARTNER_ENABLE,
    EM_TCM_EN,
    EM_LINX_EN,
    EM_PKCS1_5_DISABLE,
    EM_BIOS_SEC_BOOT_EN,
    EM_BIOS_SUBKEY_CATEGORY,
    EM_LINXCORE_DJTAG_FORBID,
    EM_DDR_JTAG_FORBID,
    EM_HBOOT_OFFSET_ENABLE,
    EM_HBOOT_MAIN_OFFSET, /* 0x40 */
    EM_HBOOT_BAK_OFFSET,
    EM_DUAL_EMMC_BOOT_MODE,
    EM_NV_COUNT_MODE,
    EM_DUAL_EMMC_HANOVER_TIME,
    EM_EMMC_PHY_USE_SEL,
    EM_EMMC_PHY_DLY1,
    EM_EMMC_PHY_DLY2,
    EM_EMMC_COMPAT_MODE_EN,
    EM_EMMC_PHY_EXT_CTRL,
    EM_CUSTOM_CMS_ROTKEY, /* 0x4A */
    EM_EFUSE_FIELD_MAX,   /* 75 */
} efuse_field_id_e;

#define EFUSE_DOMAIN_MAX        EM_EFUSE_FIELD_MAX

extern void efuse_map_show(void);
extern struct efuse_field_s *efuse_map_get_field_by_id(u32 domain_id);

#endif /* __EFUSE_MAP_H__ */
