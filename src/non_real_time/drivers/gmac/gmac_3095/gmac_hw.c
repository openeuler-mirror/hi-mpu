// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gamc hw configuration
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/rtnetlink.h>

#include "comm_knl_api.h"
#include "gmac_c_union_define.h"
#include "gmac_csr_addr_define.h"
#include "host_sub_csr_addr_define.h"
#include "host_subsys.h"
#include "hp_sub_csr_addr_define.h"
#include "hp_sub_c_union_define.h"
#include "hp_subsys.h"
#include "pcu_csr_addr_define.h"
#include "pcu_c_union_define.h"
#include "scene_mgmt_usr_api.h"
#include "usr_data.h"
#include "gmac_hw.h"

static const u8 g_hw_loop_packet[GMAC_LOOP_DATA_SIZE] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x0d, 0x88, 0xf8, 0x10, 0xba, 0xff, 0xff,
    0x01, 0x65, 0x74, 0x50, 0x6f, 0x72, 0x74, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x50, 0x61, 0x63,
    0x02, 0x65, 0x74, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x03, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x04, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x3e, 0x03, 0x02, 0xfa, 0xff, 0xff, 0xff, 0xff,
    0x05, 0x65, 0x74, 0x50, 0x6f, 0x72, 0x74, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x50, 0x61, 0x63,
    0x06, 0x65, 0x74, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x07, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x08, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x3e, 0x03, 0x02, 0xfa, 0xff, 0xff, 0xff, 0xff,
    0x09, 0x65, 0x74, 0x50, 0x6f, 0x72, 0x74, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x50, 0x61, 0x63,
    0x0a, 0x65, 0x74, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x0b, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x0c, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x3e, 0x03, 0x02, 0xfa, 0xff, 0xff, 0xff, 0xff,
    0x0d, 0x65, 0x74, 0x50, 0x6f, 0x72, 0x74, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x50, 0x61, 0x63,
    0x0e, 0x65, 0x74, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55,
    0x0f, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55, 0xaa, 0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0x55
};

void gmac_hw_rx_enable(unsigned long ulBaseAddr, u32 ulEnValue)
{
    u_port_en unPortEn;

    GMAC_REG_READ((ulBaseAddr + GMAC_CSR_PORT_EN_OFFSET_ADDR), unPortEn.val);
    unPortEn.bits.rx_en = ulEnValue;
    GMAC_REG_WRITE((ulBaseAddr + GMAC_CSR_PORT_EN_OFFSET_ADDR), unPortEn.val);

    return;
}

void gmac_hw_tx_enable(unsigned long ulBaseAddr, u32 ulEnValue)
{
    u_port_en unPortEn;

    /* read the RX channel configuration register to get current status */
    GMAC_REG_READ((ulBaseAddr + GMAC_CSR_PORT_EN_OFFSET_ADDR), unPortEn.val);
    unPortEn.bits.tx_en = ulEnValue;
    GMAC_REG_WRITE((ulBaseAddr + GMAC_CSR_PORT_EN_OFFSET_ADDR), unPortEn.val);

    return;
}

static s32 gmac_hw_reset_as_bitmap(u32 mac_num, u32 reset_bit_map)
{
#define GMAC_HP_ETH0_RESET_M        GEN_MASK(6, 0)
#define GMAC_HP_ETH1_RESET_M        GEN_MASK(13, 7)
#define GMAC_HP_ETH2_RESET_M        GEN_MASK(20, 14)
#define GMAC_HP_ETH3_RESET_M        GEN_MASK(27, 21)
#define GMAC_HOST_ETH4_RESET_M      GEN_MASK(23, 17)
#define GMAC_HOST_ETH5_RESET_M      GEN_MASK(30, 24)

    bool is_host_ge = gmac_is_host_port(mac_num);
    GMAC_HW_REG_WRITE reg_write;
    u32 srst_req_reg_addr;
    u32 srst_dis_reg_addr;
    u32 reset_bit;

    switch (mac_num) {
        case ETH0:
            reset_bit = FIELD_PREP(GMAC_HP_ETH0_RESET_M, reset_bit_map);
            break;
        case ETH1:
            reset_bit = FIELD_PREP(GMAC_HP_ETH1_RESET_M, reset_bit_map);
            break;
        case ETH2:
            reset_bit = FIELD_PREP(GMAC_HP_ETH2_RESET_M, reset_bit_map);
            break;
        case ETH3:
            reset_bit = FIELD_PREP(GMAC_HP_ETH3_RESET_M, reset_bit_map);
            break;
        case ETH4:
            reset_bit = FIELD_PREP(GMAC_HOST_ETH4_RESET_M, reset_bit_map);
            break;
        case ETH5:
            reset_bit = FIELD_PREP(GMAC_HOST_ETH5_RESET_M, reset_bit_map);
            break;
        default:
            return -EINVAL;
    }

    if (is_host_ge) {
        reg_write = host_subsys_reg_write;
        srst_req_reg_addr = HOST_SUB_CSR_HOST_SRST_REQ0_OFFSET_ADDR;
        srst_dis_reg_addr = HOST_SUB_CSR_HOST_SRST_DIS0_OFFSET_ADDR;
    } else {
        reg_write = hp_subsys_reg_write;
        srst_req_reg_addr = HP_SUB_CSR_HP_SRST_REQ1_OFFSET_ADDR;
        srst_dis_reg_addr = HP_SUB_CSR_HP_SRST_DIS1_OFFSET_ADDR;
    }

    reg_write(srst_req_reg_addr, reset_bit);
    mdelay(20); /* delay 20ms */
    reg_write(srst_dis_reg_addr, reset_bit);
    return 0;
}

s32 gmac_hw_core_reset(u32 mac_num)
{
#define GMAC_HP_CORE_RESET_BIT_MAP  0x25
#define GMAC_HOST_CORE_RESET_BIT_MAP  0x65

    if (gmac_is_host_port(mac_num)) {
        return gmac_hw_reset_as_bitmap(mac_num, GMAC_HOST_CORE_RESET_BIT_MAP);
    }

    return gmac_hw_reset_as_bitmap(mac_num, GMAC_HP_CORE_RESET_BIT_MAP);
}

