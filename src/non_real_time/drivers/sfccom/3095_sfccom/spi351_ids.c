// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * flash info parse
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"
#include "sfc0_core.h"
#include "sfc_cfi.h"
#include "spi351_ids.h"

static s32 sfc_spec_id_cmp(const struct spi_info *info, const u8 *ids_media)
{
    /* 1个0xff id,如果匹配到最后一个0xffid直接返回成功 */
    if ((info->id_len == 1) && (info->id[CFI_MFR_ADDR] == 0xff)) {
        return 0;
    }

    /* spansion 64KB和256KB default drv 区分 */
    if ((ids_media[CFI_MFR_ADDR] == CFI_MFR_SPANSION) && (info->id_len == SPANSION_SPEC_ID_LEN)) {
        if ((ids_media[CFI_MFR_ADDR] == info->id[CFI_MFR_ADDR]) &&
            (ids_media[CFI_PSA_ADDR_SPANSION] == info->id[SPANSION_SPEC_ID_LEN - 1])) {
            return 0;
        }
    }

    return 1;
}

struct spi_info *sfc_spi_serach_ids(struct spi_info *info_table, const u8 *ids)
{
    struct spi_info *info = info_table;
    struct spi_info *fit_info = NULL;

    for (; info->name; info++) {
        if (memcmp(info->id, ids, info->id_len)) {
            /* Special processing for matching the default ID */
            if (sfc_spec_id_cmp(info, ids)) {
                continue;
            }
        }

        if (fit_info == NULL || fit_info->id_len < info->id_len) {
            fit_info = info;
        }
    }

    return fit_info;
}

void sfc_spi_search_rw(struct spi_info *spiinfo, struct spi_operation *spiop_rw, u32 iftype,
                       u32 max_dummy, s32 is_read)
{
    int ix = 0;
    struct spi_operation **spiop;
    struct spi_operation **fitspiop;

    for (fitspiop = spiop = (is_read ? spiinfo->read : spiinfo->write);
         (*spiop) && ix < MAX_SPI_OP; spiop++, ix++) {
        LOG(LOG_INFO, "dump[%d] isread(%d) iftype:%u", ix, is_read, (*spiop)->iftype);

        if (((*spiop)->iftype & iftype) && ((*spiop)->dummy <= max_dummy)
            && (*fitspiop)->iftype < (*spiop)->iftype) {
            fitspiop = spiop;
        }
    }
    LOG(LOG_PRINT, "dump[%d] isread(%d) iftype:%u", ix, is_read, (*fitspiop)->iftype);
    (void)memcpy_s(spiop_rw, sizeof(struct spi_operation), (*fitspiop), sizeof(struct spi_operation));

    return;
}

void sfc_spi_get_erase(const struct spi_info *spiinfo, struct spi_operation *spiop_erase)
{
    s32 ix;
    spiop_erase->size = 0;

    for (ix = 0; ix < MAX_SPI_ERASE_OP; ix++) {
        if (spiinfo->erase[ix] == NULL) {
            break;
        }
        if (spiinfo->erasesize == spiinfo->erase[ix]->size) {
            (void)memcpy_s(spiop_erase, sizeof(struct spi_operation), spiinfo->erase[ix], sizeof(struct spi_operation));
            break;
        }
    }
    if (!spiop_erase->size) {
        LOG(LOG_ERROR, "spi erasesize error!");
    }

    return;
}
