// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver APIs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <exports.h>
#include <asm/sections.h>
#include "ddr2.h"
#include "bd_info.h"
#include "ddr/ddrphy_top_csr_reg_offset.h"
#include "ddr/ddrphy_api_protocol_reg_offset.h"
#include "ddr/ddrphy_api_circuit_reg_offset.h"
#include "ddr/ddrphy_api_app_fw_ctrl_reg_offset.h"
#include "ddr/ddrphy_top_csr_reg_c_union_define.h"
#include "ddr/ddrphy_api_protocol_c_union_define.h"
#include "ddr/ddrphy_api_circuit_c_union_define.h"
#include "ddr/ddrphy_api_app_fw_ctrl_c_union_define.h"
#include "uart_printf.h"
#include "ddr2_phy.h"

eye_scan_result_s g_margin_result = {0};

static void get_ddrphy_fw_version(s8 *buf, u32 buf_len)
{
    u32 addr = DDRPHY_REG_ADDR + 0xC5000 + 0x10;
    u32 word_size = (buf_len - 1) / ACCESS_BUS_WIDTH; /* -1 is for \0 */
    u32 *ptr = (u32*)buf;
    u32 i;

    for (i = 0; i < word_size; i++) {
        *ptr++ = readl((uintptr_t)addr);
        addr += ACCESS_BUS_WIDTH;
    }

    buf[FW_V_SIZE] = '\0';
}

static void ddrphy_dfx_func_sel(dfx_func_sel_e dfx_func)
{
    u_app_fw_ctrl_api_csr4 csr4 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG)};
    csr4.bits.dfx_func_sel_api = dfx_func;
    writel(csr4.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG);
}

static s32 ddrphy_dfx_flow_comm(void)
{
    u32 count = 0;
    u_app_fw_ctrl_api_csr0 csr0 = {};
    u_app_fw_ctrl_api_csr19 csr19 = {};

    csr0.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR0_REG);
    csr0.bits.dfx_en_api = 0x1;
    writel(csr0.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR0_REG);

    // wait fw done. The typical timeout interval is xxms.
    do {
        udelay(1);
        if (count++ > FW_FUNC_TIMEOUT_INTERVAL) {
            return -EINVAL;
        }
        csr0.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR0_REG);
    } while (csr0.bits.dfx_en_api);

    /* 19: CSR19 */
    csr19.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR19_REG);
    if (!csr19.bits.dfx_success_status_api) {
        return -EINVAL;
    }

    return 0;
}

static void ddrphy_fill_dfx_result(u32 *ptr)
{
    u32 result_start_addr = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR21_REG);
    u32 result_len = (readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR20_REG) & 0xFFFFF) / REG_OFFSET;

    for (u32 i = 0; i < result_len; i++) {
        *ptr++ = readl((uintptr_t)(DDRPHY_REG_ADDR + result_start_addr + i * REG_OFFSET));
    }
}

static void ddrphy_rank_sel(u32 rank)
{
    u_app_fw_ctrl_api_csr4 csr4 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG)};
    csr4.bits.scan_rank_in_ch_api = rank;
    writel(csr4.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG);
}

static void ddrphy_pattern_sel(pattern_sel_e pattern)
{
    u_app_fw_ctrl_api_csr6 csr6 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR6_REG)};
    csr6.bits.pattern_sel_api = pattern;
    writel(csr6.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR6_REG);
}

static void ddrphy_scan_time_sel(u32 times)
{
    u_app_fw_ctrl_api_csr4 csr4 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG)};
    csr4.bits.scan_times_api = times;
    writel(csr4.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR4_REG);
}

static void ddrphy_test_pattern_config(ddr_comm_header_s *header)
{
    ddrphy_rank_sel(header->rank);
    ddrphy_pattern_sel(header->pattern);
    ddrphy_scan_time_sel(header->scan_times);
}

s32 ddrphy_bist_test_api_cfg(bist_result_s *bist_result)
{
#define BIST_BIT_OFFSET 0x2
    ddrphy_dfx_func_sel(BIST_TEST);
    ddrphy_test_pattern_config(&bist_result->header);
    if (ddrphy_dfx_flow_comm()) {
        return -EINVAL;
    }

    ddrphy_fill_dfx_result((u32 *)(&bist_result->bist_check_result[0][0].value));
    if (GET_BITS(bist_result->bist_check_result[bist_result->header.byte_id][bist_result->header.rank].value,
        (bist_result->header.bit_id * BIST_BIT_OFFSET), BIST_BIT_OFFSET)) {
        return -EINVAL;
    }

    return 0;
}

u32 get_dx_current_vref(bdl_vref_cfg_s *bdl_cfg)
{
    if (bdl_cfg->header.location == TX) {
        u_protocol_api_csr11 csr11 = {.u32 = readl(DDRPHY_REG_ADDR + PROTOCOL_API_CSR11_REG)};
        return csr11.bits.dram_rank0_dq_vref_api;
    } else {
        u_protocol_api_csr20 csr20 = {.u32 = readl(DDRPHY_REG_ADDR + PROTOCOL_API_CSR20_REG)};
        return csr20.bits.phy_byte0_vref0_api;
    }
}

static void ddrphy_bdlvref_cfg(bdl_vref_cfg_s *cfg)
{
    u_app_fw_ctrl_api_csr5 csr5 = {};
    u_app_fw_ctrl_api_csr13 csr13 = {};

    csr5.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR5_REG);
    if (cfg->bdl_vref_type == BDL) {
        csr5.bits.scandelaysetctrl_api = 0x1;
    } else {
        csr5.bits.scandelaysetctrl_api = 0x0;
    }
    csr5.bits.scanvrefsetctrl_api = 0x1;
    csr5.bits.scan_delay_offset_api = cfg->bdl_offset;
    csr5.bits.scan_vref_offset_api = cfg->vref_offset;
    csr5.bits.vref_config_api = cfg->header.location == TX ? 0x1 : 0x0;
    writel(csr5.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR5_REG);

    csr13.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR13_REG);
    csr13.bits.bdl_location_api = cfg->header.location;
    writel(csr13.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR13_REG);
}

