// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi flash api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"
#include "sfc0_core.h"
#include "sfc350.h"
#include "sfc_api.h"

static hisfc_mgr g_sfc_mgr = { 0 };

s32 hisfc_bus_check(u32 bus)
{
    if (bus >= SFC_CTRL_CNT) {
        LOG(LOG_ERROR, "bus %u out of range!", bus);
        return -EINVAL;
    }

    return 0;
}

hisfc_core_host *hisfc_get_core_host(u32 bus)
{
    if (bus >= SFC_CTRL_CNT) {
        LOG(LOG_ERROR, "bus id out of range!");
        bus = 0;
    }

    return &g_sfc_mgr.mgr_core_host[bus];
}

void *hisfc_get_plat_data(const hisfc_core_host *c_host)
{
    return c_host->platform_data;
}

static s32 hisfc_plat_get_cfg_cs(hisfc_core_host *c_host, u32 *cfg_cs)
{
    if (!c_host->plat_ops->plat_get_cfg_cs) {
        LOG(LOG_ERROR, "plat_get_cfg_cs is NULL!");
        return -EFAULT;
    }

    return c_host->plat_ops->plat_get_cfg_cs(c_host, cfg_cs);
}

static void __iomem *hisfc_plat_get_reg_base(hisfc_core_host *c_host)
{
    if (!c_host->plat_ops->plat_get_reg_base) {
        LOG(LOG_ERROR, "plat_get_reg_base not support!");
        return NULL;
    }

    return c_host->plat_ops->plat_get_reg_base(c_host);
}

static void __iomem *hisfc_plat_get_io_base(hisfc_core_host *c_host)
{
    if (!c_host->plat_ops->plat_get_io_base) {
        LOG(LOG_ERROR, "plat_get_io_base not support!");
        return NULL;
    }

    return c_host->plat_ops->plat_get_io_base(c_host);
}

static void hisfc_plat_modify_mtd_cb(const hisfc_core_host *c_host, u8 *plat_data, u32 cs, u32 is_write, u32 mtd_flag)
{
    if (!c_host->plat_ops->plat_modify_mtd_cb) {
        LOG(LOG_ERROR, "plat_modify_mtd_cb not support!");
        return;
    }

    c_host->plat_ops->plat_modify_mtd_cb(plat_data, c_host->bus, cs, is_write, mtd_flag);

    return;
}

void hisfc_core_register_chip_ops(u32 bus, const sfc_chip_operations *ops)
{
    hisfc_get_core_host(bus)->chip_ops = ops;

    return;
}

void hisfc_core_register_plat_ops(u32 bus, const sfc_plat_operations *ops)
{
    hisfc_get_core_host(bus)->plat_ops = ops;

    return;
}

static s32 hisfc_core_check_plat_callback(u32 bus)
{
    hisfc_core_host *c_host = NULL;
    const sfc_plat_operations *p_ops = NULL;

    c_host = hisfc_get_core_host(bus);
    p_ops = c_host->plat_ops;
    if (p_ops->plat_modify_mtd_cb == NULL) {
        LOG(LOG_WARN, "warning:mem opr sfc%u not support!", bus);
    }

    if ((p_ops->plat_get_cfg_cs == NULL) || (p_ops->plat_get_reg_base == NULL) || (p_ops->plat_get_io_base == NULL)) {
        LOG(LOG_ERROR, "sfc%u plat some opr need cfg, please check!", bus);
        return -EFAULT;
    }

    return 0;
}

