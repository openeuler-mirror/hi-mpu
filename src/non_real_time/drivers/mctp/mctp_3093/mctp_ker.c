// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mctp driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "mctp_ker.h"
#include <asm/io.h>
#include <asm/uaccess.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/mm.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/cdev.h>
#include <linux/ioctl.h>
#include <linux/interrupt.h>
#include <linux/init.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/poll.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/workqueue.h>
#include <linux/kthread.h>
#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/err.h>
#include <linux/poll.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>

/* Implements MCTP soft reset. */
#define SYSCTL_SC_PERCTRL9 0x0040
#define SYSCTL_SC_PERCTRL9_MCTP_SRST_REQ_SHIFT 24
#define MCTP_UPDATE_PID                        1
#define mctp_counter_msg(format, args...) KBOX_MSG(KBOX_COUNTER, format, ##args)

static long mctp_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);
static ssize_t mctp_read(struct file *filp, char __user * buf, size_t len, loff_t *data);
static ssize_t mctp_write(struct file *filp, const char __user *buf, size_t length, loff_t *data);
static int mctp_reinit_hardware(void);
static int mctp_reset(void);

static void __iomem  *g_mctpaddr = NULL;
static void __iomem  *g_host_subsys_base_addr = NULL;
static unsigned int g_mctp_irq;
static struct mctp_queue_mapping_info g_queue_info = {0};
static unsigned int g_mctp_config_mode = INVALID_TYPE;

static unsigned int g_mctp_print_ctl = 0;
static int g_mctp_ext_mode = 0;
static unsigned int g_hi_addr_bits = 0;
struct platform_device *g_platdev;

static struct mctp_packets g_mctp_packets = { 0 };

static struct mctp_dev *g_mctp_private = NULL;

static cdev_st *g_mctpdev = NULL;

static struct delayed_work g_delayedwork;

static spinlock_t g_configtable_spinlock;

static LIST_HEAD(g_configtable_list);

static const struct file_operations g_ipmc_mctp_fops = {
    .owner = THIS_MODULE,
    .read = mctp_read,
    .write = mctp_write,
    .unlocked_ioctl = mctp_ioctl,
};

static inline unsigned int mctp_get_ring_buf_count(unsigned int head, unsigned int tail, unsigned int size)
{
    return (tail + size - head) % size;
}

void mctp_set_rx_mctp_filt_en(unsigned int td)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CTRL3);
    data = data & (~((MASK_HDR_RX_MCTP_FILT_EN << SHIFT_RX_MCTP_FILT_EN)));
    data = data | (td << SHIFT_RX_MCTP_FILT_EN);
    iowrite32(data, g_mctpaddr + REG_MCTP_CTRL3);
}

void mctp_set_rx_drop(unsigned int en)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CTRL0);
    data = data & (~((MASK_RX_MSG_DROP_EN << SHIFT_RX_MSG_DROP_EN)));
    data = data | (en << SHIFT_RX_MSG_DROP_EN);
    iowrite32(data, g_mctpaddr + REG_MCTP_CTRL0);
}

void mctp_set_rx_multipac_thrsld(unsigned int pacnum)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CTRL0);
    data = data & (~((MASK_RX_MULTIPACKET << SHIFT_RX_MULTIPACKET)));
    data = data | (pacnum << SHIFT_RX_MULTIPACKET);
    iowrite32(data, g_mctpaddr + REG_MCTP_CTRL0);
}

void mctp_set_rx_multipac_timeout(unsigned short timeout)
{
    iowrite32(timeout, g_mctpaddr + REG_MCTP_RX_TIMEOUT_CYCLES);
}

void mctp_get_and_clear_rx_pktnum(unsigned int *ppktnum)
{
    unsigned int pktnum = ioread32(g_mctpaddr + REG_MCTP_RX_PKT_NUM);
    if (ppktnum) {
        *ppktnum = pktnum;
    }
}

void mctp_clear_int_status(unsigned int intclear)
{
    iowrite32(intclear, g_mctpaddr + REG_MCTP_INT_STAT);
}

void mctp_get_int_status(unsigned int *pintstat)
{
    unsigned int intstat = ioread32(g_mctpaddr + REG_MCTP_INT_STAT);
    if (pintstat) {
        *pintstat = intstat;
    }
}

/* Enable MCTP interrupt */
void mctp_set_int_en(unsigned int inten)
{
    iowrite32(inten, g_mctpaddr + REG_MCTP_INT_EN_MASK);
}

/* Obtains the current interrupt enable status. */
void mctp_get_int_en(unsigned int *pinten)
{
    unsigned int inten = ioread32(g_mctpaddr + REG_MCTP_INT_EN_MASK);
    if (pinten) {
        *pinten = inten;
    }
}

/* Write the address of the data packet to be transmitted into the transmit address FIFO of the MCTP. */
void mctp_set_tx_start_addr(unsigned int addr)
{
    iowrite32(addr, g_mctpaddr + REG_MCTP_TX_START_ADDR);
}

/* Write the allocated RX buffer address to the RX address FIFO of the MCTP. */
void mctp_set_rx_start_addr(unsigned int addr)
{
    iowrite32(addr, g_mctpaddr + REG_MCTP_RX_START_ADDR);
}

/* Enables or disables the packet receiving function. */
void mctp_set_rx_msg_en(unsigned int rxen)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CTRL0);

    if (rxen) {
        data = data | (1 << SHIFT_RX_MSG_EN);
    } else {
        data = data & (~((1 << SHIFT_RX_MSG_EN)));
    }

    iowrite32(data, g_mctpaddr + REG_MCTP_CTRL0);
}

/* Enables or disables packet transmission. */
void mctp_set_tx_msg_en(unsigned int txen)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CTRL0);

    if (txen) {
        data = data | (1 << SHIFT_TX_MSG_EN);
    } else {
        data = data & (~((1 << SHIFT_TX_MSG_EN)));
    }

    iowrite32(data, g_mctpaddr + REG_MCTP_CTRL0);
}

/* Configure the high and low thresholds of the TX address FIFO and RX address FIFO of the MCTP. */
void mctp_set_fifo_thrsld(unsigned int txpfull, unsigned int txpempty, unsigned int rxpfull, unsigned int rxpempty)
{
    unsigned int data = ((txpfull & MASK_CFG_TX_P_FULL) << SHIFT_CFG_TX_P_FULL) |
                        ((txpempty & MASK_CFG_TX_P_EMPTY) << SHIFT_CFG_TX_P_EMPTY) |
                        ((rxpfull & MASK_CFG_RX_P_FULL) << SHIFT_CFG_RX_P_FULL) |
                        ((rxpempty & MASK_CFG_RX_P_EMPTY) << SHIFT_CFG_RX_P_EMPTY);
    iowrite32(data, g_mctpaddr + REG_MCTP_CFG_FIFO_THRSLD);
}

/* Obtains the empty/full status of the current TX address FIFO and RX address FIFO. */
void mctp_get_fifo_status(struct mctp_fifo_status *pfifo)
{
    unsigned int data = ioread32(g_mctpaddr + REG_MCTP_CURR_STATUS);

    if (pfifo) {
        pfifo->stxfull = ((data >> SHIFT_CFF_TX_FULL) & MASK_CFF_TX_FULL);
        pfifo->stxempty = ((data >> SHIFT_CFF_TX_EMPTY) & MASK_CFF_TX_EMPTY);
        pfifo->srxfull = ((data >> SHIFT_CFF_RX_FULL) & MASK_CFF_RX_FULL);
        pfifo->srxempty = ((data >> SHIFT_CFF_RX_EMPTY) & MASK_CFF_RX_EMPTY);
        pfifo->stxpfull = ((data >> SHIFT_CFF_TX_P_FULL) & MASK_CFF_TX_P_FULL);
        pfifo->stxpempty = ((data >> SHIFT_CFF_TX_P_EMPTY) & MASK_CFF_TX_P_EMPTY);
        pfifo->srxpfull = ((data >> SHIFT_CFF_RX_P_FULL) & MASK_CFF_RX_P_FULL);
        pfifo->srxpempty = ((data >> SHIFT_CFF_RX_P_EMPTY) & MASK_CFF_RX_P_EMPTY);
    }
}