void gmac_hw_ptp_reset(unsigned long base_addr)
{
#define GMAC_HP_PTP_RESET_BIT       BIT(29)
#define GMAC_HOST_PTP_RESET_BIT     BIT(31)

    static u8 init_flag = 0;
    u32 bit_map;

    if (init_flag) {
        return;
    }

    init_flag = 0x1;

    /* Resetting the PTP */
    bit_map = FIELD_PREP(GMAC_HP_PTP_RESET_BIT, 0x1);
    hp_subsys_reg_write(HP_SUB_CSR_HP_SRST_REQ1_OFFSET_ADDR, bit_map);

    mdelay(20); /* delay 20ms */

    /* 解复位ptp */
    hp_subsys_reg_write(HP_SUB_CSR_HP_SRST_DIS1_OFFSET_ADDR, bit_map);

    if (!scene_mgmt_is_ic_scenario()) {
        return;
    }

    bit_map = FIELD_PREP(GMAC_HOST_PTP_RESET_BIT, 0x1);
    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_REQ0_OFFSET_ADDR, bit_map);

    mdelay(20); /* delay 20ms */

    /* 解复位ptp */
    host_subsys_reg_write(HOST_SUB_CSR_HOST_SRST_DIS0_OFFSET_ADDR, bit_map);

    return;
}

void gmac_hw_clock_enable(u32 mac_num)
{
    bool is_host_ge = gmac_is_host_port(mac_num);
    GMAC_HW_REG_WRITE reg_write;
    GMAC_HW_REG_READ reg_read;
    u_hp_clk_cfg hp_clk_cfg = {};
    u_hp_clk_enb hp_clk_enb = {};
    u32 clk_en_reg_addr;
    u32 clk_cfg_reg_addr;

    if (is_host_ge) {
        reg_read = host_subsys_reg_read;
        reg_write = host_subsys_reg_write;
        clk_en_reg_addr = HOST_SUB_CSR_HOST_CLK_ENB_OFFSET_ADDR;
        clk_cfg_reg_addr = HOST_SUB_CSR_HOST_CLK_ST_OFFSET_ADDR;
    } else {
        reg_read = hp_subsys_reg_read;
        reg_write = hp_subsys_reg_write;
        clk_en_reg_addr = HP_SUB_CSR_HP_CLK_ENB_OFFSET_ADDR;
        clk_cfg_reg_addr = HP_SUB_CSR_HP_CLK_CFG_OFFSET_ADDR;
    }

/* host ge 和 bmc ge的时钟门控寄存器定义基本一致，因此复用bmc ge的配置
 * 其中ETH4与ETH2同，ETH5与ETH3同。
 */
    reg_read(clk_en_reg_addr, &hp_clk_enb.val);
    reg_read(clk_cfg_reg_addr, &hp_clk_cfg.val);
    if (hp_clk_cfg.bits.ptp_clk_cfg == DISABLE) {
        hp_clk_enb.bits.ptp_clk_en = ENABLE;
    }

    switch (mac_num) {
        case ETH0:
            hp_clk_enb.bits.gmac0_sysclk_en = ENABLE;
            hp_clk_enb.bits.gmac0_macclk_en = ENABLE;
            break;
        case ETH1:
            hp_clk_enb.bits.gmac1_sysclk_en = ENABLE;
            hp_clk_enb.bits.gmac1_macclk_en = ENABLE;
            break;
        case ETH2:
        case ETH4:
            hp_clk_enb.bits.gmac2_sysclk_en = ENABLE;
            hp_clk_enb.bits.gmac2_macclk_en = ENABLE;
            break;
        case ETH3:
        case ETH5:
            hp_clk_enb.bits.gmac3_sysclk_en = ENABLE;
            hp_clk_enb.bits.gmac3_macclk_en = ENABLE;
            break;
        default:
            return;
    }

    reg_write(clk_en_reg_addr, hp_clk_enb.val);

    return;
}

s32 gmac_hw_reset(unsigned long base_addr, u32 mac_num)
{
#define GMAC_RESET_RMII_BIT_MAP  0x3d
#define GMAC_RESET_SGMII_BIT_MAP  0x7d

    u_bus_rst_en bus_rst_en;

    /* Resetting pcu */
    GMAC_REG_READ((base_addr + PCU_CSR_BUS_RST_EN_OFFSET_ADDR), bus_rst_en.val);
    bus_rst_en.bits.bus_rst_en = 0x1;
    GMAC_REG_WRITE((base_addr + PCU_CSR_BUS_RST_EN_OFFSET_ADDR), bus_rst_en.val);

    if (gmac_is_sgmii_port(mac_num)) {
        return gmac_hw_reset_as_bitmap(mac_num, GMAC_RESET_SGMII_BIT_MAP);
    }

    return gmac_hw_reset_as_bitmap(mac_num, GMAC_RESET_RMII_BIT_MAP);
}

static s32 gmac_hw_set_poe_close(const struct net_device *dev)
{
    unsigned long base_addr;
    u_we_addr work_entry;

    if (dev == NULL) {
        LOG(LOG_ERROR, "dev == NULL");
        return -EINVAL;
    }

    base_addr = dev->base_addr;

    GMAC_REG_READ((base_addr + PCU_CSR_WE_ADDR_OFFSET_ADDR), work_entry.val);
    work_entry.bits.cf_we_enable = 0;
    GMAC_REG_WRITE((base_addr + PCU_CSR_WE_ADDR_OFFSET_ADDR), work_entry.val);

    return GMAC_OK;
}

s32 gmac_hw_set_bmu_close(const struct net_device *dev)
{
    unsigned long base_addr;
    u_rx_ctrl rx_ctrl;

    if (dev == NULL) {
        LOG(LOG_ERROR, "gmac set bmu close, but net_dev parm is NULL!");
        return -EINVAL;
    }

    base_addr = dev->base_addr;

    /* The debugging Ethernet port must be set to 1 to passively receive the bus write address. */
    GMAC_REG_READ((base_addr + PCU_CSR_RX_CTRL_OFFSET_ADDR), rx_ctrl.val);
    rx_ctrl.bits.cf_rx_get_addr_mode = 1;
    GMAC_REG_WRITE((base_addr + PCU_CSR_RX_CTRL_OFFSET_ADDR), rx_ctrl.val);

    return 0;
}

