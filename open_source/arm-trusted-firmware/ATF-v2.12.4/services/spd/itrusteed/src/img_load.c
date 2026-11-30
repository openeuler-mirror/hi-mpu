/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: copy teeos image to ram
 * Author: MPU Team
 */

#include "img_load.h"
#include <assert.h>
#include <securec.h>
#include "set_teeos_cfg.h"

extern uintptr_t get_buf_addr(const char *part_name);
extern int32_t storage_read(const char *part_name, uint32_t part_size, uintptr_t buf_addr);
extern int32_t verify_sign(uintptr_t buf_addr);
extern int32_t rsa_decrypt(uintptr_t buf_addr);

static int32_t copy_teeos(uintptr_t buf_addr, uint64_t dst_addr)
{
    struct secure_img_header *img_header = (struct secure_img_header*)buf_addr;
    void *src_ptr = (void *)(uintptr_t)((uint64_t)(uintptr_t)img_header + img_header->kernel_offset);
    uint32_t size = img_header->kernel_size;

    if (size > 0x200000 || img_header->kernel_offset != 0x400) {
        ERROR("img is invalid\n");
        return -1;
    }

    if (memmove((void *)(uintptr_t)dst_addr, src_ptr, size) == NULL) {
        ERROR("memmove teeos failed\n");
        return -1;
    }
    flush_dcache_range((uintptr_t)dst_addr, size);

    return 0;
}

int32_t load_teeos(uintptr_t buf_addr)
{
#if 0
    (void)part_name;
    (void)part_size;

    /* 1st step: copy teeos to ram from flash */
    uintptr_t buf_addr = read_teeos(part_name, part_size);
    if (buf_addr == 0) {
        /* log "read teeos failed" */
        return -1;
    }

    /* 2nd step: verify teeos */
    if (verify_teeos(buf_addr) != 0) {
        /* log "verify teeos failed" */
        return -1;
    }

    /* 3rd step: decrypt teeos */
    if (decrypt_teeos(buf_addr) != 0) {
        /* log "decrypt teeos failed" */
        return -1;
    }
#endif
    /* 4th step: copy teeos to destination */
    uint64_t teeos_boot_addr = get_teeos_code_start();
    if (teeos_boot_addr == 0) {
        ERROR("get teeos start addr error\n");
        return -1;
    }

    if (copy_teeos(buf_addr, teeos_boot_addr) != 0) {
        ERROR("copy to teeos failed\n");
        return -1;
    }

    return 0;
}
