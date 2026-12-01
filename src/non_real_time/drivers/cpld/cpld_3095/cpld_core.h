// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _CPLD_CORE_H
#define _CPLD_CORE_H
#include <stdbool.h>

typedef int (*CPLD_INIT)(void);
typedef int (*CPLD_EXIT)(void);
typedef void (*SET_TMS)(unsigned char);
typedef void (*SET_TCK)(unsigned char);
typedef void (*SET_TDI)(unsigned char);
typedef void (*SET_TRST)(unsigned char);
typedef unsigned char (*GET_TDO)(void);
typedef void (*SCLOCK)(void);
typedef int (*CPLD_SLEEP)(unsigned int);

struct ISP_FUNCTION {
    CPLD_INIT cpld_port_init;
    CPLD_EXIT cpld_port_release;
    SET_TMS set_tms;
    SET_TCK set_tck;
    SET_TDI set_tdi;
    SET_TRST set_trst;
    GET_TDO get_tdo;
    SCLOCK sclock;
    CPLD_SLEEP cpld_sleep;
};

#define RW_BUF_MAX_SIZE                     4096                         /* jtag指令缓存空间 */
#define PANGO_JTAG_CMD_LEN                  10                           /* PANGO Device jtag指令长度 */
#define OTHER_JTAG_CMD_LEN                  8                            /* Other Device jtag指令长度 */
#define MAX_SCAN_CHAIN_SIZE                 6
#define DEVICE_ID_MASK                      0x0FFFFFFF                   /* 设备ID掩码 */
#define DEVICE_ID_CONSTANT                  0x00000899                   /* 设备ID固定标识位，保持不变 */

typedef enum JtagState {
    JTAG_TLR = 0,                     // TEST_LOGIC_RESET_STATE = 0,
    JTAG_RTI,                         // RUN_TEST_IDLE_STATE,

    JTAG_SDS,                         // SELECT_DR_STATE,
    JTAG_CDR,                         // CAPTURE_DR_STATE,
    JTAG_SDR,                         // SHIFT_DR_STATE,
    JTAG_E1D,                         // EXIT1_DR_STATE,
    JTAG_PDR,                         // PAUSE_DR_STATE,
    JTAG_E2D,                         // EXIT2_DR_STATE,
    JTAG_UDR,                         // UPDATE_DR_STATE,

    JTAG_SIS,                         // SELECT_IR_STATE,
    JTAG_CIR,                         // CAPTURE_IR_STATE,
    JTAG_SIR,                         // SHIFT_IR_STATE,
    JTAG_E1I,                         // EXIT1_IR_STATE,
    JTAG_PIR,                         // PAUSE_IR_STATE,
    JTAG_E2I,                         // EXIT2_IR_STATE,
    JTAG_UIR,                         // UPDATE_IR_STATE,

    JTAG_STATE_SIZE                 // equal to 16
} JtagState;

typedef enum JtagRWState {
    HAS_NOOP = 0,  // initial state
    HAS_READ,
    HAS_WRITE
} JtagRWState;

typedef struct JtagChainInfo {
    unsigned int _pri_dev_num;
    unsigned int _last_dev_num;
    unsigned int _pri_dev_bits;
    unsigned int _last_dev_bits;
} JtagChainInfo;

typedef struct JtagInfo {
    JtagChainInfo _chain_info;
    JtagState _current_state;
    bool _is_first_group_data;
    JtagRWState _rw_state;
    bool _is_need_last_bit;
    unsigned char _last_bit;
} JtagInfo;

typedef struct JtagReq {
    unsigned char _buf[RW_BUF_MAX_SIZE];
    unsigned int _total_bits;
} JtagReq;

typedef struct JtagInterface {
    JtagInfo _info;
    JtagReq *_req;
} JtagInterface;

typedef struct JtagLinkInfo {
    unsigned char link_num;
    unsigned char jtag_cmd_len;
    unsigned int  device_id;
    unsigned char usHeadIR;
    unsigned char usHeadDR;
    unsigned char usTailIR;
    unsigned char usTailDR;
    unsigned char pucHIRData[MAX_SCAN_CHAIN_SIZE * 10];
    unsigned char pucHDRData[MAX_SCAN_CHAIN_SIZE * 10];
    unsigned char pucTIRData[MAX_SCAN_CHAIN_SIZE * 10];
    unsigned char pucTDRData[MAX_SCAN_CHAIN_SIZE * 10];
    unsigned char usHIRCnt;
    unsigned char usHDRCnt;
    unsigned char usTIRCnt;
    unsigned char usTDRCnt;
} JtagLinkInfo;

typedef struct JTAGDevice {
    int _current_device_id;  // -1 is invalid
    int _current_device_num;  // -1 is invalid
    unsigned char _pango_device_flag;
    unsigned char _jtag_bypass_replace_flag;
    unsigned int _chain_device_count;
    JtagLinkInfo _link_info[MAX_SCAN_CHAIN_SIZE];
    JtagInterface *_inf;
} JTAGDevice;

typedef struct JTAGDevice (*Get_JTAG_DEVICE_INFO)(void);
typedef void (*SET_DEVICE_TO_UPGRADE)(unsigned int);
typedef void (*SET_BYPASS_REPLACE)(unsigned char);
typedef void (*GOTO_STATE_JTAG_DEV)(JtagState);
typedef void (*GlOBAL_STRUCT_INIT)(unsigned char);
typedef signed char (*ISP_VM)(unsigned char *, unsigned long);
typedef void (*ISP_FUNCTION_INIT)(struct ISP_FUNCTION *, unsigned char);

struct CPLD_CORE_CALLBACK {
    ISP_VM isp_vm;
    ISP_FUNCTION_INIT isp_function_init;
    Get_JTAG_DEVICE_INFO get_jtag_dev_info;
    SET_DEVICE_TO_UPGRADE set_dev_to_upgrade;
    SET_BYPASS_REPLACE set_bypass_replace;
    GOTO_STATE_JTAG_DEV goto_state_jtag_dev;
    GlOBAL_STRUCT_INIT jtag_dev_info_init;
};

#endif