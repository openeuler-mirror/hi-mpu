// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mctp driver header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MCTP_KER_H
#define _MCTP_KER_H

#include "comm_knl_api.h"
#include "../include/usr_api/mctp_usr_api.h"

#define USE_RSV_MEM
#define MCTP_DEV_NAME_KER "mctp"
#define MCTP_REG_BASE 0x0CD30000
#define MCTP_REG_SIZE 0x100

#define MCTP_IRQ_NO 88

#define HP_SUB_BASE_ADDR 0xcd0c000
#define HP_SUB_SIZE 0x80
#define HOST_SUB_SYS_BASE_ADDR 0x8b20000
#define HOST_SUB_SYS_SIZE 0x15c
#define REG_SOFT_RESET_STAT  0x14
#define REG_SOFT_RESET  0x0c
#define MCTP_SOFT_RESET_BIT  5
#define REG_SOFT_DERESET  0x10
#define MCTP_SOFT_RESET  46
// Setting the waterline
#define REG_MCTP_CFG_FIFO_THRSLD 0x000
#define SHIFT_CFG_TX_P_FULL 20
#define SHIFT_CFG_TX_P_EMPTY 16
#define SHIFT_CFG_RX_P_FULL 8
#define SHIFT_CFG_RX_P_EMPTY 0
#define MASK_CFG_TX_P_FULL 0x0000000f
#define MASK_CFG_TX_P_EMPTY 0x0000000f
#define MASK_CFG_RX_P_FULL 0x0000003f
#define MASK_CFG_RX_P_EMPTY 0x0000003f

// Interrupt enable mask
#define REG_MCTP_INT_EN_MASK 0x004
#define INTEN_TX_PKT_ERR 0x00000020
#define INTEN_TX_EMPTY_TH 0x00000010
#define INTEN_RX_FULL_TH 0x00000008
#define INTEN_RX_EMPTY_TH 0x00000004
#define INTEN_RX_FINISH 0x00000002
#define INTEN_TX_FINISH 0x00000001

// Interrupt status
#define REG_MCTP_INT_STAT 0x008
#define INTSTAT_TX_PKT_ERR 0x00000020
#define INTSTAT_TX_EMPTY_TH 0x00000010
#define INTSTAT_RX_FULL_TH 0x00000008
#define INTSTAT_RX_EMPTY_TH 0x00000004
#define INTSTAT_RX_FINISH 0x00000002
#define INTSTAT_TX_FINISH 0x00000001

// Sets the FIFO address.
#define REG_MCTP_TX_START_ADDR 0x00c
#define REG_MCTP_RX_START_ADDR 0x010

// Controls
#define REG_MCTP_CTRL0 0x14
#define SHIFT_RX_MULTIPACKET 4
#define SHIFT_RX_MSG_DROP_EN 2
#define SHIFT_RX_MSG_EN 1
#define SHIFT_TX_MSG_EN 0
#define MASK_RX_MULTIPACKET 0x0000003f
#define MASK_RX_MSG_DROP_EN 0x00000001
#define MASK_RX_MSG_EN 0x00000001
#define MASK_TX_MSG_EN 0x00000001

// Receiving timed out
#define REG_MCTP_CTRL1 0x18
#define REG_MCTP_RX_TIMEOUT_CYCLES REG_MCTP_CTRL1

#define REG_MCTP_CTRL2 0x1c
#define SHIFT_HDR_FMT 28
#define SHIFT_HDR_VDM_CODE 24
#define SHIFT_HDR_MSG_CODE 16
#define SHIFT_HDR_VD_ID 0
#define MASK_HDR_FMT 0x00000003
#define MASK_HDR_VDM_CODE 0x0000000f
#define MASK_HDR_MSG_CODE 0x000000ff
#define MASK_HDR_VD_ID 0x0000ffff