static void ddrphy_dx_bdlvref_cfg(bdl_vref_cfg_s *cfg)
{
#define DX_BIT_LEN 13
    u_app_fw_ctrl_api_csr7 csr7 = {};
    u32 csr_offset[] = {
        APP_FW_CTRL_API_CSR7_REG,
        APP_FW_CTRL_API_CSR8_REG,
        APP_FW_CTRL_API_CSR9_REG,
        APP_FW_CTRL_API_CSR10_REG,
        APP_FW_CTRL_API_CSR11_REG,
    };

    /* invalid */
    if (cfg->header.bit_id > DX_BIT_LEN) {
        return;
    }

    /* 2: even num */
    if (cfg->header.byte_id % 2 == 0) {
        csr7.bits.dx_byte0_mask_api = BIT(cfg->header.bit_id);
    } else {
        csr7.bits.dx_byte1_mask_api = BIT(cfg->header.bit_id);
    }
    writel(csr7.u32, (uintptr_t)(DDRPHY_REG_ADDR + csr_offset[cfg->header.byte_id / 2])); /* byte_id / 2 */
}

static void ddrphy_ac_bdlvref_cfg(bdl_vref_cfg_s *cfg)
{
    u32 csr_offset[] = {APP_FW_CTRL_API_CSR12_REG, APP_FW_CTRL_API_CSR13_REG};
    u_app_fw_ctrl_api_csr13 csr13 = {}; /* csr13 is the same as csr12 */

    if (cfg->header.bit_id < MAX_REG_WIDTH_BIT) {
        csr13.u32 = BIT_(cfg->header.bit_id);
    } else {
        csr13.bits.ac_dq_mask2_api = BIT_(cfg->header.bit_id - MAX_REG_WIDTH_BIT);
    }
    writel(csr13.u32, (uintptr_t)(DDRPHY_REG_ADDR + csr_offset[cfg->header.byte_id]));
}

static void ddrphy_ckecs_bdlvref_cfg(bdl_vref_cfg_s *cfg)
{
    writel(BIT(cfg->header.bit_id), DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR13_REG);
}

static s32 ddrphy_set_bdlvref_api_cfg(bdl_vref_cfg_s *cfg)
{
    ddrphy_dfx_func_sel(SET_BDL_VREF);
    ddrphy_rank_sel(cfg->header.rank);
    ddrphy_bdlvref_cfg(cfg);
    switch (cfg->lane_type) {
        case DX:
            ddrphy_dx_bdlvref_cfg(cfg);
            break;
        case AC:
            ddrphy_ac_bdlvref_cfg(cfg);
            break;
        case CKECS:
            ddrphy_ckecs_bdlvref_cfg(cfg);
            break;
        default:
            break;
    }

    if (ddrphy_dfx_flow_comm()) {
        return -EINVAL;
    }

    return 0;
}

static s32 set_dx_bdl(u32 step, u32 vref, bdl_vref_cfg_s *bdl_cfg)
{
    bdl_cfg->bdl_vref_type = BDL;
    bdl_cfg->bdl_offset = step;
    bdl_cfg->vref_offset = vref;
    return ddrphy_set_bdlvref_api_cfg(bdl_cfg);
}

static s32 set_dx_vref(u32 vref, bdl_vref_cfg_s *bdl_cfg)
{
    bdl_cfg->bdl_vref_type = VREF;
    bdl_cfg->bdl_offset = 0x0;
    bdl_cfg->vref_offset = vref;
    return ddrphy_set_bdlvref_api_cfg(bdl_cfg);
}

static void ddrphy_header_cpy(ddr_comm_header_s *dest, ddr_comm_header_s *src)
{
    dest->rank = src->rank;
    dest->byte_id = src->byte_id;
    dest->bit_id = src->bit_id;
    dest->location = src->location;
    dest->pattern = src->pattern;
}

static s32 recover_orig_setting(bdl_vref_cfg_type_e type)
{
    u_app_fw_ctrl_api_csr5 csr5 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR5_REG)};

    ddrphy_dfx_func_sel(BDL_RECOVER);
    if (type == BDL) {
        csr5.bits.scandelaysetctrl_api = 0x1;
        csr5.bits.scanvrefsetctrl_api = 0x0;
    } else {
        csr5.bits.scanvrefsetctrl_api = 0x1;
        csr5.bits.scandelaysetctrl_api = 0x0;
    }
    writel(csr5.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR5_REG);
    if (ddrphy_dfx_flow_comm()) {
        return -EINVAL;
    }

    return 0;
}

void dmc_takeover_switch(bool en)
{
    u32 val = readl(DDRPHY_PACK_CSR_BASE_ADDR);
    /*
        enable: DMC access DRAM
        disable: PHY access DRAM
    */

    if (en) {
        CLR_BIT(val, 0x8);
    } else {
        SET_BIT(val, 0x8);
    }

    writel(val, DDRPHY_PACK_CSR_BASE_ADDR);
}

static bool is_vref_out_of_range(s32 sign, u32 orig, u32 offset, u32 max_vref)
{
    if (sign > 0) {
        return (orig + offset) > max_vref;
    } else {
        return (orig < offset);
    }
}

static u32 convert_sw_vref_to_dram_vref(u32 vref)
{
    /*
    This function aims for linear increasing DRAM VREF while scanning eye diagram in DDR4
        DDR4 DRAM VREF in software code:
        0x0~0x17 range2  (bit6 = 1) (45.00% ~ 59.95%)
        0x18~0x4A range1 (bit6 = 0) (60.00% ~ 92.50%)
    */
    if (vref < RANGE_SWITCH_THRES) {
        return BIT_(0x6) | vref;
    } else {
        return vref - RANGE_SWITCH_THRES;
    }
}

static s32 perform_bdl_margin_scan(eye_scan_cfg_s *cfg, bdl_vref_cfg_s *bdl_cfg,
                                   bist_result_s *bist_result, u32 orig_vref)
{
    for (s32 sign = -1; sign <= 1; sign += SIGN_STEP) {
        for (u32 dly = 0; dly <= MAX_DLY; dly++) {
            if (set_dx_bdl((u32)(sign), orig_vref, bdl_cfg)) {
                break;
            }

            if (ddrphy_bist_test_api_cfg(bist_result)) {
                break;
            }

            cfg->result.dly_margin[cfg->header.rank][cfg->header.byte_id]
                [cfg->header.bit_id][sign > 0][cfg->header.location != TX][0x0] = dly;
        }

        if (recover_orig_setting(BDL)) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR] recover original BDL failed\r\n");
            return -EINVAL;
        }
    }
    return 0;
}

