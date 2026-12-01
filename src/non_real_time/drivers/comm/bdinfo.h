// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Public module bdinfo header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __BDINFO_H__
#define __BDINFO_H__
#include "board_info.h"
#define DDR_8G_SIZE 0x1

enum {
    BDINFO_HOST_PCHPROTO_LPC = 0,
    BDINFO_HOST_PCHPROTO_ESPI,
    BDINFO_HOST_PCHPROTO_UCMI,
    BDINFO_HOST_PCHPROTO_PCIE,
    BDINFO_HOST_PCHPROTO_LOCALBUS,
    BDINFO_HOST_PCHPROTO_UNKNOWN,
};

/* 需要配置IO复用的IP编码 */
typedef enum {
    IO_MULTI_UART0 = 0,
    IO_MULTI_UART1,
    IO_MULTI_UART2,
    IO_MULTI_UART3,
    IO_MULTI_UART4,
    IO_MULTI_UART5 = 5,
    IO_MULTI_UART6,
    IO_MULTI_UART7,
    IO_MULTI_I2C0,
    IO_MULTI_I2C1,
    IO_MULTI_I2C2 = 10,
    IO_MULTI_I2C3,
    IO_MULTI_I2C4,
    IO_MULTI_I2C5,
    IO_MULTI_I2C6,
    IO_MULTI_I2C7 = 15,
    IO_MULTI_I2C8,
    IO_MULTI_I2C9,
    IO_MULTI_I2C10,
    IO_MULTI_I2C11,
    IO_MULTI_I2C12 = 20,
    IO_MULTI_I2C13,
    IO_MULTI_I2C14,
    IO_MULTI_I2C15,
    IO_MULTI_IPMB0_T_I2C,
    IO_MULTI_IPMB1_T_I2C = 25,
    IO_MULTI_IPMB2_T_I2C,
    IO_MULTI_IPMB3_T_I2C,
    IO_MULTI_IPMB0_R_LOCALBUS,
    IO_MULTI_IPMB1_R_LOCALBUS,
    IO_MULTI_IPMB2_R_LOCALBUS = 30,
    IO_MULTI_IPMB3_R_LOCALBUS,
    IO_MULTI_SMBUS,
    IO_MULTI_SPI0_CS0,
    IO_MULTI_SPI0_CS1,
    IO_MULTI_SPI1_CS0_T_SFC = 35,
    IO_MULTI_SPI1_CS1_T_SFC,
    IO_MULTI_SPI1_CS0_R_EMMC,
    IO_MULTI_SPI1_CS1_R_EMMC,
    IO_MULTI_SGPIO0,
    IO_MULTI_SGPIO1 = 40,
    IO_MULTI_PF_PAD0,   /* ALERT: do not add any macros inside PWM PAD0-28 */
    IO_MULTI_PF_PAD1,
    IO_MULTI_PF_PAD2,
    IO_MULTI_PF_PAD3,
    IO_MULTI_PF_PAD4 = 45,
    IO_MULTI_PF_PAD5,
    IO_MULTI_PF_PAD6,
    IO_MULTI_PF_PAD7,
    IO_MULTI_PF_PAD8,
    IO_MULTI_PF_PAD9 = 50,
    IO_MULTI_PF_PAD10,
    IO_MULTI_PF_PAD11,
    IO_MULTI_PF_PAD12,
    IO_MULTI_PF_PAD13,
    IO_MULTI_PF_PAD14 = 55,
    IO_MULTI_PF_PAD15,
    IO_MULTI_PF_PAD16,
    IO_MULTI_PF_PAD17,
    IO_MULTI_PF_PAD18,
    IO_MULTI_PF_PAD19 = 60,
    IO_MULTI_PF_PAD20,
    IO_MULTI_PF_PAD21,
    IO_MULTI_PF_PAD22,
    IO_MULTI_PF_PAD23,
    IO_MULTI_PF_PAD24 = 65,
    IO_MULTI_PF_PAD25,
    IO_MULTI_PF_PAD26,
    IO_MULTI_PF_PAD27,
    IO_MULTI_SFC0_CS0,
    IO_MULTI_SFC0_CS1 = 70,
    IO_MULTI_SFC1_CS0,
    IO_MULTI_SFC1_CS1,
    IO_MULTI_PECI,
    IO_MULTI_DMAC,
    IO_MULTI_JLC1_T_SDIO = 75,
    IO_MULTI_JLC1_R_RMII,
    IO_MULTI_CANBUS0,
    IO_MULTI_CANBUS1,
    IO_MULTI_EMMC,
    IO_MULTI_SDIO = 80,
    IO_MULTI_USB_VBUS,
    IO_MULTI_RMII0,
    IO_MULTI_RMII1,
    IO_MULTI_MDIO,
    IO_MULTI_ESPI = 85,
    IO_MULTI_LPC,
    IO_MULTI_VGA_SYNC,
    IO_MULTI_VGA_SCL_SDA,
    IO_MULTI_HOSTRTC,
    IO_MULTI_VCE_PIN_CAPTURE = 90,
    IO_MULTI_BMC_UNSE_RST0_N,
    IO_MULTI_INT,
    IO_MULTI_LOCALBUS_CS0,
    IO_MULTI_LOCALBUS_CS1,
    IO_MULTI_LOCALBUS_CS2 = 95,
    IO_MULTI_LOCALBUS_CS3,
    IO_MULTI_LOCALBUS_CPLD,
    IO_MULTI_LOCALBUS_NORFLASH,
    IO_MULTI_CHIP_ACTIVE,
    IO_MULTI_SFC0_CS0_NO_WPHOLD = 100,
    IO_MULTI_SFC0_CS1_NO_WPHOLD,
    IO_MULTI_SFC1_CS0_NO_WPHOLD,
    IO_MULTI_SFC1_CS1_NO_WPHOLD,
    IO_MULTI_UART12,
    IO_MULTI_UART13 = 105,
    IO_MULTI_MODULE_MAX = 106
}IoMultiModuleId;

