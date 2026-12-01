// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * SOL driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/console.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/clk.h>
#include <linux/slab.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include "comm_knl_api.h"
#include "bdinfo.h"
#include "lp_subsys_csr_addr_define.h"
#include "ddr_memmap.h"
#include "sol_csr_addr_define.h"
#include "sol_c_union_define.h"
#include "sol_usr_api.h"
#include "hisi_uart_sol.h"

#define DEFAULT_RX_BUF_POINT 0x88800000
#define DEFAULT_TX_BUF_POINT 0x85800000
#define SOL_RX_DEFAULT_SIZE     0x7
#define SOL_TX_DEFAULT_SIZE     0x7

static const u32 g_sol_mem_len[] = {
    256 * 1024,       /* 0.25M = 256 * 1024 */
    512 * 1024,       /* 0.5M  = 512 * 1024 */
    1024 * 1024,      /* 1M    = 1024 * 1024  */
    2 * 1024 * 1024,  /* 2M    = 2 * 1024 * 1024 */
    4 * 1024 * 1024,  /* 4M    = 4 * 1024 * 1024 */
    8 * 1024 * 1024,  /* 8M    = 8 * 1024 * 1024 */
    16 * 1024 * 1024, /* 16M   = 16 * 1024 * 1024 */
    32 * 1024 * 1024, /* 32M   = 32 * 1024 * 1024 */
};

static uart_sol_dev_s g_sol_dev;

static sol_mem_info g_sol_ddr_info[SOL_MAX_DEV_NUM] = {
    { /* hostuart1_sol */
        .tx_start_addr = DDR_SOL_UART1_TX_ADDR,
        .tx_size = 0x4,
        .rx_start_addr = DDR_SOL_UART1_RX_ADDR,
        .rx_size = 0x2,
    },
    { /* uart2_sol */
        .tx_start_addr = DDR_SOL_UART2_TX_ADDR,
        .tx_size = 0x2,
        .rx_start_addr = DDR_SOL_UART2_RX_ADDR,
        .rx_size = 0x3,
    },
    { /* uart3_sol */
        .tx_start_addr = DDR_SOL_UART3_TX_ADDR,
        .tx_size = 0x2,
        .rx_start_addr = DDR_SOL_UART3_RX_ADDR,
        .rx_size = 0x3,
    },
    { /* uart4_sol */
        .tx_start_addr = DDR_SOL_UART4_TX_ADDR,
        .tx_size = 0x2,
        .rx_start_addr = DDR_SOL_UART4_RX_ADDR,
        .rx_size = 0x3,
    },
    { /* uart5_sol */
        .tx_start_addr = DDR_SOL_UART5_TX_ADDR,
        .tx_size = 0x5,
        .rx_start_addr = DDR_SOL_UART5_RX_ADDR,
        .rx_size = 0x3,
    },
    { /* uart6_sol */
        .tx_start_addr = DDR_SOL_UART6_TX_ADDR,
        .tx_size = 0x4,
        .rx_start_addr = DDR_SOL_UART6_RX_ADDR,
        .rx_size = 0x3,
    },
    { /* uart7_sol */
        .tx_start_addr = DDR_SOL_UART7_TX_ADDR,
        .tx_size = 0x3,
        .rx_start_addr = DDR_SOL_UART7_RX_ADDR,
        .rx_size = 0x4,
    },
    { /* hostuart14_sol */
        .tx_start_addr = DDR_SOL_UART8_TX_ADDR,
        .tx_size = 0x4,
        .rx_start_addr = DDR_SOL_UART8_RX_ADDR,
        .rx_size = 0x2,
    },
    { /* hisport0_uart_sol和hostuart1_sol复用 */
        .tx_start_addr = DDR_SOL_UART1_TX_ADDR,
        .tx_size = 0x4,
        .rx_start_addr = DDR_SOL_UART1_RX_ADDR,
        .rx_size = 0x2,
    },
    { /* hisport1_uart_sol和hostuart14_sol复用 */
        .tx_start_addr = DDR_SOL_UART8_TX_ADDR,
        .tx_size = 0x4,
        .rx_start_addr = DDR_SOL_UART8_RX_ADDR,
        .rx_size = 0x2,
    },
};
static bool sol_espi_inused(void)
{
    s32 pch_proto = bdinfo_get_host_pchproto();

    return pch_proto == BDINFO_HOST_PCHPROTO_ESPI;
}