static s32 perform_vref_margin_scan(eye_scan_cfg_s *cfg, bdl_vref_cfg_s *bdl_cfg,
                                    bist_result_s *bist_result, u32 orig_vref, u32 max_vref)
{
    if (cfg->header.location == TX && bdinfo_get_ddr_type() == DDR4) {
        orig_vref += RANGE_SWITCH_THRES;
    }

    for (s32 sign = -1; sign <= 1; sign += SIGN_STEP) {
        for (u32 vref = 0x0; vref <= max_vref; vref++) {
            if (is_vref_out_of_range(sign, orig_vref, vref, max_vref)) {
                break;
            }

            u32 cur_vref = (sign > 0) ? (orig_vref + vref) : (orig_vref - vref);
            if (bdinfo_get_ddr_type() == DDR4 && cfg->header.location == TX) {
                cur_vref = convert_sw_vref_to_dram_vref(cur_vref);
            }

            if (set_dx_vref(cur_vref, bdl_cfg)) {
                break;
            }

            if (ddrphy_bist_test_api_cfg(bist_result)) {
                break;
            }

            cfg->result.vref_margin[cfg->header.rank][cfg->header.byte_id]
                [cfg->header.bit_id][cfg->header.location != TX][sign > 0] = vref;
        }

        if (recover_orig_setting(VREF)) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR] recover original VREF failed\r\n");
            return -EINVAL;
        }
    }
    return 0;
}

s32 ddrphy_dx_margin_scan(eye_scan_cfg_s *cfg)
{
    bdl_vref_cfg_s bdl_cfg = {
        .lane_type = DX,
    };
    bist_result_s bist_result = {0};
    u32 max_vref;
    s32 ret = 0;

    ddrphy_header_cpy(&(bdl_cfg.header), &(cfg->header));
    ddrphy_header_cpy(&(bist_result.header), &(cfg->header));

    dmc_takeover_switch(DISABLE);

    u32 orig_vref = get_dx_current_vref(&bdl_cfg);
    max_vref = (cfg->header.location == TX) ?
               (bdinfo_get_ddr_type() == DDR4 ? MAX_VREF_TX_DDR4 : MAX_VREF_TX_DDR5) :
               MAX_VREF;

    // 执行BDL扫描
    ret = perform_bdl_margin_scan(cfg, &bdl_cfg, &bist_result, orig_vref);
    if (ret != 0) {
        goto err;
    }

    // 执行VREF扫描
    ret = perform_vref_margin_scan(cfg, &bdl_cfg, &bist_result, orig_vref, max_vref);
    if (ret != 0) {
        goto err;
    }

err:
    dmc_takeover_switch(ENABLE);
    return ret;
}

static void margin_print_title(void)
{
    uart_early_puts(CONFIG_SYS_UART_NUM, "-----------------------------\r\n");
    uart_early_puts(CONFIG_SYS_UART_NUM,
                    "TxDly- TxDly+ TxVrf- TxVrf+ "
                    "RxDly- RxDly+ RxVrf- RxVrf+\r\n");
    uart_early_puts(CONFIG_SYS_UART_NUM, "-----------------------------\r\n");
}

void print_margin_result(eye_scan_result_s result)
{
    char buf[128] = {0};

    margin_print_title();
    for (u32 rank = 0; rank < get_max_rank(); rank++) {
        for (u32 bit_idx = 0; bit_idx < MAX_BYTE * MAX_BIT; bit_idx++) {
            UART_PRINTF(buf, sizeof(buf), "rank: %u byte: %u bit: %u   -%u   %u   -%u   %u   -%u   %u   -%u   %u\r\n",
                rank, bit_idx / MAX_BIT, bit_idx % MAX_BIT,
                result.dly_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][LEFT][TX_DIR][0x0],
                result.dly_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][RIGHT][TX_DIR][0x0],
                result.vref_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][TX_DIR][DOWN],
                result.vref_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][TX_DIR][UP],
                result.dly_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][LEFT][RX_DIR][0x0],
                result.dly_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][RIGHT][RX_DIR][0x0],
                result.vref_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][RX_DIR][DOWN],
                result.vref_margin[rank][bit_idx / MAX_BIT][bit_idx % MAX_BIT][RX_DIR][UP]);
        }
    }
    uart_early_puts(CONFIG_SYS_UART_NUM, "--------------------------\r\n");
}

static bool perform_byte_bit_scan(eye_scan_cfg_s *cfg, u32 rank)
{
    char buf[128] = {0};

    for (u32 bit_idx = 0; bit_idx < MAX_BYTE * MAX_BIT; bit_idx++) {
        cfg->header.byte_id = bit_idx / MAX_BIT;
        cfg->header.bit_id = bit_idx % MAX_BIT;

        if (ddrphy_dx_margin_scan(cfg)) {
            UART_PRINTF(buf, sizeof(buf),
                    "[DDR] dx margin scan in rank%d byte%d bit%d failed\r\n",
                    rank, cfg->header.byte_id, cfg->header.bit_id);
            return true;
        }
    }
    return false;
}

static void perform_rank_scan(eye_scan_cfg_s *cfg, u32 dir)
{
    cfg->header.location = dir;

    for (u32 rank = 0; rank < get_max_rank(); rank++) {
        cfg->header.rank = rank;

        if (perform_byte_bit_scan(cfg, rank)) {
            break;
        }
    }
}

void dx_margin(eye_scan_cfg_s *cfg)
{
    char buf[128] = {0};
    uart_early_puts(CONFIG_SYS_UART_NUM, "do_ddr_margin_test\r\n");

    u32 scan_dir[0x2] = {TX, RX_EVEN_N_ODD};

    for (u32 dir = 0; dir < 0x2; dir++) {
        perform_rank_scan(cfg, scan_dir[dir]);
    }
}

