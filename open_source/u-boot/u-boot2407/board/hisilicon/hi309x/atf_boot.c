// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Hi309x ATF boot codes for uboot
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <common.h>
#include <dm.h>
#include <asm/io.h>
#include <atf_common.h>
#include <image.h>
#include <hi309x_common.h>

static struct bl31_params *g_bl2_to_bl31_params;
static struct entry_point_info g_bl33_ep_info;
static struct atf_image_info g_bl33_image_info;

#define JUMP_ATF_ADDR 0x87180000
#define ATF_FW_SIZE 0xF000
#define R52_ATF_FW_OFFSET (436 * 1024)
#define A55_ATF_FW_OFFSET (700 * 1024)
#define UBOOT_PARAM_TO_ATF_ADDR HI309X_SRAM_BASE

/* boot load atf bl3;atf bl3 load linux kernel */
void boot_from_atf(struct bootm_headers *images, void *flag)
{
    unsigned int reg_val;
    void (*entry)(struct bl31_params *images, void *flag) = NULL;
    unsigned int atf_fw_offset;

    reg_val = readl(A55_CORE0_RVBA);

    reg_val <<= 2;  /* FCM Core 0 Reset Vector base address [33:2] */

    /* copy atf to ddr */
#ifdef CONFIG_HI309x_SECURE_BOOT
    atf_fw_offset = R52_ATF_FW_OFFSET;
#else
    atf_fw_offset = A55_ATF_FW_OFFSET;
#endif
    (void)memcpy((void *)JUMP_ATF_ADDR, (void *)(uintptr_t)(reg_val + atf_fw_offset), ATF_FW_SIZE);

    g_bl2_to_bl31_params = (struct bl31_params *)UBOOT_PARAM_TO_ATF_ADDR;

    (void)memset((void *)UBOOT_PARAM_TO_ATF_ADDR, 0, sizeof(struct bl31_params));
    (void)memset((void *)&g_bl33_ep_info, 0, sizeof(struct entry_point_info));
    (void)memset((void *)&g_bl33_image_info, 0, sizeof(struct atf_image_info));

    SET_PARAM_HEAD(g_bl2_to_bl31_params, ATF_PARAM_BL31, ATF_VERSION_1, 0);

    g_bl2_to_bl31_params->bl31_image_info = NULL;
    g_bl2_to_bl31_params->bl32_ep_info = NULL;
    g_bl2_to_bl31_params->bl32_image_info = NULL;

    g_bl2_to_bl31_params->bl33_ep_info = &g_bl33_ep_info;
    SET_PARAM_HEAD(g_bl2_to_bl31_params->bl33_ep_info, ATF_PARAM_EP, ATF_VERSION_1, ATF_EP_NON_SECURE);

    /* BL33 expects to receive the primary CPU MPID (through x0) */
    g_bl33_ep_info.args.arg0 = (u64)images->ft_addr;
    g_bl33_ep_info.args.arg1 = 0;
    g_bl33_ep_info.args.arg2 = 0;
    g_bl33_ep_info.args.arg3 = 0;
    g_bl33_ep_info.args.arg4 = images->os.load;
    g_bl33_ep_info.pc = images->os.load;
    g_bl33_ep_info.spsr = SPSR_64(MODE_EL2, MODE_SP_ELX, DISABLE_ALL_EXECPTIONS);

    g_bl2_to_bl31_params->bl33_image_info = &g_bl33_image_info;
    SET_PARAM_HEAD(g_bl2_to_bl31_params->bl33_image_info, ATF_PARAM_IMAGE_BINARY, ATF_VERSION_1, 0);

    entry = (void *)JUMP_ATF_ADDR; /* boot_jump_linux */
    printf("boot atf\n");
    entry(g_bl2_to_bl31_params, NULL);
}