unsigned int deal_with_ext_addr(unsigned long addr, unsigned long total_buf_size)
{
    unsigned int data;
    unsigned long temp_addr = addr;
    g_hi_addr_bits = (temp_addr >> BIT_OFFSET_32) & BIT_MASK_3;

   /* Deal with mode0 and mode2 */
    if (g_mctp_ext_mode != REMAP_MODE_OFFSET) {
        data = (g_hi_addr_bits << HI_RD_ADDR) |
               (g_hi_addr_bits << HI_WR_ADDR) |
               (((g_hi_addr_bits > 0) ? REMAP_MODE_HI : MODE_NORMAL) << MODE_OFFSET);
        iowrite32(data, g_mctpaddr + MCTP_EXTEND_ADDR_REG_OFFSET);
        temp_addr = temp_addr & 0xffffffff;
        g_mctp_ext_mode = (g_hi_addr_bits > 0) ? REMAP_MODE_HI : MODE_NORMAL;

        goto EXIT;
    }

    if (temp_addr < EXT_ADDR_ZERO_MODE_MAX_SIZE) {
        iowrite32(MODE_NORMAL, g_mctpaddr + MCTP_EXTEND_ADDR_REG_OFFSET);
        g_mctp_ext_mode = MODE_NORMAL;
    } else if (temp_addr + total_buf_size < EXT_ADDR_OFFSET_MODE_MAX_SIZE) {
        data = (0xf << RD_OFFSET) |
                (0xf << WR_OFFSET) |
                (REMAP_MODE_OFFSET << MODE_OFFSET);
        iowrite32(data, g_mctpaddr + MCTP_EXTEND_ADDR_REG_OFFSET);
        temp_addr = temp_addr - EXT_ADDR_ZERO_MODE_MAX_SIZE;
        g_mctp_ext_mode = REMAP_MODE_OFFSET;
    } else {
        data = (g_hi_addr_bits << HI_RD_ADDR) |
                (g_hi_addr_bits << HI_WR_ADDR) |
                (REMAP_MODE_HI << MODE_OFFSET);
        iowrite32(data, g_mctpaddr + MCTP_EXTEND_ADDR_REG_OFFSET);
        temp_addr = temp_addr & 0xffffffff;
        g_mctp_ext_mode = REMAP_MODE_HI;
    }

EXIT:
    LOG(LOG_ERROR, "g_mctp_ext_mode:%d [0 Normal,1 Offset,2 Hi]", g_mctp_ext_mode);
    return (unsigned int)temp_addr;
}

dma_addr_t get_real_dma_addr(dma_addr_t addr)
{
    dma_addr_t real_dma_addr;

    switch (g_mctp_ext_mode) {
        case REMAP_MODE_OFFSET:
            real_dma_addr = addr + (dma_addr_t)(EXT_ADDR_ZERO_MODE_MAX_SIZE);
            break;
        case REMAP_MODE_HI:
            real_dma_addr = addr + (dma_addr_t)((dma_addr_t)g_hi_addr_bits << BIT_OFFSET_32);
            break;
        case MODE_NORMAL:
        default:
            real_dma_addr = addr;
            break;
    }

    return real_dma_addr;
}

void alloc_recv_send_buffer(struct mctp_dev *pdev, unsigned long pages, dma_addr_t dmaaddr)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned long send_buf_size;
    unsigned int node_per_page = PAGE_SIZE / (sizeof(struct mctp_buffer_node));

    pdev->pages_send = pages;
#ifndef USE_RSV_MEM
    pdev->pages_recv = pages + (MCTP_MAX_SENDBUF_NUM / node_per_page) * PAGE_SIZE
        + MCTP_MAX_SENDBUF_NUM % node_per_page * sizeof(struct mctp_buffer_node);
#else
    pdev->pages_recv = pages + RSV_MEM_FOR_MCTP_SEND_LEN;
#endif

    for (i = 0; i < MCTP_MAX_SENDBUF_NUM; i++) {
        j = i / node_per_page;
        k = i % node_per_page;
        pdev->psendbuflist[i] = (struct mctp_buffer_node *)((uintptr_t)(pages + (j * PAGE_SIZE) +
            (k * (sizeof(struct mctp_buffer_node)))));
        pdev->dma_sendbuf[i] = dmaaddr + (j * PAGE_SIZE) +
            (k * (sizeof(struct mctp_buffer_node)));
    }

#ifndef USE_RSV_MEM
    unsigned int m;
    m = (MCTP_MAX_SENDBUF_NUM % node_per_page > 0) ? 1 : 0;
    send_buf_size = ((MCTP_MAX_SENDBUF_NUM / node_per_page) + m) * PAGE_SIZE;
#else
    send_buf_size = RSV_MEM_FOR_MCTP_SEND_LEN;
#endif
    for (i = 0; i < MCTP_MAX_RECVBUF_NUM; i++) {
        j = i / node_per_page;
        k = i % node_per_page;
        pdev->precvbuflist[i] = (struct mctp_buffer_node *)((uintptr_t)(pages + send_buf_size +
            (j * PAGE_SIZE) + (k * (sizeof(struct mctp_buffer_node)))));
        pdev->dma_recvbuf[i] = dmaaddr + send_buf_size +
            (j * PAGE_SIZE) + (k * (sizeof(struct mctp_buffer_node)));
    }
}

unsigned int cal_roundup_pow_of_two(unsigned int total_page)
{
    unsigned int postion = 0;
    unsigned int tmp;

    if (total_page) {
        tmp = total_page >> 1;
        while (tmp) {
            tmp = tmp >> 1;
            postion++;
        }
        if (total_page & (total_page - 1)) {
            return postion + 1;
        } else {
            return postion;
        }
    }

    return 0;
}

int mctp_alloc_buffer(struct mctp_dev *pdev, struct platform_device *platdev)
{
    unsigned long pages;
    unsigned int total_buf_size;
    dma_addr_t dmaaddr;

#ifndef USE_RSV_MEM
    unsigned int node_per_page;
    unsigned int total_buf_order;
    unsigned int total_page;
    node_per_page = PAGE_SIZE / (sizeof(struct mctp_buffer_node));
    total_page = (MCTP_MAX_RECVBUF_NUM + MCTP_MAX_RECVBUF_NUM + node_per_page - 1) / node_per_page;
    total_buf_order = cal_roundup_pow_of_two(total_page);
    total_buf_size = PAGE_SIZE << total_buf_order;
#endif

    if (!pdev) {
        LOG(LOG_ERROR, "arg pdev NULL!");
        return -EINVAL;
    }

#ifndef USE_RSV_MEM
    if (dma_set_coherent_mask(&(platdev->dev), DMA_BIT_MASK(BIT_MASK_64))) {
        LOG(LOG_ERROR, "Err 64 bit dma mask\n");
        return -EIO;
    }

    pages = (ulong)dma_alloc_coherent(&(platdev->dev), PAGE_SIZE << total_buf_order, &dmaaddr, GFP_KERNEL);
    if (!pages) {
        LOG(LOG_ERROR, "dma_alloc_coherent failed\n");
        return -EIO;
    }
#else
    pages = (uintptr_t)ioremap(RSV_MEM_FOR_MCTP_BASE_ADDR, MCTP_RESERVE_MEM_LEN);
    if (!pages) {
        LOG(LOG_ERROR, "ioremap error!");
        return -EIO;
    }
    dmaaddr = RSV_MEM_FOR_MCTP_BASE_ADDR;
    total_buf_size = MCTP_RESERVE_MEM_LEN;
#endif
    dmaaddr = deal_with_ext_addr(dmaaddr, total_buf_size);
    alloc_recv_send_buffer(pdev, pages, dmaaddr);
    return 0;
}

void mctp_free_buffer(const struct mctp_dev *pdev, struct platform_device *platdev)
{
#ifndef USE_RSV_MEM
    u32 node_per_page;
    u32 total_buf_order;
    u32 total_page;

    node_per_page = PAGE_SIZE / (sizeof(struct mctp_buffer_node));
    total_page = (MCTP_MAX_RECVBUF_NUM + MCTP_MAX_RECVBUF_NUM + node_per_page - 1) / node_per_page;
    total_buf_order = cal_roundup_pow_of_two(total_page);

    if (pdev) {
        if (pdev->pages_send) {
            dma_free_coherent(&(platdev->dev), PAGE_SIZE << total_buf_order, (void*)pdev->pages_send,
                get_real_dma_addr(pdev->dma_sendbuf[0]));
        }
    }
#else
    if (pdev) {
        if (pdev->pages_send) {
            iounmap((void*)pdev->pages_send);
        }
    }
#endif
}