void print_dx_scan_eye(u8 phy_eyescan_result[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN],
    eye_scan_cfg_s *cfg)
{
	char buf[128] = {0};
    u16 max_bdl = MAX_DLY_RANGE / PHY_DX_DLY_SCAN_STEP;
    s16 vref_end = MAX_VREF - VREF_STEP;
    u32 dx_bdl_num;
    u32 dx_bdl_pos;

    if (bdinfo_get_ddr_type() == DDR4 && cfg->header.location == TX) {
        vref_end = MAX_VREF_TX_DDR4;
    }
    uart_early_puts(CONFIG_SYS_UART_NUM, buf);
    UART_PRINTF(buf, sizeof(buf), "\r\nRANK [%u] BYTE[%u] BIT[%u]",
        cfg->header.rank, cfg->header.byte_id, cfg->header.bit_id);
    UART_PRINTF(buf, sizeof(buf), "EYE DIAGRAM START (%u)\r\n", cfg->header.location);
    UART_PRINTF(buf, sizeof(buf), "Pattern: %d\r\n", cfg->header.pattern);
    for (s16 vref = vref_end; vref >= 0; vref -= VREF_STEP) {
        if (cfg->header.location == TX) {
            UART_PRINTF(buf, sizeof(buf), "DramVref[%04d/10000] code=0x%03x", vref, vref);
        } else {
            UART_PRINTF(buf, sizeof(buf), "PhyVref[%04d/10000] code=0x%03x", vref, vref);
        }
        for (u32 idx = 0; idx < max_bdl; idx++) {
            dx_bdl_num = idx / COMPRESS_LEN;
            dx_bdl_pos = idx % COMPRESS_LEN;
            if (GET_BIT(phy_eyescan_result[vref / VREF_STEP][dx_bdl_num], dx_bdl_pos)) {
                uart_early_puts(CONFIG_SYS_UART_NUM, "@");
            } else {
                uart_early_puts(CONFIG_SYS_UART_NUM, "*");
            }
        }
        uart_early_puts(CONFIG_SYS_UART_NUM, "\r\n");
    }
}

/* Try to find the left edge in order to move eye diagram to the center of the log */
static void set_bdl_to_the_min(u32 vref, bdl_vref_cfg_s *bdl_cfg)
{
    u32 step = 0x0;
    u32 max_dly = MAX_DLY_RANGE / 0x2;
    while (step < max_dly) {
        /* -1: -1 offset of bdl */
        if (set_dx_bdl(-1, vref, bdl_cfg)) {
            break;
        }
        step++;
    }
}

static s32 ddrphy_dx_eye_dly_scan(u8 phy_eyescan_result[EYE_SCAN_BDL_LEN], u32 vref, bdl_vref_cfg_s *bdl_cfg)
{
    u32 idx = 0;
    u32 dx_bdl_num;
    u32 dx_bdl_pos;
    bist_result_s bist_result = {0};
    ddrphy_header_cpy(&(bist_result.header), &(bdl_cfg->header));
    set_bdl_to_the_min(vref, bdl_cfg);

    for (u32 dly = 0; dly < MAX_DLY_RANGE; dly += PHY_DX_DLY_SCAN_STEP) {
        if (set_dx_bdl(PHY_DX_DLY_SCAN_STEP, vref, bdl_cfg)) {
            break;
        }
        s32 has_error = ddrphy_bist_test_api_cfg(&bist_result);
        if (!has_error) {
            dx_bdl_num = idx / COMPRESS_LEN;
            dx_bdl_pos = idx % COMPRESS_LEN;
            phy_eyescan_result[dx_bdl_num] |= BIT_(dx_bdl_pos);
        }
        idx++;
    }

    /* recover origin dly */
    if (recover_orig_setting((BDL))) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR] recover original VREF failed\r\n");
        return -EINVAL;
    }

    return 0;
}

s32 ddrphy_dx_eye_scan(u8 phy_eyescan_result[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN], eye_scan_cfg_s *cfg)
{
    u32 max_vref;
    bdl_vref_cfg_s bdl_cfg = {
        .lane_type = DX,
    };
    dmc_takeover_switch(DISABLE);
    ddrphy_header_cpy(&(bdl_cfg.header), &(cfg->header));
    if (cfg->header.location == TX) {
        max_vref = bdinfo_get_ddr_type() == DDR4 ? MAX_VREF_TX_DDR4 : MAX_VREF_TX_DDR5;
    } else {
        max_vref = MAX_VREF;
    }

    for (u32 vref = 0x0; vref < max_vref; vref += VREF_STEP) {
        u32 target_vref = vref;
        if (bdinfo_get_ddr_type() == DDR4 && cfg->header.location == TX) {
            target_vref = convert_sw_vref_to_dram_vref(vref);
        }
        if (set_dx_vref(target_vref, &bdl_cfg)) {
            break;
        }

        if (ddrphy_dx_eye_dly_scan(phy_eyescan_result[vref / VREF_STEP], target_vref, &bdl_cfg)) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR] ddrphy_dx_eye_dly_scan failed\r\n");
            break; /* go to the vref recovery and dmc takeover switch */
        }
    }

    /* recover origin vref */
    if (recover_orig_setting(VREF)) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR] get_ddr_eye_result\r\n");
    }
    dmc_takeover_switch(ENABLE);

    return 0;
}


static void ddrphy_power_up(void)
{
    pack_lp_clk_sel_u clk_sel = {};
    ddrphy_clken_u clk_en = {};

    writel(0x0, DDRPHY_TOP_CSR_REG_BASE + DDRPHY_RST_REG);
    writel(0x0, DDRPHY_TOP_CSR_REG_BASE + DDRPHY_CFG_RST_REG);
    writel(0x7, DDRPHY_TOP_CSR_REG_BASE + DDRPHY_CLKEN_REG);
    writel(0x7fff, DDRPHY_TOP_CSR_REG_BASE + LP_CTRL_CLKEN_REG);
    writel(0x1, DDRPHY_TOP_CSR_REG_BASE + DPHY_DFI_EN_REG);
    clk_sel.val = readl(DDRPHY_REG_ADDR + PACK_LP_CLK_SEL_REG);
    clk_sel.bits.cfg_rank_sw_clk_sel = 0x1;
    clk_sel.bits.cfg_pib_rs_clken_sel = 0x1;
    writel(clk_sel.val, DDRPHY_REG_ADDR + PACK_LP_CLK_SEL_REG);

    clk_en.bits.mcu_clken = 0x1;
    clk_en.bits.pack_clken = 0x1;
    for (u32 i = 0; i < DDRPHY_BLOCK_USED_NUM; i++) {
        writel(clk_en.val, (uintptr_t)(DDRPHY_REG_ADDR + DFI_BLOCK_CLKEN_0_REG + (REG_OFFSET * i)));
    }
}