s32 gmac_hw_set_sgmii_an_enable(const struct net_device *dev)
{
    u32 value = 0;
    u32 times = 0;
    u_transmit_control tx_ctrl;
    unsigned long base_addr = dev->base_addr;

    GMAC_REG_WRITE(base_addr + GMAC_CSR_TX_LOCAL_PAGE_OFFSET_ADDR, 0x1);

    GMAC_REG_WRITE(base_addr + GMAC_CSR_SIXTEEN_BIT_CNTR_OFFSET_ADDR, 0x3F);

    GMAC_REG_WRITE(base_addr + GMAC_CSR_LD_LINK_COUNTER_OFFSET_ADDR, 0x2);

    GMAC_REG_READ(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);
    tx_ctrl.bits.an_enable = 1;
    GMAC_REG_WRITE(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);

    do {
            GMAC_REG_READ(base_addr + GMAC_CSR_AN_NEG_STATE_OFFSET_ADDR, value);

            if (times >= 200) { /* Up to 200 cycles */
                return -ETIMEDOUT;
            }

            mdelay(5); /* delay 5ms */
            times++;
    } while ((value & BIT(21)) == 0); /* auto-negotiation status(bit21) */

    return 0;
}

s32 gmac_hw_set_port_mode(const struct net_device *dev, u32 speed, u32 duplex)
{
    s32 ret;
    u_port_mode port_mode;
    unsigned long base_addr = dev->base_addr;
    u_mode_change_en mode_change_en;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    unsigned long flags;

    /* 判断参数的有效性 */
    if (speed > MAC_1000M_SGMII) {
        LOG(LOG_ERROR, "the value of speed(%u) is invalid", speed);
        return -EINVAL;
    }

    if (duplex > GMAC_DUPLEX_FULL) {
        LOG(LOG_ERROR, "the value of duplex is invalid");
        return -EINVAL;
    }

    gmac_hw_rx_enable(base_addr, 0);
    gmac_hw_tx_enable(base_addr, 0);

    /* Set the working mode of the port, duplex or half-duplex. */
    GMAC_REG_READ((base_addr + GMAC_CSR_DUPLEX_TYPE_OFFSET_ADDR), port_mode.val);
    port_mode.bits.port_mode = duplex;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_DUPLEX_TYPE_OFFSET_ADDR), port_mode.val);

    /* Set the speed. */
    GMAC_REG_READ((base_addr + GMAC_CSR_PORT_MODE_OFFSET_ADDR), port_mode.val);
    port_mode.bits.port_mode = speed;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_PORT_MODE_OFFSET_ADDR), port_mode.val);

    GMAC_REG_READ((base_addr + GMAC_CSR_MODE_CHANGE_EN_OFFSET_ADDR), mode_change_en.val);
    mode_change_en.bits.mode_change_en = 1;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_MODE_CHANGE_EN_OFFSET_ADDR), mode_change_en.val);

    spin_lock_irqsave(&gmac_priv->mac_lock, flags);
    /* 配置mac_core复位 */
    ret = gmac_hw_core_reset(gmac_priv->id);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) set port mode, reset gmac core failed!, ret = %d", gmac_priv->id, ret);
        spin_unlock_irqrestore(&gmac_priv->mac_lock, flags);
        return -EFAULT;
    }
    spin_unlock_irqrestore(&gmac_priv->mac_lock, flags);

    return GMAC_OK;
}

s32 gmac_hw_set_pkt_store_format(unsigned long base_addr, const GMAC_PKT_STORE_CTRL_CFG_S *pkt_store_ctrl,
                                 unsigned int id)
{
    u_rx_ctrl rx_ctrl;

    if (pkt_store_ctrl == NULL) {
        LOG(LOG_ERROR, "rx ctrl parameter is NULL!");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + PCU_CSR_RX_CTRL_OFFSET_ADDR), rx_ctrl.val);

    rx_ctrl.bits.cf_rxbuf_1st_skip_size = pkt_store_ctrl->cf_buf_1st_skip1;
    rx_ctrl.bits.cf_rxbuf_no_1st_skip_size = pkt_store_ctrl->cf_buf_n1st_skip;
    rx_ctrl.bits.cf_rx_align_num = pkt_store_ctrl->cf_rx_align_num;
    rx_ctrl.bits.cf_addr_mode = 0;
    /* The lower 3 bits indicate cf_cache_line_l. */
    rx_ctrl.bits.cf_cache_line_h = (pkt_store_ctrl->cf_cache_line) >> 3;
    rx_ctrl.bits.cf_cache_line_l = (pkt_store_ctrl->cf_cache_line) & 0x7;
    rx_ctrl.bits.cf_rxbuf_1st_skip_size2 = pkt_store_ctrl->cf_rxbuf_1st_skip_size2;
    rx_ctrl.bits.cf_port_num = id;

    GMAC_REG_WRITE((base_addr + PCU_CSR_RX_CTRL_OFFSET_ADDR), rx_ctrl.val);

    return 0;
}

s32 gmac_hw_set_pkt_input_parse_mode(unsigned long base_addr, const GMAC_RX_PKT_MODE_CFG_S *rx_pkt_mode)
{
    u_rx_pkt_mode rx_mode;
    u_mac_skip_len mac_skip_len;

    if (rx_pkt_mode == NULL) {
        LOG(LOG_ERROR, "packet mode parameter NULL!");
        return -EINVAL;
    }

    /* To set the packet input mode */
    GMAC_REG_READ((base_addr + PCU_CSR_RX_PKT_MODE_OFFSET_ADDR), rx_mode.val);
    rx_mode.bits.cf_instr_head_mode = rx_pkt_mode->cf_instr_head_mode;
    rx_mode.bits.cf_skip_len = rx_pkt_mode->cf_skip_len;
    rx_mode.bits.cf_parse_mode = rx_pkt_mode->cf_parse_mode;
    rx_mode.bits.cf_gen_id = 0;
    GMAC_REG_WRITE((base_addr + PCU_CSR_RX_PKT_MODE_OFFSET_ADDR), rx_mode.val);

    GMAC_REG_READ((base_addr + GMAC_CSR_MAC_SKIP_LEN_OFFSET_ADDR), mac_skip_len.val);
    mac_skip_len.bits.mac_skip_len = rx_pkt_mode->mac_skip_len;
    mac_skip_len.bits.mac_skip_crc = 1;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_MAC_SKIP_LEN_OFFSET_ADDR), mac_skip_len.val);

    return 0;
}

