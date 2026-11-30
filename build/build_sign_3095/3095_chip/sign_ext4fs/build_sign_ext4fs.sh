#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e
WORKING_DIR=$(pwd)
BUILD_SIGN_DIR=$(pwd)/../..
source $BUILD_SIGN_DIR/../version_5.10
source $BUILD_SIGN_DIR/../build_exports
OUTPUTDIR=$BUILD_SIGN_DIR/../output
EXT4FS_OUT_DIR=$OUTPUTDIR/img
EXT4FS_OUT_DIR_NAME="img"
FS_CFG_DIR=cfg
# TODO: unpack dir change to a new created dir
UNPACKET_DIR=$WORKING_DIR

if [ "$SIGN_TYPE" == "sfc" ]; then
    FS_DEBUG_CFG=${FS_CFG_DIR}/rootfs_coresvc_ramfs_cms_debug.cfg
    FS_CFG=${FS_CFG_DIR}/rootfs_coresvc_ramfs_cms.cfg
    FS_CMS_DEBUG_BIN=hibmc_coresvc_ext4_ramfs_cms_debug.bin
    FS_CMS_DEBUG_BIN_BAC=hibmc_coresvc_ext4_ramfs_cms_debug.bin.bac
    FS_CMS_BIN=hibmc_coresvc_ext4_ramfs_cms.bin
    FS_CMS_BIN_BAC=hibmc_coresvc_ext4_ramfs_cms.bin.bac
else
    FS_DEBUG_CFG=${FS_CFG_DIR}/rootfs_nvfs_cms_debug.cfg
    FS_CFG=${FS_CFG_DIR}/rootfs_nvfs_cms.cfg
    FS_CMS_DEBUG_BIN=hibmc_coresec_ext4_nvfs_cms_debug.bin
    FS_CMS_DEBUG_BIN_BAC=hibmc_coresec_ext4_nvfs_cms_debug.bin.bac
    FS_CMS_BIN=hibmc_coresec_ext4_nvfs_cms.bin
    FS_CMS_BIN_BAC=hibmc_coresec_ext4_nvfs_cms.bin.bac
fi

prepare_prepare()
{
    cp ${BUILD_SIGN_DIR}/3095_chip/generate_sign_image ./
    cp ${BUILD_SIGN_DIR}/*_cms_root_cert_g2.bin ./
    cp ${BUILD_SIGN_DIR}/padding.bin ./
    if [ "$SIGN_TYPE" == "sfc" ]; then
	cp ${OUTPUTDIR}/hibmc_coresvc_ext4_ramfs.img ./
	cp ${BUILD_SIGN_DIR}/hibmc_coresvc_ext4_ramfs.img.g2.cms ./
    else
	cp ${OUTPUTDIR}/hibmc_coresec_ext4_nvfs.img ./
	cp ${BUILD_SIGN_DIR}/hibmc_coresec_ext4_nvfs.img.g2.cms ./
    fi
    cp ${BUILD_SIGN_DIR}/crldata_g2.crl ./
    cp ${BUILD_SIGN_DIR}/create_directory ${OUTPUTDIR}
    cd ${OUTPUTDIR}
    sudo chmod +x create_directory
    ./create_directory $EXT4FS_OUT_DIR_NAME
    cd $WORKING_DIR
}

build_sign_cms()
{
    echo "Build sign cms ext4fs"
    chmod +x generate_sign_image

    ./generate_sign_image $FS_DEBUG_CFG
    ./generate_sign_image $FS_CFG

    mv $FS_CMS_DEBUG_BIN $FS_CMS_DEBUG_BIN_BAC
    mv $FS_CMS_BIN $FS_CMS_BIN_BAC

	dd if=$FS_CMS_DEBUG_BIN_BAC of=$FS_CMS_DEBUG_BIN bs=1k count=48
    dd if=$FS_CMS_BIN_BAC of=$FS_CMS_BIN bs=1k count=48

    cp $FS_CMS_DEBUG_BIN $OUTPUTDIR
    cp $FS_CMS_BIN $OUTPUTDIR
    cp $FS_CMS_DEBUG_BIN $EXT4FS_OUT_DIR
    cp $FS_CMS_BIN $EXT4FS_OUT_DIR
}

prepare_prepare
build_sign_cms $@