static void sol_reset(u32 sol_dev)
{
    u32 reset_mask = 0;
    u32 reg_offset = 0;

    /* hostuart和hisport不支持复位sol */
    switch (sol_dev) {
        case HOST_UART1_SOL:
                reset_mask = MODULE_RST_MASK_SUPERIO0_SOL;
                reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ3_OFFSET_ADDR;
            break;
        case BMC_UART2_SOL:
            reset_mask = MODULE_RST_MASK_UART2_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case BMC_UART3_SOL:
            reset_mask = MODULE_RST_MASK_UART3_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case BMC_UART4_SOL:
            reset_mask = MODULE_RST_MASK_UART4_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case BMC_UART5_SOL:
            reset_mask = MODULE_RST_MASK_UART5_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case BMC_UART6_SOL:
            reset_mask = MODULE_RST_MASK_UART6_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case BMC_UART7_SOL:
            reset_mask = MODULE_RST_MASK_UART7_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR;
            break;
        case HOST_UART14_SOL:
            reset_mask = MODULE_RST_MASK_SUPERIO1_SOL;
            reg_offset = LP_SUBSYS_CSR_LPSC_SRST_REQ4_OFFSET_ADDR;
            break;
        default:
            return;
    }

    (void)m_reset_handle(reg_offset, reset_mask);

    LOG(LOG_PRINT, "SOL-%u reset.", sol_dev);
}

static irqreturn_t sol_interrupt_handle(s32 irq, void *arg)
{
    u32 sol_idx = (u32)(uintptr_t)arg;
    u_sol_irq_st sol_irq_st;
    u32 irq_status;

    /* 清除标志位 */
    irq_status = readl(g_sol_dev.reg_base[sol_idx] + SOL_CSR_IRQ_ST_OFFSET_ADDR);
    sol_irq_st.val = irq_status;
    sol_irq_st.bits.sol_irq = 0x1;
    writel(sol_irq_st.val, g_sol_dev.reg_base[sol_idx] + SOL_CSR_IRQ_ST_OFFSET_ADDR);

    LOG(LOG_ERROR, "sol(%d) exception detected. sol_idx status 0x%x", sol_idx, irq_status);

    return IRQ_HANDLED;
}

static void sol_enable_irq(u32 index)
{
    u_sol_irq_st sol_irq_st = {0};

    sol_irq_st.bits.sol_irq = 0x1;
    sol_irq_st.bits.sol_irq_en = 0x1;
    writel(sol_irq_st.val, g_sol_dev.reg_base[index] + SOL_CSR_IRQ_ST_OFFSET_ADDR);
}

static void sol_disable_irq(u32 index)
{
    u_sol_irq_st sol_irq_st;

    sol_irq_st.val = 0;
    sol_irq_st.bits.sol_irq = 0x1;
    sol_irq_st.bits.sol_irq_en = 0x0;
    writel(sol_irq_st.val, g_sol_dev.reg_base[index] + SOL_CSR_IRQ_ST_OFFSET_ADDR);
}

static s32 sol_irq_init(struct platform_device *pdev)
{
    u32 irq_num, i;
    s32 ret = 0;

    static const char *sol_name[SOL_MAX_DEV_NUM] = {
        "hostuart1_sol",
        "uart2_sol",
        "uart3_sol",
        "uart4_sol",
        "uart5_sol",
        "uart6_sol",
        "uart7_sol",
        "hostuart14_sol",
        "hisport0_uart_sol",
        "hisport1_uart_sol"
    };

    for (i = 0; i < SOL_MAX_DEV_NUM; i++) {
        irq_num = irq_of_parse_and_map(pdev->dev.of_node, i);
        if (!irq_num) {
            LOG(LOG_ERROR, "%s parse irq failed.", sol_name[i]);
            return -ENODEV;
        }

        ret = devm_request_irq(&pdev->dev, irq_num, sol_interrupt_handle, 0, sol_name[i], (void *)(uintptr_t)i);
        if (ret) {
            LOG(LOG_ERROR, "%s request_irq(0x%x) failed.", sol_name[i], irq_num);
            return ret;
        }
    }

    return ret;
}

static s32 sol_enable(u32 index, u32 enable)
{
    const sol_mem_info *minfo = &g_sol_ddr_info[index];
    u_sol_start start;

    if (!g_sol_dev.reg_base[index]) {
        LOG(LOG_ERROR, "sol base addr not map!");
        return -ENODEV;
    }

    start.val = readl(g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);
    if (enable && !start.bits.sol_en) {
        /* 每次enable的时候, 把上次收到的数据清理掉, 避免上次数据的干扰. */
        (void)memset_s((void *)g_sol_dev.tx_mem_base[index], g_sol_mem_len[minfo->tx_size],
                       0, g_sol_mem_len[minfo->tx_size]);
        (void)memset_s((void *)g_sol_dev.rx_mem_base[index], g_sol_mem_len[minfo->rx_size],
                       0, g_sol_mem_len[minfo->rx_size]);
    }

    start.bits.sol_en = enable ? 1 : 0;
    writel(start.val, g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);

    return 0;
}