void gmac_hw_set_bus_ctrl(unsigned long base_addr, u32 value)
{
    u_bus_ctrl bus_ctrl;

    /* In this module, the system is set to big endian, the control word is big endian, and the data is big endian. */
    GMAC_REG_READ((base_addr + PCU_CSR_BUS_CTRL_OFFSET_ADDR), bus_ctrl.val);
    bus_ctrl.bits.cf_endian = value;
    GMAC_REG_WRITE((base_addr + PCU_CSR_BUS_CTRL_OFFSET_ADDR), bus_ctrl.val);

    return;
}

s32 gmac_hw_set_rx_max_frame_len(unsigned long base_addr, u32 frame_len)
{
    u_max_frame_len rx_max_frame_len;

    if (frame_len > 0xFFFF) {
        LOG(LOG_ERROR, "the value of frame_len is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + PCU_CSR_MAX_FRAME_LEN_OFFSET_ADDR), rx_max_frame_len.val);
    /* Lower 2 bits must be 0 as nManger says */
    rx_max_frame_len.bits.max_frame_len = (frame_len & 0xFFFC);
    GMAC_REG_WRITE((base_addr + PCU_CSR_MAX_FRAME_LEN_OFFSET_ADDR), rx_max_frame_len.val);

    return GMAC_OK;
}

s32 gmac_hw_set_max_frame_len(unsigned long base_addr, u32 max_frame_len)
{
    /* burst_len BIT(29) set to 1 can improve the TX performance.
	 * But packet drop occurs when frame size > 2028.
	 * So, BIT(29) reset to 0 when frame size > 2028.
	 */
    u32 burst_len_bit = (max_frame_len > GMAC_BURST_LEN_RESET_FRAME_SIZE) ? 0 : 1 ;
    u_max_frm_size max_frame_size;
    u32 burst_len;

    if (max_frame_len > 0x3FFF) {
        LOG(LOG_ERROR, "the value of max_frame_len is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + PCU_CSR_BRUST_LENGTH_ADDR), burst_len);
    burst_len = FIELD_PREP(GMAC_REG_BRUST_LENGTH_B, burst_len_bit);
    GMAC_REG_WRITE((base_addr + PCU_CSR_BRUST_LENGTH_ADDR), burst_len);

    /* As nManger says, frame size + 4 is the maximum length for VLAN */
    GMAC_REG_READ((base_addr + GMAC_CSR_MAX_FRM_SIZE_OFFSET_ADDR), max_frame_size.val);
    max_frame_size.bits.max_frm_size = max_frame_len;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_MAX_FRM_SIZE_OFFSET_ADDR), max_frame_size.val);

    return GMAC_OK;
}

u32 gmac_hw_get_max_frame_len(unsigned long base_addr)
{
    u_max_frm_size max_frame_size;

    GMAC_REG_READ((base_addr + GMAC_CSR_MAX_FRM_SIZE_OFFSET_ADDR), max_frame_size.val);
    return max_frame_size.val;
}

s32 gmac_hw_set_short_frame_len(unsigned long base_addr, u32 min_frame_len)
{
    u_short_runts_thr short_frame_thr;

    if ((min_frame_len == 0) || (min_frame_len > 0x1F)) {
        LOG(LOG_ERROR, "the value of min_frame_len is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + GMAC_CSR_SHORT_RUNTS_THR_OFFSET_ADDR), short_frame_thr.val);
    short_frame_thr.bits.short_runts_thr = min_frame_len;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_SHORT_RUNTS_THR_OFFSET_ADDR), short_frame_thr.val);

    return GMAC_OK;
}

s32 gmac_hw_set_tx_add_crc(unsigned long base_addr, u32 crc_en)
{
    u_transmit_control tran_ctrl;

    if (crc_en > 1) {
        LOG(LOG_ERROR, "the value of ulCrcEn is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR), tran_ctrl.val);
    tran_ctrl.bits.crc_add = crc_en;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR), tran_ctrl.val);

    return GMAC_OK;
}

s32 gmac_hw_set_rx_strip_crc(unsigned long base_addr, u32 crc_en)
{
    u_cf_crc_strip rx_crc_strip;

    if (crc_en > 1) {
        LOG(LOG_ERROR, "the value of ulCrcEn is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + GMAC_CSR_CF_CRC_STRIP_OFFSET_ADDR), rx_crc_strip.val);
    rx_crc_strip.bits.cf_crc_strip = crc_en;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_CF_CRC_STRIP_OFFSET_ADDR), rx_crc_strip.val);

    return GMAC_OK;
}

s32 gmac_hw_set_rx_strip_pad(unsigned long base_addr, u32 en)
{
    u_recv_control recv_ctrl;

    if (en > 1) {
        LOG(LOG_ERROR, "the value of ulCrcEn is invalid");
        return -EINVAL;
    }

    /* RX PAD stripping enable */
    GMAC_REG_READ((base_addr + GMAC_CSR_RECV_CONTROL_OFFSET_ADDR), recv_ctrl.val);
    recv_ctrl.bits.strip_pad_en = en;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_RECV_CONTROL_OFFSET_ADDR), recv_ctrl.val);

    return GMAC_OK;
}

s32 gmac_hw_set_rx_short_frame_recv(unsigned long base_addr, u32 en)
{
    u_recv_control recv_ctrl;

    if (en > 1) {
        LOG(LOG_ERROR, "the value of en is invalid");
        return -EINVAL;
    }

    GMAC_REG_READ((base_addr + GMAC_CSR_RECV_CONTROL_OFFSET_ADDR), recv_ctrl.val);
    recv_ctrl.bits.runt_pkt_en = en;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_RECV_CONTROL_OFFSET_ADDR), recv_ctrl.val);

    return GMAC_OK;
}

static s32 gmac_hw_set_tx_pad_add(unsigned long base_addr, u32 en_value)
{
    u_transmit_control tx_ctrl;
    u32 cmp;

    if (en_value > 1) {
        LOG(LOG_ERROR, "the value of ulEnValue is invalid");
        return -EINVAL;
    }

    /* Transparent transmission of ultra-short frames */
    GMAC_REG_READ((base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR), tx_ctrl.val);
    tx_ctrl.bits.pad_enable = en_value;
    GMAC_REG_WRITE((base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR), tx_ctrl.val);

    GMAC_REG_READ((base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR), cmp);
    if (cmp != tx_ctrl.val) {
        LOG(LOG_ERROR, "cmp != en_value.val");
        return -EIO;
    }

    return GMAC_OK;
}

