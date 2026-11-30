// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx user api - Common definitions
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef _DFX_USR_COMMON_API_H_
#define _DFX_USR_COMMON_API_H_

#define DFX_IOC_MAGIC 'd'

#define DFX_CMD_MAX_NR       27
#define DFX_DIEID_MAX_NUM    12

#define MAX_GMAC_NUM         4
#define MAX_USB_NUM          4

/* 公共的IOCTL命令（结构和值完全相同） */
#define DFX_CMD_RESERVED1                   _IOR(DFX_IOC_MAGIC, 1, int)
#define DFX_CMD_GET_DIEID                   _IOR(DFX_IOC_MAGIC, 2, int)
#define DFX_CMD_GET_PLL_LOCK_STATUS         _IOR(DFX_IOC_MAGIC, 3, int)
#define DFX_CMD_RESERVED4                   _IOR(DFX_IOC_MAGIC, 4, int)
#define DFX_CMD_GET_RESET_INFO              _IOR(DFX_IOC_MAGIC, 9, int)
#define DFX_CMD_GET_DDR_ECC_ENABLED_CHECK   _IOR(DFX_IOC_MAGIC, 10, int)
#define DFX_CMD_GET_DDR_ECC_ERR_COUNT       _IOR(DFX_IOC_MAGIC, 11, int)
#define DFX_CMD_GET_DDR_ECC_ERR_STATUS      _IOR(DFX_IOC_MAGIC, 12, int)
#define DFX_CMD_GET_GMAC_ERR_STATUS         _IOR(DFX_IOC_MAGIC, 13, int)
#define DFX_CMD_GET_GMAC_SHORT_RUNTS_THR    _IOR(DFX_IOC_MAGIC, 14, int)
#define DFX_CMD_GET_GMAC_MAX_FRM_SIZE       _IOR(DFX_IOC_MAGIC, 15, int)
#define DFX_CMD_GET_VCE_ENVC_FRM_ERR_TYPE   _IOR(DFX_IOC_MAGIC, 18, int)
#define DFX_CMD_DYING_SAYINGS               _IOR(DFX_IOC_MAGIC, 19, int)
#define DFX_CMD_SEND_HOST_LASTWORD          _IOW(DFX_IOC_MAGIC, 20, int)

/* 完全相同的枚举类型 */
enum ECC_RESULT {
    ECC_OK = 0,
    ECC_SINGLE_BIT_ERROR,
    ECC_MULTI_BIT_ERROR,
    ECC_NONE
};

enum ECC_ERR_RESULT {
    ECC_ERR_OK = 0,
    ECC_ERR_SINGLE_BIT_ERROR = 0x1,
    ECC_ERR_MULTI_BIT_ERROR = 0x2,
    ECC_ERR_SINGLE_MULTI_BIT_ERROR = (ECC_ERR_SINGLE_BIT_ERROR) | (ECC_ERR_MULTI_BIT_ERROR),
    ECC_ERR_NONE
};

enum PLL_LOCK_STATUS {
    PLL_UNLOCKED = 0,
    PLL_LOCKED = 1,
    PLL_NONE
};

#define PCIE_LINKUP (0x11)

enum SERDES_READY_STATUS {
    SERDES_UNREADY = 0,
    SERDES_READY = 1,
    SERDES_NONE
};

enum SERDES_PLL_LOCK_STATUS {
    SERDES_PLL_UNLOCKED = 0,
    SERDES_PLL_LOCKED = 1,
    SERDES_PLL_NONE
};

enum BMC_RESET_TYPE {
    CHIP_RESET = 0,
    BMC_RESET = 1,
    BMC_RESET_TYPE_NONE
};

enum HOST_RESET_STATUS {
    HOST_RESETING = 0,
    HOST_WORKING = 1,
    HOST_RESET_STATUS_NONE
};

enum BMC_LAST_RESET_TYPE {
    RESET_TYPE_POWER_UP = 0x1,
    RESET_TYPE_EXT_WDT_BUTTON = 0x2,
    RESET_TYPE_INNER_WDT = 0x4,
    RESET_TYPE_NONE
};

enum DDR_ECC_CHECK {
    DDR_ECC_DISABLED = 0,
    DDR_ECC_ENABLED = 1,
    DDR_ECC_CHECK_NONE
};

enum DDRC_INIT_CHECK {
    DDRC_INIT_WITHOUT_ECC = 0,
    DDRC_INIT_WITH_ECC = 1,
    DDRC_INIT_NONE
};

enum DDRC_SR_CHECK  {
    DDRC_SR_STOP = 0,
    DDRC_SR_WORKING = 1,
    DDRC_SR_NONE
};

enum USB_DEVICE_ERR {
    USB_DEVICE_WITHOUT_ERRTICERR = 0,
    USB_DEVICE_ERRTICERR = 1,
    USB_DEVICE_ERRTICERR_NONE
};

enum USB_HOST_OCA_CHECK {
    USB_HOST_WITHOUT_OCA = 0,
    USB_HOST_OCA = 1,
    USB_HOST_OCA_CHECK_NONE
};

enum VCE_ENVC_VSYNC_CHECK {
    VCE_ENVC_VSYNC_OK = 0,
    VCE_ENVC_VSYNC_LOST = 1,
    VCE_ENVC_VSYNC_NONE
};

/* 完全相同的结构体 */
typedef struct {
    /* DIE ID */
    unsigned int die_id[DFX_DIEID_MAX_NUM];
} dfx_die_id_s;

/* PLL Lock Status */
typedef union {
    struct {
        unsigned int cpll_lock : 1;
        unsigned int pll0_lock : 1;
        unsigned int pll1_lock : 1;
        unsigned int pll2_lock : 1;
        unsigned int reserved  : 28;
    } bits;

    u32 val;
} dfx_pll_lock_sts_s;

#endif /* _DFX_USR_COMMON_API_H_ */