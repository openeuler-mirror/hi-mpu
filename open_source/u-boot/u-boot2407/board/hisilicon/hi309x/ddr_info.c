// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR Memory initialization
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <dm.h>
#include "ddr2.h"
#include "ddr2_phy.h"
#include "uart_printf.h"
#include "configs/hi309x_memmap.h"
#include "ddr_info.h"

static unsigned long get_ddr_size(void)
{
    bdinfo_init();
    return bdinfo_get_ddr_size();
}

static u32 get_ddr_ecc_state(void)
{
    bdinfo_init();
    return bdinfo_get_ddr_ecc();
}

unsigned long get_ramdisk_size(void)
{
#ifdef IBMC_RAMDISK_SIZE
    return IBMC_RAMDISK_SIZE;
#endif

    return 0;
}

unsigned long get_ddr_rsv_size(void)
{
    return IBMC_SYS_RSV_SIZE + get_ramdisk_size();
}

int dram_init_banksize(void)
{
    unsigned char *spin_table_addr = (unsigned char *)CPU_RELEASE_ADDR;
    unsigned long ddr_size;
    unsigned long ddr_rsv_size;
    unsigned long ddr_ecc_size = 0;
    char buf[128] = {0};

    ddr_rsv_size = get_ddr_rsv_size();
    ddr_size = get_ddr_size();
    /* 计算ecc空间 */
    if (get_ddr_ecc_state()) {
        ddr_ecc_size = ddr_size >> 0x4; /* ecc开启, 右移3位 1/8空间是计算ecc空间 */
    }
    UART_PRINTF(buf, sizeof(buf), "ddr size is 0x%llx\r\n", ddr_size);

    gd->bd->bi_dram[0].start = CFG_SYS_SDRAM_BASE;
    gd->bd->bi_dram[0].size = (ddr_size - ddr_rsv_size) - ddr_ecc_size;
    UART_PRINTF(buf, sizeof(buf), "bi_dram[0].size is 0x%llx, ddr_ecc_size is 0x%llx, ddr_rsv_size is 0x%llx", \
    gd->bd->bi_dram[0].size, ddr_ecc_size, ddr_rsv_size);

    (void)memset(spin_table_addr, 0, CPU_RELEASE_ADDR_LEN);

    return 0;
}