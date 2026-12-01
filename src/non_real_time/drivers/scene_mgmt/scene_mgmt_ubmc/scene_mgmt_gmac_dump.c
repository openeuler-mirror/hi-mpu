// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host gmac dfx dump interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "host_sub_csr_addr_define.h"
#include "host_subsys.h"
#include "scene_mgmt_gmac.h"

struct hbg_ecc_info {
    const char *ecc_err_name;
    u32 bit_index;
    u64 count;
};

static struct hbg_ecc_info g_hbg_ecc_info[] = {
    { "gmac2_pcu_tx_mem_err",   2,  0  },
    { "gmac2_pcu_rx_mem_err",   6,  0  },
    { "gmac2_pcu_cfg_mem_err",  10, 0  },
    { "gmac2_pcu_tx_mem_uerr",  18, 0  },
    { "gmac2_pcu_rx_mem_uerr",  22, 0  },
    { "gmac2_pcu_cfg_mem_uerr", 26, 0  },
    { "gmac3_pcu_tx_mem_err",   3,  0  },
    { "gmac3_pcu_rx_mem_err",   7,  0  },
    { "gmac3_pcu_cfg_mem_err",  11, 0  },
    { "gmac3_pcu_tx_mem_uerr",  19, 0  },
    { "gmac3_pcu_rx_mem_uerr",  23, 0  },
    { "gmac3_pcu_cfg_mem_uerr", 27, 0  },
};

#define HOST_GMAC_ECC_INTR_ENABLE_BIT_MAP  0xCCCCCC

#define HOST_GMAC_2_REG_BASE            0x1E800000
#define HOST_GMAC_3_REG_BASE            0x1E820000
#define HOST_GMAC_REG_SIZE              0x8000
#define HOST_GMAC_REG_OFFSET            4

#define HBG_REG_VALID_ADDR              0x0000
#define HBG_REG_PUSH_REQ_ADDR           0x00F0
#define HBG_REG_MSG_HEADER_ADDR         0x00F4
#define HBG_REG_MSG_HEADER_OPCODE_M     GEN_MASK(7, 0)
#define HBG_REG_MSG_HEADER_STATUS_M     GEN_MASK(11, 8)
#define HBG_REG_MSG_HEADER_DATA_NUM_M   GEN_MASK(19, 12)
#define HBG_REG_MSG_HEADER_RESP_CODE_M  GEN_MASK(27, 20)
#define HBG_REG_MSG_DATA_BASE_ADDR      0x0100
#define HBG_MSG_DATA_MAX_NUM    64
#define HBG_MSG_MAX_COUNT       24

#define hbg_field_modify(reg_value, mask, value)    \
    do {                                            \
        (reg_value) &= ~(mask);                     \
        (reg_value) |= FIELD_PREP(mask, value);     \
    } while (0)

enum hbg_push_cmd {
    HBG_PUSH_CMD_IRQ = 0,
    HBG_PUSH_CMD_STATS,
    HBG_PUSH_CMD_LINK,
};

struct hbg_hw_message {
    u32 opcode;
    u32 status;
    u32 data_num;

    u32 data[HBG_MSG_DATA_MAX_NUM];
};

struct hibmcge_dfx_priv {
    void __iomem *gmac2_base;
    void __iomem *gmac3_base;
};

struct hbg_stats_info {
    u64 id;
    const char *name;
};

#define HBG_STATS_I(name, id) {id, #name}

static const struct hbg_stats_info g_hbg_irq_list[] = {
    HBG_STATS_I(RX, 0),
    HBG_STATS_I(TX, 1),
    HBG_STATS_I(TX_PKT_CPL, 2),
    HBG_STATS_I(MAC_MII_FIFO_ERR, 3),
    HBG_STATS_I(MAC_PCS_RX_FIFO_ERR, 4),
    HBG_STATS_I(MAC_PCS_TX_FIFO_ERR, 5),
    HBG_STATS_I(MAC_APP_RX_FIFO_ERR, 6),
    HBG_STATS_I(MAC_APP_TX_FIFO_ERR, 7),
    HBG_STATS_I(SRAM_PARITY_ERR, 8),
    HBG_STATS_I(TX_AHB_ERR, 9),
    HBG_STATS_I(RX_BUF_AVL, 10),
    HBG_STATS_I(REL_BUF_ERR, 11),
    HBG_STATS_I(TXCFG_AVL, 12),
    HBG_STATS_I(TX_DROP, 13),
    HBG_STATS_I(RX_DROP, 14),
    HBG_STATS_I(RX_AHB_ERR, 15),
    HBG_STATS_I(MAC_FIFO_ERR, 16),
    HBG_STATS_I(RBREQ_ERR, 17),
    HBG_STATS_I(WE_ERR, 18),
};

