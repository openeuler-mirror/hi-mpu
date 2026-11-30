// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: KCS protocol file.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _HISI_KCS_PROTOCOL_H_
#define _HISI_KCS_PROTOCOL_H_

#define KCS_RX_STATE_IDLE  0 /* idle state */
#define KCS_RX_STATE_START 1 /* host--->BMC: transmit start */
#define KCS_RX_STATE_END   2 /* host--->BMC: transmit end */
#define KCS_RX_STATE_READY 3 /* host--->BMC: transmit one frame over */
#define KCS_RX_STATE_WRESP 4
#define KCS_RX_STATE_RESP  5

#define KCS_BUF_SIZE 100

#define KCS_IF_STATE_IDLE  0
#define KCS_IF_STATE_READ  1
#define KCS_IF_STATE_WRITE 2
#define KCS_IF_STATE_ERROR 3

#define KCS_IF_CONTROL_GET_STATUS_ABORT 0x60 /* Request Interface Status / Abort Current operation */
#define KCS_IF_CONTROL_WRITE_START      0x61 /* Write the First byte of an Write Transfer */
#define KCS_IF_CONTROL_WRITE_END        0x62 /* Write the Last byte of an Write Transfer */
/* 0x63~0x67 reserved */
#define KCS_IF_CONTROL_READ 0x68 /* Request the next data byte */

#define KCS_IF_STATUS_NOERROR     0x0
#define KCS_IF_STATUS_ABORTBYCMD  0x1
#define KCS_IF_STATUS_NOTCTLCODE  0x2
#define KCS_IF_STATUS_LENGTHERR   0x6
#define KCS_IF_STATUS_UNSPECIFIED 0xff

#define KCS_TX_STATE_IDLE 0
#define KCS_TX_STATE_REQ  1
#define KCS_TX_STATE_OVER 2

#endif