static s32 sol_get_data_mem_info(const sol_data_read_s *sol_data, u8 **mem_map_start_addr,
                                 u32 *mem_start_addr, u32 *mem_cur_addr, u32 *mem_len)
{
    u32 direction = sol_data->cur;
    u32 rd_len = sol_data->length;
    u32 index = sol_data->index;
    u32 i;

    if (direction == SOL_SEND_CUR) { /* HOST发送串口的DDR数据 */
        *mem_map_start_addr = g_sol_dev.tx_mem_base[index];

        /* 获取发送通道DDR的起始地址 */
        *mem_start_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);

        /* 获取发送通道DDR大小 */
        i = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_SIZE_OFFSET_ADDR) & 0x7;
        *mem_len = (u32)g_sol_mem_len[i];

        /* 获取发送通路数据SOL记录地址 */
        *mem_cur_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_WADDR_L_OFFSET_ADDR);
    } else { /* HOST接收串口的DDR数据 */
        *mem_map_start_addr = g_sol_dev.rx_mem_base[index];

        /* 获取接收通道DDR的起始地址 */
        *mem_start_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_START_ADDR_L_OFFSET_ADDR);

        /* 获取接收通道DDR大小 */
        i = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_SIZE_OFFSET_ADDR) & 0x7;
        *mem_len = (u32)g_sol_mem_len[i];

        /* 获取接收通路数据SOL记录地址 */
        *mem_cur_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_WADDR_L_OFFSET_ADDR);
    }

    if (rd_len > *mem_len) {
        LOG(LOG_ERROR, "sol read_length(0x%x) is larger than mem_size(0x%x)!", rd_len, *mem_len);
        return -EINVAL;
    }

    return 0;
}

static s32 sol_copy_data_to_user(const sol_data_read_s *sol_data, u8 full, u8 *mem_map_start_addr,
                                 u8 *mem_map_cur_addr, u32 mem_len)
{
    u32 rd_len = sol_data->length;
    u32 read_len;

    if (sol_data->p_read_buff == NULL) {
        LOG(LOG_ERROR, "sol data read buff is NULL");
        return -EINVAL;
    }

    if (full) {
        read_len = mem_map_start_addr + mem_len - mem_map_cur_addr;

        if (copy_to_user((void __user *)sol_data->p_read_buff, (void *)mem_map_cur_addr, read_len)) {
            LOG(LOG_ERROR, "first part copy_to_user error");
            return -EFAULT;
        }

        if (copy_to_user((void __user *)sol_data->p_read_buff + read_len, (void *)mem_map_start_addr,
                         rd_len - read_len)) {
            LOG(LOG_ERROR, "second part copy_to_user error");
            return -EFAULT;
        }
    } else {
        if (copy_to_user((void __user *)sol_data->p_read_buff, (void *)mem_map_cur_addr, rd_len)) {
            LOG(LOG_ERROR, "copy_to_user error");
            return -EFAULT;
        }
    }

    return 0;
}

static s32 check_read_len(const sol_data_read_s *sol_data)
{
    u32 direction = sol_data->cur;
    u32 rd_len = sol_data->length;
    u32 index = sol_data->index;
    u32 size;

    size = (direction == SOL_RECEIVE_CUR) ? g_sol_ddr_info[index].rx_size : g_sol_ddr_info[index].tx_size;
    if ((rd_len > g_sol_mem_len[size]) || (rd_len == 0)) {
        LOG(LOG_ERROR, "sol-%u read %s data_length(0x%x) is invalid.!", index, direction ? "Rx" : "Tx", rd_len);
        return -EINVAL;
    }

    return 0;
}