static int match_mctp_msg(const unsigned char msg_type, const int eid,
                          const struct mctp_msgtype_table *msgtype_table)
{
    if (msgtype_table->msg_data.eid == DEFAULT_EID_VAL) {
        return (msgtype_table->msg_data.msg_type == msg_type) ? 1 : 0;
    } else {
        return ((msgtype_table->msg_data.msg_type == msg_type) && (msgtype_table->msg_data.eid == eid)) ? 1 : 0;
    }
}

int vdm_head_check(struct mctp_dev *pdev, ppcie_vdm_head_rx p_vdm_head_rx, unsigned int index)
{
    if ((pdev->rx_mctp_index_table[index].msg_tag == p_vdm_head_rx->mcptransport.tag) &&
        (pdev->rx_mctp_index_table[index].tag_owner == p_vdm_head_rx->mcptransport.to) &&
        (pdev->rx_mctp_index_table[index].source_ep_id == p_vdm_head_rx->mcptransport.srceid)) {
        return 1;
    }
    return 0;
}

void category_vdm_packet(ppcie_vdm_head_rx p_vdm_head_rx, u32 *p_packet_class)
{
    if ((p_vdm_head_rx->mcptransport.som == 1) && (p_vdm_head_rx->mcptransport.eom == 1)) {
        *p_packet_class = OTHER_PACKET;
    } else if ((p_vdm_head_rx->mcptransport.som == 1) && (p_vdm_head_rx->mcptransport.eom == 0)) {
        *p_packet_class = HEAD_PACKET;
    } else if ((p_vdm_head_rx->mcptransport.som == 0) && (p_vdm_head_rx->mcptransport.eom == 1)) {
        *p_packet_class = TAIL_PACKET;
    } else {
        *p_packet_class = MIDDLE_PACKET;
    }
}


static int deal_head_packet(struct mctp_dev *pdev, const char *pbuf, u32 index, struct mctp_msg_data *msg_data,
                            struct add_rq_tag *ptag)
{
    ppcie_vdm_head_rx p_vdm_head_rx;
    pmctp_msg_head msgtype_head;
    int fret;

    msgtype_head = (pmctp_msg_head)(pbuf + sizeof(pcie_vdm_head_rx));
    p_vdm_head_rx = (ppcie_vdm_head_rx)pbuf;
    fret = vdm_head_check(pdev, p_vdm_head_rx, index);
    if (fret == 1) {
        msg_data->msg_type = msgtype_head->type;
        msg_data->eid = p_vdm_head_rx->mcptransport.srceid;
        return 1;
    }
    if (index == (MAX_INDEX - 1) && (ptag->is_need_get_tag == 1)) {
        pdev->rx_mctp_index_table[ptag->first_no_use_tag].msg_tag = p_vdm_head_rx->mcptransport.tag;
        pdev->rx_mctp_index_table[ptag->first_no_use_tag].tag_owner = p_vdm_head_rx->mcptransport.to;
        pdev->rx_mctp_index_table[ptag->first_no_use_tag].source_ep_id = p_vdm_head_rx->mcptransport.srceid;
        pdev->rx_mctp_index_table[ptag->first_no_use_tag].msg_type = msgtype_head->type;
        pdev->rx_mctp_index_table[ptag->first_no_use_tag].is_use = 1;
        msg_data->msg_type = msgtype_head->type;
        msg_data->eid = p_vdm_head_rx->mcptransport.srceid;
        return 1;
    }
    return 0;
}

static int deal_middle_packet(struct mctp_dev *pdev, const char *pbuf, unsigned int index,
                              struct mctp_msg_data *msg_data)
{
    ppcie_vdm_head_rx p_vdm_head_rx;
    int fret;

    p_vdm_head_rx = (ppcie_vdm_head_rx)pbuf;
    fret = vdm_head_check(pdev, p_vdm_head_rx, index);
    if (fret == 1) {
        msg_data->msg_type = pdev->rx_mctp_index_table[index].msg_type;
        msg_data->eid = p_vdm_head_rx->mcptransport.srceid;
        return 1;
    }
    return 0;
}

static int deal_tail_packet(struct mctp_dev *pdev, const char *pbuf, unsigned int index,
                            struct mctp_msg_data *msg_data)
{
    ppcie_vdm_head_rx p_vdm_head_rx;
    int fret;

    p_vdm_head_rx = (ppcie_vdm_head_rx)pbuf;
    fret = vdm_head_check(pdev, p_vdm_head_rx, index);
    if (fret == 1) {
        msg_data->msg_type = pdev->rx_mctp_index_table[index].msg_type;
        msg_data->eid = p_vdm_head_rx->mcptransport.srceid;
        pdev->rx_mctp_index_table[index].msg_tag = 0;
        pdev->rx_mctp_index_table[index].tag_owner = 0;
        pdev->rx_mctp_index_table[index].source_ep_id = 0;
        pdev->rx_mctp_index_table[index].msg_type = 0;
        pdev->rx_mctp_index_table[index].is_use = 0;
        return 1;
    }
    return 0;
}

static void deal_enter_queue(struct mctp_dev *pdev, const char *pbuf, struct mctp_msg_data *msg_data)
{
    unsigned int count = 0;
    struct mctp_msgtype_table *msgtype_table = NULL;

    list_for_each_entry(msgtype_table, &g_configtable_list, msg_type_list) {
        if (!match_mctp_msg(msg_data->msg_type, msg_data->eid, msgtype_table)) {
            continue;
        }
        count = mctp_get_ring_buf_count(pdev->recv_queue[msgtype_table->count].rq_head,
            pdev->recv_queue[msgtype_table->count].rq_tail, MAX_RQ_NUM);
        if (count >= (MAX_RQ_NUM - 1)) {
            g_mctp_packets.drop_fifo1++;
        } else {
            memcpy_s(pdev->recv_queue[msgtype_table->count].rq_buf[pdev->recv_queue[msgtype_table->count].rq_tail],
                     MCTP_MAX_PACKET_SIZE, pbuf, MCTP_MAX_PACKET_SIZE);
            pdev->recv_queue[msgtype_table->count].rq_tail =
                (pdev->recv_queue[msgtype_table->count].rq_tail + 1) % MAX_RQ_NUM;
        }
        break;
    }
}

/*
 * The data in the receive queue is put into the receive queue corresponding to each PID.
 * If the value is less than 0, an error occurs. Other values indicate the number of bytes read.
 */
static int mctp_add_to_rq(struct mctp_dev *pdev, const char *pbuf)
{
    pmctp_msg_head msgtype_head;
    ppcie_vdm_head_rx p_vdm_head_rx;
    struct mctp_msg_data msg_data;
    unsigned int i;
    unsigned int packet_class;
    int flag;
    struct add_rq_tag tag = {
        .first_no_use_tag = 0,
        .is_need_get_tag = 0,
    };

    msgtype_head = (pmctp_msg_head)(pbuf + sizeof(pcie_vdm_head_rx));
    p_vdm_head_rx = (ppcie_vdm_head_rx)pbuf;

    category_vdm_packet(p_vdm_head_rx, &packet_class);
    if (packet_class == OTHER_PACKET) {
        msg_data.msg_type = msgtype_head->type;
        msg_data.eid = p_vdm_head_rx->mcptransport.srceid;
        goto enter_queue;
    }
    for (i = 0; i < MAX_INDEX; i++) {
        if ((pdev->rx_mctp_index_table[i].is_use == 0) && (tag.is_need_get_tag == 0)) {
            tag.first_no_use_tag = i;
            tag.is_need_get_tag = 1;
        }
        /* head_packet */
        if (packet_class == HEAD_PACKET) {
            flag = deal_head_packet(pdev, pbuf, i, &msg_data, &tag);
        /* tail_packet */
        } else if (packet_class == TAIL_PACKET) {
            flag = deal_tail_packet(pdev, pbuf, i, &msg_data);
        } else {   /* middle_packet */
            flag = deal_middle_packet(pdev, pbuf, i, &msg_data);
        }

        if (flag == 1) {
            break;
        }

        if (i == (MAX_INDEX - 1)) {
            g_mctp_packets.drop_fifo1++;
            return 0;
        }
    }
enter_queue:
    if (msg_data.msg_type == MCTP_CONTROL) {
        msg_data.eid = DEFAULT_EID_VAL;
    }
    spin_lock_bh(&g_configtable_spinlock);
    deal_enter_queue(pdev, pbuf, &msg_data);
    spin_unlock_bh(&g_configtable_spinlock);
    return 0;
}