void gmac_hw_enable_interrupt(u32 mac_num, unsigned long ulBaseAddr)
{
    u_cf_intrpt_msk unIntMsk;

    GMAC_REG_READ((ulBaseAddr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), unIntMsk.val);

    unIntMsk.bits.cf_we_err_int_msk = ENABLE;
    unIntMsk.bits.cf_rbreq_err_int_msk = ENABLE;
    unIntMsk.bits.cf_mac_ff_err_int_msk = ENABLE;
    unIntMsk.bits.cf_rx_ahb_err_int_msk = ENABLE;
    unIntMsk.bits.cf_pkg_intrpt_msk = ENABLE;
    /* The receive packet loss interrupt should be disabled only when the test is performed. */
    unIntMsk.bits.cf_rx_drop_int_msk = DISABLE;
    /* The TX packet loss interrupt should be disabled only when the test is performed. */
    unIntMsk.bits.cf_tx_drop_int_msk = ENABLE;
    unIntMsk.bits.cf_txcfg_avl_msk = ENABLE;
    unIntMsk.bits.cf_rel_buf_msk = ENABLE;
    unIntMsk.bits.cf_buf_avl_msk = DISABLE;
    unIntMsk.bits.cf_tx_ahb_err_int_msk = ENABLE;
    unIntMsk.bits.reserved_0 = DISABLE;
    unIntMsk.bits.cf_sram_parity_err_int_msk = DISABLE;

    if ((mac_num == ETH0) || (mac_num == ETH1)) {
        unIntMsk.bits.cf_intrpt_pkt = 0xf;
        unIntMsk.bits.cf_intrpt_time = 0x1;
    } else {
        unIntMsk.bits.cf_intrpt_pkt = 0x3F;
        unIntMsk.bits.cf_intrpt_time = 0x1;
    }

    GMAC_REG_WRITE((ulBaseAddr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), unIntMsk.val);

    /* Enable Tx Interrupt */
    if (gmac_is_sgmii_port(mac_num)) {
        GMAC_REG_WRITE((g_gmac_dev->mac_devs[mac_num]->base_addr + PCU_CSR_CF_IND_TXINT_MSK_OFFSET_ADDR), 1);
    }

    /* Enable Rx Interrupt */
    if (gmac_is_sgmii_port(mac_num)) {
        GMAC_REG_WRITE((g_gmac_dev->mac_devs[mac_num]->base_addr + PCU_CSR_CF_IND_RXINT_MSK_OFFSET_ADDR), 1);
    }

    return;
}

s32 gmac_hw_set_port_mode_all(const struct net_device *dev, gmac_private_s *gmac_priv, s32 lIndex)
{
    s32 ret;
    unsigned long base_addr = dev->base_addr;
    u_transmit_control tx_ctrl;

    if ((lIndex == ETH0) || (lIndex == ETH1)) {
        ret = gmac_hw_set_port_mode(dev, MAC_100M_MII, GMAC_DUPLEX_FULL);
        if (ret) {
            LOG(LOG_ERROR, "gmac_hw_set_port_mode fail");
            return ret;
        }
    } else {
        ret = gmac_hw_set_port_mode(dev, MAC_1000M_SGMII, GMAC_DUPLEX_FULL);
        if (ret) {
            LOG(LOG_ERROR, "gmac_hw_set_port_mode fail(eth%d)", lIndex);
            return ret;
        }

        if (gmac_priv->is_nophy_scene) {
            GMAC_REG_READ(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);
            tx_ctrl.bits.an_enable = 0;
            GMAC_REG_WRITE(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);
        } else {
            ret = gmac_hw_set_sgmii_an_enable(dev);
            if (ret) {
                LOG(LOG_WARN, "SGMII auto-negotiation not complete");
            }
        }
    }

    ret = gmac_hw_set_tx_pad_add(base_addr, 1);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_tx_pad_add fail");
        return ret;
    }

    ret = gmac_hw_set_bmu_close(dev);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_bmu_close failed");
        return ret;
    }

    ret = gmac_hw_set_poe_close(dev);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_poe_close failed");
        return ret;
    }

    return GMAC_OK;
}

s32 gmac_hw_set_autoneg(const struct net_device *net_dev, const ETH_DRV_AUTO_NEGO_SET *set)
{
    u_transmit_control unTranCtrl;

    if (set->phy_auto_nego_enable && !set->gmac_auto_nego_enable) {
        LOG(LOG_ERROR, "if phy_auto_nego_enable is 'enable', gmac_auto_nego_enable must be 'enable'");
        return -EINVAL;
    }
    GMAC_REG_READ(net_dev->base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, unTranCtrl.val);
    if (set->gmac_auto_nego_enable) {
        unTranCtrl.bits.an_enable = 1;
    } else {
        unTranCtrl.bits.an_enable = 0;
    }
    GMAC_REG_WRITE(net_dev->base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, unTranCtrl.val);

    return 0;
}

s32 gmac_hw_set_pause_en(const struct net_device *dev, u32 tx_en, u32 rx_en)
{
    u_pause_en pause_en;
    unsigned long base_addr = dev->base_addr;

    GMAC_REG_READ(base_addr + GMAC_CSR_PAUSE_EN_OFFSET_ADDR, pause_en.val);
    pause_en.bits.tx_fdfc = tx_en;
    pause_en.bits.rx_fdfc = rx_en;
    GMAC_REG_WRITE(base_addr + GMAC_CSR_PAUSE_EN_OFFSET_ADDR, pause_en.val);

    return 0;
}

s32 gmac_hw_get_pause_en(const struct net_device *dev, u32 *tx_en, u32 *rx_en)
{
    u_pause_en pause_en;
    unsigned long base_addr = dev->base_addr;

    GMAC_REG_READ(base_addr + GMAC_CSR_PAUSE_EN_OFFSET_ADDR, pause_en.val);
    *tx_en = pause_en.bits.tx_fdfc;
    *rx_en = pause_en.bits.rx_fdfc;

    return 0;
}

