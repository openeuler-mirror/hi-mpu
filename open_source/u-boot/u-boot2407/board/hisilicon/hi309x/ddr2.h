// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR drivers header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDR_1712_H__
#define __DDR_1712_H__

#include <hi309x_common.h>
#define ENABLE 1
#define DISABLE 0


#define DDRC_REG_BASE               0x18B00000UL
#define BASE_ADDR DDRC_REG_BASE
#define DDRC_PRINT_BUF_SIZE         512
#define DDRC_SUBSYS_REG_ADDR        0x18c00000
#define DDRC_TO_DDRSUBCYS_OFFSET    0x00100000
#define HI1712_DDR_FIRST_ADDR       0x80000000
#define MAX_RANK      8
#define REG_OFFSET   4
#define FW_FUNC_TIMEOUT_INTERVAL            3000000
#define APP_FW_CTRL_API_CSR0                0x0
#define DDRC_REG_ADDR                       0x18c00000
#define DDRC_DMC_REG_ADDR                   (DDRC_REG_ADDR + 0x34000)
#define DDRC_TOP_REG_ADDR                   (DDRC_REG_ADDR + 0x38000)
#define DDRC_IECC_REG_ADDR                  (DDRC_REG_ADDR + 0x36800)
#define DDRC_RASC_REG_ADDR                  (DDRC_REG_ADDR + 0x35000)
#define DDRPHY_REG_ADDR                     0x18b00000
#define DDRC_SEC_BASE                       (0x18C81000)
#define DDR_QIC_TBD_ADDR                    (0x18CA2020)
#define DDRC_PORT_NUM                       (8)
#define TBD_SEC_CTRL                        (DDRC_SEC_BASE + 0x20)
#define PORT_OFST                           (0x2000)
#define PORT_OFFSET(port)                   (PORT_OFST * (port))
#define CA_ERR_INJ_POS_MAX                  0x1B
#define CA_ERR_INJ_CMD_MAX                  0x1F
#define CA_ERR_INJ_NUM_MAX                  0xF
#define ECC_ERR_INJ_BANK_MAX                0x1F
#define ECC_ERR_INJ_COL_MAX                 0x3bf
#define INVALID_DATA 0xFFFFFFFF
#define ACCESS_BUS_WIDTH 4

#define WIDTH_0 0
#define WIDTH_2 2
#define WIDTH_3 3
#define WIDTH_4 4
#define WIDTH_5 5
#define WIDTH_7 7
#define WIDTH_8 8
#define WIDTH_9 9
#define WIDTH_12 12
#define WIDTH_13 13
#define WIDTH_14 14
#define WIDTH_16 16
#define WIDTH_17 17
#define WIDTH_20 20
#define WIDTH_24 24
#define WIDTH_31 31

#define  BIT_MSK_WIDTH (32)
#define  BIT_MSK(x) (0xFFFFFFFFU >> (32 - (x)))
#define  BIT_RANGE(s, e)  (BIT_MSK((e) - (s) + 1) << (s))
#define  BIT_(x) (0x1ULL << (x))
#define  GET_BIT(val, bit) (((val) >> (bit)) & 0x1)
#define  SET_BIT(val, bit) ((val) |= BIT_(bit))
#define  CLR_BIT(val, bit) ((val) &= ~BIT_(bit))
#define  SET_BITS(data, val, pos, len) ((data) = (((data) & (~(BIT_RANGE((pos), ((pos) + (len) - 1))))) | \
    (((unsigned int)(val) & BIT_MSK(len)) << (unsigned int)(pos))))
#define  GET_BITS(data, pos, len) (((data) & (BIT_RANGE((pos), ((pos) + (len) - 1)))) >> (pos))
#define CMD_SET_FORMAT1(CMD, CMD_DATA) ((u32)(CMD) | ((u32)(CMD_DATA) << 8))
#define mbt_cmd_set_row_col_bank(row, col, bank)   (CMD_SET_FORMAT1(MBT_CMD_SET_ROW_COL_BANK_BITS, \
    (row) | ((col) << 8) | ((bank) << 16)))

typedef enum {
    DDR_FREQ_4000_MBPS,
    DDR_FREQ_3600_MBPS,
    DDR_FREQ_3200_MBPS,
    DDR_FREQ_2933_MBPS,
    DDR_FREQ_2666_MBPS,
    DDR_FREQ_2400_MBPS,
    DDR_FREQ_2133_MBPS,
    DDR_FREQ_1866_MBPS,
    DDR_FREQ_1600_MBPS,
    DDR_FREQ_END,
} ddr_freq_e;

typedef enum {
    DDR_2GBIT,
    DDR_4GBIT,
    DDR_8GBIT,
    DDR_16GBIT,
    DDR_24GBIT,
    DDR_32GBIT,
    DDR_64GBIT,
    DDR_SINGLE_DRAM_TYPE_END,
} ddr_single_dram_type_e;

typedef enum {
    DDR4,
    DDR5,
    DDR_TYPE_END
} ddr_type_e;

typedef struct {
    u32 ca_mode;
    u32 training_bitmap;
    u32 dmc_takeover;
    u32 ddr_freq;
} ddr_usr_cfg_s;

typedef enum {
    DDR_X16,
    DDR_X8,
    DDR_WIDTH_TYPE_END,
} ddr_width_type_e;

typedef enum {
    DDR_1RANK,
    DDR_2RANK,
    DDR_RANK_TYPE_END,
} ddr_rank_type_e;

typedef enum {
    DDR_VOLUMN_4GB,
    DDR_VOLUMN_8GB,
    DDR_VOLUMN_1GB,
    DDR_VOLUMN_2GB,
    DDR_VOLUMN_TYPE_END,
} ddr_volumn_type_e;

typedef struct {
    ddr_type_e ddr_type;
    ddr_freq_e ddr_freq;
    ddr_width_type_e ddr_width_type;
    ddr_volumn_type_e ddr_volumn_type;
    ddr_rank_type_e ddr_rank_type;
    u32 dmc_takeover;
} ddr_param_s;

void dram2_init(void);
void gds_training(void);
void ddr_init_finish_cmd(void);
u32 bdinfo_get_ddr_row_bit(void);
ddr_usr_cfg_s* get_usr_cfg(void);
u32 get_max_rank(void);
bool is_valid_ddr_freq(u32 freq);
u32 bdinfo_get_single_dram_size(void);
#endif