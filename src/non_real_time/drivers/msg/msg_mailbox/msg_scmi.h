// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description :Component description file about scmi.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MSG_SCMI_H_
#define _MSG_SCMI_H_

/* SCMI Base address of Module's Register */
#define SCMI_BASE                       (0x0)

/******************************************************************************/
/*                      SCMI Registers' Definitions                           */
/******************************************************************************/

#define SCMI_DOORBELL_REG             (SCMI_BASE + 0x0)   /* SCMI DOORBELL寄存器。 */
#define SCMI_DOORBELL_MSK_REG         (SCMI_BASE + 0x4)   /* SCMI DOORBELL屏蔽寄存器。 */
#define SCMI_DOORBELL_SET_REG         (SCMI_BASE + 0x8)   /* SCMI 置DOORBELL寄存器。 */
#define SCMI_DOORBELL_CLR_REG         (SCMI_BASE + 0xC)   /* SCMI 清DOORBELL寄存器。 */
#define SCMI_DOORBELLACK_REG          (SCMI_BASE + 0x10)  /* SCMI DOORBELLACK寄存器。 */
#define SCMI_DOORBELLACK_MSK_REG      (SCMI_BASE + 0x14)  /* SCMI DOORBELLACK屏蔽寄存器。 */
#define SCMI_DOORBELLACK_SET_REG      (SCMI_BASE + 0x18)  /* SCMI 置DOORBELLACK寄存器。 */
#define SCMI_DOORBELLACK_CLR_REG      (SCMI_BASE + 0x1C)  /* SCMI 清DOORBELLACK寄存器。 */
#define SCMI_NOTIFYINT_REG            (SCMI_BASE + 0x20)  /* SCMI NOTIFYINT寄存器。 */
#define SCMI_NOTIFYINT_MSK_REG        (SCMI_BASE + 0x24)  /* SCMI NOTIFYINT屏蔽寄存器。 */
#define SCMI_NOTIFYINT_SET_REG        (SCMI_BASE + 0x28)  /* SCMI 置NOTIFYINT寄存器。 */
#define SCMI_NOTIFYINT_CLR_REG        (SCMI_BASE + 0x2C)  /* SCMI 清NOTIFYINT寄存器。 */
#define SCMI_CHANNEL_ENABLE_REG       (SCMI_BASE + 0x30)  /* SCMI 通道使能寄存器。 */
#define SCMI_CHANNEL_ST0_REG          (SCMI_BASE + 0x34)  /* SCMI 忙状态寄存器。 */
#define SCMI_CHANNEL_ST1_REG          (SCMI_BASE + 0x38)  /* SCMI 忙状态HOST（发起者）寄存器。 */
#define SCMI_PCC_DOORBELL_REG         (SCMI_BASE + 0x40)  /* PCC DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELL_MSK_REG     (SCMI_BASE + 0x44)  /* PCC DOORBELL屏蔽寄存器。 */
#define SCMI_PCC_DOORBELL_SET_REG     (SCMI_BASE + 0x48)  /* PCC 置DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELL_CLR_REG     (SCMI_BASE + 0x4C)  /* PCC 清DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELLACK_REG      (SCMI_BASE + 0x50)  /* PCC DOORBELLACK寄存器。 */
#define SCMI_PCC_DOORBELLACK_MSK_REG  (SCMI_BASE + 0x54)  /* PCC DOORBELLACK屏蔽寄存器。 */
#define SCMI_PCC_DOORBELLACK_SET_REG  (SCMI_BASE + 0x58)  /* PCC 置DOORBELLACK寄存器。 */
#define SCMI_PCC_DOORBELLACK_CLR_REG  (SCMI_BASE + 0x5C)  /* PCC 清DOORBELLACK寄存器。 */
#define SCMI_PCC_NOTIFYINT_REG        (SCMI_BASE + 0x60)  /* PCC NOTIFYINT寄存器。 */
#define SCMI_PCC_NOTIFYINT_MSK_REG    (SCMI_BASE + 0x64)  /* PCC NOTIFYINT屏蔽寄存器。 */
#define SCMI_PCC_NOTIFYINTACK_SET_REG (SCMI_BASE + 0x68)  /* PCC 置NOTIFYINT寄存器。 */
#define SCMI_PCC_NOTIFYINT_CLR_REG    (SCMI_BASE + 0x6C)  /* PCC 清NOTIFYINT寄存器。 */
#define SCMI_PCC_CHANNEL_ENABLE_REG   (SCMI_BASE + 0x70)  /* PCC 通道使能寄存器。 */
#define SCMI_PCC_CHANNEL_ST0_REG      (SCMI_BASE + 0x74)  /* PCC 忙状态寄存器。 */
#define SCMI_PCC_CHANNEL_ST1_REG      (SCMI_BASE + 0x78)  /* PCC 忙状态HOST（发起者）寄存器。 */
#define SCMI_MBX_DFX0_REG             (SCMI_BASE + 0x80)  /* SCMI Mailbox DFX0寄存器。 */
#define SCMI_MBX_DFX1_REG             (SCMI_BASE + 0x84)  /* SCMI Mailbox DFX1寄存器。 */
#define SCMI_MBX_DFX2_REG             (SCMI_BASE + 0x88)  /* SCMI Mailbox DFX2寄存器。 */
#define SCMI_MBX_DR_0_REG             (SCMI_BASE + 0x200) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_1_REG             (SCMI_BASE + 0x204) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_2_REG             (SCMI_BASE + 0x208) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_3_REG             (SCMI_BASE + 0x20C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_4_REG             (SCMI_BASE + 0x210) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_5_REG             (SCMI_BASE + 0x214) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_6_REG             (SCMI_BASE + 0x218) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_7_REG             (SCMI_BASE + 0x21C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_8_REG             (SCMI_BASE + 0x220) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_9_REG             (SCMI_BASE + 0x224) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_10_REG            (SCMI_BASE + 0x228) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_11_REG            (SCMI_BASE + 0x22C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_12_REG            (SCMI_BASE + 0x230) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_13_REG            (SCMI_BASE + 0x234) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_14_REG            (SCMI_BASE + 0x238) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_15_REG            (SCMI_BASE + 0x23C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_16_REG            (SCMI_BASE + 0x240) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_17_REG            (SCMI_BASE + 0x244) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_18_REG            (SCMI_BASE + 0x248) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_19_REG            (SCMI_BASE + 0x24C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_20_REG            (SCMI_BASE + 0x250) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_21_REG            (SCMI_BASE + 0x254) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_22_REG            (SCMI_BASE + 0x258) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_23_REG            (SCMI_BASE + 0x25C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_24_REG            (SCMI_BASE + 0x260) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_25_REG            (SCMI_BASE + 0x264) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_26_REG            (SCMI_BASE + 0x268) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_27_REG            (SCMI_BASE + 0x26C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_28_REG            (SCMI_BASE + 0x270) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_29_REG            (SCMI_BASE + 0x274) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_30_REG            (SCMI_BASE + 0x278) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_31_REG            (SCMI_BASE + 0x27C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_32_REG            (SCMI_BASE + 0x280) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_33_REG            (SCMI_BASE + 0x284) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_34_REG            (SCMI_BASE + 0x288) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_35_REG            (SCMI_BASE + 0x28C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_36_REG            (SCMI_BASE + 0x290) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_37_REG            (SCMI_BASE + 0x294) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_38_REG            (SCMI_BASE + 0x298) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_39_REG            (SCMI_BASE + 0x29C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_40_REG            (SCMI_BASE + 0x2A0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_41_REG            (SCMI_BASE + 0x2A4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_42_REG            (SCMI_BASE + 0x2A8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_43_REG            (SCMI_BASE + 0x2AC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_44_REG            (SCMI_BASE + 0x2B0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_45_REG            (SCMI_BASE + 0x2B4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_46_REG            (SCMI_BASE + 0x2B8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_47_REG            (SCMI_BASE + 0x2BC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_48_REG            (SCMI_BASE + 0x2C0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_49_REG            (SCMI_BASE + 0x2C4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_50_REG            (SCMI_BASE + 0x2C8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_51_REG            (SCMI_BASE + 0x2CC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_52_REG            (SCMI_BASE + 0x2D0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_53_REG            (SCMI_BASE + 0x2D4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_54_REG            (SCMI_BASE + 0x2D8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_55_REG            (SCMI_BASE + 0x2DC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_56_REG            (SCMI_BASE + 0x2E0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_57_REG            (SCMI_BASE + 0x2E4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_58_REG            (SCMI_BASE + 0x2E8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_59_REG            (SCMI_BASE + 0x2EC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_60_REG            (SCMI_BASE + 0x2F0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_61_REG            (SCMI_BASE + 0x2F4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_62_REG            (SCMI_BASE + 0x2F8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_63_REG            (SCMI_BASE + 0x2FC) /* SCMI Mailbox数据寄存器。 */