void deal_recv_packet(struct mctp_dev *pdev, unsigned int currecvnum, unsigned int fill_buf_count)
{
    struct mctp_buffer_node *pbufnode = NULL;
    unsigned int i;
    unsigned int up_addr;
    unsigned int count = fill_buf_count;
    for (i = 0; i < currecvnum; i++) {
        /* Heading node processing */
        pbufnode = pdev->precvbuflist[pdev->recv_head];
#ifndef USE_RSV_MEM
#ifndef USE_COHERENT_DMA
        /* Cache consistency processing. The cache is invalid before data is read. */
        dma_sync_single_for_cpu(NULL, get_real_dma_addr(pdev->dma_recvbuf[pdev->recv_head]),
            MCTP_MAX_PACKET_SIZE, DMA_BIDIRECTIONAL);
#endif
#endif
        (void)mctp_add_to_rq(pdev, (char *)pbufnode->buffer);

#ifndef USE_RSV_MEM
#ifndef USE_COHERENT_DMA
        dma_sync_single_for_device(NULL, get_real_dma_addr(pdev->dma_recvbuf[pdev->recv_head]),
            MCTP_MAX_PACKET_SIZE, DMA_BIDIRECTIONAL);
#endif
#endif

        if (count > 0) {
            up_addr = pdev->dma_recvbuf[pdev->recv_tail] + sizeof(pdev->precvbuflist[pdev->recv_tail]->state);
            mctp_set_rx_start_addr(up_addr);
            pdev->recv_tail = (pdev->recv_tail + 1) % MCTP_MAX_RECVBUF_NUM;
            count--;
        }
        /* Remove the next head node. */
        pdev->recv_head = (pdev->recv_head + 1) % MCTP_MAX_RECVBUF_NUM;
    }
}

void mctp_recv_tasklet(unsigned long data)
{
    struct mctp_dev *pdev = (struct mctp_dev *)data;
    unsigned int currecvnum = 0;
    unsigned int intmask = 0;
    unsigned int free_buf_count;
    unsigned int fill_buf_count;
    unsigned int recvcount = 0;
    unsigned int current_buf_count;
    unsigned int up_addr;

    for (;;) {
        mctp_get_and_clear_rx_pktnum(&currecvnum);
        if (!currecvnum) {
            /* All submissions have been processed. Interrupt open and then exit. */
            mctp_get_int_en(&intmask);
            intmask |= INTEN_RX_FINISH;
            mctp_set_int_en(intmask);
            break;
        }
        g_mctp_packets.cout_in += currecvnum;
        /* Add the RX buffer as soon as possible to avoid packet loss caused by FIFO overflow
         * due to improper RX buffer configuration. */
        fill_buf_count = currecvnum;
        /* Calculate the number of remaining empty buffers. */
        current_buf_count = mctp_get_ring_buf_count(pdev->recv_head, pdev->recv_tail, MCTP_MAX_RECVBUF_NUM);
        free_buf_count = MCTP_MAX_RECVBUF_NUM - current_buf_count;
        while (fill_buf_count > 0 && free_buf_count > 0) {
            up_addr = pdev->dma_recvbuf[pdev->recv_tail] + sizeof(pdev->precvbuflist[pdev->recv_tail]->state);
            mctp_set_rx_start_addr(up_addr);
            /* Move to next buffer */
            pdev->recv_tail = (pdev->recv_tail + 1) % MCTP_MAX_RECVBUF_NUM;
            fill_buf_count--;
            free_buf_count--;
        }
        deal_recv_packet(pdev, currecvnum, fill_buf_count);
        recvcount += currecvnum;
        if (recvcount >= MCTP_RECV_THRSLD_IN_TASKLET) {
            mctp_get_int_en(&intmask);
            intmask |= INTEN_RX_FINISH;
            mctp_set_int_en(intmask);
            break;
        }
    }
}

int mctp_check_and_transfer(struct mctp_dev *pdev)
{
    unsigned int count;
    struct mctp_fifo_status spfifo;
    struct mctp_buffer_node *pbufnode = NULL;
    int sendcount = 0;
    for (;;) {
        mctp_get_fifo_status(&spfifo);
        if (spfifo.stxfull) {
            LOG(LOG_INFO, "tx fifo is full");
            break;
        }
        count = mctp_get_ring_buf_count(pdev->send_tohw, pdev->send_tail, MCTP_MAX_SENDBUF_NUM);
        if (!count) {
            break;
        }

        /* If the sending address is not full and there are requests, continue to increase the number. */
        pbufnode = pdev->psendbuflist[pdev->send_tohw];

        pbufnode->state = 0xffffffffffffffff;

        mctp_set_tx_start_addr(pdev->dma_sendbuf[pdev->send_tohw]);

        pdev->send_tohw = ((pdev->send_tohw + 1) % MCTP_MAX_SENDBUF_NUM);
        g_mctp_packets.cout_out++;
        sendcount++;
    }
    return sendcount;
}

void mctp_send_tasklet(unsigned long data)
{
    struct mctp_dev *pdev = (struct mctp_dev *)data;
    struct mctp_buffer_node *pbufnode = NULL;
    unsigned int intmask = 0;
    unsigned int count;
    unsigned long flags = 0;

    for (;;) {
        spin_lock_irqsave(&pdev->mctp_reglock, flags);

        (void)mctp_check_and_transfer(pdev);

        if (pdev->send_head == pdev->send_tohw) {
            /* All submissions have been processed. Interrupt open and then exit. */
            mctp_get_int_en(&intmask);
            intmask |= INTEN_TX_FINISH;
            mctp_set_int_en(intmask);
            spin_unlock_irqrestore(&pdev->mctp_reglock, flags);
            break;
        }

        /* The pointer traversal from send_head to send_tohw is required. */
        pbufnode = pdev->psendbuflist[pdev->send_head];
        if (pbufnode->state != SENDSTATE_IDLE) {
            /* The node is not completely sent. The interrupt is enabled and then exits. */
            mctp_get_int_en(&intmask);
            intmask |= INTEN_TX_FINISH;
            mctp_set_int_en(intmask);
            spin_unlock_irqrestore(&pdev->mctp_reglock, flags);
            break;
        }

        /* The hardware has been processed. Resources need to be released. */
        pdev->send_head = (pdev->send_head + 1) % MCTP_MAX_SENDBUF_NUM;

        count = mctp_get_ring_buf_count(pdev->send_head, pdev->send_tail, MCTP_MAX_SENDBUF_NUM);
        if ((MCTP_MAX_SENDBUF_NUM - count) == (LEFT_BUFNUM_FOR_APP + 1)) {
            /* The number of empty jumps changes from insufficient to empty, and the application is woken up. */
            wake_up(&pdev->mctp_wwait_queue);
        } else {
            LOG(LOG_INFO, "there is not enough space!!\n");
        }

        spin_unlock_irqrestore(&pdev->mctp_reglock, flags);
    }

    return;
}

irqreturn_t mctp_irq_handler(int irq, void *p)
{
    unsigned int intstat = 0;
    unsigned int intmask = 0;
    unsigned long flags;
    struct mctp_dev *pdev = (struct mctp_dev *)p;

    spin_lock_irqsave(&pdev->mctp_reglock, flags);
    mctp_get_int_status(&intstat);
    mctp_clear_int_status(intstat);

    if (intstat & INTSTAT_RX_FINISH) {
        /* After receiving is complete (timeout), the interrupt is disabled and the recv_tasklet is triggered. */
        mctp_get_int_en(&intmask);
        intmask &= (~INTEN_RX_FINISH);
        mctp_set_int_en(intmask);
        tasklet_schedule(&pdev->recv_tasklet);
    }

    if (intstat & INTSTAT_TX_FINISH) {
        /* After the sending is complete, the interrupt is disabled and send_tasklet processing is triggered. */
        mctp_get_int_en(&intmask);
        intmask &= (~INTEN_TX_FINISH);
        mctp_set_int_en(intmask);
        tasklet_schedule(&pdev->send_tasklet);
    }

    spin_unlock_irqrestore(&pdev->mctp_reglock, flags);

    return IRQ_HANDLED;
}