#define REG_MCTP_CTRL3 0x20
#define SHIFT_HDR_FUNC_NUM 13
#define SHIFT_HDR_ATTR 10
#define SHIFT_RX_MCTP_FILT_EN 9
#define SHIFT_HDR_TC 6
#define SHIFT_HDR_TYPE 1
#define SHIFT_MSG_MAT_SEL 0
#define MASK_HDR_FUNC_NUM 0x00000007
#define MASK_HDR_ATTR 0x00000007
#define MASK_HDR_RX_MCTP_FILT_EN 0x00000001
#define MASK_HDR_TC 0x00000007
#define MASK_HDR_TYPE 0x0000001f
#define MASK_MSG_MAT_SEL 0x00000001

// Debugging the state machine
#define REG_MCTP_DEBUG_ST_MCH 0x24
#define SHIFT_RX_ST_MCH 8
#define SHIFT_TX_ST_MCH 0
#define MASK_RX_ST_MCH 0x000000ff
#define MASK_TX_ST_MCH 0x000000ff

// FIFO status
#define REG_MCTP_CURR_STATUS 0x28
#define SHIFT_CFF_TX_P_FULL 15
#define SHIFT_CFF_TX_FULL 14
#define SHIFT_CFF_TX_P_EMPTY 13
#define SHIFT_CFF_TX_EMPTY 12
#define SHIFT_CFF_RX_P_FULL 11
#define SHIFT_CFF_RX_FULL 10
#define SHIFT_CFF_RX_P_EMPTY 9
#define SHIFT_CFF_RX_EMPTY 8

#define SHIFT_RFF_FULL 7
#define SHIFT_RFF_EMPTY 6
#define SHIFT_RX_OUTSTAND_FIFO_FULL 5
#define SHIFT_RX_OUTSTAND_FIFO_EMPTY 4
#define SHIFT_TFF_EMPTY 3
#define SHIFT_RX_OUTSTAND_FIFO_CNT 0

#define MASK_CFF_TX_P_FULL 0x00000001
#define MASK_CFF_TX_FULL 0x00000001
#define MASK_CFF_TX_P_EMPTY 0x00000001
#define MASK_CFF_TX_EMPTY 0x00000001
#define MASK_CFF_RX_P_FULL 0x00000001
#define MASK_CFF_RX_FULL 0x00000001
#define MASK_CFF_RX_P_EMPTY 0x00000001
#define MASK_CFF_RX_EMPTY 0x00000001

#define MASK_RFF_FULL 0x00000001
#define MASK_RFF_EMPTY 0x00000001
#define MASK_RX_OUTSTAND_FIFO_FULL 0x00000001
#define MASK_RX_OUSTAND_FIFO_EMTPY 0x00000001
#define MASK_TFF_EMPTY 0x00000001
#define MASK_RX_OUTSTAND_FIFO_CNT 0x00000007

#define REG_MCTP_CFF_DATA_NUM 0x2c
#define SHIFT_RX_CFG_NUM 16
#define SHIFT_TX_CFG_NUM 0
#define MASK_RX_CFG_NUM 0x000000ff
#define MASK_TX_CFG_NUM 0x000000ff

#define REG_MCTP_FF_NUM 0x30
#define SHIFT_RX_LEN_ERR 24
#define SHIFT_TFF_CNT 16
#define SHIFT_RFF_CNT 0
#define MASK_RX_LEN_ERR 0x00000001
#define MASK_TFF_CNT 0x000000ff
#define MASK_RFF_CNT 0x000000ff

#define REG_MCTP_ERR_CNT 0x34
#define REG_MCTP_DROP_CNT 0x38

#define REG_MCTP_HDR_MATCH_STAT 0x3c
#define SHIFT_MSG_UNMAT_CNT 0
#define MASK_MSG_UNMAT_CNT 0x0000ffff

#define REG_MCTP_RX_ERR_DROP_NUM 0x40

#define REG_MCTP_TX_PKT_NUM 0x44
#define REG_MCTP_RX_PKT_NUM 0x48

// Set the loopback mode.
#define REG_MCTP_LOOP_BACK 0x4c
#define SHIFT_LOOP_BACK 11
#define MASK_MSG_BACK 0x00000001

#define SENDSTATE_SWUSE 2
#define SENDSTATE_HWUSE 1
#define SENDSTATE_IDLE 0