/* IO复用配置信息 */
typedef struct {
    u16 module_id;                       /* 对应IoMultiModuleId */
    u32 debug_flag;                      /* 是否打印配置信息: 0: 不打印; 1: 打印 */

    u32 reg_cnt;                           /* 需要配置的实际寄存器数目 */
    u32 reg_type[IO_MULTI_REG_MAX_CNT];    /* support:LP,IOR,IOT,要求寄存器的属性只能是RO\RW */
    u32 reg_offset[IO_MULTI_REG_MAX_CNT];
    u32 reg_mask[IO_MULTI_REG_MAX_CNT];
    u32 reg_val[IO_MULTI_REG_MAX_CNT];
}io_multi_cfg_s;

#define VALID_MASK_BIT_NUM     (32)

#define USE_MODULE_MASK_NUM    ((IO_MULTI_MODULE_MAX - 1) / VALID_MASK_BIT_NUM + 1)

/* board cfg info */
typedef struct {
    u32 board_type;
    u32 plat_id;
    u32 board_id;
    u32 pcb_ver;
    u32 use_module_mask[USE_MODULE_MASK_NUM];
}bd_cfg_info;

/* boot_cfg definition, corresponding to sysctrl register: INITIAL_INF_REG */
typedef union {
    struct {
        unsigned int single_chip : 1; /* [0] BMC primary/secondary indication. */
        unsigned int pcb_ver : 3;     /* [1..3] PCB version number. */
        unsigned int board_id : 8;    /* [4..11] board id. */
        unsigned int platform_id : 4; /* [12..15] platform id. */
        unsigned int ddr_size : 2;    /* [16..17] memory capacity. */
        unsigned int ddr_bits : 1;    /* [18] memory bus width mode. */
        unsigned int debug_gmac : 1;  /* [19] debug ethernet port indication. */
        unsigned int system_type : 1; /* [20] system type indication/VGA usage indication. */
        unsigned int ddr_ecc : 1;     /* [21] DDR ECC function configuration. */
        unsigned int is_espi : 1;     /* [22] eSPI/LPC function configuration. */
        unsigned int board_type : 1;  /* [23] card insertion indication. */
        unsigned int reserved : 8;    /* [24..31] */
    } v1_bits;

    struct {
        unsigned int pcb_ver : 3;     /* [1..3] PCB 版本号 */
        unsigned int board_id : 8;    /* [4..11] 单板ID */
        unsigned int platform_id : 4; /* [12..15] 平台ID */
        unsigned int ddr_size : 2;    /* [16..17] 内存容量 */
        unsigned int ddr_bits : 1;    /* [18] 内存位宽模式 */
        unsigned int ddr_rank : 1;    /* [19] ddr rank模式 */
        unsigned int ddr_mode : 1;    /* [20] DDR4/DDR5功能使用指示 */
        unsigned int host_mgn : 2;    /* [21..22] 主机管理模式 */
        unsigned int debug_gmac : 1;  /* [23] 调试网口指示 */
        unsigned int system_type : 1; /* [24] 系统类型指示/VGA使用指示 */
        unsigned int ddr_ecc : 1;     /* [25] DDR ECC功能配置 */
        unsigned int ddr_rate : 2;    /* [26..27] DDR速率配置 */
        unsigned int rsvd28_29 : 2;   /* [28..29] Reserved28-29 */
        unsigned int is_espi : 1;     /* [30] eSPI/LPC功能配置 */
        unsigned int ddr_cfg : 2;     /* [31..32] 内存链路默认参数:RTT/RON等参数 */
    } v2_bits;

    unsigned int val;
} boot_cfg_info_s;

/* configuration module io pin multiplexing information. */
extern s32 bdinfo_set_module_iocfg(u16 module_id);

/* get board_id. */
extern u32 bdinfo_get_board_id(void);

/* get platform_id. */
extern u32 bdinfo_get_platform_id(void);

/* get pcb version number. */
extern u32 bdinfo_get_pcb_ver(void);

/* get board type. */
extern u32 bdinfo_get_board_type(void);

extern s32 bdinfo_get_host_pchproto(void);

/* get board system type. */
extern u32 bdinfo_get_system_type(void);

/* get board boot_cfg pin information. */
extern u32 bdinfo_get_boot_cfg_info(void);

extern s32 bdinfo_get_ioreg_val_by_index(u16 module_id, u32 reg_index, u32 *val);

extern s32 bdinfo_iocfg_check(u16 module_id);

extern u32 bdinfo_get_ddr_size_index(void);

extern s32 bdinfo_cfg_init(void);

extern s32 bdinfo_cfg_exit(void);

extern s32 bdinfo_cur_board_moduleid_is_used(u32 module_id);

#endif /* __BDINFO_H__ */