void mctp_send_delay_func(struct work_struct *works)
{
    unsigned long flags;
    struct mctp_dev *pdev = g_mctp_private;

    spin_lock_irqsave(&pdev->mctp_reglock, flags);

    (void)mctp_check_and_transfer(pdev);

    /* Clear the delay bit to start a new delay */
    clear_bit(FLAG_DELAYED, &pdev->flags);
    spin_unlock_irqrestore(&pdev->mctp_reglock, flags);
}

static int mctp_read_statistics(struct mctp_statistics *stats)
{
    if (stats == NULL) {
        LOG(LOG_ERROR, "mctp stats is NULL!!");
        return -EINVAL;
    }

    g_mctp_packets.drop_crc += ioread32(g_mctpaddr + REG_MCTP_RX_ERR_DROP_NUM);
    g_mctp_packets.drop_len  = ioread32(g_mctpaddr + REG_MCTP_ERR_CNT);
    g_mctp_packets.drop_fifo += ioread32(g_mctpaddr + REG_MCTP_DROP_CNT);
    g_mctp_packets.out_reg += ioread32(g_mctpaddr + REG_MCTP_TX_PKT_NUM);

    stats->packets_drop_crc = g_mctp_packets.drop_crc;
    stats->packets_drop_fifo = g_mctp_packets.drop_fifo;
    stats->packets_drop_len = g_mctp_packets.drop_len;
    stats->packets_in = g_mctp_packets.cout_in;
    stats->packets_out = g_mctp_packets.cout_out;
    stats->packets_out_reg = g_mctp_packets.out_reg;
    stats->packets_drop_fifo1 = g_mctp_packets.drop_fifo1;

    return 0;
}

void mctp_dfx_dump(void)
{
    int retval;
    struct mctp_statistics stats = {0};

    retval = mctp_read_statistics(&stats);
    if (retval) {
        mctp_counter_msg("read mctp stats fail!!, no dump.\n");
        return;
    }

    mctp_counter_msg(" recv packets: 0x%08llx\n send packets: 0x%08llx\n send packets(reg): 0x%08llx\n",
                      stats.packets_in, stats.packets_out, stats.packets_out_reg);
    mctp_counter_msg(" drop for crc: 0x%08llx\n drop for len: 0x%08llx\n drop for fifo: 0x%08llx\n",
                      stats.packets_drop_crc, stats.packets_drop_fifo, stats.packets_drop_len);
    mctp_counter_msg(" drop for app fifo: 0x%08llx\n", stats.packets_drop_fifo1);
}
EXPORT_SYMBOL(mctp_dfx_dump);

static int mctp_read_config_info(query_config_info *query_info, unsigned long arg)
{
    int ret = 0;
    struct mctp_msgtype_table *msgtype_table = NULL;

    query_info->count = 0;

    spin_lock_bh(&g_configtable_spinlock);

    list_for_each_entry(msgtype_table, &g_configtable_list, msg_type_list) {
        if (query_info->count >= MCTP_MAX_QUERY_NUM) {
            LOG(LOG_ERROR, "the number of configed nodes is larger than MAX(%u)", MCTP_MAX_QUERY_NUM);
            goto exit;
        }

        query_info->config_info[query_info->count].pid = msgtype_table->pid;
        query_info->config_info[query_info->count].process_tag = msgtype_table->process_tag;
        query_info->config_info[query_info->count].msg_type = msgtype_table->msg_data.msg_type;
        query_info->config_info[query_info->count].eid = msgtype_table->msg_data.eid;
        query_info->config_info[query_info->count].queue_cnt = msgtype_table->count;
        query_info->count++;
    }

exit:
    spin_unlock_bh(&g_configtable_spinlock);

    if (copy_to_user((void*)(uintptr_t)arg, query_info, sizeof(query_config_info))) {
        LOG(LOG_ERROR, "Copy file to user fail!!!");
        ret = -EAGAIN;
    }

    return ret;
}

static ssize_t mctp_read(struct file *filp, char __user * buf, size_t len, loff_t *data)
{
    struct mctp_dev *pdev = g_mctp_private;
    struct mctp_msgtype_table *msgtype_table = NULL;
    char *from = NULL;
    unsigned int count = 0;

    if (len != MCTP_MAX_PACKET_SIZE) {
        LOG(LOG_ERROR, "buf len(%u) is invalid, at least %u\n", len, MCTP_MAX_PACKET_SIZE);
        return -EINVAL;
    }

    if (!buf) {
        LOG(LOG_ERROR, "buf is NULL!!\n");
        return -EINVAL;
    }

    /* Match the PID, find the PID read by the corresponding process in the entry, and obtain the entry. */
    spin_lock_bh(&g_configtable_spinlock);
    list_for_each_entry(msgtype_table, &g_configtable_list, msg_type_list)
    {
        if (msgtype_table->pid == current->tgid) {
            goto found;
        }
    }
    spin_unlock_bh(&g_configtable_spinlock);
    LOG(LOG_ERROR, "Can't find msgtype in table! pid(%u),currentpid(%d)\n", msgtype_table->pid, current->tgid);
    return -EINVAL;

found:
    spin_unlock_bh(&g_configtable_spinlock);
    /* Obtains the PID queue of the corresponding process and returns the packet header to the application layer.
     * If no packet exists, the CPU waits. */
    for (;;) {
        count = mctp_get_ring_buf_count(pdev->recv_queue[msgtype_table->count].rq_head,
            pdev->recv_queue[msgtype_table->count].rq_tail, MAX_RQ_NUM);
        if (count != 0) {
            from = pdev->recv_queue[msgtype_table->count].rq_buf[pdev->recv_queue[msgtype_table->count].rq_head];
            if (copy_to_user(buf, from, MCTP_MAX_PACKET_SIZE)) {
                LOG(LOG_ERROR, "copy_to_user fail!!\n");
                return -EAGAIN;
            }
            pdev->recv_queue[msgtype_table->count].rq_head =
                (pdev->recv_queue[msgtype_table->count].rq_head + 1) % MAX_RQ_NUM;
            break;
        } else {
            if (!signal_pending(current)) {
                msleep(50);
                continue;
            }
            return -ERESTARTSYS;
        }
    }

    return (ssize_t)len;
}

int deal_wr_timeout(struct mctp_dev *pdev)
{
    unsigned int fill_sendbuf_count;
    int ret;

    fill_sendbuf_count = mctp_get_ring_buf_count(pdev->send_head, pdev->send_tail, MCTP_MAX_SENDBUF_NUM);
    ret = wait_event_interruptible_timeout(pdev->mctp_wwait_queue,
        (MCTP_MAX_SENDBUF_NUM - fill_sendbuf_count) > LEFT_BUFNUM_FOR_APP, TIME_OUT_500);
    if (ret == -ERESTARTSYS) {
        LOG(LOG_ERROR, "wait_event interruptible !!!!");
        return 1;
    }

    if (!ret) {
        if (!g_mctp_print_ctl) {
            g_mctp_print_ctl++;
            LOG(LOG_ERROR, "wait_event_interruptible timeout! send_head is %u, send tail is %u",
                pdev->send_head, pdev->send_tail);
        }
        return -1;
    }
    return 0;
}

void whether_send_packet(struct mctp_dev *pdev)
{
    unsigned int count;
    count = mctp_get_ring_buf_count(pdev->send_head, pdev->send_tail, MCTP_MAX_SENDBUF_NUM);
    if (count >= MCTP_START_TX_THRESHOLD) {
        (void)mctp_check_and_transfer(pdev);
    } else {
        if (!test_and_set_bit(FLAG_DELAYED, &pdev->flags)) {
            (void)schedule_delayed_work(&g_delayedwork, 1);
        }
    }
}

int judge_len(unsigned int len, size_t length)
{
    if (len < MCTP_MIN_PACKET_SIZE || len > MCTP_MAX_PACKET_SIZE) {
        LOG(LOG_ERROR, "msg len(%u) is invalid!", len);
        return 1;
    }
    if (len != length) {
        LOG(LOG_ERROR, "msg len(%u) is not equal to buf len(%u)!", len, length);
        return 1;
    }
    return 0;
}

