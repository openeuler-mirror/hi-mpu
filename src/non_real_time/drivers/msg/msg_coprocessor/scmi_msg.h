// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * msg coprocessor
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _MSG_SCMI_H_
#define _MSG_SCMI_H_

/* SCMI Base address of Module's Register */
#define SCMI_BASE_ADDR                       (0x0)

/******************************************************************************/
/*                      SCMI Registers' Definitions                           */
/******************************************************************************/

#define SCMI_DOORBELL_REG             (SCMI_BASE_ADDR + 0x0)   /* SCMI DOORBELL寄存器。 */
#define SCMI_DOORBELL_MSK_REG         (SCMI_BASE_ADDR + 0x4)   /* SCMI DOORBELL屏蔽寄存器。 */
#define SCMI_DOORBELL_SET_REG         (SCMI_BASE_ADDR + 0x8)   /* SCMI 置DOORBELL寄存器。 */
#define SCMI_DOORBELL_CLR_REG         (SCMI_BASE_ADDR + 0xC)   /* SCMI 清DOORBELL寄存器。 */
#define SCMI_DOORBELLACK_REG          (SCMI_BASE_ADDR + 0x10)  /* SCMI DOORBELLACK寄存器。 */
#define SCMI_DOORBELLACK_MSK_REG      (SCMI_BASE_ADDR + 0x14)  /* SCMI DOORBELLACK屏蔽寄存器。 */
#define SCMI_DOORBELLACK_SET_REG      (SCMI_BASE_ADDR + 0x18)  /* SCMI 置DOORBELLACK寄存器。 */
#define SCMI_DOORBELLACK_CLR_REG      (SCMI_BASE_ADDR + 0x1C)  /* SCMI 清DOORBELLACK寄存器。 */
#define SCMI_NOTIFYINT_REG            (SCMI_BASE_ADDR + 0x20)  /* SCMI NOTIFYINT寄存器。 */
#define SCMI_NOTIFYINT_MSK_REG        (SCMI_BASE_ADDR + 0x24)  /* SCMI NOTIFYINT屏蔽寄存器。 */
#define SCMI_NOTIFYINT_SET_REG        (SCMI_BASE_ADDR + 0x28)  /* SCMI 置NOTIFYINT寄存器。 */
#define SCMI_NOTIFYINT_CLR_REG        (SCMI_BASE_ADDR + 0x2C)  /* SCMI 清NOTIFYINT寄存器。 */
#define SCMI_CHANNEL_ENABLE_REG       (SCMI_BASE_ADDR + 0x30)  /* SCMI 通道使能寄存器。 */
#define SCMI_CHANNEL_ST0_REG          (SCMI_BASE_ADDR + 0x34)  /* SCMI 忙状态寄存器。 */
#define SCMI_CHANNEL_ST1_REG          (SCMI_BASE_ADDR + 0x38)  /* SCMI 忙状态HOST（发起者）寄存器。 */
#define SCMI_PCC_DOORBELL_REG         (SCMI_BASE_ADDR + 0x40)  /* PCC DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELL_MSK_REG     (SCMI_BASE_ADDR + 0x44)  /* PCC DOORBELL屏蔽寄存器。 */
#define SCMI_PCC_DOORBELL_SET_REG     (SCMI_BASE_ADDR + 0x48)  /* PCC 置DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELL_CLR_REG     (SCMI_BASE_ADDR + 0x4C)  /* PCC 清DOORBELL寄存器。 */
#define SCMI_PCC_DOORBELLACK_REG      (SCMI_BASE_ADDR + 0x50)  /* PCC DOORBELLACK寄存器。 */
#define SCMI_PCC_DOORBELLACK_MSK_REG  (SCMI_BASE_ADDR + 0x54)  /* PCC DOORBELLACK屏蔽寄存器。 */
#define SCMI_PCC_DOORBELLACK_SET_REG  (SCMI_BASE_ADDR + 0x58)  /* PCC 置DOORBELLACK寄存器。 */
#define SCMI_PCC_DOORBELLACK_CLR_REG  (SCMI_BASE_ADDR + 0x5C)  /* PCC 清DOORBELLACK寄存器。 */
#define SCMI_PCC_NOTIFYINT_REG        (SCMI_BASE_ADDR + 0x60)  /* PCC NOTIFYINT寄存器。 */
#define SCMI_PCC_NOTIFYINT_MSK_REG    (SCMI_BASE_ADDR + 0x64)  /* PCC NOTIFYINT屏蔽寄存器。 */
#define SCMI_PCC_NOTIFYINTACK_SET_REG (SCMI_BASE_ADDR + 0x68)  /* PCC 置NOTIFYINT寄存器。 */
#define SCMI_PCC_NOTIFYINT_CLR_REG    (SCMI_BASE_ADDR + 0x6C)  /* PCC 清NOTIFYINT寄存器。 */
#define SCMI_PCC_CHANNEL_ENABLE_REG   (SCMI_BASE_ADDR + 0x70)  /* PCC 通道使能寄存器。 */
#define SCMI_PCC_CHANNEL_ST0_REG      (SCMI_BASE_ADDR + 0x74)  /* PCC 忙状态寄存器。 */
#define SCMI_PCC_CHANNEL_ST1_REG      (SCMI_BASE_ADDR + 0x78)  /* PCC 忙状态HOST（发起者）寄存器。 */
#define SCMI_MBX_DFX0_REG             (SCMI_BASE_ADDR + 0x80)  /* SCMI Mailbox DFX0寄存器。 */
#define SCMI_MBX_DFX1_REG             (SCMI_BASE_ADDR + 0x84)  /* SCMI Mailbox DFX1寄存器。 */
#define SCMI_MBX_DFX2_REG             (SCMI_BASE_ADDR + 0x88)  /* SCMI Mailbox DFX2寄存器。 */
#define SCMI_MBX_DR_0_REG             (SCMI_BASE_ADDR + 0x200) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_1_REG             (SCMI_BASE_ADDR + 0x204) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_2_REG             (SCMI_BASE_ADDR + 0x208) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_3_REG             (SCMI_BASE_ADDR + 0x20C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_4_REG             (SCMI_BASE_ADDR + 0x210) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_5_REG             (SCMI_BASE_ADDR + 0x214) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_6_REG             (SCMI_BASE_ADDR + 0x218) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_7_REG             (SCMI_BASE_ADDR + 0x21C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_8_REG             (SCMI_BASE_ADDR + 0x220) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_9_REG             (SCMI_BASE_ADDR + 0x224) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_10_REG            (SCMI_BASE_ADDR + 0x228) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_11_REG            (SCMI_BASE_ADDR + 0x22C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_12_REG            (SCMI_BASE_ADDR + 0x230) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_13_REG            (SCMI_BASE_ADDR + 0x234) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_14_REG            (SCMI_BASE_ADDR + 0x238) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_15_REG            (SCMI_BASE_ADDR + 0x23C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_16_REG            (SCMI_BASE_ADDR + 0x240) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_17_REG            (SCMI_BASE_ADDR + 0x244) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_18_REG            (SCMI_BASE_ADDR + 0x248) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_19_REG            (SCMI_BASE_ADDR + 0x24C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_20_REG            (SCMI_BASE_ADDR + 0x250) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_21_REG            (SCMI_BASE_ADDR + 0x254) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_22_REG            (SCMI_BASE_ADDR + 0x258) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_23_REG            (SCMI_BASE_ADDR + 0x25C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_24_REG            (SCMI_BASE_ADDR + 0x260) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_25_REG            (SCMI_BASE_ADDR + 0x264) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_26_REG            (SCMI_BASE_ADDR + 0x268) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_27_REG            (SCMI_BASE_ADDR + 0x26C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_28_REG            (SCMI_BASE_ADDR + 0x270) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_29_REG            (SCMI_BASE_ADDR + 0x274) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_30_REG            (SCMI_BASE_ADDR + 0x278) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_31_REG            (SCMI_BASE_ADDR + 0x27C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_32_REG            (SCMI_BASE_ADDR + 0x280) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_33_REG            (SCMI_BASE_ADDR + 0x284) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_34_REG            (SCMI_BASE_ADDR + 0x288) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_35_REG            (SCMI_BASE_ADDR + 0x28C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_36_REG            (SCMI_BASE_ADDR + 0x290) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_37_REG            (SCMI_BASE_ADDR + 0x294) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_38_REG            (SCMI_BASE_ADDR + 0x298) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_39_REG            (SCMI_BASE_ADDR + 0x29C) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_40_REG            (SCMI_BASE_ADDR + 0x2A0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_41_REG            (SCMI_BASE_ADDR + 0x2A4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_42_REG            (SCMI_BASE_ADDR + 0x2A8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_43_REG            (SCMI_BASE_ADDR + 0x2AC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_44_REG            (SCMI_BASE_ADDR + 0x2B0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_45_REG            (SCMI_BASE_ADDR + 0x2B4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_46_REG            (SCMI_BASE_ADDR + 0x2B8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_47_REG            (SCMI_BASE_ADDR + 0x2BC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_48_REG            (SCMI_BASE_ADDR + 0x2C0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_49_REG            (SCMI_BASE_ADDR + 0x2C4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_50_REG            (SCMI_BASE_ADDR + 0x2C8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_51_REG            (SCMI_BASE_ADDR + 0x2CC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_52_REG            (SCMI_BASE_ADDR + 0x2D0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_53_REG            (SCMI_BASE_ADDR + 0x2D4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_54_REG            (SCMI_BASE_ADDR + 0x2D8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_55_REG            (SCMI_BASE_ADDR + 0x2DC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_56_REG            (SCMI_BASE_ADDR + 0x2E0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_57_REG            (SCMI_BASE_ADDR + 0x2E4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_58_REG            (SCMI_BASE_ADDR + 0x2E8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_59_REG            (SCMI_BASE_ADDR + 0x2EC) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_60_REG            (SCMI_BASE_ADDR + 0x2F0) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_61_REG            (SCMI_BASE_ADDR + 0x2F4) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_62_REG            (SCMI_BASE_ADDR + 0x2F8) /* SCMI Mailbox数据寄存器。 */
#define SCMI_MBX_DR_63_REG            (SCMI_BASE_ADDR + 0x2FC) /* SCMI Mailbox数据寄存器。 */