static s32 sol_get_data(const sol_data_read_s *sol_data)
{
    u32 rd_len = sol_data->length;
    u8 *mem_map_start_addr = NULL;
    u8 *mem_map_cur_addr = NULL;
    u32 mem_start_addr;
    bool full = false;
    u32 mem_cur_addr;
    u32 mem_len;
    u32 cur_off;
    s32 ret;
    u32 i;

    ret = check_read_len(sol_data);
    if (ret) {
        return ret;
    }

    ret = sol_get_data_mem_info(sol_data, &mem_map_start_addr, &mem_start_addr, &mem_cur_addr, &mem_len);
    if (ret) {
        return ret;
    }

    /*
     * 记录规则: 每满32个字节(8burst, 1个burst 4字节)往DDR写一次, 所以TX RX指针肯定整除burst
     * 该指针指向的是最后写入DDR的地址, 并不是下一个要写入DDR的地址
     */
    cur_off = mem_cur_addr + BURST_LEN - mem_start_addr;

    if (mem_cur_addr == DEFAULT_TX_BUF_POINT || mem_cur_addr == DEFAULT_RX_BUF_POINT) {
        /*
         * 只会出现在SOL被复位后, 并且还没有开始记录数据前, TX指针默认是0x85800000, RX指针默认是0x85c00000
         * 当前TX buf和RX buf的配置不可能用到这2个地址, 一旦开始记录数据, 这2个指针读数就会正常
         * 这种情况下就从起始地址开始读
        */
        mem_map_cur_addr = mem_map_start_addr;
    } else if (rd_len <= cur_off) {
        /* buf是循环使用的, 驱动也不知道数据是否有覆盖, 所以只能返回从当前指针往前读count个字节的数据 */
        mem_map_cur_addr = mem_map_start_addr + (cur_off - rd_len);
    } else {
        /* 判读指针之后的数据是否为0，为0表示未发生覆盖， 因为X86 uart传输的是文本，
         * 8为一个经验值，表示不可能出现连续8个u32为0的情况。
         */
        for (i = 0; (i < 8) && (cur_off + BURST_LEN * i < mem_len); i++) {
            /* 不为0，说明发生了数据覆盖 */
            if (readl((void *)(mem_map_start_addr + (cur_off + BURST_LEN * i)))) {
                full = true;
                break;
            }
        }

        if (full) {
            mem_map_cur_addr = mem_map_start_addr + mem_len - (rd_len - cur_off);
        } else {
            mem_map_cur_addr = mem_map_start_addr;
        }
    }

    return sol_copy_data_to_user(sol_data, full, mem_map_start_addr, mem_map_cur_addr, mem_len);
}

static void sol_get_regs(sol_reg_val_s *reg_info)
{
    u32 index = reg_info->index;

    reg_info->start      = readl(g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);
    reg_info->tx_add     = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);
    reg_info->tx_size    = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_SIZE_OFFSET_ADDR);
    reg_info->rx_add     = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_START_ADDR_L_OFFSET_ADDR);
    reg_info->rx_size    = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_SIZE_OFFSET_ADDR);
    reg_info->tx_now     = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_WADDR_L_OFFSET_ADDR);
    reg_info->rx_now     = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_WADDR_L_OFFSET_ADDR);
    reg_info->fifo_state = readl(g_sol_dev.reg_base[index] + SOL_CSR_FIFO_STATUS_OFFSET_ADDR);
    reg_info->err_times  = readl(g_sol_dev.reg_base[index] + SOL_CSR_HERR_TIME_OFFSET_ADDR);
    reg_info->irq        = readl(g_sol_dev.reg_base[index] + SOL_CSR_IRQ_ST_OFFSET_ADDR);
    reg_info->re_times   = readl(g_sol_dev.reg_base[index] + SOL_CSR_RE_TIME_TH_OFFSET_ADDR);
}

static void sol_get_tx_pos(sol_data_pos_s *data_pos)
{
    u32 index = data_pos->index;
    u32 start_addr;
    u32 cur_addr;

    /* 获取发送通路的DDR起始地址 */
    start_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);
    /* 获取发送通路数据当前记录地址 */
    cur_addr = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_WADDR_L_OFFSET_ADDR);
    /* 只会出现在SOL被复位后，并且还没有开始记录数据前，TX指针默认是0x85800000，RX指针默认是0x85c00000
       当前TX buf和RX buf的配置不可能用到这2个地址，一旦开始记录数据，这2个指针读数就会正常
       这种情况下就从起始地址开始读 */
    if (cur_addr == DEFAULT_TX_BUF_POINT) {
        data_pos->pos_offset = 0;
    } else {
        data_pos->pos_offset = cur_addr - start_addr;
    }
    data_pos->ah = 0;
    data_pos->pos_start = start_addr;
}

