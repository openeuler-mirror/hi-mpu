/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: copy teeos config info to teeos memory
 * Author: MPU Team
 */
#include <set_teeos_cfg.h>
#include <assert.h>
#include <securec.h>

#define TEEOS_TEXT_OFFSET (0x8000)
#define ALIGN_SIZE_2M    (0x200000)

struct platform_info {
    uint64_t plat_cfg_size;
    uint64_t phys_region_size;
    paddr_t phys_region_start;
    paddr_t uart_addr;
    uint64_t uart_type;
    p_region_t protected_regions[MAX_PROTECTED_REGIONS];
    uint64_t reserved;
    uint64_t shmem_size;
    uint32_t random_seed;
    struct gic_config_t gic_config;
    uint32_t spi_num_for_notify;
    uint64_t plat_features;
    struct extend_datas_t {
        uint64_t extend_length;
        char extend_paras[0];
    } extend_datas;
};

static struct platform_info g_teeos_cfg = {0};

static uintptr_t g_teeos_base_addr = 0;

static uint32_t big2little(uint32_t be)
{
    return ((be & 0xff) << 24) |
        ((be & 0xff00) << 8) |
        ((be & 0xff0000) >> 8) |
        ((be >> 24) & 0xff);
}

static uint64_t big2little64(uint64_t be)
{
    return ((be & 0xffULL) << 56) |
        ((be & 0xff00ULL) << 40) |
        ((be & 0xff0000ULL) << 24) |
        ((be & 0xff000000ULL) << 8) |
        ((be & 0xff00000000ULL) >> 8) |
        ((be & 0xff0000000000ULL) >> 24) |
        ((be & 0xff000000000000ULL) >> 40) |
        ((be & 0xff00000000000000ULL) >> 56);
}

int32_t set_teeos_mem(uintptr_t teeos_base_addr, uint64_t size)
{
    g_teeos_base_addr = teeos_base_addr;
    g_teeos_cfg.phys_region_size = size;
    if ((uint64_t)teeos_base_addr % ALIGN_SIZE_2M != 0)
        return -1;

    g_teeos_cfg.phys_region_start = (uint64_t)teeos_base_addr;

    return 0;
}

void set_teeos_uart(uint64_t uart_addr, uint64_t uart_type)
{
    g_teeos_cfg.uart_addr = uart_addr;
    g_teeos_cfg.uart_type = uart_type;
}

bool set_protected_regions(p_region_t *protected_regions, uint32_t regions_num)
{
    if (regions_num > MAX_PROTECTED_REGIONS)
        return false;

    if (protected_regions == NULL)
        return false;

    if (memcpy_s(g_teeos_cfg.protected_regions, sizeof(p_region_t) * regions_num,
                 protected_regions, sizeof(p_region_t) * regions_num) != EOK)
        return false;

    return true;
}

void set_sharedmem_size(uint64_t shmem_size)
{
    g_teeos_cfg.shmem_size   = shmem_size;
}

bool set_random(uint64_t random_data)
{
    if (random_data == 0)
        return false;

    g_teeos_cfg.random_seed = random_data;

    return true;
}

void set_gic(struct gic_config_t gic_config)
{
    g_teeos_cfg.gic_config = gic_config;
}

void set_spi_num(uint32_t spi_num)
{
    g_teeos_cfg.spi_num_for_notify = spi_num;
}

void set_plat_features(uint64_t plat_features)
{
    g_teeos_cfg.plat_features = plat_features;
}

bool copy_extend_datas(void *extend_datas, uint64_t extend_length)
{
    if (extend_datas == NULL)
        return false;

    if (sizeof(struct platform_info) + extend_length > MAX_CONFIG_LENGTH)
        return false;


    g_teeos_cfg.extend_datas.extend_length = extend_length;
    char *dst = (char *)(uintptr_t)(g_teeos_cfg.phys_region_start + sizeof(g_teeos_cfg));

    if (memcpy_s(dst, MAX_CONFIG_LENGTH - sizeof(g_teeos_cfg),
                 extend_datas, extend_length) != EOK)
        return false;

    return true;
}

