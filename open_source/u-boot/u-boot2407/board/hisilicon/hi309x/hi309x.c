// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Hi309x uboot platform specific APIs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <hi309x_common.h>
#include "ddr2.h"
#include "pll_api.h"
#include "bd_info.h"
#include "env.h"
#define SYSCNT_ENABLE_VAL ((1UL << 8) | 0x1)

/* 对内存重新划分，在board cfg里面新增加了bmc类型，需要兼容在此之前的单板，
下面2个数组列出了在此之前的所有单板 */
#define HOST_PCHPROTO_ESPI 0x1
#define HI309x_ENV_SIZE 512
#define PTE_BLOCK_AP_R (2 << 6)
#define PTE_BLOCK_AP_RW (0 << 6)
#define MMU_ATTR_DEVICE_NGNRNE (PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE))
#define MMU_ATTR_DEVICE (PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRE))
#define MMU_ATTR_UNCACHE_UNSHARE (PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) | PTE_BLOCK_NON_SHARE)
#define MMU_ATTR_UNCACHE_SHARE (PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) | PTE_BLOCK_INNER_SHARE)
#define MMU_ATTR_CACHE_UNSHARE (PTE_BLOCK_MEMTYPE(MT_NORMAL) | PTE_BLOCK_NON_SHARE)
#define MMU_ATTR_CACHE_SHARE (PTE_BLOCK_MEMTYPE(MT_NORMAL) | PTE_BLOCK_INNER_SHARE)
#define MMU_ACCESS_NONE (PTE_BLOCK_AP_RW)
#define MMU_ACCESS_R (PTE_BLOCK_AF | PTE_BLOCK_UXN | PTE_BLOCK_PXN | PTE_BLOCK_AP_R)
#define MMU_ACCESS_RW (PTE_BLOCK_AF | PTE_BLOCK_UXN | PTE_BLOCK_PXN | PTE_BLOCK_AP_RW)
#define MMU_ACCESS_RWX (PTE_BLOCK_AF | PTE_BLOCK_AP_RW)
#define MMU_ACCESS_RX (PTE_BLOCK_AF | PTE_BLOCK_AP_R)
#define PCIE_CTRL8 0xcd0e020
#define PCIE_CREDIT_CLOSE 0x20000

#define BOOT_FROM_SFC  0x0
#define BOOT_FROM_LBUS 0x1
#define BOOT_FROM_EMMC 0x2

static struct mm_region g_hi309x_mem_map[] = {
    {
        /* BOOT AREA */
        .virt = 0x0,
        .phys = 0x0,
        .size = 0x08000000,
        .attrs = MMU_ATTR_DEVICE_NGNRNE | MMU_ACCESS_RWX,
    },
    {
        /* ROM */
        .virt = 0x08000000,
        .phys = 0x08000000,
        .size = 0x100000,
        .attrs = MMU_ATTR_CACHE_SHARE | MMU_ACCESS_R,
    },
    {
        /* SRAM */
        .virt = 0x08100000,
        .phys = 0x08100000,
        .size = 0x100000,
        .attrs = MMU_ATTR_CACHE_SHARE | MMU_ACCESS_RWX,
    },
    {
        /* Secure SRAM */
        .virt = 0x08200000,
        .phys = 0x08200000,
        .size = 0x100000,
        .attrs = MMU_ATTR_CACHE_SHARE | MMU_ACCESS_RWX,
    },
    {
        /* Registers */
        .virt = 0x08300000,
        .phys = 0x08300000,
        .size = 0x27D00000,
        .attrs = MMU_ATTR_DEVICE_NGNRNE | MMU_ACCESS_RW,
    },
    {
        /* Local bus ,SFC */
        .virt = 0x30000000,
        .phys = 0x30000000,
        .size = 0x50000000,
        .attrs = MMU_ATTR_DEVICE_NGNRNE | MMU_ACCESS_RWX,
    },
    {
        /* ddr cache */
        .virt = 0x80000000,
        .phys = 0x80000000,
        .size = 0x80000000,
        .attrs = MMU_ATTR_CACHE_SHARE | MMU_ACCESS_RWX,
    },
    {
        /* DDR */
        /* List terminator */
        0,
    }
};

struct mm_region *mem_map = g_hi309x_mem_map;

