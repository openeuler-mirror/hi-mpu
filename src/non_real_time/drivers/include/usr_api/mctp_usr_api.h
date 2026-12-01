// SPDX-License-Identifier: GPL-2.0-or-later
/*
 *  mctp user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MCTP_USR_API_H_
#define _MCTP_USR_API_H_

#include "comm/mctp_usr_common_api.h"

/* New-specific definitions */

/* Device names */
#define DEV_MCTP_NAME      "mctp"
#define MCTP0_CDEV_NAME    "mctp"
#define MCTP1_CDEV_NAME    "mctp1"

/* Port configuration */
#define MCTP_PORT_NUM      2
#define MCTP_TX_TIMEOUT    10000  /* 10 seconds timeout for TX operations */

/* PCIe header default values (new format) */
#define MCTP_PH_FMT        0x3
#define MCTP_PH_TYPE       0x13  /* 0x12: route by id, 0x13: broadcast */
#define MCTP_PH_TC         0x0
#define MCTP_PH_TD         0x0
#define MCTP_PH_EP         0x0
#define MCTP_PH_ATTR       0x0
#define MCTP_PH_PADLEN     0x0
#define MCTP_PH_VENDERID   0x1ab4
#define MCTP_PH_VDMCODE    0x0
#define MCTP_PH_MSGCODE    0x7f
#define MCTP_PH_REQ        0x0
#define MCTP_PH_TAR        0x0

/* MCTP transport header default values (new format) */
#define MCTP_TH_VER        0x01
#define MCTP_TH_TAG        0x0
#define MCTP_TH_TO         0x01
#define MCTP_TH_SEQ        0x0
#define MCTP_TH_SOM        0x0
#define MCTP_TH_EOM        0x0
#define MCTP_TH_SRCEID     0xff  /* 0xff: broadcast */
#define MCTP_TH_DESTEID    0xff  /* 0xff: broadcast */

/* Alignment definitions */
#define MCTP_ALIGN_BASE    (4)
#define MCTP_ALIGN_MASK    (4 - 1)

/* Packet size definitions with new header length */
#define MCTP_MSG_HEAD_LEN      32
#define MCTP_MIN_PACKET_SIZE  (MCTP_MIN_PAYLOAD_LEN + MCTP_MSG_HEAD_LEN)
#define MCTP_MAX_PACKET_SIZE  (MCTP_MAX_PAYLOAD_LEN + MCTP_MSG_HEAD_LEN)

#pragma pack(1)

/* New PCIe header structure */
typedef struct {
    u16  length : 10;
    u16  at : 2;
    u16  attr : 2;
    u16  ep : 1;    /* error present */
    u16  td : 1;

    u8   rsv2 : 4;
    u8   tc : 3;    /* traffic class */
    u8   rsv1 : 1;

    u8   type : 5;
    u8   fmt : 2;
    u8   rsv : 1;

    u8   msg_code;  /* 0111_1111b */

    u8   vdm_code : 4;
    u8   pad_len : 2;
    u8   rsv4 : 2;

    u16  pci_request_id;
    u16  vendor;
    u16  pci_target_id;
} mctp_pcie_header_s;

/* New MCTP transport header structure */
typedef struct {
    u8   msg_tag : 3;
    u8   to : 1;
    u8   seq : 2;
    u8   eom : 1;
    u8   som : 1;

    u8   src_eid;
    u8   dest_eid;

    u8   hdr_ver : 4;
    u8   rsv : 4;
} mctp_trans_header_s;

/* Hisilicon MCTP header (includes 4 additional double words) */
typedef struct {
    mctp_pcie_header_s  ph;
    mctp_trans_header_s th;
    u32             prefix;
    u32             reserve0;
    u32             reserve1;
    u32             reserve2;
} mctp_hisi_header_s;

/* New message type data structure */
typedef struct {
    pid_t pid;
    unsigned char msg_type;
} msgtype_data_s, *pmsgtype_data_s;

/* New process information structure (same as common but with specific name) */
typedef struct {
    pid_t pid;
    unsigned int process_tag; /* Used to uniquely confirm process identity */
    unsigned int reserved;    /* Reserved field for interface expansion */
} process_info_s;