static const struct hbg_stats_info g_hbg_stats_list[] = {
    HBG_STATS_I(rx_desc_drop, 0),
    HBG_STATS_I(rx_desc_l2_err_cnt, 1),
    HBG_STATS_I(rx_desc_pkt_len_err_cnt, 2),
    HBG_STATS_I(rx_desc_l3_wrong_head_cnt, 3),
    HBG_STATS_I(rx_desc_l3_csum_err_cnt, 4),
    HBG_STATS_I(rx_desc_l3_len_err_cnt, 5),
    HBG_STATS_I(rx_desc_l3_zero_ttl_cnt, 6),
    HBG_STATS_I(rx_desc_l3_other_cnt, 7),
    HBG_STATS_I(rx_desc_l4_err_cnt, 8),
    HBG_STATS_I(rx_desc_l4_wrong_head_cnt, 9),
    HBG_STATS_I(rx_desc_l4_len_err_cnt, 10),
    HBG_STATS_I(rx_desc_l4_csum_err_cnt, 11),
    HBG_STATS_I(rx_desc_l4_zero_port_num_cnt, 12),
    HBG_STATS_I(rx_desc_l4_other_cnt, 13),
    HBG_STATS_I(rx_desc_frag_cnt, 14),
    HBG_STATS_I(rx_desc_ip_ver_err_cnt, 15),
    HBG_STATS_I(rx_desc_ipv4_pkt_cnt, 16),
    HBG_STATS_I(rx_desc_ipv6_pkt_cnt, 17),
    HBG_STATS_I(rx_desc_no_ip_pkt_cnt, 18),
    HBG_STATS_I(rx_desc_ip_pkt_cnt, 19),
    HBG_STATS_I(rx_desc_tcp_pkt_cnt, 20),
    HBG_STATS_I(rx_desc_udp_pkt_cnt, 21),
    HBG_STATS_I(rx_desc_vlan_pkt_cnt, 22),
    HBG_STATS_I(rx_desc_icmp_pkt_cnt, 23),
    HBG_STATS_I(rx_desc_arp_pkt_cnt, 24),
    HBG_STATS_I(rx_desc_rarp_pkt_cnt, 25),
    HBG_STATS_I(rx_desc_multicast_pkt_cnt, 26),
    HBG_STATS_I(rx_desc_broadcast_pkt_cnt, 27),
    HBG_STATS_I(rx_desc_ipsec_pkt_cnt, 28),
    HBG_STATS_I(rx_desc_ip_opt_pkt_cnt, 29),
    HBG_STATS_I(rx_desc_key_not_match_cnt, 30),
    HBG_STATS_I(rx_octets_total_ok_cnt, 31),
    HBG_STATS_I(rx_uc_pkt_cnt, 32),
    HBG_STATS_I(rx_mc_pkt_cnt, 33),
    HBG_STATS_I(rx_bc_pkt_cnt, 34),
    HBG_STATS_I(rx_vlan_pkt_cnt, 35),
    HBG_STATS_I(rx_octets_bad_cnt, 36),
    HBG_STATS_I(rx_octets_total_filt_cnt, 37),
    HBG_STATS_I(rx_filt_pkt_cnt, 38),
    HBG_STATS_I(rx_trans_pkt_cnt, 39),
    HBG_STATS_I(rx_framesize_64, 40),
    HBG_STATS_I(rx_framesize_65_127, 41),
    HBG_STATS_I(rx_framesize_128_255, 42),
    HBG_STATS_I(rx_framesize_256_511, 43),
    HBG_STATS_I(rx_framesize_512_1023, 44),
    HBG_STATS_I(rx_framesize_1024_1518, 45),
    HBG_STATS_I(rx_framesize_bt_1518, 46),
    HBG_STATS_I(rx_fcs_error_cnt, 47),
    HBG_STATS_I(rx_data_error_cnt, 48),
    HBG_STATS_I(rx_align_error_cnt, 49),
    HBG_STATS_I(rx_frame_long_err_cnt, 50),
    HBG_STATS_I(rx_jabber_err_cnt, 51),
    HBG_STATS_I(rx_pause_macctl_frame_cnt, 52),
    HBG_STATS_I(rx_unknown_macctl_frame_cnt, 53),
    HBG_STATS_I(rx_frame_very_long_err_cnt, 54),
    HBG_STATS_I(rx_frame_runt_err_cnt, 55),
    HBG_STATS_I(rx_frame_short_err_cnt, 56),
    HBG_STATS_I(rx_overflow_cnt, 57),
    HBG_STATS_I(rx_bufrq_err_cnt, 58),
    HBG_STATS_I(rx_we_err_cnt, 59),
    HBG_STATS_I(rx_overrun_cnt, 60),
    HBG_STATS_I(rx_lengthfield_err_cnt, 61),
    HBG_STATS_I(rx_fail_comma_cnt, 62),
    HBG_STATS_I(rx_dma_err_cnt, 63),
    HBG_STATS_I(rx_fifo_less_empty_thrsld_cnt, 64),
    HBG_STATS_I(tx_octets_total_ok_cnt, 65),
    HBG_STATS_I(tx_uc_pkt_cnt, 66),
    HBG_STATS_I(tx_mc_pkt_cnt, 67),
    HBG_STATS_I(tx_bc_pkt_cnt, 68),
    HBG_STATS_I(tx_vlan_pkt_cnt, 69),
    HBG_STATS_I(tx_octets_bad_cnt, 70),
    HBG_STATS_I(tx_trans_pkt_cnt, 71),
    HBG_STATS_I(tx_pause_frame_cnt, 72),
    HBG_STATS_I(tx_framesize_64, 73),
    HBG_STATS_I(tx_framesize_65_127, 74),
    HBG_STATS_I(tx_framesize_128_255, 75),
    HBG_STATS_I(tx_framesize_256_511, 76),
    HBG_STATS_I(tx_framesize_512_1023, 77),
    HBG_STATS_I(tx_framesize_1024_1518, 78),
    HBG_STATS_I(tx_framesize_bt_1518, 79),
    HBG_STATS_I(tx_underrun_err_cnt, 80),
    HBG_STATS_I(tx_add_cs_fail_cnt, 81),
    HBG_STATS_I(tx_bufrl_err_cnt, 82),
    HBG_STATS_I(tx_crc_err_cnt, 83),
    HBG_STATS_I(tx_drop_cnt, 84),
    HBG_STATS_I(tx_excessive_length_drop_cnt, 85),
    HBG_STATS_I(tx_dma_err_cnt, 86),
    HBG_STATS_I(reset_fail_cnt, 87),
};