/* disable  L3cache */
static void disable_l3_pctl(void)
{
    asm volatile("mrs x0, S3_0_c15_c1_4"
                 :
                 :
                 : "x0");
    asm volatile("mov x1, #0xc00"
                 :
                 :
                 : "x1");
    asm volatile("bic x0, x0, #0xc00"
                 :
                 :
                 : "x0");
    asm volatile("orr x0, x0, #0x1000"
                 :
                 :
                 : "x0");
    asm volatile("msr S3_0_c15_c1_4, x0"
                 :
                 :
                 : "x0");
}

static void close_pci_credit(void)
{
    #ifndef CONFIG_HI3095
    writel(PCIE_CREDIT_CLOSE, PCIE_CTRL8);
    #endif
}


/* Check if init_flag is set, if set, return 1 else return 0 */
int sys_init_flag_check(unsigned int init_flag)
{
    unsigned int sys_init_flag;

    sys_init_flag = readl(SYSCTL_A55_INFO0_BASE);
    if (sys_init_flag & init_flag) {
        return 1;
    }

    return 0;
}

/* set init_flag */
void sys_init_flag_set(unsigned int init_mask, unsigned int init_flag)
{
    unsigned int sys_init_flag;

    sys_init_flag = readl(SYSCTL_A55_INFO0_BASE);
    sys_init_flag &= ~init_mask;
    sys_init_flag |= init_flag;
    writel(sys_init_flag, SYSCTL_A55_INFO0_BASE);
}

/* get init_flag */
unsigned int sys_inif_flag_get(unsigned int mask, unsigned int bit_off)
{
    unsigned int sys_init_flag;

    sys_init_flag = readl(SYSCTL_A55_INFO0_BASE);
    sys_init_flag &= mask;
    sys_init_flag >>= bit_off;
    return sys_init_flag;
}

/* delay without timer */
void early_udelay(unsigned long usec)
{
    volatile unsigned long count;

    count = usec * 1000; /* 1GHZ 执行一条命令消耗1ns 1000倍表示us */
    while (count-- != 0) {
        asm volatile("nop");
    }

    return;
}

/* check boot mode,if low_temp return 1; else return 0 */
static int is_low_temp_routine(void)
{
    unsigned int ppll0_ctrl1_reg;

    ppll0_ctrl1_reg = readl(SYSCTL_PPLL0_CTRL1_BASE);
    ppll0_ctrl1_reg &= 0xFFF;

    /*
     * the value of fbdiv indicates that:
     * 0x50 -> APB 100Mhz
     * 0x3c -> APB 75Mhz (low temperature routine)
     */
    if (ppll0_ctrl1_reg == 0x3C) {
        return 1;
    }

    return 0;
}

static void low_temperature_process(void)
{
    u32 reg_val;

    if (!is_low_temp_routine()) {
        return;
    }

    /* PPLL0 works on 1.5Ghz so that lp_clk is 300Mhz, fix clock div for special modules */
    reg_val = readl(SYSCTL_USB_REF_CLK_CFG_BASE);
    reg_val &= ~(USB_PHY_CLK_DIV_MASK);
    reg_val |= (USB_PHY_CLK_DIV_LOW_TEMP);
    writel(reg_val, SYSCTL_USB_REF_CLK_CFG_BASE);
}

void system_counter_enable(void)
{
    writel(CONFIG_SYS_REF_CLOCK_FREQ, SYSCNT_FREQ_TBL_REG_BASE);
    writel(SYSCNT_ENABLE_VAL, SYSCNT_CTL_REG_BASE);
}

void system_critical_module_dis_reset(void)
{
    /* host rtc, mctp,gpu, vce, pcie1,pcie0 */
    writel(0x7f, HOST_RST_DISABLE_BASE);
}

/* SOC level init */
int mach_cpu_init(void)
{
    system_counter_enable();
    #ifndef CONFIG_HI3095
    system_critical_module_dis_reset();
    #endif
    return 0;
}

static int get_boot_core_by_rvba(void)
{
    if (readl(A55_CORE0_RVBA)) {
        return BOOT_CORE_SECURE_M3;
    }

    return BOOT_CORE_A55;
}