/* New message type with EID data structure */
typedef struct {
    process_info_s p_info;
    unsigned char msg_type;
    unsigned char eid;
} msgtype_eid_data_s, *pmsgtype_eid_data_s;

/* New configured MCTP information */
typedef struct {
    unsigned char msg_type;
    unsigned int pid;
    unsigned int process_tag;
    unsigned int queue_cnt;
    int eid;
} mctp_configed_info_s;

/* New query configuration information */
typedef struct {
    mctp_configed_info_s config_info[MCTP_MAX_QUERY_NUM];
    unsigned int count;
} query_config_info_s;

/* New MCTP message header structure */
typedef struct _mctp_msg_head {
    /* These two fields exist only in the first packet's header */
    unsigned char type : 7;     /* Identifies the payload format used for higher level protocols */
    unsigned char ic   : 1;     /* Integrity Check bit */
    unsigned char instance_id : 5;
    unsigned char rsv         : 1;
    unsigned char d_bit       : 1;
    unsigned char rq          : 1;
    unsigned char com_code;
} mctp_msg_head_s, *pmctp_msg_head_s;

/* New MCTP error statistics structure */
typedef struct {
    /* Packets dropped from DDR read back due to header errors on MCTP TX side */
    unsigned long long packets_tx_head_error;

    /* AXI bus BRESP error count */
    unsigned long long packets_rx_axi_err;

    /* AXI bus RRESP error count */
    unsigned long long packets_tx_axi_err;

    /* Packets dropped due to full receive ring buffer on MCTP RX side */
    unsigned long long packets_rx_buff_full_drop;
    
    /* Packets dropped due to TLP packet errors on MCTP RX side */
    unsigned long long packets_rx_tlp_err_drop;

    /* Packets dropped from DDR read back due to TQM buffer allocation failure on MCTP TX side */
    unsigned long long packets_alloc_buff_fail_drop;
    
    /* Packets dropped from DDR read back due to packet length greater than MPS on MCTP TX side */
    unsigned long long packets_tx_len_err_drop;
} mctp_error_statistics_s;

/* New complete MCTP statistics structure */
typedef struct {
    /* Received packet count */
    unsigned long long packets_in;

    /* Dropped packet count due to full upper-layer receive buffer */
    unsigned long long packets_in_drop;

    /* Sent packet count (counts write operations to send FIFO) */
    unsigned long long packets_out;

    /* Total sent packet count (counts MCTP send statistic register value) */
    unsigned long long packets_out_reg_all;
    
    /* Successful sent packet count (counts MCTP successful send statistic register value) */
    unsigned long long packets_out_reg;

    /* Total received packet count (counts MCTP receive statistic register value) */
    unsigned long long packets_in_reg_all;
    
    /* Successful received packet count (counts MCTP successful receive statistic register value) */
    unsigned long long packets_in_reg;

    /* Packet count dropped due to CRC errors */
    unsigned long long packets_err_cnt;

    /* Packet count dropped due to full receive ring buffer (register statistic) */
    unsigned long long packets_rx_buff_full_drop_reg;

    /* Detailed error information statistics (software counted) */
    mctp_error_statistics_s error_info;
} mctp_statistics_s;

#pragma pack()

/* New-specific IOCTL command definitions with actual types */
#undef MCTP_CMD_CONFIG_TABLE
#undef MCTP_CMD_STATISTICS
#undef MCTP_CMD_CONFIG_EID_TABLE
#undef MCTP_CMD_CONFIG_INFO

#define MCTP_CMD_CONFIG_TABLE     _IOW(MCTP_IOC_MAGIC, 0, msgtype_data_s)
#define MCTP_CMD_STATISTICS       _IOR(MCTP_IOC_MAGIC, 2, mctp_statistics_s)
#define MCTP_CMD_CONFIG_EID_TABLE _IOW(MCTP_IOC_MAGIC, 3, msgtype_eid_data_s)
#define MCTP_CMD_CONFIG_INFO      _IOR(MCTP_IOC_MAGIC, 4, query_config_info_s)

#endif /* _MCTP_USR_API_H_ */