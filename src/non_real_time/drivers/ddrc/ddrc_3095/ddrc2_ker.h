// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ddrc2 driver interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _DDRC2_KER_H
#define _DDRC2_KER_H

#include "ddrc2_cmd.h"

/* 设备名 */
#define DEV_DDRC_NAME "ddrc2"

#define DDRC_IOC_MAGIC             'd'
#define DDRC_GET_MARGIN                          _IOR(DDRC_IOC_MAGIC, 1, EYE_SCAN_RESULT_S)
#define DDRC_GET_EXMBIST_STATUS                  _IOR(DDRC_IOC_MAGIC, 2, ddr_exmbist_result_s)
#define DDRC_GET_REFRESH_PARAM                   _IOR(DDRC_IOC_MAGIC, 3, DDRC_REFRESH_PARAM_S)
#define DDRC_GET_EYESCAN_RESULT                  _IOWR(DDRC_IOC_MAGIC, 4, phy_eyescan_result_perbit_s)
#define DDRC_GET_CA_MARGIN_RESULT                _IOR(DDRC_IOC_MAGIC, 5, CA_MARGIN_RESULT_S)
#define DDRC_ECC_ERR_INJ                         _IOW(DDRC_IOC_MAGIC, 6, ecc_err_inj_s)
#define DDRC_GET_RETRAIN_LOG                     _IOR(DDRC_IOC_MAGIC, 7, RET_FLOW_LOG_S)
#define DDRC_GET_UCE_ADDR_LOG                    _IOR(DDRC_IOC_MAGIC, 8, ddr_uce_adddr_log_s)
#define DDRC_CMD_MAXNR                           8

#define DDR_SUBSYS_INT_CLR_MASK     0xf
#define DDRC_IECC_INT_CLR_MASK      0x7FFFF

#define DDR_PORT_NUM  8
#define DDR_SEC_ATTR_ACCESS_TYPE_BIT 19
#define DDR_SEC_ATTR_ACCESS_NONSEC_BIT 17
#define DDRC_BASE_ADDR 0x18c00000
#define DDRC_MAP_SIZE 0x200000
#define DDRC_PORT_OFFSET 0x2000
#define DDRC_TBD_SEC_INTR_STATUS 0x710
#define DDRC_TBD_SEC_INTR_CLR 0x708
#define DDRC_TBD_SEC_INTR_INFO0 0x740
#define DDRC_TBD_SEC_INTR_INFO1 0x744
#define DDRC_TBD_SEC_INTR_INFO2 0x748
#define DDRC_TBD_SEC_INTR_INFO3 0x74C
#define DDRC_PORT_OFFSET 0x2000
#define DDR_SUBSYS_INT_STATUS 0x54
#define QOC_INT1_STATUS       0x24
#define QIC_INT               0x3
#define DDRC_INT              0x0
#define DDRC_IECC_INTSTS_REG           0x08
#define DDRC_IECC_RINT_REG             0x10
#define DDRC_IECC_SERR_RINT            0x7 /* 1bit original interrupt */
#define DDRC_IECC_DERR_RINT            0x8 /* 2bit original interrupt */
#define QIC_INT                        0x3
#define DDRC_INT                       0x0
#define DDR_SUBSYS_QIC_INT1_ST_REG     0x24
#define DDRC_SUBSYS_OFFSET             0x100000
#define DDRC_SEC_BASE_REG              0x81000
#define DDRC_IECC_BASE_REG             0x36800
#define DDRC_DMC_BASE_REG              0x34000
#define DDRC_CFG_TIMING4_REG           0x360 /* DDRC_CFG_TIMING4是行刷新命令看的相关时序参数 */
#define DDRC_CFG_TIMING2_REG           0x358 /* DDRC_CFG_TIMING2是行precharge命令看的相关时序参数 */
#define DDR_START_ADDR                 0x80000000

#define  bit_msk(x) (0xFFFFFFFFU >> (32 - (x)))
#define  bit_range(s, e)  (bit_msk((e) - (s) + 1) << (s))
#define  bit_(x) (0x1U << (x))
#define  get_bit(val, bit) (((val) >> (bit)) & 0x1)
#define  set_bit(val, bit) ((val) |= bit_(bit))
#define  clr_bit(val, bit) ((val) &= ~bit_(bit))
#define  set_bits(data, val, pos, len) ((data) = (((data) & (~(bit_range((pos), ((pos) + (len) - 1))))) | \
    (((u32)(val) & bit_msk(len)) << (u32)(pos))))
#define  get_bits(data, pos, len) (((data) & (bit_range((pos), ((pos) + (len) - 1)))) >> (pos))

typedef enum {
    MSG_SUBCMD_GET_DDR_MARGIN = 0x2e,
    MSG_SUBCMD_GET_DDR_EYE,
    MSG_SUBCMD_GET_DDR_EXMBIST_RESULT,
    MSG_SUBCMD_GET_DDR_CA_MARGIN = 0x32,
    MSG_SUBCMD_SET_ECC_ERR_INJ  = 0x33,
    MSG_SUBCMD_GET_UCE_ADDR_LOG  = 0x34,
} ddr_subcmd_e;

typedef enum {
    MSG_ERR_TYPE_MATCH_FAILED = 0xf101,
    MSG_ERR_SWITCH_OPEN_FAILED,
    MSG_ERR_DATA_CHECK_ERROR,
    MSG_DATA_SPEC = 0xf104,
} ddr_error_code;

typedef struct {
    u32 cmd;
    s32 (*func)(u32, unsigned long);
} ddrc_ioctl_func_table_s;

extern void __iomem *g_ddrc_dmc_reg;
extern void __iomem *g_ddrc_phy_reg;

#endif  // _DDRC2_KER_H