struct hibmcge_dfx_priv g_dfx_priv = {0};

static const char* hibmcge_get_stats_name(u64 id, const struct hbg_stats_info *name_list, u32 list_len)
{
    u32 i;

    if (id < list_len && name_list[id].id == id) {
        return name_list[id].name;
    }

    for (i = 0; i < list_len; i++) {
        if (name_list[i].id == id) {
            return name_list[i].name;
        }
    }

    return NULL;
}

static s32 hibmcge_u64_stats_dump(const struct hbg_hw_message *msg,
                                  u32 mac_id, const char *prefix_str,
                                  const struct hbg_stats_info *name_list, u32 list_len)
{
    u64 *data = (u64 *)msg->data;
    u32 data_num = msg->data_num / 2; /* 2: u64 / u32 */
    const char *name;
    u32 i;

    if (msg->data_num % 2 != 0) { /* 此函数按照u64进行dump, msg->data是u32类型, 因此个数必须是2的整数倍， 避免越界 */
        return -EINVAL;
    }

    /* 每一个统计信息都包含一个id和一个统计值，
     * id用来匹配统计项名字的的字符串
     * 因此每次循环都是取两个值进行处理， 所以i每次+2
     */
    for (i = 0; i < data_num; i += 2) {
        name = hibmcge_get_stats_name(data[i], name_list, list_len);
        if (name == NULL) {
            name = "UNKNOWN";
        }

        KBOX_LOG(KBOX_DUMP, "(mac%u) %s: (%lu) %s: %lu", mac_id, prefix_str, data[i], name, data[i + 1]);
    }

    return 0;
}

