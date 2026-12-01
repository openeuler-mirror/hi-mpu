// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * env dfx dump interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "dfx_module_api.h"
#include "usr_data.h"
#include "dfx_dump_env.h"

/* 静态初始化所有宏信息 */
static const EnvDfxInfo g_env_dfx_info[] = {
    {PCIE0_MISC_BAR0_SIZE, "pcie0MiscBar0Size"},
    {PCIE0_MISC_BAR2_SIZE, "pcie0MiscBar2Size"},
    {PCIE0_MISC_BAR4_SIZE, "pcie0MiscBar4Size"},
    {PCIE1_MISC_BAR0_SIZE, "pcie1MiscBar0Size"},
    {PCIE1_MISC_BAR2_SIZE, "pcie1MiscBar2Size"},
    {PCIE1_MISC_BAR4_SIZE, "pcie1MiscBar4Size"},
    {BMC_UART_PORT, "bmcUartPort"},
    {RSV_DRAM_SIZE, "rsvDramSize"},
    {SCENE_MGMT_H10_USAGE, "sceneMgmtH10Usage"},
    {SCENE_MGMT_H25_USAGE, "sceneMgmtH25Usage"},
    {SCENE_MGMT_GMAC2_MACADDR_L, "sceneMgmtGmac2MacAddr_l"},
    {SCENE_MGMT_GMAC2_MACADDR_H, "sceneMgmtGmac2MacAddr_h"},
    {SCENE_MGMT_GMAC3_MACADDR_L, "sceneMgmtGmac3MacAddr_l"},
    {SCENE_MGMT_GMAC3_MACADDR_H, "sceneMgmtGmac3MacAddr_h"},
    {SCENE_MGMT_GMAC_IO_MODE, "sceneMgmtGmacPhysAddr"},
    {DFX_LASTWORD_IS_GPIO, "dfxLastWordIsGpio"},
    {DFX_LASTWORD_GPIO_PIN, "dfxLastWordGpioPin"},
    {H10_SSC, "h10Ssc"},
    {H25_SSC, "h25Ssc"},
    {COP_BOOT_SIZE, "copBootSize"},
    {DP_LANE0_TX_DEEMPH, "dpLane0TxDeemph"},
    {DP_LANE1_TX_DEEMPH, "dpLane1TxDeemph"},
    {RTOS_MEM_ADDR, "rtosMemAddr"},
    {A55_DDR_PORT_BW_THRESHOLD, "a55DdrBwThreshold"},
    {PWM_LIGHT_CFG, "pwmLightCfg"},
    {MMC_FORCE_TUNING, "mmcForceTuning"},
    {CPLL_HIGH_FREQ_SEL, "cpllHighFreqSel"},
    {CPLL_FREQ_CONFIG, "cpllFreqConfig"},
    {GMAC_PHYS_ADDR, "gmacPhysAddr"},
    {TRFCAB, "trfcab"},
    {TRFCPB, "trfcpb"},
    {TRPAB, "trpab"},
    {TRPPB, "trppb"},
    {EXMBISTBITMAP, "exmbistBitmap"},
    {MARGINSWITCH, "marginSwitch"},
    {EYESCAN_SWITCH, "eyescanSwitch"},
    {EYESCAN_DIR, "eyescanDir"},
    {EYESCAN_PATTERN, "eyescanPattern"},
    {PCIE0_PF_USAGE0, "pcie0PFUsage0"},
    {PCIE0_PF_USAGE1, "pcie0PFUsage1"},
    {PCIE1_PF_USAGE, "pcie1PFUsage"},
    {GPU_BAR_TYPE, "gpuBarType"},
    {CAVREF, "caVref"},
    {CAMARGINSWITCH, "caMarginSwitch"},
    {VDAC_GC, "vdac_gc"},
    {RETRAIN_CHECK, "retrainCheck"},
    {MMC_TUNING_DLY1, "mmcTuningDly1"}
};

static void env_dfx_dump_info(u32 index, const char *str)
{
    u32 val = 0;
    s32 ret;

    ret = usr_data_read(index, &val);
    if (ret) {
        LOG(LOG_ERROR, "get usrdata(%s) failed, index=%u ret=%d", str, index, ret);
        return;
    }

    KBOX_MSG(KBOX_DUMP, "%-25s : 0x%x\n", str, val);
}

static void env_dfx_dump(void *arg)
{
    LOG(LOG_PRINT, "env dfx dump");
    
    /* 循环调用dump函数 */
    for (size_t i = 0; i < sizeof(g_env_dfx_info) / sizeof(g_env_dfx_info[0]); i++) {
        env_dfx_dump_info(g_env_dfx_info[i].value, g_env_dfx_info[i].name);
    }
    
    (void)arg; /* for code check */
}

s32 dfx_dump_env_init(void)
{
    s32 ret;

    ret = dfx_dump_register("env", DFX_DUMP_IDX_ENV, env_dfx_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "env dfx dump register failed, ret=%d", ret);
    }

    return ret;
}

void dfx_dump_env_exit(void)
{
    dfx_dump_unregister(DFX_DUMP_IDX_ENV);
}