static s32 sol_mem_region_verify_scope(u32 start, u32 size)
{
    /* 转换成u64，减少翻圈检查 */
    u64 startl = start;
    u64 sizel = size;

    /* 0x1FUL: 起始地址必须32字节对齐 */
    if (start & 0x1FUL) {
        LOG(LOG_ERROR, "start address(0x%x) must aligned with 32 bytes", start);
        return -EINVAL;
    }

    if ((startl >= DDR_SOL_REGION0_ADDR) && (startl + sizel <= DDR_SOL_REGION0_ADDR + DDR_SOL_REGION0_SIZE)) {
        return 0;
    }

    if ((startl >= DDR_SOL_REGION1_ADDR) && (startl + sizel <= DDR_SOL_REGION1_ADDR + DDR_SOL_REGION1_SIZE)) {
        return 0;
    }

    LOG(LOG_ERROR, "out of sol ddr range, region0[0x%x - 0x%x], region1[0x%x - 0x%x].",
        DDR_SOL_REGION0_ADDR, DDR_SOL_REGION0_ADDR + DDR_SOL_REGION0_SIZE,
        DDR_SOL_REGION1_ADDR, DDR_SOL_REGION1_ADDR + DDR_SOL_REGION1_SIZE);
    return -EINVAL;
}

static s32 sol_mem_region_verify(const sol_start_size_s *mem_region)
{
    u32 ts, rs;

    if (mem_region->tx_size >= ARRAY_SIZE(g_sol_mem_len)) {
        LOG(LOG_ERROR, "tx size(0x%x) out of scope.", mem_region->tx_size);
        return -EINVAL;
    }

    if (mem_region->rx_size >= ARRAY_SIZE(g_sol_mem_len)) {
        LOG(LOG_ERROR, "rx size(0x%x) out of scope.", mem_region->rx_size);
        return -EINVAL;
    }

    ts = g_sol_mem_len[mem_region->tx_size];
    rs = g_sol_mem_len[mem_region->rx_size];

    if (sol_mem_region_verify_scope(mem_region->tx_start_al, ts)) {
        LOG(LOG_ERROR, "address(0x%x) size(0x%x), tx config is out of scope.", mem_region->tx_start_al, ts);
        return -EINVAL;
    }

    if (sol_mem_region_verify_scope(mem_region->rx_start_al, rs)) {
        LOG(LOG_ERROR, "address(0x%x) size(0x%x), rx config is out of scope.", mem_region->rx_start_al, rs);
        return -EINVAL;
    }

    return 0;
}

static bool sol_mem_region_check(const sol_start_size_s *mem_region)
{
    u32 index = mem_region->index;

    if (mem_region->rx_start_al != g_sol_ddr_info[index].rx_start_addr  ||
        mem_region->rx_size != g_sol_ddr_info[index].rx_size ||
        mem_region->tx_start_al != g_sol_ddr_info[index].tx_start_addr ||
        mem_region->tx_size != g_sol_ddr_info[index].tx_size) {
        return true;
    }

    return false;
}

static void sol_set_reg_val(const sol_start_size_s *mem_region)
{
    u32 index = mem_region->index;

    g_sol_ddr_info[index].tx_start_addr = mem_region->tx_start_al;
    g_sol_ddr_info[index].rx_start_addr = mem_region->rx_start_al;
    g_sol_ddr_info[index].tx_size  = mem_region->tx_size;
    g_sol_ddr_info[index].rx_size  = mem_region->rx_size;

    /* 配置SOL接收和发送的DDR大小 */
    writel(mem_region->tx_size, g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_SIZE_OFFSET_ADDR);
    writel(mem_region->rx_size, g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_SIZE_OFFSET_ADDR);
    /* 配置SOL接收和发送的基地址 */
    writel(mem_region->tx_start_al, g_sol_dev.reg_base[index] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);
    writel(mem_region->rx_start_al, g_sol_dev.reg_base[index] + SOL_CSR_RX_START_ADDR_L_OFFSET_ADDR);

    LOG(LOG_PRINT, "SOL[%u] Set Rx-size 0x%x, Tx-size 0x%x.", index, mem_region->rx_size, mem_region->tx_size);
}