void convert_teeos_cfg_big2litte(void)
{
    g_teeos_cfg.plat_cfg_size = big2little64(g_teeos_cfg.plat_cfg_size);
    g_teeos_cfg.phys_region_size = big2little64(g_teeos_cfg.phys_region_size);
    g_teeos_cfg.phys_region_start = big2little64(g_teeos_cfg.phys_region_start);
    g_teeos_cfg.uart_addr = big2little64(g_teeos_cfg.uart_addr);
    g_teeos_cfg.uart_type = big2little64(g_teeos_cfg.uart_type);
    for (int i = 0; i < MAX_PROTECTED_REGIONS; i++) {
        g_teeos_cfg.protected_regions[i].start = big2little64(g_teeos_cfg.protected_regions[i].start);
        g_teeos_cfg.protected_regions[i].end = big2little64(g_teeos_cfg.protected_regions[i].end);
    }
    g_teeos_cfg.reserved = big2little64(g_teeos_cfg.reserved);
    g_teeos_cfg.shmem_size = big2little64(g_teeos_cfg.shmem_size);
    if (g_teeos_cfg.gic_config.version == GIC_V3_VERSION) {
        g_teeos_cfg.gic_config.v3.dist.start = big2little64(g_teeos_cfg.gic_config.v3.dist.start);
        g_teeos_cfg.gic_config.v3.dist.end = big2little64(g_teeos_cfg.gic_config.v3.dist.end);
        g_teeos_cfg.gic_config.v3.redist_num = big2little(g_teeos_cfg.gic_config.v3.redist_num);
        g_teeos_cfg.gic_config.v3.redist_stride = big2little(g_teeos_cfg.gic_config.v3.redist_stride);
        for (int i = 0; i < GICR_MAX_NUM; i++) {
            g_teeos_cfg.gic_config.v3.redist[i].start = big2little64(g_teeos_cfg.gic_config.v3.redist[i].start);
            g_teeos_cfg.gic_config.v3.redist[i].end = big2little64(g_teeos_cfg.gic_config.v3.redist[i].end);
        }
    } else {
        g_teeos_cfg.gic_config.v2.dist.start = big2little64(g_teeos_cfg.gic_config.v2.dist.start);
        g_teeos_cfg.gic_config.v2.dist.end = big2little64(g_teeos_cfg.gic_config.v2.dist.end);
        g_teeos_cfg.gic_config.v2.contr.start = big2little64(g_teeos_cfg.gic_config.v2.contr.start);
        g_teeos_cfg.gic_config.v2.contr.end = big2little64(g_teeos_cfg.gic_config.v2.contr.end);
    }
    g_teeos_cfg.spi_num_for_notify = big2little(g_teeos_cfg.spi_num_for_notify);
    g_teeos_cfg.random_seed = big2little(g_teeos_cfg.random_seed);
    g_teeos_cfg.plat_features = big2little64(g_teeos_cfg.plat_features);
}

bool copy_teeos_cfg(void)
{
    if (g_teeos_cfg.phys_region_start == 0) {
        ERROR("phys_region_start is invalid\n");
        return false;
    }
    /* no extend data */
    g_teeos_cfg.extend_datas.extend_length = 0;
    uint32_t tmp_plat_cfg_size = sizeof(struct platform_info) + g_teeos_cfg.extend_datas.extend_length;
    char *dst = (void *)(uintptr_t)g_teeos_cfg.phys_region_start;
    g_teeos_cfg.plat_cfg_size = tmp_plat_cfg_size - sizeof(uint64_t);
    g_teeos_cfg.shmem_size = 0;
    convert_teeos_cfg_big2litte();

    /*
    g_teeos_cfg.plat_cfg_size = big2litte64(tmp_plat_cfg_size);
    g_teeos_cfg.phys_region_size = big2litte64(phys_region_size);
    g_teeos_cfg.phys_region_start = big2litte(phys_region_size);
    ...
    */
    if (memcpy_s(dst, sizeof(g_teeos_cfg),
                 (char *)&g_teeos_cfg, tmp_plat_cfg_size - sizeof(uint64_t)) != EOK) {
        ERROR("memcpy teeos cfg failed\n");
        return false;
    }
    flush_dcache_range((uintptr_t)dst, tmp_plat_cfg_size - sizeof(uint64_t));

    return true;
}

uint64_t get_teeos_start(void)
{
    return g_teeos_cfg.phys_region_start;
}

uint64_t get_teeos_code_start(void)
{
    return g_teeos_cfg.phys_region_start + TEEOS_TEXT_OFFSET;
}

uint64_t get_teeos_size(void)
{
    return g_teeos_cfg.phys_region_size;
}

uint64_t get_sharedmem_start(void)
{
    return g_teeos_cfg.phys_region_start + g_teeos_cfg.phys_region_size - g_teeos_cfg.shmem_size;
}

uint64_t get_sharedmem_size(void)
{
    return g_teeos_cfg.shmem_size;
}