static s32 hisfc_core_check_chip_callback(u32 bus)
{
    hisfc_core_host *c_host = NULL;
    const sfc_chip_operations *c_ops = NULL;

    c_host = hisfc_get_core_host(bus);
    c_ops = c_host->chip_ops;
    if (c_ops == NULL) {
        LOG(LOG_ERROR, "chip_ops sfc%u not set!", bus);
        return -EFAULT;
    }
    if ((c_ops->sfc_clock_switch_ctrl == NULL) || (c_ops->sfc_set_clock == NULL)) {
        LOG(LOG_WARN, "warning:some clock operator sfc%u not support!", bus);
    }

    if (c_ops->sfc_reset_handle == NULL) {
        LOG(LOG_WARN, "warning:reset sfc%u not support!", bus);
    }

    if (c_ops->sfc_init_extend_addr_mode == NULL) {
        LOG(LOG_WARN, "warning:extend_addr_mode sfc%u not init!", bus);
    }

    if (c_ops->sfc_check_permission == NULL) {
        LOG(LOG_WARN, "warning:sfc_check_permission sfc%u not init!", bus);
    }

    return 0;
}

static s32 hisfc_core_check_callback(u32 bus)
{
    s32 ret;

    ret = hisfc_core_check_chip_callback(bus);
    if (ret) {
        return ret;
    }

    return hisfc_core_check_plat_callback(bus);
}

static s32 hisfc_sfc_check_permission(hisfc_core_host *c_host)
{
    if (c_host->chip_ops == NULL) {
        LOG(LOG_ERROR, "sfc%u no permission!", c_host->bus);
        return -EACCES;
    }

    if (c_host->chip_ops->sfc_check_permission == NULL) {
        /* If this parameter is not set, the check is not performed by default. */
        return 0;
    }

    return c_host->chip_ops->sfc_check_permission(c_host->bus);
}

s32 hisfc_set_clk(u32 bus_id, u32 sfc_clk)
{
    s32 ret;
    hisfc_core_host *c_host = NULL;

    ret = hisfc_bus_check(bus_id);
    if (ret) {
        LOG(LOG_ERROR, "clk sfc_spec para_check fail!");
        return ret;
    }

    c_host = hisfc_get_core_host(bus_id);
    if (!c_host->chip_ops->sfc_set_clock) {
        LOG(LOG_ERROR, "sfc%u sfc_set_clock not support!", bus_id);
        return -1;
    }

    return c_host->chip_ops->sfc_set_clock(bus_id, sfc_clk);
}

s32 hisfc_module_reset(u32 bus)
{
    hisfc_core_host *c_host = NULL;

    c_host = hisfc_get_core_host(bus);
    if (!c_host->chip_ops->sfc_reset_handle) {
        LOG(LOG_ERROR, "sfc%u sfc_reset_handle not support!", bus);
        return -1;
    }

    return c_host->chip_ops->sfc_reset_handle(bus);
}

static void hisfc_init_extend_addr_mode(hisfc_core_host *c_host)
{
    if (!c_host->chip_ops->sfc_init_extend_addr_mode) {
        LOG(LOG_ERROR, "sfc_init_extend_addr_mode not support!");
        return;
    }

    c_host->chip_ops->sfc_init_extend_addr_mode();

    return;
}

s32 hisfc_reg_read(sfc_bus_info info, loff_t from, size_t len, size_t *retlen, u8 *buf)
{
    hisfc_core_host *c_host = NULL;
    hisfc_spi *spi = NULL;
    s32 ret;

    *retlen = 0;
    c_host = hisfc_get_core_host(info.bus);

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_reg_read bus %u no permission", info.bus);
        return ret;
    }

    spi = &c_host->spi[info.cs];

    mutex_lock(&c_host->lock);
    sfc_core_addr_mode_set(spi);
    ret = sfc_core_reg_read_for_all(spi, from, len, retlen, buf);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_read failed %d", ret);
    }
    mutex_unlock(&c_host->lock);

    return ret;
}

s32 hisfc_reg_write(sfc_bus_info info, loff_t to, size_t len, size_t *retlen, const u8 *data)
{
    hisfc_core_host *c_host = NULL;
    hisfc_spi *spi = NULL;
    s32 ret;

    *retlen = 0;
    c_host = hisfc_get_core_host(info.bus);

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_reg_write bus %u no permission", info.bus);
        return ret;
    }

    spi = &(c_host->spi[info.cs]);

    mutex_lock(&c_host->lock);
    sfc_core_addr_mode_set(spi);
    ret = sfc_core_reg_write(spi, to, len, retlen, data);
    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_write failed %d", ret);
    }
    mutex_unlock(&c_host->lock);

    return ret;
}