/*
 * BIT0 represents booting core 0 - A55 1 - secure M3
 * If booting from Secure M3
 * env bootcmd is set to run_linux(booti kernel_addr initrd_addr dtb_addr)
 * since kernel, initrd and dtb is already loaded at DDR by secure M3
 *
 */
int get_boot_core(void)
{
    #ifndef CONFIG_HI3095
    unsigned int secure_en;
    unsigned int boot_strap;
    unsigned int boot_medium;
    unsigned int boot_core;

    boot_strap = readl(SYSCTL_STRAP_STATUS_BASE);
    /* Boot strap bit[1:0] indicates whether the system is booted from sfc or localbus or emmc */
    boot_medium = boot_strap & 0x3;
    /* Boot strap bit2 indicates whether the system is booted from Secure M3(1) or A55(0)
     * if strap bit[1:0] is not 10(boot from emmc) */
    boot_core = boot_strap & 0x4;
    /* Boot define bit0 indicates whether efuse secure bits are burned */
    secure_en = readl(SYSCTL_BOOT_DEFINE_BASE) & 0x1;
    if (secure_en || boot_core || (boot_medium == BOOT_FROM_EMMC)) {
        return BOOT_CORE_SECURE_M3;
    }

    return BOOT_CORE_A55;
    #else
    return get_boot_core_by_rvba();
    #endif
}

unsigned int get_boot_media_type(void)
{
    unsigned int boot_media;

    boot_media = readl(SYSCTL_STRAP_STATUS_BASE) & 0x3;
    /* define BOOT mode equal reg bit01 */
    return boot_media;
}

int misc_init_r(void)
{
    int boot_core;
    unsigned int boot_media = get_boot_media_type();

    boot_core = get_boot_core();
    /* The boot core is safe m3 and boot media is sfc, use cramfs parsing */
    if ((boot_core == BOOT_CORE_SECURE_M3) && (boot_media == BOOT_MODE_SFC)) {
        printf("sfc boot mode\n");
        env_set("bootcmd", "run hi309x_sfc_fitimage_boot");
    }

    return 0;
}

void sys_reset_reason(void)
{
    return;
}

/* init uart */
#ifdef CONFIG_BOARD_EARLY_INIT_F
void uart_early_init(void)
{
    unsigned int uart_src_clk = CONFIG_SYS_APB_CLOCK_FREQ;
    struct uart_cfg cfg = {
        8,  /* Data length: 8 */
        0,  /* Stop bit: 1 */
        0,  /* Parity Enable: 0 */
        0,  /* Parity Select: NA */
        CONFIG_BAUDRATE
    };

    #ifndef CONFIG_HI3095
    unsigned int lpsc_crg_div_ctrl;
    unsigned int apb_div_cnt;

    lpsc_crg_div_ctrl = readl(LP_SUBSYS_CRG_DIV_CTRL_BASE);
    lpsc_crg_div_ctrl &= ~LPSC_APB_DIV_MASK;
    apb_div_cnt = ((lpsc_crg_div_ctrl >> 20) & 0xF);  /* bit[23:20] -> apb_clk_div_cnt, 0XF is 4bit */

    low_temperature_process();
    if (sys_init_flag_check(PLL_INIT_DONE) && is_low_temp_routine()) {
        /* If chip is used under low-temperature condition and apb_div_cnt is 0x4 APB is 75Mhz */
        if (apb_div_cnt == 0x4) {
            uart_src_clk = CONFIG_SYS_APB_CLOCK_FREQ_LOW_TEMP;
        }
    }

    /* Write IOCFG to 0 for uart2 */
    writel(0x0, 0x874506c);
    writel(0x0, 0x8745070);
    #else
#ifdef CONFIG_PLATFORM_MODE_ASIC
        if (sys_init_flag_check(PLL_INIT_DONE) == 0) {
            /* if PLL not inited,APB is 5MHz for ASIC */
            uart_src_clk = CONFIG_SYS_APB_BYPASS_CLOCK_FREQ;
            cfg.baudrate = CONFIG_BAUDRATE_LOW;
        }

        /* 0x18960020、0x18960024 iocfg for uart2 */
        writel(0, 0x18960020);
        writel(0, 0x18960024);
#endif
     #endif
    (void)uart_init(CONFIG_SYS_UART_NUM, &cfg, uart_src_clk);
}

