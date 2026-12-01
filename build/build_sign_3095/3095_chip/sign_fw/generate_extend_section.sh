#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e

FIRMWARE_PATH=../../../../platform/firmware

DDRPHY_BIN=$FIRMWARE_PATH/DanqueHR064C1XV101_SRAM_FW_V1.5.2.bin
DDRPHY_TARGET=./ddrphy_fw.bin

HILINK_H10_FW=$FIRMWARE_PATH/H10CC_XTXR_XUPSD_SAS_DP_V0.2.3_SRAM_FINAL_DEFAULT_V1.3.0.bin
HILINK_H25_FW=$FIRMWARE_PATH/XianYangC1X_API_V1.2.1_SRAM_Calib_V0.5.6_Adapt_V2.1.2.bin
HILINK_TARGET=./hilink_fw.bin

rm -f $DDRPHY_TARGET
rm -f $HILINK_TARGET

cp $DDRPHY_BIN $DDRPHY_TARGET

dd if=$HILINK_H10_FW of=$HILINK_TARGET bs=1k count=16
dd if=$HILINK_H25_FW of=$HILINK_TARGET bs=1k seek=16 count=64