static s32 sol_set_mem_region(const sol_start_size_s *mem_region)
{
    u32 index = mem_region->index;
    u_sol_start old_start, start;
    void *tx_mem = NULL;
    void *rx_mem = NULL;
    u32 ts, rs;

    if (sol_mem_region_verify(mem_region)) {
        LOG(LOG_ERROR, "size verify failed.");
        return -EINVAL;
    }

    ts = g_sol_mem_len[mem_region->tx_size];
    rs = g_sol_mem_len[mem_region->rx_size];

    if (!sol_mem_region_check(mem_region)) {
        LOG(LOG_PRINT, "target sol mem region is same as current, don't need set.");
        return 0;
    }

    rx_mem = devm_ioremap_wc(&g_sol_dev.pdev->dev, mem_region->rx_start_al, rs);
    if (!rx_mem) {
        LOG(LOG_ERROR, "sol set mem region ioremap rx error.");
        return -EIO;
    }
    tx_mem = devm_ioremap_wc(&g_sol_dev.pdev->dev, mem_region->tx_start_al, ts);
    if (!tx_mem) {
        LOG(LOG_ERROR, "sol set mem region ioremap tx error.");
        devm_iounmap(&g_sol_dev.pdev->dev, rx_mem);
        return -EIO;
    }

    start.val = readl(g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);
    old_start.val = start.val;
    start.bits.sol_en = 0;
    writel(start.val, g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);

    sol_reset(index);
    sol_set_reg_val(mem_region);

    devm_iounmap(&g_sol_dev.pdev->dev, g_sol_dev.tx_mem_base[index]);
    devm_iounmap(&g_sol_dev.pdev->dev, g_sol_dev.rx_mem_base[index]);
    g_sol_dev.tx_mem_base[index] = tx_mem;
    g_sol_dev.rx_mem_base[index] = rx_mem;

    (void)memset_s(g_sol_dev.tx_mem_base[index], ts, 0, ts);
    (void)memset_s(g_sol_dev.rx_mem_base[index], rs, 0, rs);

    start.val = readl(g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);
    start.bits.sol_en = old_start.bits.sol_en;
    writel(start.val, g_sol_dev.reg_base[index] + SOL_CSR_START_OFFSET_ADDR);

    return 0;
}