u32 get_ddr_data_freq(ddr_freq_e freq)
{
    u32 freq_table[] = {
        [DDR_FREQ_4000_MBPS] = 4000,
        [DDR_FREQ_3600_MBPS] = 3600,
        [DDR_FREQ_3200_MBPS] = 3200,
        [DDR_FREQ_2933_MBPS] = 2933,
        [DDR_FREQ_2666_MBPS] = 2666,
        [DDR_FREQ_2400_MBPS] = 2400,
        [DDR_FREQ_2133_MBPS] = 2133,
        [DDR_FREQ_1866_MBPS] = 1866,
        [DDR_FREQ_1600_MBPS] = 1600,
    };

    return freq_table[freq];
}

static u32 calc_mcu_clk_ratio(void)
{
    u32 mcu_clk_ratio_tlb[] = {0x1, 0x2, 0x4, 0x8};
    u32 mcu_clk_ratio = GET_BITS(readl(DDRC_SUBSYS_REG_ADDR + DDRC_CRG_DIV_CTRL), 0x0, 0x2);
    return mcu_clk_ratio_tlb[mcu_clk_ratio];
}

static s32 move_binary_to_sram(void)
{
    for (u32 i = 0; i < DDRPHY_FW_SIZE; i += REG_OFFSET) {
        u32 ddrphy_fw_val = readl((uintptr_t)(FW_BASE_ADDR + i));
        writel(ddrphy_fw_val, (uintptr_t)(FW_FIRST_PC + i));
    }
    return 0;
}

static s32 load_ddrphy_fw_to_sram(ddr_freq_e freq)
{
    u32 ddr_data_freq = get_ddr_data_freq(freq) / 2; /* 2: DataFreq(Mhz) = DataRate(Mbps) / 2 */
    u32 dfi_ratio = 0x2;                             /* 1to2 */
    u32 mcu_clk_ratio = calc_mcu_clk_ratio();
    u32 mcu_clk_freq = (ddr_data_freq) / (mcu_clk_ratio * dfi_ratio); /* Mbps -> MHZ */
    s8 buf[FW_V_SIZE + 0x1] = {0};
    char buf1[128] = {0};
    int ret;
    u_app_fw_ctrl_api_csr1 csr1 = {};
    // 0x5 for HI1712 as default
    writel(0x5, DDRPHY_MCUWRAP_CSR_BASE_ADDR + DTCM_MEMORY_SIZE);
    // 0xF for HI1712 as default
    writel(0xF, DDRPHY_MCUWRAP_CSR_BASE_ADDR + ITCM_MEMORY_SIZE);
    writel(0x7FFF, DDRPHY_MCUWRAP_CSR_BASE_ADDR + TCM_RAM_CFG0_EN);
    writel(0x0, DDRPHY_MCUWRAP_CSR_BASE_ADDR + TCM_RAM_CFG1_EN);
    writel(0x0, DDRPHY_MCUWRAP_CSR_BASE_ADDR + TCM_RAM_CFG2_EN);
    writel(0xC5, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_ITCM_RGN_START_ADDR);
    writel(0xE2, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_ITCM_RGN_END_ADDR);
    writel(0xE3, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_DTCM_RGN_START_ADDR);
    writel(0xEC, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_DTCM_RGN_END_ADDR);
    writel(0x0, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_PMEM_RGN_START_ADDR);
    writel(0xC4, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_PMEM_RGN_END_ADDR);
    writel(0xC5000, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_POR_RST_PC);
    if (move_binary_to_sram()) {
        return -EINVAL;
    }
    get_ddrphy_fw_version(buf, FW_V_SIZE + 0x1);
    UART_PRINTF(buf1, sizeof(buf1), "load ddr phy firmware success! version %s.\r\n", buf);
    /* BIT22~BIT31 MCU_CLK_FREQ_API */
    csr1.bits.mcu_clk_feq_api = mcu_clk_freq;
    writel(csr1.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR1_REG);
    writel(0x0, MPI_DIP_RV_CORE_CFG_BASE_ADDR + DIP_RV_CORE_CPU_WAIT);

    return 0;
}

static void ac_swap_info_register_config(void)
{
    u32 ac_ckecs_select_cfg_ddr4[] = {
        0x2,  0x3,  0x0,  0x1,  0x4,  0x5,  0x6,  0x7,  0x8,  0x9,
        0xa,  0xb,  0xc,  0xd,  0xe,  0xf,  0x10, 0x11, 0x12, 0x13,
        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1d
    };

    u32 io_swap_cfg_ddr4[] = {
        0x0,  0x1,  0x2,  0x3,  0x4,  0x5,  0x6,  0x7,  0x8,  0x9,
        0xa,  0xb,  0xc,  0xd,  0xe,  0xf,  0x10, 0x11, 0x12, 0x17,
        0x18, 0x15, 0x16, 0x19, 0x1a, 0x13, 0x14, 0x0, 0x1
    };

    u32 ac_ckecs_select_cfg_ddr5[] = {
        0x0,  0x1,  0x4,  0x5,  0x6,  0x7,  0x8,  0x9,  0xa,  0xb,
        0xc,  0xd,  0xe,  0xf,  0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
        0x16, 0x17, 0x18, 0x19, 0x1a, 0x19, 0x1a, 0x1b, 0x1d
    };

    u32 io_swap_cfg_ddr5[] = {
        0x0,  0x1,  0x0,  0x1,  0x2,  0x3,  0x4,  0x5,  0x6,  0x7,
        0x8,  0x9,  0xa,  0xb,  0xc,  0xd,  0xe,  0xf,  0x10, 0x11,
        0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a
    };

    for (u32 i = 0; i < DDRPHY_AC_CKECS_USED_NUM; i++) {
        writel(0x0, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + CFG_AC_DISABLE + (REG_OFFSET * i)));
    }

    for (u32 i = 0; i < DDRPHY_CK_USED_NUM; i++) {
        writel(0x0, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + CFG_CK_CTRL + (REG_OFFSET * i)));
    }

    for (u32 i = 0; i < DDRPHY_DX_BLOCK_USED_NUM; i++) {
        writel(0x00FF01FF, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + BIT_EN_CONFIG + (DDRPHY_BT_NUM_OFST * i)));
    }

    for (u32 i = 0; i < DDRPHY_DX_BLOCK_USED_NUM * DDRPHY_DX_BLOCK_DQS_USED_NUM; i++) {
        writel(0x3, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + SEC_CONFIG + (DDRPHY_DQS_NUM_OFST * i)));
    }
    // SYB 缺了CFG_AC_LDO_CHAN_SEL[acblkIdx]配置
    writel(0x00FF01FF, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + CHANNEL_MAP));

    // AC SWAP
    for (u32 i = 0; i < DDRPHY_AC_CKECS_USED_NUM; i++) {
        writel(bdinfo_get_ddr_type() == DDR5 ? io_swap_cfg_ddr5[i] : io_swap_cfg_ddr4[i],
               (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + AC_IO_SWAP_CFG + (REG_OFFSET * i)));
        writel(bdinfo_get_ddr_type() == DDR5 ? ac_ckecs_select_cfg_ddr5[i] : ac_ckecs_select_cfg_ddr4[i],
               (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + AC_CKECS_SELECT_CFG + (REG_OFFSET * i)));
    }
}

