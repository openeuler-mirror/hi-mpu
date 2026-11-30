// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * serdes module sdk interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __SERDES_USR_API_H__
#define __SERDES_USR_API_H__

#define SERDES_MODULE_DEVNAME  "/dev/serdes"

#define SERDES_IOC_MAGIC 's'

typedef enum {
    IOCTL_SYS_RESERVE0        = 0,
    IOCTL_SYS_RESERVE1        = 1,
    IOCTL_SYS_RESERVE2        = 2,
    IOCTL_HILINK_INIT         = 3,
    IOCTL_NORMAL_ADAPT        = 4,
    IOCTL_DATA_RATE_SWITCH    = 5,
    IOCTL_GET_DS_POWER_STATE  = 6,
    IOCTL_SET_DS_POWER_DOWN   = 7,
    IOCTL_MACRO_POWER_UP      = 8,
    IOCTL_MACRO_POWER_DOWN    = 9,
    IOCTL_PLL_POWER_DOWN      = 10,
    IOCTL_LANE_RESET          = 11,
    IOCTL_MCU_RESET           = 12,
    IOCTL_GET_TX_CFG          = 13,
    IOCTL_SET_TX_CFG          = 14,
    IOCTL_GET_RX_CFG          = 15,
    IOCTL_SET_RX_CFG          = 16,
    IOCTL_CDR_CFG             = 17,
    IOCTL_RX_ADAPT            = 18,
    IOCTL_GET_VOLTAGE         = 19,
    IOCTL_COUPLE_SEL          = 20,
    IOCTL_IMPEDANCE           = 21,
    IOCTL_LOOPBACK            = 22,
    IOCTL_PRBS                = 23,
    IOCTL_FOUR_EYE_SCAN       = 24,
    IOCTL_FULL_EYE_SCAN       = 25,
    IOCTL_GET_SNR             = 26,
    IOCTL_SSC                 = 27,
    IOCTL_GET_PN              = 28,
    IOCTL_SET_PN              = 29,
    IOCTL_GET_BITORDER        = 30,
    IOCTL_SET_BITORDER        = 31,
    IOCTL_KEY_INFO            = 32,
    IOCTL_DPM_INFO            = 33,
    IOCTL_REG_READ_BY_ADDR    = 34,
    IOCTL_REG_READ_BY_NAME    = 35,
    IOCTL_REG_WRITE_BY_ADDR   = 36,
    IOCTL_REG_WRITE_BY_NAME   = 37,
    IOCTL_DUMP_REG            = 38,
    IOCTL_GET_PCIE_LINK_LOG   = 40,
    IOCTL_GREENBOX            = 41,
    IOCTL_GET_FW_VERSION      = 42,
    IOCTL_FW_LOAD             = 43,
    IOCTL_GET_VERSION         = 44,
    IOCTL_SET_CTRL_MODE       = 45,
    IOCTL_TYPE_NUM
} ioctl_type_e;

typedef struct {
    unsigned char *s_buff;
    unsigned int  s_len;
    unsigned char *r_buff;
    unsigned int  r_len;
} SERDES_MODULE_CMD_S;

#define SERDES_OUT_HEADER_SIZE 16
#define SERDES_OUT_BUF_SIZE 10240

#endif