static ssize_t mctp_write(struct file *filp, const char __user *buf, size_t length, loff_t *data)
{
    unsigned long flags;
    struct mctp_buffer_node *pbufnode = NULL;
    struct mctp_dev *pdev = g_mctp_private;
    pcie_medium_head *ppmh = NULL;
    unsigned int len = 0;
    int r_val = 0;

    if ((length < MCTP_MIN_PACKET_SIZE) || (length > MCTP_MAX_PACKET_SIZE)) {
        LOG(LOG_ERROR, "buf len(%u) is invalid!!\n", length);
        return -EINVAL;
    }

    /*  Ensure that only one process is writing data. */
    if (down_interruptible(&pdev->mctp_write_access_sem)) {
        LOG(LOG_ERROR, "down_interruptible fail!!\n");
        return -EIO;
    }

    /* A timeout response mechanism needs to be added for the write operation of the MCTP module.
     * Otherwise, the OS will be stuck in this position when it is powered on and off. */
    r_val = deal_wr_timeout(pdev);
    if (r_val == 1) {
        up(&pdev->mctp_write_access_sem);
        return -EINTR;
    } else if (r_val == -1) {
        up(&pdev->mctp_write_access_sem);
        return -ETIME;
    }

    pbufnode = pdev->psendbuflist[pdev->send_tail];
    if (copy_from_user(pbufnode->buffer, buf, length)) {
        LOG(LOG_ERROR, "copy_from_user fail");
        up(&pdev->mctp_write_access_sem);
        return -EFAULT;
    }
    ppmh = (pcie_medium_head *)pbufnode->buffer;
    len = ((ppmh->len_l | (ppmh->len_h << 8)) << 2) + MCTP_MSG_HEAD_LEN;

    /* Length judgment */
    r_val = judge_len(len, length);
    if (r_val == 1) {
        up(&pdev->mctp_write_access_sem);
        return -EINVAL;
    }

    pbufnode->state = SENDSTATE_SWUSE;

    /* Update pointer */
    pdev->send_tail = ((pdev->send_tail + 1) % MCTP_MAX_SENDBUF_NUM);

    up(&pdev->mctp_write_access_sem);

    spin_lock_irqsave(&pdev->mctp_reglock, flags);

    whether_send_packet(pdev);
    spin_unlock_irqrestore(&pdev->mctp_reglock, flags);
    g_mctp_print_ctl = 0;
    return (ssize_t)length;
}

int judge_msgtype_data(const pid_t pid, const unsigned int process_tag, unsigned char msgtype)
{
    unsigned int i;
    unsigned char mctp_msg_type[MCTP_MSGTYPE_NUM] = {MCTP_CONTROL, MCTP_PLDM, MCTP_NCSI, MCTP_ETHERNET,
                                                     MCTP_NVME_MI, MCTP_PCI, MCTP_IANA};

    if (pid != current->tgid) {
        LOG(LOG_ERROR, "mctp pid(0x%x) is invalid!", pid);
        return -EINVAL;
    }

    if (pid == 0 || process_tag == 0) {
        LOG(LOG_ERROR, "mctp pid(0x%x) or process_tag(0x%x) is invalid!", pid, process_tag);
        return -EINVAL;
    }

    for (i = 0; i < MCTP_MSGTYPE_NUM; i++) {
        if (msgtype == mctp_msg_type[i]) {
            return 0;
        }
    }
    LOG(LOG_ERROR, "msg type(0x%x) is invalid!", msgtype);

    return -EINVAL;
}

static int establish_queue_mapping(struct mctp_msgtype_table *config_node, unsigned int mapping_mode)
{
    unsigned int i;

    /* MSG queue mapping */
    if (mapping_mode == MCTP_MSG_MATCH_TYPE) {
        for (i = 0; i < MAX_QUEUE_COUNT; i++) {
            if (g_queue_info.config_process_info[i].pid == 0) {
                g_queue_info.config_process_info[i].pid = config_node->pid;
                config_node->count = i;
                g_queue_info.config_cnt++;

                return 0;
            }

            if (g_queue_info.config_process_info[i].pid == config_node->pid) {
                config_node->count = i;

                return 0;
            }
        }

        goto failed;
    }

    /* MSG_EID queue mapping */
    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        /* Adding a message queue */
        if (g_queue_info.config_process_info[i].process_tag == 0) {
            g_queue_info.config_process_info[i].process_tag = config_node->process_tag;
            config_node->count = i;
            g_queue_info.config_cnt++;

            return 0;
        }

        /* Reuse the message queue of the registered process. */
        if (g_queue_info.config_process_info[i].process_tag == config_node->process_tag) {
            config_node->count = i;

            return 0;
        }
    }

failed:
    LOG(LOG_ERROR, "mapped queue is full(%d), can not map any more!", g_queue_info.config_cnt);
    return -ENOMEM;
}

static bool judge_queue_source(const unsigned int process_tag)
{
    unsigned int i;

    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        if ((g_queue_info.config_process_info[i].process_tag == 0) ||
            (g_queue_info.config_process_info[i].process_tag == process_tag)) {
                return true;
        }
    }

    LOG(LOG_ERROR, "there is no source to map queue");

    return false;
}

/*
 * The process for handling registration of messages that are the same as those in the registration table:
 * For the registration process of msgtype + eid:
 *   1. If the same message is registered by a process with the same tag number,
 *      for the scenario of re-registering for process restart:
 *      - Only update the PID without adding a new node, and use the original process's message queue.
 *   2. If the same message is registered by processes with different tag numbers,
 *      for the scenario of registering the message for a new process:
 *      - Delete the original process's registration node, add a new registration node,
 *        and map the queue for the new registration node.
 * For the registration process of msgtype:
 *   1. For the old interface, by default, the same message will only be registered by the same process:
 *      - When the process_tag is the default value, only update the PID.
 */
static int traverse_and_change_config_table(const pid_t pid, const unsigned char msg_type, const int eid,
                                            const unsigned int process_tag)
{
    struct mctp_msgtype_table *already_config_node = NULL;
    struct mctp_msgtype_table *tmp_node = NULL;

    list_for_each_entry_safe(already_config_node, tmp_node, &g_configtable_list, msg_type_list) {
        if (!match_mctp_msg(msg_type, eid, already_config_node)) {
            return 0;
        }

        if (already_config_node->process_tag == process_tag) {
            already_config_node->pid = pid;
            /* Update the PID of the mapped queue for subsequent message allocation. */
            g_queue_info.config_process_info[already_config_node->count].pid = pid;
            LOG(LOG_PRINT, "mctp table is configured again! pid(%d), process_tag(%u), msgtype(%d)",
                pid, process_tag, msg_type);
            return MCTP_UPDATE_PID;
        } else {
            /* Before deleting a node, check whether message queue resources can be mapped. */
            if (!judge_queue_source(process_tag)) {
                return -ENOMEM;
            }
            list_del(&already_config_node->msg_type_list);
            kfree(already_config_node);
            break;
        }
    }

    return 0;
}

static int judge_mctp_config_mode(const unsigned int mode)
{
    if (g_mctp_config_mode == INVALID_TYPE) {
        return 0;
    }

    if (g_mctp_config_mode != mode) {
        LOG(LOG_ERROR, "config mode conflicted. configed mode:%u, config mode:%u", g_mctp_config_mode, mode);
        return -EINVAL;
    }

    return 0;
}

/*
 * Configures received configuration entries.
 * If the value is less than 0, an error occurs. Other values indicate the number of bytes read.
 */
static int config_table(const pid_t pid, const unsigned char msg_type, const int eid,
                        const unsigned int process_tag, const unsigned int mode)
{
    int ret = 0;
    struct mctp_msgtype_table *config_node = NULL;

    if (mode >= INVALID_TYPE) {
        LOG(LOG_ERROR, "config mode(%u) failed", mode);
        return -EINVAL;
    }

    config_node = (struct mctp_msgtype_table *)kzalloc(sizeof(struct mctp_msgtype_table), GFP_KERNEL);
    if (config_node == NULL) {
        LOG(LOG_ERROR, "config_node kzalloc err!!!");
        return -ENOMEM;
    }

    config_node->process_tag = process_tag;
    config_node->pid = pid;

    spin_lock_bh(&g_configtable_spinlock);

    ret = judge_mctp_config_mode(mode);
    if (ret) {
        goto exit;
    }

    ret = traverse_and_change_config_table(pid, msg_type, eid, process_tag);
    if (ret) {
        ret = (ret == MCTP_UPDATE_PID) ? 0 : ret;
        goto exit;
    }

    ret = establish_queue_mapping(config_node, mode);
    if (ret) {
        goto exit;
    }

    config_node->msg_data.msg_type = msg_type;
    config_node->msg_data.eid = eid;
    list_add(&config_node->msg_type_list, &g_configtable_list);
    g_mctp_config_mode = mode;

    spin_unlock_bh(&g_configtable_spinlock);

    return ret;

exit:
    kfree(config_node);
    spin_unlock_bh(&g_configtable_spinlock);
    return ret;
}