#define SCMI_MAX_WAIT_COUNT 500
#define SCMI_MAILBOX_REG_LENGTH 4
#define SCMI_CMD_TOTAL_LENGTH 512
#define SCMI_CH_MB_REG_NUM 128
#define SCMI_CMD_BASE_LENGTH 16
#define SCMI_MAX_DATA_LEN (SCMI_CMD_TOTAL_LENGTH - SCMI_CMD_BASE_LENGTH)
#define MAILBOX_MAX_ROUND 5
#define MAILBOX_MAX_DATA_IN_ROUND (SCMI_MAX_DATA_LEN / SCMI_MAILBOX_REG_LENGTH)
/* 当前支持(512 - 16)*5字节数据交互，会按照此大小申请空间 */
#define MAILBOX_MAX_RSP_DATA_NUM (MAILBOX_MAX_ROUND * MAILBOX_MAX_DATA_IN_ROUND)
#define WAIT_CPL_STATUS_MAX_CNT 120000

#define MSG_SCMI0_BASE_ADDR 0x18A00000 /* A55-R52 SCMI0 safe */
#define MSG_SCMI1_BASE_ADDR 0x18A10000 /* A55-Linx170 SCMI1 unsafe */
#define MSG_SCMI_SIZE 0xFFFF
#define CRYPTO_SHA256_SIZE 32

#define NOTIFY_HOST         0
#define DOORBELL_HOST       1
#define A55_TO_HISS_FLAG    0x5A5A
#define HISS_TO_A55_FLAG    0xA5A5

typedef union {
    struct {
        u16 cmd_op_code;
        u16 status;
        u16 data_len;
        u16 cpl_status;
        u64 sn;
        u32 data[0];
    } header;
    u32 reg[SCMI_CH_MB_REG_NUM];
} scmi_command_s;

typedef union {
    struct {
        u16 cmd_op_code;
        u16 status;
        u16 data_len;
        u16 cpl_status;
    } header;
    u64 val;
} scmi_header_s;

typedef struct {
    u32 data[MAILBOX_MAX_RSP_DATA_NUM];
    u32 data_len;
} msg_buf_info_s;

extern u64 g_msg_mailbox_sn;
s32 send_msg_to_r52(const void *base, const msg_buf_info_s *msg_data, u32 channel);
void scmi_init(const void *base);
void scmi_exit(const void *base);
void get_scmi_msg_reg(const void *base, scmi_command_s *msg_data);
void set_scmi_msg_reg(const void *base, scmi_command_s *msg_data);
void scmi_clear_busy(const void *base, u32 channel);

#endif // _MSG_SCMI_H_