s32 hisfc_bus_read(sfc_bus_info info, loff_t addr, size_t len, size_t *retlen, u8 *buf)
{
    hisfc_core_host *c_host = NULL;
    hisfc_spi *spi = NULL;
    s32 ret;

    *retlen = 0;
    c_host = hisfc_get_core_host(info.bus);

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_bus_read bus %u no permission", info.bus);
        return ret;
    }

    spi = &c_host->spi[info.cs];
    if ((buf == NULL) || (sfc_core_bus_addr_align_detect(addr))) {
        LOG(LOG_ERROR, "hisfc_bus_read input err, data is NULL");
        return -EINVAL;
    }

    ret = sfc_core_check_addr_len(spi, addr, len, 0);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_bus_read sfc_core_check_addr_len failed %d", ret);
        if (ret == SFC_RW_LEN_ZERO) {
            return 0;
        }

        return ret;
    }

    mutex_lock(&c_host->lock);
    sfc_core_addr_mode_set(spi);
    ret = spi->driver->wait_ready(spi, SPI_OPR_NOLOCK);
    if (ret) {
        LOG(LOG_ERROR, "SPIFlash is WIP!");
        goto exit;
    }

    (void)spi->driver->bus_prepare(spi, SFC_SERACH_READ);
    ret = memcpy_s((void *)buf, len, (void *)(spi->iobase + addr), len);
    if (ret != 0) {
        LOG(LOG_ERROR, "mem cpy error,%d", ret);
        goto exit;
    }

    *retlen = len;

exit:
    mutex_unlock(&c_host->lock);

    return ret;
}

s32 hisfc_bus_write(sfc_bus_info info, loff_t to, size_t len, size_t *retlen, const u8 *buf)
{
    hisfc_core_host *c_host = NULL;
    hisfc_spi *spi = NULL;
    s32 result;

    *retlen = 0;
    c_host = hisfc_get_core_host(info.bus);

    result = hisfc_sfc_check_permission(c_host);
    if (result) {
        LOG(LOG_ERROR, "hisfc_bus_write bus %u no permission", info.bus);
        return result;
    }

    spi = &(c_host->spi[info.cs]);
    if ((buf == NULL) || (sfc_core_bus_addr_align_detect(to))) {
        LOG(LOG_ERROR, "bus write buf is NULL");
        return -EINVAL;
    }

    result = sfc_core_check_addr_len(spi, to, len, 0);
    if (result) {
        LOG(LOG_ERROR, "hisfc_bus_write sfc_core_check_addr_len failed %d", result);
        if (result == SFC_RW_LEN_ZERO) {
            return 0;
        }

        return result;
    }

    mutex_lock(&c_host->lock);
    sfc_core_addr_mode_set(spi);
    result = spi->driver->wait_ready(spi, SPI_OPR_NOLOCK);
    if (result) {
        LOG(LOG_ERROR, "hisfc_bus_write wait ready failed %d", result);
        goto exit;
    }

    (void)spi->driver->bus_prepare(spi, SFC_SERACH_WRITE);

    sfc_core_bus_write_enable(c_host, SFC_ENABLE);
    result = memcpy_s((void *)(spi->iobase + to), len, (void *)buf, len);
    if (result != 0) {
        LOG(LOG_ERROR, "mem cpy error,%d", result);
        goto exit;
    }
    sfc_core_bus_write_enable(c_host, SFC_DISABLE);

    *retlen = len;

exit:
    mutex_unlock(&c_host->lock);

    return result;
}