static int mctp_config_table(msg_type_data_s *msgtype_data)
{
    int ret;

    ret = judge_msgtype_data(msgtype_data->pid, DEFAULT_PROCEE_TAG_VAL, msgtype_data->msg_type);
    if (ret) {
        return ret;
    }

    return config_table(msgtype_data->pid, msgtype_data->msg_type,
                        DEFAULT_EID_VAL, DEFAULT_PROCEE_TAG_VAL, MCTP_MSG_MATCH_TYPE);
}

static int mctp_config_eid_table(msg_type_eid_data_s *msgtype_data)
{
    int ret;

    ret = judge_msgtype_data(msgtype_data->p_info.pid, msgtype_data->p_info.process_tag, msgtype_data->msg_type);
    if (ret) {
        return ret;
    }

    if (msgtype_data->msg_type == MCTP_CONTROL) {
        return config_table(msgtype_data->p_info.pid, msgtype_data->msg_type, DEFAULT_EID_VAL,
                            msgtype_data->p_info.process_tag, MCTP_MSG_EID_MATCH_TYPE);
    } else {
        return config_table(msgtype_data->p_info.pid, msgtype_data->msg_type, msgtype_data->eid,
                            msgtype_data->p_info.process_tag, MCTP_MSG_EID_MATCH_TYPE);
    }
}

int deal_cmd_config_table(msg_type_data_s *pmsgtype_data, unsigned long arg)
{
    int retval;
    if (copy_from_user(pmsgtype_data, (const void __user*)(uintptr_t)arg, sizeof(msg_type_data_s))) {
        LOG(LOG_ERROR, "Copy user_file fail!!!\n");
        return -EAGAIN;
    }

    retval = mctp_config_table(pmsgtype_data);
    if (retval) {
        LOG(LOG_ERROR, "config table fail!!\n");
        return retval;
    }

    return 0;
}

int deal_cmd_config_eid_table(msg_type_eid_data_s *pmsgtype_eid_data, unsigned long arg)
{
    int ret;

    if (copy_from_user(pmsgtype_eid_data, (const void __user *)(uintptr_t)arg, sizeof(msg_type_eid_data_s))) {
        LOG(LOG_ERROR, "Copy user_file fail!!!");
        return -EAGAIN;
    }

    ret = mctp_config_eid_table(pmsgtype_eid_data);
    if (ret) {
        LOG(LOG_ERROR, "config eid table fail");
        return ret;
    }

    return 0;
}

int deal_cmd_statistics(struct mctp_statistics *pstats, unsigned long arg)
{
    int retval;

    if (copy_from_user(pstats, (const void __user*)(uintptr_t)arg, sizeof(struct mctp_statistics))) {
        LOG(LOG_ERROR, "Copy user_file fail!!!\n");
        return -EAGAIN;
    }

    retval = mctp_read_statistics(pstats);
    if (retval) {
        LOG(LOG_ERROR, "read mctp stats fail!!\n");
        return retval;
    }

    if (copy_to_user((void*)(uintptr_t)arg, pstats, sizeof(struct mctp_statistics))) {
        LOG(LOG_ERROR, "Copy file to user fail!!!\n");
        return -EAGAIN;
    }

    return 0;
}

static long mctp_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    int retval;
    msg_type_data_s msgtype_data;
    msg_type_eid_data_s msgtype_eid_data;
    struct mctp_statistics stats;
    query_config_info info = {0};

    retval = comm_ioc_parm_check(cmd, (void __user *)arg, MCTP_IOC_MAGIC, MCTP_IOC_MAXNR);
    if (retval) {
        return retval;
    }

    switch (cmd) {
        case MCTP_CMD_CONFIG_TABLE:
            retval = deal_cmd_config_table(&msgtype_data, arg);
            if (retval) {
                return retval;
            }
            break;

        case MCTP_CMD_CONFIG_EID_TABLE:
            retval = deal_cmd_config_eid_table(&msgtype_eid_data, arg);
            if (retval) {
                return retval;
            }
            break;

        case MCTP_CMD_REINIT:
            retval = mctp_reinit_hardware();
            if (retval) {
                LOG(LOG_ERROR, "mctp reinit hardware fail!!\n");
                return retval;
            }
            break;

        case MCTP_CMD_STATISTICS:
            retval = deal_cmd_statistics(&stats, arg);
            if (retval) {
                return retval;
            }
            break;

        case MCTP_CMD_CONFIG_INFO:
            return mctp_read_config_info(&info, arg);

        default:
            LOG(LOG_ERROR, "param cmd invalid fail cmd = 0x%x", cmd);
            retval = -EINVAL;
            break;
    }

    return retval;
}

static int mctp_ioremap_init(void)
{
    /* map physical address to virtual address */
    g_mctpaddr = NULL;
    g_host_subsys_base_addr = NULL;
    g_mctpaddr = ioremap(MCTP_REG_BASE, MCTP_REG_SIZE);
    if (!g_mctpaddr) {
        LOG(LOG_ERROR, "ioremap for mctp_reg_base fail\n");
        return -EIO;
    }

    g_host_subsys_base_addr = ioremap(HOST_SUB_SYS_BASE_ADDR, HOST_SUB_SYS_SIZE);
    if (!g_host_subsys_base_addr) {
        LOG(LOG_ERROR, "ioremap for host_subsys_base_addr fail\n");
        iounmap(g_mctpaddr);
        g_mctpaddr = NULL;
        return -EIO;
    }

    return 0;
}

static void mctp_ioremap_clean(void)
{
    if (g_host_subsys_base_addr) {
        iounmap(g_host_subsys_base_addr);
        g_host_subsys_base_addr = NULL;
    }

    if (g_mctpaddr) {
        iounmap(g_mctpaddr);
        g_mctpaddr = NULL;
    }
}

static int mctp_irq_init(struct platform_device *pdev)
{
    int ret;
    unsigned int vmctp_irq;
    struct device_node *node = pdev->dev.of_node;

    vmctp_irq = irq_of_parse_and_map(node, 0);
    g_mctp_irq = vmctp_irq;
    ret = request_irq(vmctp_irq, mctp_irq_handler, 0, MCTP_DEV_NAME_KER, g_mctp_private);
    if (ret) {
        LOG(LOG_ERROR, "request mctp irq fail");
    }

    return ret;
}

void mctp_irq_clean(void)
{
    free_irq(g_mctp_irq, g_mctp_private);
}

static int mctp_reset(void)
{
    int ret;
    unsigned int data;

    mctp_set_tx_msg_en(0);
    mctp_set_rx_msg_en(0);
    data = ioread32(g_host_subsys_base_addr + REG_SOFT_RESET);

    data |= 1 << MCTP_SOFT_RESET_BIT;
    iowrite32(data, g_host_subsys_base_addr + REG_SOFT_RESET);
    data = ioread32(g_host_subsys_base_addr + REG_SOFT_RESET_STAT);
    if (data & (1 << MCTP_SOFT_RESET_BIT)) {
        LOG(LOG_ERROR, "reset mctp ok!");
        ret = 0;
    } else {
        LOG(LOG_ERROR, "reset mctp failed!");
        ret = -1;
    }

    return ret;
}

static int mctp_dereset(void)
{
    int ret;
    unsigned int data;

    data = ioread32(g_host_subsys_base_addr + REG_SOFT_DERESET);
    data |= 1 << MCTP_SOFT_RESET_BIT;
    iowrite32(data, g_host_subsys_base_addr + REG_SOFT_DERESET);

    data = ioread32(g_host_subsys_base_addr + REG_SOFT_RESET_STAT);
    if (data & (1 << MCTP_SOFT_RESET_BIT)) {
        LOG(LOG_ERROR, "dereset mctp failed!");
        ret = -1;
    } else {
        LOG(LOG_ERROR, "dereset mctp ok!");
        ret = 0;
    }

    return ret;
}

