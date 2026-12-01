/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: HiBMC platform specific header files
 * Author: MPU Team
 */
#ifndef __HIBMC_PLAT_H__
#define __HIBMC_PLAT_H__
#include <common/bl_common.h>

#define HIBMC_CHIP_VERSION_BASE 0x188003c4

typedef enum {
    CHIP_HI1711=1,
    CHIP_HI1712=2,
} hibmc_chip_version;

static inline hibmc_chip_version hibmc_get_chip_version(void)
{
    return (*(volatile unsigned int *)(HIBMC_CHIP_VERSION_BASE) == 0x5a5a5a5a) ? CHIP_HI1712 : CHIP_HI1711;
}

/* hibmc APB clock frequency */
#ifndef PLATFORM_MODE_ASIC
#define CONFIG_SYS_CPU_FREQ                 ((hibmc_get_chip_version() == CHIP_HI1712) ? 25000000 : 1000000000)
#define CONFIG_SYS_APB_CLOCK_FREQ           ((hibmc_get_chip_version() == CHIP_HI1712) ? 25000000 : 100000000)
#define CONFIG_SYS_REF_CLOCK_FREQ           ((hibmc_get_chip_version() == CHIP_HI1712) ? 25000000 : 100000000)
#define CONFIG_SYS_APB_CLOCK_FREQ_LOW_TEMP  75000000
#else
#define CONFIG_SYS_CPU_FREQ                 1000000000
#define CONFIG_SYS_APB_CLOCK_FREQ           100000000
#define CONFIG_SYS_REF_CLOCK_FREQ           100000000
#define CONFIG_SYS_APB_CLOCK_FREQ_LOW_TEMP  75000000
#endif
#define CONFIG_SYS_UART_NUM                 2

/* hibmc regs base define */
#define SYSCTL_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18950000UL : 0x08740000UL)
#define LP_SUBSYS_REG_BASE          ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18800000UL : 0x0871D000UL)
#define HP_SUB_CSR_BASE_ADDR        ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x1C030000UL : 0x0cd0c000UL)
#define A55_REG_BASE                ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x19402000UL : 0x14000000UL)
#define FCM_PMCTRL_CSR_BASE_ADDR    ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x19408000UL : 0x14009000UL)
#define GICD_BASE_ADDR              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x1A000000UL : 0x24000000UL)
#define GICR_BASE_ADDR              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x1A040000UL : 0x24040000UL)
#define HISFC0_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18220000UL : 0x08640000UL)
#define HISFC1_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18230000UL : 0x08600000UL)
#define IO_CONFIG_R_BASE_ADDR       ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18800000UL : 0x0876e000UL)
#define IO_CONFIG_T_BASE_ADDR       ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18800000UL : 0x08745000UL)
#define MDIO_BASE_ADDR              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x183f0000UL : 0x08747000UL)
#define DDRC_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18B00000UL : 0x08780000UL)
#define MAC_BASE_ADDR               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x1d200000UL : 0x0cd00000UL)
#define SYSCNT_CTL_REG_BASE         ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x19400000UL : 0x14002000UL)
#define UART0_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18109000UL : 0x0872A000UL) /* LPC_UART */
#define UART1_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x1810a000UL : 0x0872B000UL) /* LPC_UART */
#define UART2_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18330000UL : 0x08710000UL)
#define UART3_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18340000UL : 0x08711000UL)
#define UART4_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18350000UL : 0x08743000UL)
#define UART5_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18360000UL : 0x08744000UL)
#define UART6_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18370000UL : 0x0875D000UL)
#define UART7_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18380000UL : 0x0875E000UL)
#define UART8_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18760000UL : 0UL)
#define UART9_REG_BASE              ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18770000UL : 0UL)
#define UART10_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18780000UL : 0UL)
#define UART11_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18790000UL : 0UL)
#define UART12_REG_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x187a0000UL : 0UL)
#define WDG0_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18700000UL : 0x08763000UL)
#define WDG1_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18710000UL : 0x08764000UL)
#define WDG2_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18720000UL : 0x08765000UL)
#define WDG3_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18730000UL : 0x08766000UL)
#define WDG4_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18740000UL : 0x08767000UL)
#define WDG5_REG_BASE               ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18750000UL : 0x08768000UL)

/* hibmc sram base define */
#define HIBMC_SRAM_BASE             ((hibmc_get_chip_version() == CHIP_HI1712) ? 0x18000000UL : 0x08100000UL)

/* hibmc interrupt num define */
#define HIBMC_INT_MAX_NUM 32
/* use WDG5 as FIQ */
#define HI1711_WDT5_S 141
#define HI1712_WDT5_S 83
#define HIBMC_WDT5_S ((hibmc_get_chip_version() == CHIP_HI1712) ? HI1712_WDT5_S : HI1711_WDT5_S)
/* use SGI8 as inter-core communication  */
#define HIBMC_SGI8_S 8

void hibmc_plat_init(void);

#endif