int board_early_init_f(void)
{
    uart_early_init();
    return 0;
}
#endif
void hi309x_pcie_init(void);
int board_init(void)
{
    #ifndef CONFIG_HI3095
    hi309x_pcie_init();
    #endif
    disable_l3_pctl();
    close_pci_credit();
    dboot_info_show();
    sys_reset_reason();

    bdinfo_init();

    return 0;
}

/* close chip watchdog */
void wdg_disable(void)
{
    unsigned int wd_ctrl;

    /* disable all watchdog */
    writel(0x0, WDG0_CONTROL_BASE);
    writel(0x0, WDG1_CONTROL_BASE);
    writel(0x0, WDG2_CONTROL_BASE);
    writel(0x0, WDG3_CONTROL_BASE);
    writel(0x0, WDG4_CONTROL_BASE);

    /* unlock wdg5 */
    writel(WDG_UNLOCK_VALUE, WDG5_LOCK_BASE);
    /* set wdg5 timeout 60s */
    writel(WDG5_UBOOT_TIMEOUT, WDG5_FEED_BASE);
    /* enable wdg5 */
    writel(WDG_ENABLE_VALUE, WDG5_CONTROL_BASE);
    /* lock wdg5 */
    writel(WDG_LOCK_VALUE, WDG5_LOCK_BASE);

    if (BOOT_CORE_A55 == get_boot_core()) {
        /*
         * If booted from A55, sec watchdog
         * heart beat output must be disabled
         * since sec watchdog timeout will pull
         * up the heart beat outpu signal
         */
        wd_ctrl = readl(SYSCTL_WDG_CTRL_BASE);
        wd_ctrl &= ~WDG6_OUT_EN_MASK;
        writel(wd_ctrl, SYSCTL_WDG_CTRL_BASE);
    }

    return;
}

/* load uboot */
void prepare_uboot(void)
{
    unsigned long long run_addr = CONFIG_TEXT_BASE;

    if (BOOT_CORE_SECURE_M3 == get_boot_core()) {
        return;
    }
    uart_early_puts(CONFIG_SYS_UART_NUM, "Booted from A55 core\r\n");
    (void)memcpy((void *)run_addr, (void *)UBOOT_COPY_ADDR, UBOOT_COPY_SIZE);

    return;
}

/* reset cpu */
void reset_cpu(void)
{
#ifdef CONFIG_HI309x_SECURE_BOOT
    u32 pcie0_rst_record = readl(SYSCTRL_PCIE0_RST_RECORD) & PCIE_RST_STATUS_MASK;
    u32 pcie1_rst_record = readl(SYSCTRL_PCIE1_RST_RECORD) & PCIE_RST_STATUS_MASK;
    /* Check whether the PCIE has been reset. */
    if ((pcie0_rst_record && pcie1_rst_record) == 0) {
        /* PCIe reset */
        writel(IOCFG_GPIO34_REUSE_MASK, IOCFG_REG_BASE + IOCFG_GPIO34_OFFSET);
        writel(IOCFG_GPIO35_REUSE_MASK, IOCFG_REG_BASE + IOCFG_GPIO35_OFFSET);
        writel(GPIO34_MASK, GPIO_BASE_ADDR + GPIO_CFG_DIR_OFFSET);
        writel(GPIO35_MASK, GPIO_BASE_ADDR + GPIO_CFG_OUTPUT_OFFSET);
    }
#endif
    /* unlock wdg5 */
    writel(WDG_UNLOCK_VALUE, WDG5_LOCK_BASE);
    /* disable wdg5 */
    writel(0, WDG5_CONTROL_BASE);
    /* set wdg5 timeout 0s */
    writel(0, WDG5_FEED_BASE);
    /* enable wdg5 */
    writel(WDG_ENABLE_VALUE, WDG5_CONTROL_BASE);
    /* lock wdg5 */
    writel(WDG_LOCK_VALUE, WDG5_LOCK_BASE);

    return;
}

/* Initialize CPLL(for A55 Cluster) and PPLL1(for ddrc_clk) */
void sys_pll_init(void)
{
    #ifdef CONFIG_HI3095
    sys_pll_v2_init();
    #else
    sys_pll_v1_init();
    #endif
}

int dram_init(void)
{
    #ifdef CONFIG_HI3095
    dram2_init();
    #endif

    return 0;
}