static s32 hibmcge_irq_stats_dump(struct hbg_hw_message *msg, u32 mac_id)
{
    return hibmcge_u64_stats_dump(msg, mac_id, "irq", g_hbg_irq_list, ARRAY_SIZE(g_hbg_irq_list));
}

static s32 hibmcge_stats_dump(struct hbg_hw_message *msg, u32 mac_id)
{
    return hibmcge_u64_stats_dump(msg, mac_id, "stats", g_hbg_stats_list, ARRAY_SIZE(g_hbg_stats_list));
}

static s32 hibmcge_link_status_dump(struct hbg_hw_message *msg, u32 mac_id)
{
    if (msg->data_num != 2) { /* 只有2个状态 */
        return -EINVAL;
    }

    KBOX_LOG(KBOX_DUMP, "(mac%u) PHY link status: %u", mac_id, msg->data[0]);
    KBOX_LOG(KBOX_DUMP, "(mac%u) MAC link status: %u", mac_id, msg->data[1]);

    return 0;
}

static void hibmcge_msg_data_dump(struct hbg_hw_message *msg, u32 mac_id)
{
    u32 i;

    for (i = 0; i < msg->data_num; i++) {
        KBOX_LOG(KBOX_DUMP, "opcode: %u, index: %u, value: %u", msg->opcode, i, msg->data[i]);
    }
}

static s32 hibmcge_msg_handle(struct hbg_hw_message *msg, u32 mac_id)
{
    switch (msg->opcode) {
        case HBG_PUSH_CMD_IRQ:
            return hibmcge_irq_stats_dump(msg, mac_id);
        case HBG_PUSH_CMD_STATS:
            return hibmcge_stats_dump(msg, mac_id);
        case HBG_PUSH_CMD_LINK:
            return hibmcge_link_status_dump(msg, mac_id);
        default:
            LOG(LOG_ERROR, "unsupport opcode(%u)", msg->opcode);
            hibmcge_msg_data_dump(msg, mac_id);
            return -ENOTSUPP;
    }

    return 0;
}

static void hibmcge_dump(void __iomem *base, u32 mac_id)
{
#define HBG_HW_PUSH_WAIT_TIMEOUT_US     (2 * 1000 * 1000)
#define HBG_HW_PUSH_WAIT_INTERVAL_US    (1 * 1000)

    struct hbg_hw_message msg = {0};
    u32 msg_count = 0;
    u32 timeout = 0;
    u32 header;
    s32 ret;
    u32 i;

    if (readl(base + HBG_REG_VALID_ADDR) == 0) {
        return;
    }

    /* 请求dfx信息 */
    writel(1, base + HBG_REG_PUSH_REQ_ADDR);

    do {
        /* 检查是否有新消息 */
        header = readl(base + HBG_REG_MSG_HEADER_ADDR);
        if (FIELD_GET(HBG_REG_MSG_HEADER_STATUS_M, header) == 0) {
            timeout += HBG_HW_PUSH_WAIT_INTERVAL_US;
            usleep_range(HBG_HW_PUSH_WAIT_INTERVAL_US, HBG_HW_PUSH_WAIT_INTERVAL_US);
            continue;
        }

        msg_count++;
        if (msg_count >= HBG_MSG_MAX_COUNT) {
            LOG(LOG_ERROR, "too many messages(%u), mac_id: %u", msg_count, mac_id);
            break;
        }

        /* 读取消息内容 */
        ret = -ENOSPC;
        msg.opcode = FIELD_GET(HBG_REG_MSG_HEADER_OPCODE_M, header);
        msg.data_num = FIELD_GET(HBG_REG_MSG_HEADER_DATA_NUM_M, header);
        if (msg.data_num <= HBG_MSG_DATA_MAX_NUM && msg.data_num != 0) {
            for (i = 0; i < msg.data_num; i++) {
                msg.data[i] = readl(base + HBG_REG_MSG_DATA_BASE_ADDR + i * HOST_GMAC_REG_OFFSET);
            }

            /* dump 消息内容 */
            ret = hibmcge_msg_handle(&msg, mac_id);
            if (ret) {
                LOG(LOG_ERROR, "failed to dump hibmcge dfx info, opcode: %u", msg.opcode);
            }
        }
        hbg_field_modify(header, HBG_REG_MSG_HEADER_RESP_CODE_M, (u32)-ret);

        /* 消息处理完毕, 清空状态位 */
        hbg_field_modify(header, HBG_REG_MSG_HEADER_STATUS_M, 0);
        writel(header, base + HBG_REG_MSG_HEADER_ADDR);

        /* 当前消息处理完毕, 重置超时时间, 继续处理下一个消息 */
        timeout = 0;
    } while (timeout < HBG_HW_PUSH_WAIT_TIMEOUT_US && readl(base + HBG_REG_PUSH_REQ_ADDR));

    writel(0, base + HBG_REG_PUSH_REQ_ADDR);
    if (timeout >= HBG_HW_PUSH_WAIT_TIMEOUT_US || msg_count >= HBG_MSG_MAX_COUNT) {
        LOG(LOG_ERROR, "failed to get hibmcge dfx info.");
    }
}

