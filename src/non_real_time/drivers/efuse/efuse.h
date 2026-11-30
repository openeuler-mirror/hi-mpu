// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: efuse driver data structure and API header files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __EFUSE_H__
#define __EFUSE_H__

#include "msg_scm3_user_api.h"
#include "efuse_map.h"

/* IOCTL: Efuse Domain */
#define EFUSE_DOMAIN_HISS_JTAG_FORBID       (0)
#define EFUSE_DOMAIN_ALLSCAN_FORBID         (1)
#define EFUSE_DOMAIN_J2DJS_FORBID           (2)
#define EFUSE_DOMAIN_DETTOP_SJ2TDRE_FORBID  (3)
#define EFUSE_DOMAIN_SECURE_ENABLE          (4) /* NS_FORBID */
#define EFUSE_DOMAIN_BIOS_SEC_BOOT_EN       (5)
#define EFUSE_DOMAIN_ROTPK                  (6)
#define EFUSE_DOMAIN_SUBK_CAT               (7)
#define EFUSE_DOMAIN_UNSEC_SJ2TDRE_FORBID   (8)
#define EFUSE_DOMAIN_A55_DBG_CTRL           (9)
#define EFUSE_DOMAIN_BIOS_SUBK_CAT          (10)
#define EFUSE_DOMAIN_PKCS1_5_DISABLE        (11)
#define EFUSE_DOMAIN_LOG_DISABLE            (12)
#define EFUSE_DOMAIN_GUEST_SUBK_CATEGORY    (13)
#define EFUSE_DOMAIN_GUEST_ROTPK_HASH       (14)
#define EFUSE_DOMAIN_DRSB_ENABLE            (15)
#define EFUSE_DOMAIN_DICE_ECC_CURVE_SEL     (16)
#define EFUSE_DOMAIN_DICE_HASH_ALG          (17)
#define EFUSE_DOMAIN_PARTNER_ENABLE         (18)
#define EFUSE_DOMAIN_TCM_ENABLE             (19)
#define EFUSE_DOMAIN_UNSEC_EFUSE_LCS        (20) /* unsec efuse lifecycle */
#define EFUSE_DOMAIN_SEC_EFUSE_LCS          (21) /* sec efuse lifecycle */

#define EFUSE_DOMAIN_CNT                 (EFUSE_DOMAIN_MAX)

/* IOCTL: Read or Write */
#define EFUSE_RD_REQ           (0)
#define EFUSE_WR_REQ           (1)
#define EFUSE_WORD_CNT         (128)
#define EFUSE_DOMAIN_BUF_LEN   (512)
#define EFUSE_EQUIP_WORD_START (11)
#define EFUSE_EQUIP_WORD_CNT   (22) /* Word 11 - 32 */
/*
 * Efuse wr_buf format:
 * [field_cnt](4 bytes)
 * [field_domain_id0](4 bytes)
 * [filed_word_cnt0](4 bytes)
 * [filed_value0] - as field_domain_id specified
 * ...
 * [field_domain_idN](4 bytes)
 * [filed_word_cntN](4 bytes)
 * [filed_valueN] - as field_domain_id specified
 * So max wr_buffer len is:
 * field_cnt(4 bytes) + all equipment efuse data len([EFUSE_EQUIP_WORD_CNT - 4(except uds&rotpk(host&guest))] * 4)
 * + all field_hdr(field_id + field_word_cnt) len(EFUSE_DOMAIN_CNT * 8)
 * For UDS,ROTPK(host&guest) each is 32 bytes(8-words long) total 4 * 32 = 128 bytes
 */
#define EFUSE_WR_BUF_MAX_LEN_1711 (444)
#define EFUSE_WR_BUF_MAX_LEN    (4 * 500)

/* Write specific domain(equipment domain) */
struct domain_request {
    u32 domain;  /* Efuse domain count */
    u32 len;     /* Length of data */
    u8 *data;    /* Module inner data */
};

/* Write any word of efuse */
struct raw_request {
    u32 word_offset;
    u32 *value;
};

/* Write buffer check */
#define WR_BUF_FIELD_VALUE_ERROR  (0xFFFF0002)
#define WR_BUF_FIELD_CNT_ERROR    (0xFFFF0003) /* Field cnt == 0 or > EFUSE_DOMAIN_CNT */
#define WR_BUF_FIELD_ID_ERROR     (0xFFFF0004) /* Field id > EFUSE_DOMAIN_MAX */
#define WR_BUF_FIELD_ID_NONENTRY  (0xFFFF0005) /* efuse_map_get_field error */
#define WR_BUF_FILED_OUT_OF_RANGE (0xFFFF0006) /* Buffer out of range */
#define WR_BUF_FIELD_CNT_NOMATCH  (0xFFFF0007) /* Actual fields processed != the number specified by field_cnt */
#define WR_BUF_LEN_TRUNCATED      (0xFFFF0008) /* Actual length processed < buffer len */
#define WR_BUF_DOMAIN_CNT_ERROR   (0xFFFF0009)

#define SEC_EFUSE_WRITE_CHECK_ERR  0xf001
#define SEC_EFUSE_WRITE_BURN_ERR   0xf002

#define EFUSE_DATA_BUF_SIZE 492

struct wr_buf_check_request {
    u8 *wr_buf;
    u32 len;
    u32 result; /* Indicates if wr_buf format is valid */
    u32 err_id; /* If result != 0, indicate which field(index) is invalid */
};

struct efuse_requests {
    unsigned int domain_cnt;
    struct domain_request req;
    struct raw_request raw_req;
    struct wr_buf_check_request wr_buf_req;
};

typedef struct _efuse_request {
    u32 rw; /* Read or write: 0 - read, 1 -  write */
    struct efuse_requests request;
} efuse_req_t;

typedef struct {
    msg_user_head_s hd;
    u16 field_num;
    u8 operation; /* 0: write, 1: read */
    u8 need_check;
    u32 buf[EFUSE_DATA_BUF_SIZE];
    u16 reserved;
    u16 crc_16;
} __attribute__((packed)) sec_efuse_write_req_s;

typedef struct {
    msg_user_head_s hd;
    u16 fail_id;
    u16 rsp_code;
    u32 buf[EFUSE_DATA_BUF_SIZE];
    u16 reserved;
    u16 crc_16;
} __attribute__((packed)) sec_efuse_write_resp_s;

#define DATA_BUF_U32_OFFSET   2
#define FIELD_BUF_DATA_OFFSET 3

#define EFUSE_IOC_MAGIC            'e'
#define EFUSE_IOCTL_DOMAIN_RW      _IOW(EFUSE_IOC_MAGIC, 0, efuse_req_t)
#define EFUSE_IOCTL_MAP            _IOW(EFUSE_IOC_MAGIC, 1, efuse_req_t)
#define EFUSE_IOCTL_RAW_RW         _IOW(EFUSE_IOC_MAGIC, 2, efuse_req_t)
#define EFUSE_IOCTL_RW_EQUIPMENT   _IOW(EFUSE_IOC_MAGIC, 3, efuse_req_t)
#define EFUSE_IOCTL_GET_DOMAIN_CNT _IOW(EFUSE_IOC_MAGIC, 4, efuse_req_t)
#define EFUSE_IOCTL_CHECK_WR_BUF   _IOW(EFUSE_IOC_MAGIC, 5, efuse_req_t)

#endif /* __EFUSE_H__ */
