/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: transfer teeos shared memory by tlv format
 * Author: MPU Team
 */
#include "tlv_sharedmem.h"

#include <stdlib.h>
#include <string.h>
#include <securec.h>

#include "teeos_uuid.h"
#include "set_teeos_cfg.h"

static struct tlv_tag *g_tlv_start = NULL;
static uint64_t g_teeos_share_mem = 0;

static int32_t tlv_start_init(void)
{
    if (g_tlv_start != NULL) {
        /* debug log "tlv already started " */
        return 0;
    }

    uint64_t sharedmem_start = get_sharedmem_start();
    uint64_t sharedmem_size = get_sharedmem_size();

    if (sharedmem_start == 0 || sharedmem_size == 0) {
        /* log "sharedmem start addr or size error " */
        return -1;
    }

    if (sharedmem_size < sizeof(struct tlv_tag)) {
        /* log "sharedmem size not enough " */
        return -1;
    }

    if (memset_s((void *)(uintptr_t)sharedmem_start, sizeof(struct tlv_tag),
                 0, sizeof(struct tlv_tag)) != EOK) {
        /* log "memset tlv start failed " */
        return -1;
    }

    g_teeos_share_mem = sharedmem_start + sizeof(struct tlv_tag);
    struct tlv_tag *tlv = (struct tlv_tag *)(uintptr_t)sharedmem_start;
    tlv->magic = MAGIC_START;
    tlv->tlv_num = 0;
    g_tlv_start = tlv;

    return 0;
}

static int32_t alloc_teeos_shared_mem(uint64_t *addr, uint32_t length)
{
    if (addr == NULL || length == 0) {
        /* log "invalid params\n" */
        return -1;
    }

    uint64_t teeos_mem_start = get_teeos_start();
    uint64_t teeos_mem_size = get_teeos_size();

    if (UINT64_MAX - g_teeos_share_mem < length) {
        /* log error "tlv length too large " */
        return -1;
    }

    if (g_teeos_share_mem + length > teeos_mem_start + teeos_mem_size) {
        /* log error "tlv length too large " */
        return -1;
    }

    if (memset_s((void *)(uintptr_t)g_teeos_share_mem, length, 0, length) != EOK) {
        /* log "memset sharedmem to zero failed " */
        return -1;
    }

    *addr = g_teeos_share_mem;
    g_teeos_share_mem += length;

    return 0;
}

static int32_t share_mem_tlv_init_item(struct tlv_item_tag *new_item, struct tlv_item_data tlv_item_data)
{
    uint32_t magic = MAGIC_START + tlv_item_data.value_len + tlv_item_data.owner_len;
    struct tlv_item_tag tmp_item;
    if (new_item == NULL) {
        /* log "invalide params " */
        return 1;
    }

    if (tlv_item_data.value_len == 0)
        return 1;

    memset(&tmp_item, 0, sizeof(tmp_item));
    if (memcpy_s(tmp_item.type, MAX_TAG_LEN,
                 tlv_item_data.type, tlv_item_data.type_len) != EOK) {
        /* log "memcpy to tmp_item failed" */
        return -1;
    }
    tmp_item.length = tlv_item_data.value_len;
    tmp_item.owner_len = tlv_item_data.owner_len;
    tmp_item.magic = magic;

    if (memcpy_s(new_item, sizeof(struct tlv_item_tag), &tmp_item, sizeof(struct tlv_item_tag)) != EOK) {
        /* log "memcpy tag to new_item failed" */
        return -1;
    }

    if (memcpy_s((uint8_t *)(uintptr_t)TLV_ITEM_DATA(new_item), tlv_item_data.owner_len,
                 (uint8_t *)tlv_item_data.owner_list, tlv_item_data.owner_len) != EOK) {
        /* log "memcpy owner_list to new_item failed" */
        return -1;
    }

    if (memcpy_s((uint8_t *)(uintptr_t)(TLV_ITEM_DATA(new_item) + tlv_item_data.owner_len), tlv_item_data.value_len,
                 (uint8_t *)tlv_item_data.value, tlv_item_data.value_len) != EOK) {
        /* log "memcpy value to new_item failed" */
        return -1;
    }
    return 0;
}

struct tlv_item_tag* share_mem_tlv_find(uint64_t start_share_mem, struct tlv_tag *tlv, char *type)
{
    struct tlv_item_tag *pos = NULL;
    uint32_t len;
    uint64_t sharedmem_vaddr = g_teeos_share_mem + sizeof(struct tlv_tag);

    pos = (struct tlv_item_tag *)(uintptr_t)(start_share_mem + sizeof(struct tlv_tag));
    for (uint32_t i = 0; i < tlv->tlv_num; i++) {
        len = sizeof(struct tlv_item_tag) + pos->length + pos->owner_len;
        if (memcmp(pos->type, type, strlen(type)) == 0)
            return pos;
        if (i < tlv->tlv_num - 1)
            pos = (struct tlv_item_tag *)(uintptr_t)(sharedmem_vaddr + len);
    }

    return NULL;
}

uint32_t update_share_mem_tlv(struct tlv_item_data tlv_item_data)
{
    struct tlv_item_tag *new_item = NULL;

    new_item = share_mem_tlv_find(g_teeos_share_mem, g_tlv_start, tlv_item_data.type);

    if (new_item == NULL) {
        /* log "invalide params " */
        return 1;
    }

    if (new_item->length == tlv_item_data.value_len)
        share_mem_tlv_init_item(new_item, tlv_item_data);
    else
        return 1;
    return 0;
}

static uint32_t share_mem_tlv_append(struct tlv_tag *tlv, struct tlv_item_data tlv_item_data)
{
    uint64_t addr;
    if (tlv == NULL) {
        /* log "invalide params " */
        return 1;
    }

    if (tlv->magic != MAGIC_START) {
        /* log "append error, tlv format error " */
        return 1;
    }

    /* length is the tlv length */
    uint32_t total_len = tlv_item_data.value_len + tlv_item_data.owner_len + sizeof(struct tlv_item_tag);
    uint32_t ret = alloc_teeos_shared_mem(&addr, total_len);
    if (ret != 0) {
        /* log "get share mem error " */
        return 1;
    }

    share_mem_tlv_init_item((struct tlv_item_tag *)(uintptr_t)addr, tlv_item_data);
    tlv->tlv_num++;

    uint64_t sharedmem_size = get_sharedmem_size();
    if (tlv->total_len + sizeof(struct tlv_tag) >= sharedmem_size) {
        /* log "out of share mem size " */
        return 1;
    }

    tlv->total_len += tlv_item_data.value_len + tlv_item_data.owner_len + sizeof(struct tlv_item_tag);
    return 0;
}

uint32_t put_tlv_shared_mem(struct tlv_item_data tlv_item_data)
{
    uint32_t ret;

    if (tlv_start_init() != 0) {
        /* log "tlv init failed" */
        return 1;
    }

    if (tlv_item_data.type == NULL || tlv_item_data.value == NULL) {
        /* log "tlv_item data error" */
        return 1;
    }

    if (tlv_item_data.owner_len % (uint32_t)(sizeof(TEE_UUID)) != 0) {
        /* log "tlv_item owner_len error" */
        return 1;
    }

    if (tlv_item_data.type_len >= MAX_TAG_LEN || tlv_item_data.type_len < MIN_TAG_LEN) {
        /* log "tlv_item type_len error" */
        return 1;
    }

    ret = share_mem_tlv_append(g_tlv_start, tlv_item_data);
    if (ret != 0) {
        /* log "add share mem error " */
        return ret;
    }
    return ret;
}