s32 hisfc_reg_erase(sfc_bus_info info, unsigned long long offset, unsigned long long length)
{
    hisfc_core_host *c_host = NULL;
    hisfc_spi *spi = NULL;
    s32 ret;

    c_host = hisfc_get_core_host(info.bus);

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_reg_erase bus %u no permission", info.bus);
        return ret;
    }

    spi = &(c_host->spi[info.cs]);
    if (spi->driver == NULL) {
        LOG(LOG_ERROR, "spi->driver is NULL");
        return -EINVAL;
    }

    mutex_lock(&c_host->lock);
    sfc_core_addr_mode_set(spi);
    if (spi->driver->erase_process != NULL) {
        ret = spi->driver->erase_process(spi, offset, length, SPI_OPR_NOLOCK);
    } else {
        ret = sfc_core_reg_erase(spi, offset, length);
    }

    if (ret) {
        LOG(LOG_ERROR, "sfc_core_reg_erase failed %d", ret);
    }

    mutex_unlock(&c_host->lock);

    return ret;
}

static void hisfc_lock_destroy(u32 bus)
{
    if (sfc_core_bus_is_used(bus, hisfc_get_core_host(bus)->cfg_use_cs)) {
        mutex_destroy(&hisfc_get_core_host(bus)->lock);
    }

    return;
}

static void hisfc_res_unmap(u32 bus)
{
    hisfc_core_host *c_host = NULL;

    c_host = hisfc_get_core_host(bus);
    if (c_host->regbase) {
        iounmap(c_host->regbase);
    }

    if (c_host->iobase) {
        iounmap(c_host->iobase);
    }

    return;
}

static s32 hisfc_module_res_init(u32 bus, platform_init_callback plat_init, void *plat_data)
{
    hisfc_core_host *c_host = NULL;
    u32 cfg_cs_id = 0;
    s32 result;

    /* platform ressource init */
    if (plat_init) {
        plat_init(plat_data);
    }

    c_host = hisfc_get_core_host(bus);
    result = hisfc_plat_get_cfg_cs(c_host, &cfg_cs_id);
    if (result) {
        LOG(LOG_ERROR, "hisfc_plat_get_cfg_cs id failed. ret %d", result);
        return result;
    }
    hisfc_init_extend_addr_mode(c_host);
    c_host->cfg_use_cs = cfg_cs_id;
    c_host->bus = bus;
    if (sfc_core_bus_is_used(bus, cfg_cs_id)) {
        init_waitqueue_head(&c_host->sfc_wait_queue);
        mutex_init(&c_host->lock);
        if (hisfc_core_check_callback(bus)) {
            result = -EFAULT;
            goto FAIL;
        }

        c_host->regbase = hisfc_plat_get_reg_base(c_host);
        if (!c_host->regbase) {
            LOG(LOG_ERROR, "spi base reg ioremap failed.");
            result = -EFAULT;
            goto FAIL;
        }

        /* Flash space: 256 MB */
        c_host->iobase = hisfc_plat_get_io_base(c_host);
        if (!c_host->iobase) {
            LOG(LOG_ERROR, "spi buffer ioremap failed.");
            result = -EFAULT;
            goto FAIL;
        }

        c_host->set_system_clock = hisfc351_set_system_clock;
        c_host->set_host_addr_mode = sfc_core_set_host_addr_mode;
    }

    return 0;

FAIL:
    hisfc_lock_destroy(bus);
    hisfc_res_unmap(bus);

    return result;
}

static void hisfc_module_res_exit(u32 bus)
{
    hisfc_lock_destroy(bus);
    hisfc_res_unmap(bus);

    return;
}

static s32 hisfc_base_probe(hisfc_core_host *c_host)
{
    sfc_core_timing_cfg(c_host);
    if (!sfc_core_spi_probe(c_host)) {
        return -1;
    }

    return 0;
}