static void swap_info_register_config(void)
{
    // AC SWAP
    ac_swap_info_register_config();

    // DX DQ SWAP
    // byteIdx取值范围为 0~DDRPHY_DX_BLOCK_USED_NUM
    for (u32 i = 0; i < DDRPHY_DX_BLOCK_USED_NUM; i++) {
        writel(0x76543210, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DX_SWAP_DQ_MAP_TX + (DDRPHY_BT_NUM_OFST * i)));
        writel(0x8, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DX_SWAP_DM_MAP_TX + (DDRPHY_BT_NUM_OFST * i)));
    }

    // DX NIBBLE SWAP
    for (u32 i = 0; i < DDRPHY_NB_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DX_SWAP_N2N_TX + (DDRPHY_BT_NUM_OFST * i)));
    }

    // DFI REMAP ODT CFG
    for (u32 i = 0; i < DDRPHY_REMAP_ODT_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + REMAP_ODT_CFG + (REG_OFFSET * i)));
    }

    // DFI REMAP CKE CFG
    for (u32 i = 0; i < DDRPHY_REMAP_CKE_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + REMAP_CKE_CFG + (REG_OFFSET * i)));
    }

    // DFI REMAP CS CFG
    for (u32 i = 0; i < DDRPHY_REMAP_CS_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + REMAP_CS_CFG + (REG_OFFSET * i)));
    }

    // DPCP REMAP ODT CFG
    for (u32 i = 0; i < DDRPHY_PACK_ODT_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DPCP_REMAP_ODT + (REG_OFFSET * i)));
    }

    // DPCP REMAP CKE CFG
    for (u32 i = 0; i < DDRPHY_PACK_CKE_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DPCP_REMAP_CKE + (REG_OFFSET * i)));
    }

    // DPCP REMAP CS CFG
    for (u32 i = 0; i < DDRPHY_CS_USED_NUM; i++) {
        writel(i, (uintptr_t)(DDRPHY_PACK_CSR_BASE_ADDR + DPCP_REMAP_CS + (REG_OFFSET * i)));
    }
}

static void ddrphy_pll_reg_config(ddr_freq_e freq)
{
    rg_pll_div_cfg_a_u pll_cfg = {};
    u32 pll_freq_table[] = {
        [DDR_FREQ_4000_MBPS] = 0x50,
        [DDR_FREQ_3600_MBPS] = 0x48,
        [DDR_FREQ_3200_MBPS] = 0x40,
        [DDR_FREQ_2933_MBPS] = 0x3A,
        [DDR_FREQ_2666_MBPS] = 0x35,
        [DDR_FREQ_2400_MBPS] = 0x30,
        [DDR_FREQ_2133_MBPS] = 0x2A,
        [DDR_FREQ_1866_MBPS] = 0x25,
        [DDR_FREQ_1600_MBPS] = 0x20,
    };

    writel(0x0, DDRPHY_REG_ADDR + RG_CLK_RELEASE_PLL_EN_REG);
    writel(0x1, DDRPHY_REG_ADDR + RG_PLL_BIAS_EN_A_REG);
    pll_cfg.bits.rg_pll_prediv_a = 0x2;
    pll_cfg.bits.rg_ssc_r_div_int_a = pll_freq_table[freq];
    writel(pll_cfg.val, DDRPHY_REG_ADDR + RG_PLL_DIV_CFG_A_REG);
}

static void ddrphy_reg_config(ddr_freq_e freq)
{
    ddrphy_pll_reg_config(freq);
    swap_info_register_config();
}

static void ddrphy_training_api_config(ddr_param_s *ddr_param)
{
    u_app_fw_ctrl_api_csr2 csr2 = {};

    if (bdinfo_get_ddr_type() == DDR5) {
        csr2.bits.use_default_bypass_val_api = 0;
        csr2.bits.rdbi_train_bypass_api = 1;
        csr2.bits.rdqs_dcc_train_bypass_api = 1;
        csr2.bits.wdqs_dcc_train_bypass_api = 1;
        csr2.bits.ck_dcc_train_bypass_api = 1;
        csr2.bits.eq_train_bypass_api = 1;
        csr2.bits.wl2_train_bypass_api = 1;
        csr2.bits.ca_train_bypass_api = 1;
        csr2.bits.cs_train_bypass_api = 1;
        csr2.bits.rx_offset_cal_bypass_api = 1;
    } else if (bdinfo_get_ddr_type() == DDR4) {
        csr2.bits.rx_offset_cal_bypass_api = 1;
        csr2.bits.cs_train_bypass_api = 1;
        csr2.bits.ca_train_bypass_api = 1;
        csr2.bits.eq_train_bypass_api = 1;
        csr2.bits.ck_dcc_train_bypass_api = 1;
        csr2.bits.wdqs_dcc_train_bypass_api = 1;
        csr2.bits.rdqs_dcc_train_bypass_api = 1;
        csr2.bits.rdbi_train_bypass_api = 1;
    }
    csr2.bits.dmc_takeover_bypass_api = ddr_param->dmc_takeover;

    writel(csr2.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR2_REG);
}