static long sol_ioctl_enable(u32 cmd, unsigned long arg)
{
    sol_enable_s sol_enable_info;
    s32 ret;

    if (copy_from_user(&sol_enable_info, (void __user *)(uintptr_t)arg, sizeof(sol_enable_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_from_user err!", cmd);
        return -EFAULT;
    }

    if (sol_enable_info.index >= SOL_MAX_DEV_NUM) {
        LOG(LOG_ERROR, "sol_enable_info.index(%u) invalid.", sol_enable_info.index);
        return -EINVAL;
    }

    down(&g_sol_dev.sem[sol_enable_info.index]);
    ret = sol_enable(sol_enable_info.index, sol_enable_info.enable);
    up(&g_sol_dev.sem[sol_enable_info.index]);

    if (ret < 0) {
        LOG(LOG_ERROR, "sol_enable err(%d).", ret);
        return ret;
    }

    return 0;
}

static long sol_ioctl_read(u32 cmd, unsigned long arg)
{
    sol_data_read_s sol_data;
    s32 ret;

    if (copy_from_user(&sol_data, (void __user *)(uintptr_t)arg, sizeof(sol_data_read_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_from_user err!", cmd);
        return -EFAULT;
    }

    if (sol_data.index >= SOL_MAX_DEV_NUM) {
        LOG(LOG_ERROR, "sol_get_data.index(%u) invalid.", sol_data.index);
        return -EINVAL;
    }

    if (sol_data.length > SOL_READ_MAX_LEN) {
        return -EINVAL;
    }

    down(&g_sol_dev.sem[sol_data.index]);
    ret = sol_get_data(&sol_data);
    up(&g_sol_dev.sem[sol_data.index]);

    if (ret < 0) {
        LOG(LOG_ERROR, "sol cmd(0x%x) get_data failed(%d)!", cmd, ret);
        return ret;
    }

    return 0;
}

static long sol_ioctl_get_registers(u32 cmd, unsigned long arg)
{
    sol_reg_val_s reg_info;

    if (copy_from_user(&reg_info, (void __user *)(uintptr_t)arg, sizeof(sol_reg_val_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_from_user err!", cmd);
        return -EFAULT;
    }

    if (reg_info.index >= SOL_MAX_DEV_NUM) {
        LOG(LOG_ERROR, "sol_get_regs(%u) invalid.", reg_info.index);
        return -EINVAL;
    }

    down(&g_sol_dev.sem[reg_info.index]);
    sol_get_regs(&reg_info);
    up(&g_sol_dev.sem[reg_info.index]);

    if (copy_to_user((void __user *)(uintptr_t)arg, &reg_info, sizeof(sol_reg_val_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_to_user err!", cmd);
        return -EFAULT;
    }

    return 0;
}

static long sol_ioctl_set_mem_region(u32 cmd, unsigned long arg)
{
    sol_start_size_s mem_region;
    s32 ret;

    if (copy_from_user(&mem_region, (void __user *)(uintptr_t)arg, sizeof(sol_start_size_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_from_user err!", cmd);
        return -EFAULT;
    }

    /* hisport sol不支持单独复位，中途修改ddr可能有风险，讨论决定不支持hisport修改ddr */
    if (mem_region.index >= HISPORT0_UART_SOL) {
        LOG(LOG_ERROR, "mem_region.index(%u) invalid.", mem_region.index);
        return -EINVAL;
    }

    down(&g_sol_dev.sem[mem_region.index]);
    ret = sol_set_mem_region(&mem_region);
    up(&g_sol_dev.sem[mem_region.index]);

    if (ret < 0) {
        LOG(LOG_ERROR, "sol[%u] cmd(0x%x) set_mem_region failed(%d)!", mem_region.index, cmd, ret);
        return ret;
    }

    return 0;
}

static long sol_ioctl_get_tx_pos(u32 cmd, unsigned long arg)
{
    sol_data_pos_s data_pos;

    if (copy_from_user(&data_pos, (void __user *)(uintptr_t)arg, sizeof(sol_data_pos_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_from_user err!", cmd);
        return -EFAULT;
    }

    if (data_pos.index >= SOL_MAX_DEV_NUM) {
        LOG(LOG_ERROR, "sol_get_regs(%u) invalid.", data_pos.index);
        return -EINVAL;
    }

    down(&g_sol_dev.sem[data_pos.index]);
    sol_get_tx_pos(&data_pos);
    up(&g_sol_dev.sem[data_pos.index]);

    if (copy_to_user((void __user *)(uintptr_t)arg, &data_pos, sizeof(sol_data_pos_s))) {
        LOG(LOG_ERROR, "sol cmd(0x%x) copy_to_user err!", cmd);
        return -EFAULT;
    }
    
    return 0;
}

static long sol_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    switch (cmd) {
        case SOL_CMD_START:
            return sol_ioctl_enable(cmd, arg);
        case SOL_CMD_READ:
            return sol_ioctl_read(cmd, arg);
        case SOL_CMD_GET_REGS:
            return sol_ioctl_get_registers(cmd, arg);
        case SOL_CMD_SET_START_SIZE:
            return sol_ioctl_set_mem_region(cmd, arg);
        case SOL_CMD_TX_POS:
            return sol_ioctl_get_tx_pos(cmd, arg);
        default:
            LOG(LOG_ERROR, "sol cmd(0x%08x-%08x) isn't support.", cmd, _IOC_NR(cmd));
            return -EINVAL;
    }
}

static const struct file_operations g_sol_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = sol_ioctl,
};

static s32 sol_ddrinfo_update(u32 index)
{
    sol_mem_info *minfo = &g_sol_ddr_info[index];
    sol_start_size_s mem_region;
    u32 value;

    value = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_DDR_SIZE_OFFSET_ADDR);
    mem_region.tx_size = (value == SOL_TX_DEFAULT_SIZE) ? minfo->tx_size : value;
    value = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_DDR_SIZE_OFFSET_ADDR);
    mem_region.rx_size = (value == SOL_RX_DEFAULT_SIZE) ? minfo->rx_size : value;
    value = readl(g_sol_dev.reg_base[index] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);
    mem_region.tx_start_al = (value == DEFAULT_TX_BUF_POINT) ? minfo->tx_start_addr : value;
    value = readl(g_sol_dev.reg_base[index] + SOL_CSR_RX_START_ADDR_L_OFFSET_ADDR);
    mem_region.rx_start_al = (value == DEFAULT_RX_BUF_POINT) ? minfo->rx_start_addr : value;

    if (sol_mem_region_verify(&mem_region)) {
        LOG(LOG_ERROR, "SOL[%u] ddrinfo update, mem region verify failed!", index);
        return -EINVAL;
    }

    minfo->tx_size  = mem_region.tx_size;
    minfo->rx_size  = mem_region.rx_size;
    minfo->tx_start_addr = mem_region.tx_start_al;
    minfo->rx_start_addr = mem_region.rx_start_al;

    LOG(LOG_PRINT, "SOL[%u] Init Rx-size 0x%x, Tx-size 0x%x.", index, minfo->rx_size, minfo->tx_size);
    return 0;
}

static s32 sol_ioremap(struct platform_device *pdev)
{
    const sol_mem_info *minfo = NULL;
    struct resource *res = NULL;
    u32 dts_reg_base_index;
    s32 ret;
    u32 i;

    LOG(LOG_PRINT, "SOL use %s!", sol_espi_inused() ? "eSPI" : "LPC");

    for (i = 0; i < SOL_MAX_DEV_NUM; i++) {
        /* 获取dts中寄存器起始地址序列号 */
        dts_reg_base_index = ((!sol_espi_inused()) && (i == 0)) ? 0x0 : 0x1;
        res = platform_get_resource(pdev, IORESOURCE_MEM, dts_reg_base_index + i);
        if (!res) {
            LOG(LOG_ERROR, "no node resource, idx: %u", dts_reg_base_index + i);
            ret = -ENODEV;
            break;
        }

        g_sol_dev.reg_base[i] = devm_ioremap(&pdev->dev, res->start, resource_size(res));
        if (!g_sol_dev.reg_base[i]) {
            LOG(LOG_ERROR, "SOL cannot map sol device registers");
            ret = -EIO;
            break;
        }

        /* 根据芯片当前配置更新ddr信息 */
        ret = sol_ddrinfo_update(i);
        if (ret) {
            LOG(LOG_ERROR, "SOL(%d) ddr info update failed.", i);
            ret = -EIO;
            break;
        }

        minfo = &g_sol_ddr_info[i];
        /* 配置Tx缓存区的起始地址和大小 */
        writel(minfo->tx_start_addr, g_sol_dev.reg_base[i] + SOL_CSR_TX_START_ADDR_L_OFFSET_ADDR);
        writel(minfo->tx_size, g_sol_dev.reg_base[i] + SOL_CSR_TX_DDR_SIZE_OFFSET_ADDR);

        /* 配置Rx缓存区的起始地址和大小 */
        writel(minfo->rx_start_addr, g_sol_dev.reg_base[i] + SOL_CSR_RX_START_ADDR_L_OFFSET_ADDR);
        writel(minfo->rx_size, g_sol_dev.reg_base[i] + SOL_CSR_RX_DDR_SIZE_OFFSET_ADDR);

        g_sol_dev.tx_mem_base[i] = devm_ioremap_wc(&pdev->dev, minfo->tx_start_addr, g_sol_mem_len[minfo->tx_size]);
        if (!g_sol_dev.tx_mem_base[i]) {
            LOG(LOG_ERROR, "SOL ioremap tx mem base err");
            ret = -EIO;
            break;
        }

        g_sol_dev.rx_mem_base[i] = devm_ioremap_wc(&pdev->dev, minfo->rx_start_addr, g_sol_mem_len[minfo->rx_size]);
        if (!g_sol_dev.rx_mem_base[i]) {
            LOG(LOG_ERROR, "SOL ioremap rx mem base err");
            ret = -EIO;
            break;
        }
    }

    return ret;
}

static void sol_init(void)
{
    u32 i;

    for (i = 0; i < SOL_MAX_DEV_NUM; i++) {
        init_mutex(&g_sol_dev.sem[i]);
        sol_enable_irq(i);
    }
}

static void sol_deinit(void)
{
    u32 i;

    for (i = 0; i < SOL_MAX_DEV_NUM; i++) {
        sol_disable_irq(i);
    }
}

static s32 sol_probe(struct platform_device *pdev)
{
    s32 ret;

    ret = sol_ioremap(pdev);
    if (ret) {
        return ret;
    }

    /* 中断初始化 */
    ret = sol_irq_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "SOL sol_irq_init failed(%d).", ret);
        return ret;
    }

    sol_init();
    g_sol_dev.pdev = pdev;
    /* 创建设备 */
    ret = comm_init_dev(&g_sol_dev.cdev, &g_sol_fops, DEV_SOL_KER_NAME);
    if (ret) {
        sol_deinit();
        g_sol_dev.pdev = NULL;
        LOG(LOG_ERROR, "SOL comm_init_dev failed(%d).", ret);
        return ret;
    }
    LOG(LOG_PRINT, "uart sol init ok!");

    return 0;
}

static s32 sol_remove(struct platform_device *pdev)
{
    comm_cleanup_dev(&g_sol_dev.cdev);
    sol_deinit();
    g_sol_dev.pdev = NULL;
    LOG(LOG_PRINT, "sol clean ok.");

    return 0;
}

static const struct of_device_id g_sol_match[] = {
    { .compatible = "hisilicon, hibmc-sol" },
    {}
};

static struct platform_driver g_sol_driver = {
    .driver = {
        .name = DEV_SOL_KER_NAME,
        .of_match_table = g_sol_match,
    },

    .probe = sol_probe,
    .remove = sol_remove,
};
module_platform_driver(g_sol_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("sol driver");