void init_mctp_hardware(struct mctp_dev *pdev, unsigned int init_model)
{
    unsigned int up_rx_addr;
    unsigned int i;
    errno_t nret;
    pdev->send_tail = 0;
    pdev->send_tohw = 0;
    pdev->send_head = 0;

    pdev->recv_tail = 0;
    pdev->recv_head = 0;

    for (i = 0; i < MAX_QUEUE_COUNT; i++) {
        pdev->recv_queue[i].rq_head = 0;
        pdev->recv_queue[i].rq_tail = 0;
    }

    nret = memset_s(pdev->rx_mctp_index_table, MAX_INDEX * sizeof(struct mctp_index_table),
        0, MAX_INDEX * sizeof(struct mctp_index_table));
    if (nret != EOK) {
        LOG(LOG_ERROR, "memset rx_mctp_index_table failed!");
        return;
    }

    /* Before initializing MCTP hardware resources, perform a soft reset on an MCTP logic. */
    if (init_model == 0) {
        clear_bit(FLAG_DELAYED, &pdev->flags);
    }
    (void)mctp_reset();
    udelay(MCTP_RESET_DELAY_1000);
    (void)mctp_dereset();
    /* In loopback mode, you must configure loopback before configuring the receive address.
     *  Otherwise, data cannot be received. */
    /* Set the receive buffer to start receiving. */
    for (i = 0; i < MCTP_RX_ADDR_FIFO_DEPTH; i++) {
        up_rx_addr = pdev->dma_recvbuf[pdev->recv_tail] + sizeof(pdev->precvbuflist[pdev->recv_tail]->state);
        mctp_set_rx_start_addr(up_rx_addr);
        pdev->recv_tail = (pdev->recv_tail + 1) % MCTP_MAX_RECVBUF_NUM;
    }

    mctp_set_fifo_thrsld(MCTP_TX_FIFO_FULL_THRSLD, MCTP_TX_FIFO_EMPTY_THRSLD,
        MCTP_RX_FIFO_FULL_THRSLD, MCTP_RX_FIFO_EMPTY_THRSLD);
    mctp_set_int_en(INTEN_RX_FINISH | INTEN_TX_FINISH);
    mctp_set_rx_multipac_thrsld(MCTP_RX_MULTIPAC_THRSLD);
    mctp_set_rx_multipac_timeout(MCTP_RX_MULTIPAC_TIMEOUT);
    mctp_set_rx_drop(MCTP_ENABLE);
    mctp_set_tx_msg_en(MCTP_ENABLE);
    mctp_set_rx_msg_en(MCTP_ENABLE);
    mctp_set_rx_mctp_filt_en(MCTP_ENABLE);
}

static int mctp_reinit_hardware(void)
{
    int ret;
    struct mctp_dev *pdev = g_mctp_private;
    /* Clear the registered interrupt first. If the interrupt is not cleared, a warm reset may cause problems. */
    mctp_irq_clean();

    init_mctp_hardware(pdev, REINIT_MODEL);

    /* Finally, re-open the registration interrupt. */
    ret = mctp_irq_init(g_platdev);
    if (ret < 0) {
        (void)mctp_reset();
        LOG(LOG_ERROR, "mctp irq init fail!!");
    }

    return ret;
}

void init_mctp_node(struct mctp_dev *pdev)
{
    tasklet_init(&pdev->send_tasklet, mctp_send_tasklet, (uintptr_t)pdev);
    tasklet_init(&pdev->recv_tasklet, mctp_recv_tasklet, (uintptr_t)pdev);

    INIT_DELAYED_WORK(&g_delayedwork, mctp_send_delay_func);

    init_mutex(&pdev->mctp_write_access_sem);

    init_waitqueue_head(&pdev->mctp_wwait_queue);

    spin_lock_init(&g_configtable_spinlock);
    spin_lock_init(&pdev->mctp_reglock);
}

int init_mctp_dev(struct mctp_dev *pdev, struct platform_device *platdev)
{
    int ret;

    /* mctp reg's ioremap 0xcd30000 0x100 */
    ret = mctp_ioremap_init();
    if (ret < 0) {
        LOG(LOG_ERROR, "ioremap error\n");
        goto err_ioremap_init;
    }

    /* alloc recv and send buffers and init into nodes(state and data buffer) for mctp_dev */
    ret = mctp_alloc_buffer(pdev, platdev);
    if (ret < 0) {
        LOG(LOG_ERROR, "Alloc send and recv buf failed!!\n");
        goto err_private_init;
    }

    /* init two tasklet callbacks (send and recv) */
    init_mctp_node(pdev);

    /* init mctp's queue head tail and regs */
    init_mctp_hardware(pdev, INIT_MODEL);

    /* init irq */
    ret = mctp_irq_init(platdev);
    if (ret  < 0) {
        (void)mctp_reset();
        goto err_irq_init;
    }

    return 0;
err_irq_init:
    mctp_free_buffer(pdev, platdev);

err_private_init:
    mctp_ioremap_clean();

err_ioremap_init:
    return ret;
}

static int mctp_probe(struct platform_device *platdev)
{
    int ret;
    struct mctp_dev *pdev = NULL;

    g_platdev = platdev;

    /* alloc a char dev */
    g_mctpdev = (cdev_st*)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (!g_mctpdev) {
        LOG(LOG_ERROR, "mctpdev malloc error\n");
        ret = -ENOMEM;
        goto err_mctpdev_malloc;
    }
    /* init char dev devid,name fops */
    ret = (int)comm_init_dev(g_mctpdev, &g_ipmc_mctp_fops, MCTP_DEV_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "mctpdev init error\n");
        goto err_mctpdev_init;
    }

    pdev = (struct mctp_dev*)kzalloc(sizeof(struct mctp_dev), GFP_KERNEL);
    if (!pdev) {
        LOG(LOG_ERROR, "private malloc error\n");
        ret = -ENOMEM;
        goto err_private_malloc;
    }

    g_mctp_private = pdev;

    ret = init_mctp_dev(pdev, platdev);
    if (ret) {
        LOG(LOG_ERROR, "init mctp error\n");
        goto err_init_mctp;
    }
    return 0;

err_init_mctp:
    if (pdev) {
        kfree(pdev);
    }
    g_mctp_private = NULL;

err_private_malloc:
    comm_cleanup_dev(g_mctpdev);

err_mctpdev_init:
    if (g_mctpdev != NULL) {
        kfree(g_mctpdev);
        g_mctpdev = NULL;
    }

err_mctpdev_malloc:
    return ret;
}

static int mctp_remove(struct platform_device *platdev)
{
    struct mctp_dev *pdev = g_mctp_private;
    struct mctp_msgtype_table *msgtype_table = NULL;
    struct mctp_msgtype_table *tmp = NULL;

    if (pdev) {
        mctp_irq_clean();
        (void)mctp_reset();
        (void)mctp_dereset();
        mctp_ioremap_clean();
        mctp_free_buffer(pdev, platdev);
        tasklet_kill(&pdev->send_tasklet);
        tasklet_kill(&pdev->recv_tasklet);
        kfree(pdev);
        g_mctp_private = NULL;
    }

    if (g_mctpdev) {
        comm_cleanup_dev(g_mctpdev);
        kfree(g_mctpdev);
        g_mctpdev = NULL;
    }

    spin_lock_bh(&g_configtable_spinlock);
    list_for_each_entry_safe(msgtype_table, tmp, &g_configtable_list, msg_type_list)
    {
        list_del(&msgtype_table->msg_type_list);
        kfree(msgtype_table);
    }
    spin_unlock_bh(&g_configtable_spinlock);
return 0;
}

static const struct of_device_id g_mctp_match[] = {
    {.compatible = "hisilicon,hi1711-mctp_driver"},
    {}
};

static struct platform_driver g_mctp_driver = {
    .driver = {
        .name = MCTP_DEV_NAME_KER,
        .of_match_table = g_mctp_match,
    },

    .probe  = mctp_probe,
    .remove = mctp_remove,
};

static int __init mctp_module_init(void)
{
    return platform_driver_register(&g_mctp_driver);
}

static void __exit mctp_module_exit(void)
{
    platform_driver_unregister(&g_mctp_driver);
}

module_init(mctp_module_init);
module_exit(mctp_module_exit);
module_param(g_mctp_ext_mode, int, 0644);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("mctp driver");