static s32 hisfc_flash_scan_init(u32 bus)
{
    hisfc_core_host *c_host = NULL;
    s32 result = 0;

    c_host = hisfc_get_core_host(bus);
    if (sfc_core_bus_is_used(bus, c_host->cfg_use_cs)) {
        LOG(LOG_PRINT, "hisfc_probe start bus %u", bus);

        /* The default working clock of the SFC controller is 25 MHz. */
        if (hisfc_set_clk(bus, hisfc_get_config_clk_frequency())) {
            LOG(LOG_ERROR, "sfc(%u) set clock error", bus);
            return -EFAULT;
        }

        if (hisfc_base_probe(c_host)) {
            LOG(LOG_ERROR, "hisfc_base_probe failed. bus %u", bus);
            return -EFAULT;
        }
        if (c_host->mtd_init) {
            result = c_host->mtd_init(c_host->mtd_data);
            if (result) {
                LOG(LOG_ERROR, "warning:mtd init faild bus %u ret %d", bus, result);
            }
        }
    }

    return result;
}

s32 hisfc_std_init(u32 bus, platform_init_callback plat_init, u8 *plat_data)
{
    s32 ret;

    if (bus >= SFC_CTRL_CNT) {
        LOG(LOG_ERROR, "hisfc_std_init bus %u err", bus);
        return -EFAULT;
    }

    ret = hisfc_module_res_init(bus, plat_init, plat_data);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_module_res_init bus %u failed. ret %d", bus, ret);
        return ret;
    }

    ret = hisfc_flash_scan_init(bus);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_flash_scan_init bus %u failed %d", bus, ret);
        goto FAIL;
    }

    return 0;
FAIL:
    hisfc_module_res_exit(bus);

    return ret;
}

void hisfc_std_release(u32 bus)
{
    hisfc_module_res_exit(bus);

    return;
}

void hisfc_shutdown_single_controller(hisfc_core_host *c_host)
{
    s32 ret;

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "shutdown_single_controler bus %u no permission", c_host->bus);
        return;
    }

    sfc_core_suspend_shutdown_com_process(c_host, 0);

    return;
}

void hisfc_suspend_single_controller(hisfc_core_host *c_host)
{
    s32 ret;

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc suspend controler bus %u no permission", c_host->bus);
        return;
    }

    sfc_core_suspend_shutdown_com_process(c_host, 1);

    return;
}

s32 hisfc_resume(hisfc_core_host *c_host)
{
    s32 ret;

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "hisfc_resume bus %u no permission", c_host->bus);
        return ret;
    }

    return sfc_core_resume(c_host);
}

s32 hisfc_cmd_set_iftype(sfc_set_iftype *io_iftype)
{
    s32 ret;
    u32 bus_id;
    u32 cs_id;
    hisfc_core_host *c_host = NULL;

    if (io_iftype == NULL) {
        LOG(LOG_ERROR, "hisfc_cmd_set_iftype para is NULL!");
        return -EINVAL;
    }

    ret = sfc_core_com_para_check(&io_iftype->com_info);
    if (ret) {
        return ret;
    }

    ret = sfc_core_iftype_check(io_iftype->com_info.if_type, io_iftype->is_write);
    if (ret) {
        return ret;
    }

    bus_id = io_iftype->com_info.bus;
    cs_id = io_iftype->com_info.cs;

    c_host = hisfc_get_core_host(bus_id);

    ret = hisfc_sfc_check_permission(c_host);
    if (ret) {
        LOG(LOG_ERROR, "set_iftype bus %u no permission", bus_id);
        return ret;
    }
    /* Search first and then map */
    ret = sfc_core_spi_iftype_update(c_host, cs_id, io_iftype->is_write, io_iftype->com_info.if_type);

    /* Modify the mtd debug parameter. */
    if (io_iftype->mtd_flag) {
        c_host->bus = bus_id;
        hisfc_plat_modify_mtd_cb(c_host, c_host->platform_data, cs_id, io_iftype->is_write, io_iftype->mtd_flag);
    }

    return ret;
}