static dma_addr_t gmac_hw_get_ddr_extend_mac_haddr(u8 mode, u64 offset, u64 hi)
{
    dma_addr_t tx_mac_haddr;

    switch (mode) {
        case 0x1:
            tx_mac_haddr = offset << 28; /* need left shift 28 bits */
            break;
        case 0x2:
            tx_mac_haddr = hi << 32; /* need left shift 32 bits */
            break;
        default:
            tx_mac_haddr = 0;
            break;
    }

    return tx_mac_haddr;
}

static dma_addr_t gmac_hw_get_tx_ddr_extend_mac_haddr(u_hp_mac_haddr_extend *extend)
{
    return gmac_hw_get_ddr_extend_mac_haddr(extend->bits_1712.m1_addr_remap_mode,
                                            extend->bits_1712.m1_haddr_offset,
                                            extend->bits_1712.m1_haddr_hi);
}

u32 gmac_hw_get_tx_ddr_relative_addr(u32 gmac_id, dma_addr_t phy_addr)
{
    bool is_host_ge = gmac_is_host_port(gmac_id);
    u_hp_mac_haddr_extend hp_mac_haddr_extend = {};
    dma_addr_t tx_mac_haddr;
    dma_addr_t relative_addr;

    if (is_host_ge) {
        host_subsys_reg_read((HOST_SUB_CSR_HOST_MAC_HADDR_EXTEND_0_OFFSET_ADDR + (gmac_get_host_mac_id(gmac_id) * 0x4)),
                             &hp_mac_haddr_extend.val);
    } else {
        hp_subsys_reg_read((HP_SUB_CSR_HP_MAC_HADDR_EXTEND_0_OFFSET_ADDR + (gmac_id * 0x4)), &hp_mac_haddr_extend.val);
    }

    tx_mac_haddr = gmac_hw_get_tx_ddr_extend_mac_haddr(&hp_mac_haddr_extend);
    if (phy_addr < tx_mac_haddr) {
        LOG(LOG_ERROR, "gmac%u's HADDR_EXTEND(0x%x) is inval!", gmac_id, hp_mac_haddr_extend.val);
        return (u32)phy_addr;
    }

    relative_addr = phy_addr - tx_mac_haddr;
    if ((relative_addr >> 32) != 0) { // >> 32
        LOG(LOG_ERROR, "gmac%u's tx HP_MAC_HADDR_EXTEND(0x%x) is inval!", gmac_id, hp_mac_haddr_extend.val);
        return (u32)phy_addr;
    }

    return (u32)relative_addr;
}

static dma_addr_t gmac_hw_get_rx_ddr_extend_mac_haddr(u_hp_mac_haddr_extend *extend)
{
    return gmac_hw_get_ddr_extend_mac_haddr(extend->bits_1712.m0_addr_remap_mode,
                                            extend->bits_1712.m0_haddr_offset,
                                            extend->bits_1712.m0_haddr_hi);
}

u32 gmac_hw_get_rx_ddr_relative_addr(u32 gmac_id, dma_addr_t phy_addr)
{
    bool is_host_ge = gmac_is_host_port(gmac_id);
    u_hp_mac_haddr_extend hp_mac_haddr_extend = {};
    dma_addr_t rx_mac_haddr;
    dma_addr_t relative_addr;

    if (is_host_ge) {
        host_subsys_reg_read((HOST_SUB_CSR_HOST_MAC_HADDR_EXTEND_0_OFFSET_ADDR + (gmac_get_host_mac_id(gmac_id) * 0x4)),
                             &hp_mac_haddr_extend.val);
    } else {
        hp_subsys_reg_read((HP_SUB_CSR_HP_MAC_HADDR_EXTEND_0_OFFSET_ADDR + (gmac_id * 0x4)), &hp_mac_haddr_extend.val);
    }

    rx_mac_haddr = gmac_hw_get_rx_ddr_extend_mac_haddr(&hp_mac_haddr_extend);
    if (phy_addr < rx_mac_haddr) {
        LOG(LOG_ERROR, "gmac%u's HADDR_EXTEND(0x%x) is inval!", gmac_id, hp_mac_haddr_extend.val);
        return (u32)phy_addr;
    }

    relative_addr = phy_addr - rx_mac_haddr;
    if ((relative_addr >> 32) != 0) { // >> 32
        LOG(LOG_ERROR, "gmac%u's rx HP_MAC_HADDR_EXTEND(0x%x) is inval!", gmac_id, hp_mac_haddr_extend.val);
        return (u32)phy_addr;
    }

    return (u32)relative_addr;
}

s32 gmac_hw_haddr_extern_config(u32 mac_num)
{
    bool is_host_ge = gmac_is_host_port(mac_num);
    u_hp_mac_haddr_extend hp_mac_haddr_extend;

    hp_mac_haddr_extend.val = 0;
    hp_mac_haddr_extend.bits_1712.m0_haddr_offset = GMAC_RX_HADDR_OFFSET;
    hp_mac_haddr_extend.bits_1712.m0_addr_remap_mode = GMAC_RX_ADDR_REMAP_MODE;
    hp_mac_haddr_extend.bits_1712.m1_haddr_offset = GMAC_TX_HADDR_OFFSET;
    hp_mac_haddr_extend.bits_1712.m1_addr_remap_mode = GMAC_TX_ADDR_REMAP_MODE;

    if (is_host_ge) {
        mac_num = gmac_get_host_mac_id(mac_num);
        host_subsys_reg_write((HOST_SUB_CSR_HOST_MAC_HADDR_EXTEND_0_OFFSET_ADDR +
                              (mac_num * 0x4)), hp_mac_haddr_extend.val);
    } else {
        hp_subsys_reg_write((HP_SUB_CSR_HP_MAC_HADDR_EXTEND_0_OFFSET_ADDR + (mac_num * 0x4)),
                            hp_mac_haddr_extend.val);
    }

    return GMAC_OK;
}

