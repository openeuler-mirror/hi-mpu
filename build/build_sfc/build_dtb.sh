#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..
DTC=$PROJECT_PATH/build/output/kernel_build/scripts/dtc/dtc
DTB_FILE_NAME=hi171x_asic.dtb
if [ "$SYS_TYPE" == "oe_uniproton" ]; then
    DTS_FILE_NAME=hi${CHIP_PLATFORM}_mcs_3with1.dts
elif [ "$SYS_TYPE" == "oe_ubmc" -o "$SYS_TYPE" == "oe_openubmc" ]; then
    DTS_FILE_NAME=hi3095_ubmc.dts
elif [ "$SYS_TYPE" == "oe_general" ]; then
    DTS_FILE_NAME=hi${CHIP_PLATFORM}_general.dts
else
    DTS_FILE_NAME=hi${CHIP_PLATFORM}.dts
fi

if [ ! -d "sfc_output" ] ; then
    echo "mkdir sfc_output"
    mkdir sfc_output
fi

echo "copy dts here"
[ -n "$DTS_FILE_NAME" ] && rm -rf $DTS_FILE_NAME
cp $PROJECT_PATH/build/build_rtos/$DTS_FILE_NAME .

if [ -e "$DTB_FILE_NAME" ] ; then
    echo "delete dtb made before"
    rm $DTB_FILE_NAME
fi

$DTC -I dts -O dtb -o $DTB_FILE_NAME $DTS_FILE_NAME
mv $DTB_FILE_NAME  sfc_output/
rm $DTS_FILE_NAME