#define LEFT_BUFNUM_FOR_APP 8

#define MCTP_START_TX_THRESHOLD 15

#define MAX_RQ_NUM 2048
#define MAX_QUEUE_COUNT 4

#define MAX_INDEX 200

#define MCTP_MAX_SENDBUF_NUM 48
#define MCTP_MAX_RECVBUF_NUM 96

// Maximum depth of the MCTP receive address FIFO
#define MCTP_RX_ADDR_FIFO_DEPTH 64

#define MCTP_ERROR_MAXNUM 16

#define MCTP_ENABLE  1
#define MCTP_DISABLE 0

#define MCTP_EXTEND_ADDR_REG_OFFSET   0x88
#define MODE_NORMAL        0
#define REMAP_MODE_OFFSET  1
#define REMAP_MODE_HI      2
#define MODE_OFFSET        8
#define HI_RD_ADDR         16
#define HI_WR_ADDR         12
#define RD_OFFSET          4
#define WR_OFFSET          0
#define EXT_ADDR_OFFSET_MODE_MAX_SIZE 0x1efffffff
#define EXT_ADDR_ZERO_MODE_MAX_SIZE      0xf0000000

/*
 * In the recv tasklet, once MCTP_RECV_THRSLD_IN_TASKLET packets are received, the tasklet should exit to
 * avoid the kernel running continuously in the recv tasklet and not being able to schedule other processes
 * (such as the watchdog thread). This value is an empirical value and can be modified based on actual conditions.
 */
#define MCTP_RECV_THRSLD_IN_TASKLET 200

#define MCTP_RX_MULTIPAC_THRSLD  0x20
/*
 * MCTP multi-packet reception completion reports a timeout parameter in units of 256 APB clock cycles; for example,
 * if the APB clock is 100MHz, the unit is 2.56us. The completion interrupt reporting waterline setting for
 * multi-packet reception completion interrupt reporting; when set to 0, the timeout interrupt is not reported.
 * After receiving the previous complete packet, an internal counter (calculating the interval between 2 packets)
 * starts counting. It resets when a new packet arrives. If the counter reaches the timeout parameter set after
 * receiving one packet, the timeout interrupt is triggered.
 * For example:
 *  If the completion interrupt reporting waterline setting is 5, and the system receives the first 3 packets normally
 *  but doesn't receive the 4th packet until it exceeds the timeout value,
 *  then a timeout interrupt is triggered (along with the completion interrupt). The current APB bus speed is 100MHz.
 **/
#define MCTP_RX_MULTIPAC_TIMEOUT 0xf42

#define MCTP_RX_FIFO_EMPTY_THRSLD 0x1
#define MCTP_RX_FIFO_FULL_THRSLD  0x3f
#define MCTP_TX_FIFO_EMPTY_THRSLD 0x1
#define MCTP_TX_FIFO_FULL_THRSLD  0xf

#define MCTP_LOG LOG
#define BIT_OFFSET_32 32
#define BIT_OFFSET_31 31
#define BIT_MASK_64   64
#define BIT_MASK_3 3

#define INIT_MODEL 0
#define REINIT_MODEL 1

// Based on the PCIE_VDM package type
#define OTHER_PACKET 0
#define HEAD_PACKET 1
#define TAIL_PACKET 2
#define MIDDLE_PACKET 3

#define TIME_OUT_500 500
#define MCTP_RESET_DELAY_1000 1000

#define USE_COHERENT_DMA

#define MCTP_MSGTYPE_NUM 7
#define DEFAULT_EID_VAL (-1)
#define DEFAULT_PROCEE_TAG_VAL 0xffffffff

#ifdef USE_RSV_MEM
#define RSV_MEM_FOR_MCTP_BASE_ADDR 0x848e0000
// The size of the TX buffer is 16 KB.
#define RSV_MEM_FOR_MCTP_SEND_LEN (0x1000 * 4)
// Receive buffer: 32 KB
#define RSV_MEM_FOR_MCTP_RECV_LEN (0x1000 * 8)
// Reserved memory: 64 KB
#define MCTP_RESERVE_MEM_LEN (0x1000 * 16)
#endif

