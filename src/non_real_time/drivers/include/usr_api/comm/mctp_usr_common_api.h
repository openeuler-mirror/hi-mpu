// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mctp user api - Common definitions
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _MCTP_USR_COMMON_API_H_
#define _MCTP_USR_COMMON_API_H_

#define MCTP_MAX_QUERY_NUM   24

/* MCTP message types */
#define MCTP_CONTROL     0x00
#define MCTP_PLDM        0x01
#define MCTP_NCSI        0x02
#define MCTP_ETHERNET    0x03
#define MCTP_NVME_MI     0x04
#define MCTP_PCI         0x7E
#define MCTP_IANA        0x7F

/* MCTP packet size definitions */
#define MCTP_MIN_PAYLOAD_LEN 4
#define MCTP_MAX_PAYLOAD_LEN 256
/* Note: MCTP_MSG_HEAD_LEN is defined in version-specific headers */
/* Note: MCTP_MIN/MAX_PACKET_SIZE are calculated in version-specific headers */

#pragma pack(1)

/* Process information structure (common base) */
typedef struct {
    pid_t pid;
    unsigned int process_tag;  /* Used to uniquely identify processes */
    unsigned int reserved;     /* Reserved for future expansion */
} process_info_common;

/* Message type configuration structure (common base) */
typedef struct {
    pid_t pid;
    unsigned char msg_type;
} msgtype_config_common;

/* EID configuration structure (common base) */
typedef struct {
    process_info_common p_info;
    unsigned char msg_type;
    unsigned char eid;
} msgtype_eid_config_common;

/* Configured MCTP information (common base) */
typedef struct {
    unsigned char msg_type;
    unsigned int pid;
    unsigned int process_tag;
    unsigned int queue_cnt;
    int eid;
} mctp_configed_info_common;

/* Query configuration information (common base) */
typedef struct {
    mctp_configed_info_common config_info[MCTP_MAX_QUERY_NUM];
    unsigned int count;
} query_config_info_common;

/* MCTP message header (common format) */
typedef struct {
    /* These two fields exist only in the first packet's header */
    unsigned char type : 7;        /* Identifies the payload format for higher level protocols */
    unsigned char ic   : 1;        /* Integrity Check bit */
    unsigned char instance_id : 5;
    unsigned char rsv         : 1;
    unsigned char d_bit       : 1;
    unsigned char rq          : 1;
    unsigned char com_code;
} mctp_msg_header_common;

#pragma pack()

/* MCTP IOCTL definitions */
#define MCTP_IOC_MAGIC 'm'
#define MCTP_IOC_MAXNR 5

/* IOCTL commands (common interface) */
#define MCTP_CMD_CONFIG_TABLE     _IOW(MCTP_IOC_MAGIC, 0, void *)  /* Config message type table */
#define MCTP_CMD_REINIT           _IO(MCTP_IOC_MAGIC, 1)           /* Reinitialize MCTP */
#define MCTP_CMD_STATISTICS       _IOR(MCTP_IOC_MAGIC, 2, void *)  /* Get statistics */
#define MCTP_CMD_CONFIG_EID_TABLE _IOW(MCTP_IOC_MAGIC, 3, void *)  /* Config EID table */
#define MCTP_CMD_CONFIG_INFO      _IOR(MCTP_IOC_MAGIC, 4, void *)  /* Query config info */

#endif /* _MCTP_USR_COMMON_API_H_ */