#define SCMI_MAX_WAIT_COUNT 500
#define SCMI_COPROCESSOR_REG_LENGTH 4
#define SCMI_CMD_TOTAL_LENGTH 512
#define SCMI_CH_MB_REG_NUM 128
#define SCMI_CMD_BASE_LENGTH 16
#define SCMI_MAX_DATA_LEN (SCMI_CMD_TOTAL_LENGTH - SCMI_CMD_BASE_LENGTH)
#define COPROCESSOR_MAX_ROUND 3
#define COPROCESSOR_MAX_DATA_IN_ROUND (SCMI_MAX_DATA_LEN / SCMI_COPROCESSOR_REG_LENGTH)
#define COPROCESSOR_MAX_RSP_DATA_NUM (COPROCESSOR_MAX_ROUND * COPROCESSOR_MAX_DATA_IN_ROUND)

#define MSG_SCMI0_BASE_ADDR 0x18A00000 /* A55-R52 SCMI0 safe */
#define MSG_SCMI1_BASE_ADDR 0x18A10000 /* A55-R52 SCMI1 unsafe */
#define LP_SCMI_REG_BASE    0x188A0000 /* 用于A55和LINX170通信 */
#define MSG_SCMI_SIZE 0xFFFF

typedef union {
    struct {
        u16 cmd_op_code;
        u16 status;
        u16 data_len;
        u16 need_resp;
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
        u16 need_resp;
    } header;
    u64 val;
} scmi_header_s;

s32 send_msg_to_coprocessor(const void *base, const scmi_command_s *cmd, u32 channel);
void init_scmi(const void *base);
void exit_scmi(const void *base);
void get_scmi_msg(const void *base, scmi_command_s *msg_data);
void set_scmi_msg(const void *base, scmi_command_s *msg_data);
void clear_scmi_busy(const void *base, u32 channel);

#endif // _MSG_SCMI_H_