static void hibmcge_ecc_stats_dump(void)
{
    u32 i;

    for (i = 0; i < ARRAY_SIZE(g_hbg_ecc_info); i++) {
        KBOX_LOG(KBOX_DUMP, "%s: %lu", g_hbg_ecc_info[i].ecc_err_name, g_hbg_ecc_info[i].count);
    }
}

void host_gmac_dump(struct scene_mgmt_priv *priv)
{
    if (!scene_mgmt_get_host0_reset_done()) {
        return;
    }

    g_dfx_priv.gmac2_base = ioremap(HOST_GMAC_2_REG_BASE, HOST_GMAC_REG_SIZE);
    if (!g_dfx_priv.gmac2_base) {
        LOG(LOG_ERROR, "failed to ioremap gmac2 base");
    }

    g_dfx_priv.gmac3_base = ioremap(HOST_GMAC_3_REG_BASE, HOST_GMAC_REG_SIZE);
    if (!g_dfx_priv.gmac3_base) {
        LOG(LOG_ERROR, "failed to ioremap gmac3 base");
    }

    if (g_dfx_priv.gmac2_base) {
        hibmcge_dump(g_dfx_priv.gmac2_base, 2); /* mac2 */
    }

    if (g_dfx_priv.gmac3_base) {
        hibmcge_dump(g_dfx_priv.gmac3_base, 3); /* mac3 */
    }

    if (g_dfx_priv.gmac2_base) {
        iounmap(g_dfx_priv.gmac2_base);
        g_dfx_priv.gmac2_base = NULL;
    }

    if (g_dfx_priv.gmac3_base) {
        iounmap(g_dfx_priv.gmac3_base);
        g_dfx_priv.gmac3_base = NULL;
    }

    hibmcge_ecc_stats_dump();
}

void host_gmac_ecc_irq_enable(bool enabled)
{
    u32 enabled_bit = enabled ? HOST_GMAC_ECC_INTR_ENABLE_BIT_MAP : 0;

    host_subsys_reg_write(HOST_SUB_CSR_HOST_ECC_INT_EN_OFFSET_ADDR, enabled_bit);
}

irqreturn_t host_gmac_ecc_irq_handle(s32 irq, void *data)
{
    unsigned long ecc_state = 0;
    u32 i;

    host_gmac_ecc_irq_enable(false);
    host_subsys_reg_read(HOST_SUB_CSR_HOST_GMAC_MEM_ECC_OFFSET_ADDR, (u32 *)(uintptr_t)&ecc_state);
    LOG(LOG_PRINT, "ecc err state: %#x", ecc_state);
    for (i = 0; i < ARRAY_SIZE(g_hbg_ecc_info); i++) {
        if (test_bit(g_hbg_ecc_info[i].bit_index, &ecc_state) == 0) {
            continue;
        }

        g_hbg_ecc_info[i].count++;
    }

    /* 写1表示清空ecc错误, 否则会持续报中断 */
    host_subsys_reg_write(HOST_SUB_CSR_HOST_GMAC_MEM_ECC_OFFSET_ADDR, ecc_state);
    host_gmac_ecc_irq_enable(true);
    return IRQ_HANDLED;
}