enum {
    MCTP_MSG_MATCH_TYPE,
    MCTP_MSG_EID_MATCH_TYPE,
    INVALID_TYPE,
};

#pragma pack(1)

struct mctp_buffer_node {
    unsigned long long state;
    unsigned char buffer[MCTP_MAX_PACKET_SIZE];
    unsigned char reserve[MCTP_RESERVE_PACKET_SIZE];
};

struct mctp_msg_data {
    unsigned char msg_type;
    int eid;
};

struct mctp_msgtype_table {
    unsigned int pid;                          // Process ID.
    unsigned int process_tag;	               // Used to truly confirm the uniqueness of the process
    struct mctp_msg_data msg_data;             // MCTP packets required by the corresponding process
    struct list_head msg_type_list;            // Linked list for storing entries
    char table_rqbuf[MCTP_MAX_PACKET_SIZE];    // Temporary storage area
    unsigned int count;
};

struct mctp_recv_queue {
    char rq_buf[MAX_RQ_NUM][MCTP_MAX_PACKET_SIZE];
    volatile unsigned int rq_head;
    volatile unsigned int rq_tail;
};

struct mctp_index_table {
    unsigned char is_use;
    unsigned char tag_owner;
    unsigned char msg_tag;
    unsigned char source_ep_id;
    unsigned char msg_type;
};

struct mctp_queue_mapping_info {
    unsigned int config_cnt;
    process_info config_process_info[MAX_QUEUE_COUNT];
};

struct mctp_fifo_status {
    unsigned int stxfull;
    unsigned int stxempty;
    unsigned int srxfull;
    unsigned int srxempty;
    unsigned int stxpfull;
    unsigned int stxpempty;
    unsigned int srxpfull;
    unsigned int srxpempty;
};

struct add_rq_tag {
    unsigned int first_no_use_tag;
    unsigned int is_need_get_tag;
};

#pragma pack()

struct mctp_packets  {
    volatile unsigned long long cout_in;
    volatile unsigned long long cout_out;
    volatile unsigned long long out_reg;
    volatile unsigned long long drop_crc;
    volatile unsigned long long drop_len;
    volatile unsigned long long drop_fifo;
    volatile unsigned long long drop_fifo1;
};

struct mctp_dev {
    /* Mutual exclusion of access to multiple apply processes */
    struct semaphore mctp_write_access_sem;

    /* Synchronization of request processing */
    wait_queue_head_t mctp_wwait_queue;

    struct mctp_index_table rx_mctp_index_table[MAX_INDEX];

    /* Mutual exclusion of register operations */
    spinlock_t mctp_reglock;

    struct mctp_buffer_node *psendbuflist[MCTP_MAX_SENDBUF_NUM];
    struct mctp_buffer_node *precvbuflist[MCTP_MAX_RECVBUF_NUM];

    dma_addr_t dma_sendbuf[MCTP_MAX_SENDBUF_NUM];
    dma_addr_t dma_recvbuf[MCTP_MAX_RECVBUF_NUM];

    unsigned long pages_send;

    unsigned long pages_recv;

    /* The application is added to the kernel buffer, and then the status changes toSendSTATE_SWUSE. */
    volatile unsigned int send_tail;
    /* The kernel submits the request to the hardware, and then the status changes toSendSTATE_HWUSE. */
    volatile unsigned int send_tohw;
    /* After the hardware processing is complete, the status changes toSendSTATE_IDLE. */
    volatile unsigned int send_head;
    /* The kernel sends the message to the hardware, and then the status changes to RECVSTATE_HWUSE. */
    volatile unsigned int recv_tail;
    /* After processing the data,
     * the software sends the data to the application, and then the status changes to RECVSTATE_IDLE. */
    volatile unsigned int recv_head;

    struct tasklet_struct send_tasklet;
    struct tasklet_struct recv_tasklet;

    struct mctp_recv_queue recv_queue[MAX_QUEUE_COUNT];

#define FLAG_DELAYED 2
    unsigned long flags;
};

void mctp_dfx_dump(void);

#endif /* _MCTP_KER_H */