void gmac_hw_txrx_fifo_thrsld_init(unsigned long base_addr)
{
    u_cf_tx_fifo_thrsld tx_fifo;
    u_cf_rx_fifo_thrsld rx_fifo;
    u_cf_cfg_fifo_thrsld cfg_thrsld;

    /* Configuring the TX BD Threshold */
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_CF_CFG_FIFO_THRSLD_OFFSET_ADDR), cfg_thrsld.val);
    cfg_thrsld.bits.cfg_tx_p_full_th = 0x1;
    GMAC_REG_WRITE((uintptr_t)(base_addr + PCU_CSR_CF_CFG_FIFO_THRSLD_OFFSET_ADDR), cfg_thrsld.val);

    /* Configuring the TX data threshold */
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_CF_TX_FIFO_THRSLD_OFFSET_ADDR), tx_fifo.val);
    tx_fifo.bits.cf_tx_p_empty_th = 0x1f0;
    tx_fifo.bits.cf_tx_p_full_th = 0x300;
    GMAC_REG_WRITE((uintptr_t)(base_addr + PCU_CSR_CF_TX_FIFO_THRSLD_OFFSET_ADDR), tx_fifo.val);

    /* Configuring the RX data threshold */
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_CF_RX_FIFO_THRSLD_OFFSET_ADDR), rx_fifo.val);
    rx_fifo.bits.cf_rx_p_empty_th = 0x80;
    rx_fifo.bits.cf_rx_p_full_th = 0x100;
    GMAC_REG_WRITE((uintptr_t)(base_addr + PCU_CSR_CF_RX_FIFO_THRSLD_OFFSET_ADDR), rx_fifo.val);

    return;
}

void gmac_hw_tx_flow_ctrl_config(unsigned long base_addr)
{
    u_fc_tx_timer tx_timer;
    u_pause_thr pause_thr;

    /* Configuring the Send Flow Control Time Parameters */
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_FC_TX_TIMER_OFFSET_ADDR), tx_timer.val);
    tx_timer.bits.fc_tx_timer = 0xFFFF;
    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_FC_TX_TIMER_OFFSET_ADDR), tx_timer.val);

    /* Configuring the TX Flow Control Interval */
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_PAUSE_THR_OFFSET_ADDR), pause_thr.val);
    pause_thr.bits.pause_thr = 0x7FF;
    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_PAUSE_THR_OFFSET_ADDR), pause_thr.val);

    return;
}

static void gmac_hw_mac_lb_en(const struct net_device *dev, u32 value_enable)
{
    u_line_loop_back loopback;
    u_loop_reg loopreg;
    unsigned long ulBaseAddr = dev->base_addr;

    /* Disable line loopback. */
    GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);
    loopback.bits.line_loop_back = 0;
    GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);

    /* Enable application loopback */
    GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
    loopreg.bits.cf2mi_lp_en = value_enable;
    GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
}

static s32 gmac_hw_mac_line_en(const struct net_device *dev, u32 value_enable)
{
    u_line_loop_back loopback;
    u_loop_reg loopreg;
    unsigned long ulBaseAddr = dev->base_addr;

    switch (value_enable) {
        case 0: /* 0: disabled */
            GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);
            loopback.bits.line_loop_back = 0;
            GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);

            GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
            loopreg.bits.cf_ext_drive_lp = 1;
            GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
            break;

        case 1: /* 1: enabled */
            GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);
            loopback.bits.line_loop_back = 1;
            GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LINE_LOOP_BACK_OFFSET_ADDR, loopback.val);

            GMAC_REG_READ(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
            loopreg.bits.cf_ext_drive_lp = 0;
            GMAC_REG_WRITE(ulBaseAddr + GMAC_CSR_LOOP_REG_OFFSET_ADDR, loopreg.val);
            break;

        default:
            LOG(LOG_ERROR, "ulEnValue is error!");
            return -EINVAL;
    }

    return GMAC_OK;
}

static u32 gmac_hw_get_h10_macro_type(u32 mac_num)
{
    switch (mac_num) {
        case ETH2:
            return SC_H10_MACRO_TYPE_BMC_GE0;
        case ETH3:
            return SC_H10_MACRO_TYPE_BMC_GE1;
        case ETH4:
            return SC_H10_MACRO_TYPE_P_GE0;
        case ETH5:
            return SC_H10_MACRO_TYPE_P_GE1;
        default:
            return SC_H10_MACRO_TYPE_INVALID;
    }
}

static s32 gmac_hw_serdes_lb_en(const struct net_device *dev, u32 value_enable)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    u32 h10_macro_type;
    s32 ret;

    h10_macro_type = gmac_hw_get_h10_macro_type(gmac_priv->id);

    ret = scene_mgmt_hilink_loopback_enable(h10_macro_type, !!value_enable);
    if (ret) {
        LOG(LOG_ERROR, "%u: set serdes loopback mode failed!", h10_macro_type);
    }

    return ret;
}

static s32 gmac_hw_set_lb_mode(const struct net_device *dev, u32 loop_value, LOOP_MODE_E loop_mode)
{
    s32 ret = 0;

    if ((loop_value != ENABLE) && (loop_value != DISABLE)) {
        LOG(LOG_ERROR, "the value of ulLoopEn is invalid!");
        return -EINVAL;
    }

    if (loop_mode == ETH_NO_LOOP) {
        LOG(LOG_ERROR, "the value of enLoopMode is ETH_NO_LOOP");
        return -EINVAL;
    }

    /* Set the loopback mode. */
    switch (loop_mode) {
        case ETH_MAC_SYS_LOOP:
            gmac_hw_mac_lb_en(dev, loop_value);
            break;
        case ETH_MAC_LINE_LOOP:
            (void)gmac_hw_mac_line_en(dev, loop_value);
            break;
        case ETH_SERDES_SYS_LOOP:
            ret = gmac_hw_serdes_lb_en(dev, loop_value);
            break;
        case ETH_SERDES_LINE_LOOP:
            break;
        default:
            LOG(LOG_ERROR, "the value of loop_mode is invalid");
            return -EINVAL;
    }

    return ret;
}

static s32 gmac_hw_debug_pkt_send(struct net_device *dev, const void *pkt, u32 len)
{
    struct sk_buff *skb = NULL;
    s32 ret;

    if ((len == 0) || (len > GMAC_MAX_PKT_LEN)) {
        LOG(LOG_ERROR, "The packet length is invalid!");
        return -EINVAL;
    }

    skb = dev_alloc_skb(RX_BUFFER_SIZE);
    if (skb == NULL) {
        LOG(LOG_ERROR, "PktSend dev_alloc_skb failed");
        return -ENOMEM;
    }

    (void)memset_s(skb->head, RX_BUFFER_SIZE, 0x0, RX_BUFFER_SIZE);
    ret = memcpy_s(skb->data, RX_BUFFER_SIZE, pkt, len);
    if (ret) {
        dev_kfree_skb_any(skb);
        return ret;
    }

    skb->len = len;

    ret = dev->netdev_ops->ndo_start_xmit(skb, dev);
    if (ret) {
        LOG(LOG_ERROR, "Send Packet fail with code %d!", ret);
        dev_kfree_skb_any(skb);
        return -EBUSY;
    }

    return GMAC_OK;
}