static void ddrphy_protocol_api_csr_0_to_7_config(ddr_param_s *ddr_param)
{
    u_protocol_api_csr0 csr0 = {};
    u_protocol_api_csr1 csr1 = {};
    u_protocol_api_csr2 csr2 = {};
    u_protocol_api_csr3 csr3 = {};
    u_protocol_api_csr4 csr4 = {};
    u_protocol_api_csr5 csr5 = {};

    if (bdinfo_get_ddr_type() == DDR5) {
        csr0.bits.protocol_type_api = 0x3;
    }
    csr0.bits.byte_mask_api = 0x3;
    csr0.bits.rank_mask_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x3 : 0x1;
    csr0.bits.channel_mask_api = 0x1;
    csr0.bits.socket_mask_api = 0x1;
    writel(csr0.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR0_REG);

    csr1.bits.dram_width_api = bdinfo_get_dram_width() == DDR_X16 ? 0x2 : 0x1;
    writel(csr1.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR1_REG);

    csr2.bits.ddrdatarate_api = get_ddr_data_freq(ddr_param->ddr_freq); /* frequency x 2 */
    writel(csr2.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR2_REG);

    csr3.bits.dfi_ratio_api = 0x1;
    writel(csr3.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR3_REG);
    if (bdinfo_get_ddr_type() == DDR5) {
        csr4.bits.write_postamble_api = 0x0;
        csr4.bits.write_preamble_api = 0x1;
        csr4.bits.read_postamble_api = 0x0;
        csr4.bits.read_preamble_api = 0x1;
    }
    writel(csr4.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR4_REG);
    if (bdinfo_get_ddr_rank() == DDR_2RANK) {
        csr5.bits.mirror_mode_api = 0x2;
    }
    writel(csr5.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR5_REG);
    writel(0, DDRPHY_REG_ADDR + PROTOCOL_API_CSR6_REG);
    writel(0, DDRPHY_REG_ADDR + PROTOCOL_API_CSR7_REG);
}

static void ddrphy_protocol_api_csr_8_to_11_config(void)
{
    u_protocol_api_csr8 csr8 = {};
    u_protocol_api_csr9 csr9 = {};
    u_protocol_api_csr10 csr10 = {};
    u_protocol_api_csr11 csr11 = {};

    csr8.bits.caxn_mode_api = 0x1;
    csr8.bits.dm_en_api = 0x1;
    writel(csr8.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR8_REG);

    csr9.bits.dram_rtt_park_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x3 : 0x1;
    csr9.bits.dram_rtt_nom_api = 0x1;
    if (bdinfo_get_ddr_type() == DDR5) {
        csr9.bits.dram_dqs_rtt_park_api = 0x4;
        csr9.bits.dram_rtt_park_api = 0x4;
        csr9.bits.dram_rtt_nom_api = 0x4;
        csr9.bits.dram_rtt_nom_wr_api = 0x4;
        csr9.bits.dram_rttwr_api = 0x4;
    }
    writel(csr9.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR9_REG);
    if (bdinfo_get_ddr_type() == DDR5) {
        csr10.bits.dram_cs_odtb_api = 0x2;
        csr10.bits.dram_ca_odtb_api = 0x2;
        csr10.bits.dram_ckcke_odtb_api = 0x2;
        csr10.bits.dram_ckcke_odta_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x7 : 0x0;
        csr10.bits.dram_ca_odta_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x4 : 0x0;
        csr10.bits.dram_cs_odta_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x4 : 0x0;
    }
    writel(csr10.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR10_REG);
    if (bdinfo_get_ddr_type() == DDR5) {
        csr11.bits.dram_rank0_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x27 : 0x3b;
        csr11.bits.dram_rank0_cs_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x2a : 0x53;
        csr11.bits.dram_rank0_ca_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x2a : 0x53;
    } else {
        csr11.bits.dram_rank0_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
    }
    writel(csr11.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR11_REG);
}

static void ddrphy_protocol_api_csr_12_to_19_config(void)
{
    u_protocol_api_csr12 csr12 = {};
    u_protocol_api_csr13 csr13 = {};
    u_protocol_api_csr14 csr14 = {};
    u_protocol_api_csr15 csr15 = {};
    u_protocol_api_csr16 csr16 = {};
    u_protocol_api_csr17 csr17 = {};
    u_protocol_api_csr18 csr18 = {};
    u_protocol_api_csr19 csr19 = {};

    if (bdinfo_get_ddr_type() == DDR4) {
        csr12.bits.dram_rank1_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr13.bits.dram_rank2_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr14.bits.dram_rank3_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr15.bits.dram_rank4_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr16.bits.dram_rank5_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr17.bits.dram_rank6_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
        csr18.bits.dram_rank7_dq_vref_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x1c : 0xc;
    }

    writel(csr12.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR12_REG);
    writel(csr13.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR13_REG);
    writel(csr14.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR14_REG);
    writel(csr15.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR15_REG);
    writel(csr16.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR16_REG);
    writel(csr17.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR17_REG);
    writel(csr18.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR18_REG);
    csr19.bits.phy_ca_ron_api = 0x7;
    csr19.bits.phy_ck_ron_api = 0x7;
    csr19.bits.phy_cke_ron_api = 0x7;
    csr19.bits.phy_dqs_ront_api = 0x7;
    csr19.bits.phy_dq_ron_api = 0x7;
    csr19.bits.phy_dqs_odt_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x6 : 0x4;
    csr19.bits.phy_dq_odt_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x6 : 0x4;
    writel(csr19.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR19_REG);
}

static void ddrphy_protocol_api_csr_20_to_24_config(void)
{
    u_protocol_api_csr20 csr20 = {};
    u_protocol_api_csr21 csr21 = {};
    u_protocol_api_csr22 csr22 = {};
    u_protocol_api_csr23 csr23 = {};
    u_protocol_api_csr24 csr24 = {};

    if (bdinfo_get_ddr_type() == DDR4) {
        csr20.bits.phy_byte0_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr20.bits.phy_byte1_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr21.bits.phy_byte2_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr21.bits.phy_byte3_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr22.bits.phy_byte4_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr22.bits.phy_byte5_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr23.bits.phy_byte6_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr23.bits.phy_byte7_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr24.bits.phy_byte8_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
        csr24.bits.phy_byte9_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x60;
    } else {
        csr20.bits.phy_byte0_vref0_api = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xCA : 0x74;
    }

    writel(csr20.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR20_REG);
    writel(csr21.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR21_REG);
    writel(csr22.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR22_REG);
    writel(csr23.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR23_REG);
    writel(csr24.u32, DDRPHY_REG_ADDR + PROTOCOL_API_CSR24_REG);
}

