// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef _SCENE_MGMT_MISC_H_
#define _SCENE_MGMT_MISC_H_

#include "msg_scm3_user_api.h"
#include "msg_mailbox.h"
#include "scene_mgmt_comm.h"

#define SCENE_MGMT_MSG_CMD 0x25
#define SCENE_MSG_OPCODE_GPU                    0
#define SCENE_MSG_OPCODE_GMAC_ADDRESS           1
#define SCENE_MSG_OPCODE_SERDES_LOOPBACK        2
#define SCENE_MSG_OPCODE_PHY_READ               3
#define SCENE_MSG_OPCODE_PHY_WRITE              4
#define SCENE_MSG_OPCODE_MDIO_SETTING           5
#define SCENE_MSG_OPCODE_MDIO_GET_SETTING       6

struct mdio_setting {
    u32 identifier;
    u32 mdio_id;
    u32 reg_num;
    u32 crc16;
    struct mdio_phy_reg reg[PHY_REG_MAX_NUM];
};

typedef struct {
    msg_user_head_s sec_cmd_head;
    u8 opcode;
    union {
        struct {
            u32 gpu_num;
            u32 mode;
        } gpu;

        struct {
            u32 mac_id;
            u64 mac_addr;
        } gmac_address;

        struct {
            u32 macro_type;
            u32 enable;
        } serdes_loopback;

        struct {
            u32 mdio_id;
            u32 phy_addr;
            u32 regnum;
            u16 value;
        } phy;

        struct mdio_setting mdio_settings;
    };
} __attribute__((packed)) scene_mgmt_msg_s;

typedef struct {
    sec_common_msg_resp_s sec_comm_resp;

    union {
        struct mdio_setting mdio_settings;

        u32 rsv[MAILBOX_MAX_RSP_DATA_NUM];
    };
} __attribute__((packed)) scene_mgmt_resp_s;

s32 host_misc_init(struct scene_mgmt_priv *priv);
void host_misc_exit(struct scene_mgmt_priv *priv);

s32 scene_mgmt_serdes_loopback_enable(u32 macro_type, u32 enable);

#endif