/*****************************************************************************
 函 数 名  : gmac_hw_lb_recv
 功能描述  : 循环测试时，报文接收处理函数
*****************************************************************************/
void gmac_hw_lb_recv(const struct net_device *dev, const struct sk_buff *pstSkbuff)
{
    s8 *data_buf = NULL;
    s8 *rx_descrip = NULL; /* MAC packet descriptor */
    u32 len;
    gmac_private_s *gmac_priv = NULL;

    if ((dev == NULL) ||  (pstSkbuff == NULL)) {
        return;
    }

    gmac_priv = (gmac_private_s *)netdev_priv(dev);
    rx_descrip = pstSkbuff->data;

    // << 8
    len = ((u8)rx_descrip[GMAC_DESC_PKT_LEN_HIGH] << 8) + rx_descrip[GMAC_DESC_PKT_LEN_LOW];
    data_buf = (s8 *)(pstSkbuff->data + (PACKET_HEAD_SIZE + NET_IP_ALIGN));
    if (len == GMAC_LOOP_DATA_SIZE) {
        if (memcmp((void *)data_buf, (void *)g_hw_loop_packet, GMAC_LOOP_DATA_SIZE) == 0) {
            gmac_priv->gmac_loop_cnt++;
        }
    }
}

static s32 gmac_hw_check_loop_mode_ok(u32 mode, u32 mac_num)
{
    if (mode == ETH_NO_LOOP) {
        LOG(LOG_ERROR, "the value of enLoopMode is GMAC_NO_LOOP");
        return -EINVAL;
    }

    if (mode >= ETH_UNKNOWN_LOOP_MODE) {
        LOG(LOG_ERROR, "the value of Loop Mode is invalid.");
        return -EINVAL;
    }

    /* SerDes is used only for sgmii. */
    if (((mode == ETH_SERDES_SYS_LOOP) || (mode == ETH_SERDES_LINE_LOOP)) &&
        !gmac_is_sgmii_port(mac_num)) {
        LOG(LOG_ERROR, "eth%u do not support ETH_SERDES_SYS_LOOP mode", mac_num);
        return -EINVAL;
    }

    return 0;
}

s32 gmac_hw_debug_lb_test(struct net_device *dev, u32 mode)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    LOOP_MODE_E loop_mode = mode;
    u32 index;
    s32 ret;

    ret = gmac_hw_check_loop_mode_ok(mode, gmac_priv->id);
    if (ret) {
        return ret;
    }

    /* 先设置相应的环回模式 */
    ret = gmac_hw_set_lb_mode(dev, ENABLE, loop_mode);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_lb_mode failed");
        return ret;
    }

    netif_testing_on(dev);
    gmac_priv->gmac_loop_cnt = 0;
    mdelay(1);

    for (index = 0; index < GMAC_LOOP_NUM; index++) {
        if (gmac_hw_debug_pkt_send(dev, (void *)g_hw_loop_packet, GMAC_LOOP_DATA_SIZE)) {
            LOG(LOG_ERROR, "PktSend failed");
            ret = -EINVAL;
            goto ERROUT;
        }

        mdelay(1);
    }

    /* wait frame receive */
    for (index = 0; index < GMAC_LOOP_WAIT; index++) {
        msleep(10); /* 10ms */
        if (gmac_priv->gmac_loop_cnt == GMAC_LOOP_NUM) {
            break;
        }
    }

    if (index >= GMAC_LOOP_WAIT) {
        ret = -ETIME;
    }

    LOG(LOG_ERROR, "(Transmitted %u frames,received %u frames!)", GMAC_LOOP_NUM, gmac_priv->gmac_loop_cnt);
    LOG(LOG_ERROR, "loop test %s", (gmac_priv->gmac_loop_cnt != GMAC_LOOP_NUM) ? "fail" : "success");

ERROUT:
    netif_testing_off(dev);

    /* 取消环回模式 */
    if (gmac_hw_set_lb_mode(dev, DISABLE, loop_mode)) {
        LOG(LOG_ERROR, "gmac_hw_set_lb_mode failed");
    }

    return ret;
}

s32 gmac_hw_config_rmii_clk_info(struct net_device *dev, struct eth_drv_rmii_config *rmii_info)
{
    gmac_private_s *priv = (gmac_private_s *)netdev_priv(dev);
    u_hp_clk_sel hp_clk_sel = {};
    u_port_mode port_mode;

    if (rmii_info->clk_sel != 0 && rmii_info->clk_sel != 1) {
        LOG(LOG_ERROR, "clk sel(%u) is invalid", rmii_info->clk_sel);
        return -EINVAL;
    }

    if (rmii_info->clk_edge_sel != 0 && rmii_info->clk_edge_sel != 1) {
        LOG(LOG_ERROR, "clk edge(%u) is invalid", rmii_info->clk_edge_sel);
        return -EINVAL;
    }

    GMAC_REG_READ(dev->base_addr + GMAC_CSR_PORT_MODE_OFFSET_ADDR, port_mode.val);
    hp_subsys_reg_read(HP_SUB_CSR_HP_CLK_SEL_OFFSET_ADDR, &hp_clk_sel.val);

    if (priv->id == ETH0) {
        hp_clk_sel.bits.gmac0_rmii_sel = rmii_info->clk_sel;
        port_mode.bits.rmii_clk_edge = rmii_info->clk_edge_sel;
    } else if (priv->id == ETH1) {
        hp_clk_sel.bits.gmac1_rmii_sel = rmii_info->clk_sel;
        port_mode.bits.rmii_clk_edge = rmii_info->clk_edge_sel;
    } else {
        LOG(LOG_ERROR, "mac(%u) is invalid", priv->id);
        return EINVAL;
    }

    GMAC_REG_WRITE(dev->base_addr + GMAC_CSR_PORT_MODE_OFFSET_ADDR, port_mode.val);
    hp_subsys_reg_write(HP_SUB_CSR_HP_CLK_SEL_OFFSET_ADDR, hp_clk_sel.val);

    return 0;
}