static void ddrphy_api_protocol_config(ddr_param_s *ddr_param)
{
    /*
    SI table:
        |     | DDR type | dram type | dir   | Ron | target-ODT | non-targer-ODT | Vref(mv) |   |   |
        |-----|----------|-----------|-------|-----|------------|----------------|----------|---|---|
        | DQ  | DDR4     | 1Rx8      | write | 34  | 60         | NA             | 817      |   |   |
        |     |          |           | read  | 34  | 60         | NA             | 817      |   |   |
        |     | DDR5     | 1Rx8      | write | 34  | 60         | NA             | 749      |   |   |
        |     |          |           | read  | 34  | 60         | NA             | 749      |   |   |
        |     | DDR4     | 2Rx8      | write | 34  | 60         | 48             | 936      |   |   |
        |     |          |           | read  | 34  | 60         | 40             | 952      |   |   |
        |     | DDR5     | 2Rx8      | write | 34  | 60         | 48             | 858      |   |   |
        |     |          |           | read  | 34  | 60         | 40             | 872      |   |   |
        |     |          | 1Rx16     | write | 34  | 60         | NA             | 749      |   |   |
        |     |          |           | read  | 34  | 60         | NA             | 749      |   |   |
        | CA  | DDR4     | 1Rx8      |       | 34  | NA         | NA             | 600      |   |   |
        |     |          | 2Rx8      |       | 34  | NA         | NA             | 600      |   |   |
        |     | DDR5     | 1Rx8      |       | 34  | 240        | NA             | 618      |   |   |
        |     |          | 2Rx8      |       | 34  | 近240，远80 | NA             | 842      |   |   |
        |     |          | 1Rx16     |       | 34  | 240        | NA             | 618      |   |   |
        | CLK | DDR4     | 1Rx8      |       | 34  | NA         | NA             | 600      |   |   |
        |     |          | 2Rx8      |       | 34  | NA         | NA             | 600      |   |   |
        |     | DDR5     | 1Rx8      |       | 34  | 240        | NA             | 618      |   |   |
        |     |          | 2Rx8      |       | 34  | 近240，远40 | NA             | 618      |   |   |
        |     |          | 1Rx16     |       | 34  | 240        | NA             | 916      |   |   |
    */

    ddrphy_protocol_api_csr_0_to_7_config(ddr_param);
    ddrphy_protocol_api_csr_8_to_11_config();
    ddrphy_protocol_api_csr_12_to_19_config();
    ddrphy_protocol_api_csr_20_to_24_config();
}

static void ddrphy_api_circuit_config(void)
{
    u_circuit_api_csr0 csr0 = {};
    u_circuit_api_csr2 csr2 = {};

    csr0.bits.ip_drop_version_api = 0x1;
    csr0.bits.ldo_bypass_api = 0x1;
    csr0.bits.ac_block_num_api = 0x4;

    if (bdinfo_get_ddr_rank() == DDR_2RANK) {
        csr0.bits.dqs_pathsel_api = 0x1;
        csr0.bits.dq_pathsel_api = 0x1;
    }
    writel(csr0.u32, DDRPHY_REG_ADDR + CIRCUIT_API_CSR0_REG);
    writel(0x2000, DDRPHY_REG_ADDR + CIRCUIT_API_CSR1_REG);
    csr2.bits.zq_mask_api = 0x1;
    writel(csr2.u32, DDRPHY_REG_ADDR + CIRCUIT_API_CSR2_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR3_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR4_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR5_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR6_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR7_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR8_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR9_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR10_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR11_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR12_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR13_REG);
    writel(0x0, DDRPHY_REG_ADDR + CIRCUIT_API_CSR14_REG);
}

static void ddrphy_api_config(ddr_param_s *ddr_param)
{
    ddrphy_training_api_config(ddr_param);
    ddrphy_api_protocol_config(ddr_param);
    ddrphy_api_circuit_config();
}

static void ddrphy_init_config(ddr_param_s *ddr_param)
{
    ddrphy_reg_config(ddr_param->ddr_freq);
    ddrphy_api_config(ddr_param);
}

static void print_ddrphy_fsm(void)
{
    char buf[128] = {0};
    int ret;
    u_app_fw_ctrl_api_csr18 csr18 = {.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR18_REG)};
    UART_PRINTF(buf, sizeof(buf), "ddrphy init flow %u failed\r\n", csr18.bits.sub0_fsm_api);
}

s32 ddrphy_init(ddr_param_s *ddr_param)
{
    u32 count = 0;
    char buf[DDRC_PRINT_BUF_SIZE] = { 0 };
    u_app_fw_ctrl_api_csr0 csr0 = {};
    u_app_fw_ctrl_api_csr19 csr19 = {};

    ddrphy_power_up();

    // Include key registers, fw ctrl api and so on.
    if (load_ddrphy_fw_to_sram(ddr_param->ddr_freq)) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "load ddr phy fw failed\r\n!!");
        return -EINVAL;
    }

    ddrphy_init_config(ddr_param);

    // Config enable api
    csr0.bits.phy_init_en_api = 1;
    writel(csr0.u32, DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR0_REG);

    // wait fw done. The typical timeout interval is xxms.
    do {
        csr0.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR0_REG);
        udelay(1);
        if (count++ > FW_FUNC_TIMEOUT_INTERVAL) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "DDR Subsys initialization is timeout!!\r\n");
            return -EINVAL;
        }
    } while (csr0.bits.phy_init_en_api);

    /* 19: CSR19 */
    csr19.u32 = readl(DDRPHY_REG_ADDR + APP_FW_CTRL_API_CSR19_REG);
    if (!csr19.bits.phy_init_success_status_api) {
        UART_PRINTF(buf, sizeof(buf), "Exception Message API value:0x%08x\r\n", csr19.bits.exception_msg_api);
        print_ddrphy_fsm();
        uart_early_puts(CONFIG_SYS_UART_NUM, "DDR Subsys initialization failed!!\r\n");
        return -EINVAL;
    }
    uart_early_puts(CONFIG_SYS_UART_NUM, "DDR Subsys initialization success!!\r\n");
    return 0;
}