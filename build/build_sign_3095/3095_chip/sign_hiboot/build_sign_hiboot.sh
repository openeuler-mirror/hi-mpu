#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e
WORKING_DIR=$(pwd)
BUILD_SIGN_DIR=$(pwd)/../..
source $BUILD_SIGN_DIR/../version_5.10
source $BUILD_SIGN_DIR/../build_exports
OUTPUTDIR=$BUILD_SIGN_DIR/../output
TARGETDIR=$OUTPUTDIR/sign_hiboot
# TODO: unpack dir change to a new created dir
UNPACKET_DIR=$WORKING_DIR

PACKET_FILE=""
SIGN_RSA_CFG_FILE=""
SIGN_CMS_CFG_FILE=""
TARGET_RSA_FILE=""
TARGET_CMS_FILE=""

if [ "$BOOT_TYPE" == "uboot" ]; then
    TAR_NAME=external_uboot
else
    TAR_NAME=external_hiboot
fi

build_prepare_sign()
{
    if [[ "$1" == "debug_fw" ]]; then
        PACKET_FILE=$OUTPUTDIR/${TAR_NAME}_debug.tar.gz
        SIGN_RSA_CFG_FILE=cfg/hiboot_rsa_debug.cfg
        SIGN_CMS_CFG_FILE=cfg/hiboot_cms_debug.cfg
        TARGET_RSA_FILE=hiboot_rsa_debug.bin
        TARGET_CMS_FILE=hiboot_cms_debug.bin
    else
        PACKET_FILE=$OUTPUTDIR/${TAR_NAME}.tar.gz
        SIGN_RSA_CFG_FILE=cfg/hiboot_rsa.cfg
        SIGN_CMS_CFG_FILE=cfg/hiboot_cms.cfg
        TARGET_RSA_FILE=hiboot_rsa.bin
        TARGET_CMS_FILE=hiboot_cms.bin
    fi

    mkdir -p $TARGETDIR

    tar -zxvf $PACKET_FILE -C $UNPACKET_DIR
}

build_prepare_encrypt()
{
    if [[ "$1" == "debug_fw" ]]; then
        PACKET_FILE=$OUTPUTDIR/${TAR_NAME}_debug.tar.gz
        SIGN_RSA_CFG_FILE=cfg/hiboot_rsa_aes_debug.cfg
        TARGET_RSA_FILE=hiboot_rsa_aes_debug.bin
    else
        PACKET_FILE=$OUTPUTDIR/${TAR_NAME}.tar.gz
        SIGN_RSA_CFG_FILE=cfg/hiboot_rsa_aes.cfg
        TARGET_RSA_FILE=hiboot_rsa_aes.bin
    fi

    mkdir -p $TARGETDIR

    tar -zxvf $PACKET_FILE -C $UNPACKET_DIR
}

prepare_prepare()
{
    cp $BUILD_SIGN_DIR/*_rsa_rtpubk_4096_C.bin $WORKING_DIR
    cp $BUILD_SIGN_DIR/padding.bin $WORKING_DIR
    cp $BUILD_SIGN_DIR/rsacert.cer $WORKING_DIR
    cp $BUILD_SIGN_DIR/signcert_pri.pem $WORKING_DIR
    cp $BUILD_SIGN_DIR/3095_chip/prepare_code_sign_data $WORKING_DIR
    cp $BUILD_SIGN_DIR/3095_chip/generate_sign_image $WORKING_DIR

    if [[ "$2" == "sign" ]]; then
        build_prepare_sign $@
    else
        build_prepare_encrypt $@
    fi
}

build_sign_rsa()
{
    echo "Build sign rsa hiboot: $1"

    chmod +x prepare_code_sign_data
    chmod +x generate_sign_image

    ./prepare_code_sign_data hiboot.bin $SIGN_RSA_CFG_FILE

    openssl dgst -sha256 -sigopt rsa_padding_mode:pss \
    -sigopt rsa_pss_saltlen:32 -sign signcert_pri.pem \
    -out hiboot_hash_sign.bin.rsa -binary hiboot_hash_sign.bin

    cp hiboot_hash_sign.bin hiboot_hash_sign.bin.bac
    cp hiboot_hash_sign.bin.rsa hiboot_hash_sign.bin.rsa.bac

    ./generate_sign_image $SIGN_RSA_CFG_FILE
    cp $TARGET_RSA_FILE $TARGETDIR
    rm -rf rsacert.cer
}

build_sign_cms()
{
    echo "Build sign cms hiboot: $1"

    chmod +x generate_sign_image

    if [[ "$BUILD_PLATFORM" == "build1.0" ]]; then
        java -jar $SIGN_PLUGIN10_JAR $SIGN_CMS_PLUGIN_CFG -taskname sign_cms_g2
        mv hiboot.bin.cms hiboot.bin.g2.cms
    else
        sudo -E bash -c "java -jar $SIGN_PLUGIN20_JAR $SIGN_CMS_PLUGIN_CFG -taskname sign_cms_g2_build20"
        mv hiboot.bin.cms hiboot.bin.g2.cms
    fi

    ./generate_sign_image $SIGN_CMS_CFG_FILE
    cp $TARGET_CMS_FILE $TARGETDIR
}

prepare_prepare $@
build_sign_rsa $@