#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..

source $PROJECT_PATH/build/version_${KERNEL_VERSION_MAIN}
source $PROJECT_PATH/build/build_exports

if [ "$CHIP_PLATFORM" == "3095" ]; then
    UBOOT_VER_PATH=u-boot2407
else
    echo "Error: This version only supports the Hi3095 chip platform!"
    exit 1
    UBOOT_VER_PATH=u-boot
fi

UBOOT_SRC_PATH=$PROJECT_PATH/open_source/u-boot
UBOOT_BUILD_PATH=$UBOOT_SRC_PATH/$UBOOT_VER_PATH
UBOOT_TOOLSENV_PATH=$UBOOT_SRC_PATH/$UBOOT_VER_PATH/tools/env
OUTPUTDIR=$PROJECT_PATH/build/build_sfc/sfc_output
UBOOT_INCLUDE_CONFIGS=$UBOOT_SRC_PATH/$UBOOT_VER_PATH/include/configs
BAREMETAL_INCLUDE=$PROJECT_PATH/src/real_time/baremetal/include
DOCKER_FILEDIR=$PROJECT_PATH/custom/open_euler

if [ ! -d "sfc_output" ] ; then
    echo "mkdir sfc_output"
    mkdir sfc_output
fi

function compile_uboot()
{
	cd $UBOOT_BUILD_PATH
    make distclean
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        make mrproper
        # set +e
        # git apply --ignore-whitespace $PROJECT_PATH/src/patches/uboot/uboot-mtd-spi.patch
        # set -e
        if [ "$1" == "baremetal" ]; then
            make hi3093_sfc_baremetal_defconfig
        elif [ "$1" == "sfc_16M" ]; then
            make hi3093_sfc_16M_defconfig
        else
            make hi3093_sfc_defconfig
        fi
    else
        if [ "$1" == "fastboot" ]; then
            make hi3095_sfc_fastboot_defconfig
        else
            make hi3095_sfc_defconfig
        fi
    fi
    make ARCH=arm CROSS_COMPILE=aarch64-openeuler-linux- all -j$COMPILE_PROCESS_NUM
    aarch64-openeuler-linux-objdump -D u-boot > u-boot.dump
    make envtools ARCH=arm CROSS_COMPILE=aarch64-openeuler-linux- HOSTCFLAGS="-fstack-protector-strong" HOSTLDFLAGS="-Wl,-z,now"
}

function copy_uboot()
{
	cp $UBOOT_BUILD_PATH/u-boot.bin $OUTPUTDIR
	cp $UBOOT_BUILD_PATH/System.map $OUTPUTDIR
	cp $UBOOT_BUILD_PATH/u-boot.map $OUTPUTDIR
	cp $UBOOT_BUILD_PATH/u-boot.dump $OUTPUTDIR
    cp $UBOOT_TOOLSENV_PATH/fw_printenv $OUTPUTDIR
    cp $UBOOT_TOOLSENV_PATH/fw_env.config $OUTPUTDIR
}

function clean_uboot()
{
    if [ ! -d "$DOCKER_FILEDIR" ]; then
        mkdir -p $DOCKER_FILEDIR
    fi

    if [ -e "$DOCKER_FILEDIR"/mkimage ]; then
        rm $DOCKER_FILEDIR/mkimage
    fi

    cp $UBOOT_BUILD_PATH/tools/mkimage $DOCKER_FILEDIR
    cd $UBOOT_BUILD_PATH
    make ARCH=arm CROSS_COMPILE=aarch64-openeuler-linux- clean

    if [ -e "$UBOOT_BUILD_PATH"/scripts/dtc/dtc ]; then
        rm $UBOOT_BUILD_PATH/scripts/dtc/dtc
    fi

    if [ -e "$UBOOT_BUILD_PATH"/scripts/basic/fixdep ]; then
        rm $UBOOT_BUILD_PATH/scripts/basic/fixdep
    fi

    if [ -e "$UBOOT_BUILD_PATH"/scripts/kconfig/conf ]; then
        rm $UBOOT_BUILD_PATH/scripts/kconfig/conf
    fi
}

compile_uboot $1
copy_uboot
clean_uboot
