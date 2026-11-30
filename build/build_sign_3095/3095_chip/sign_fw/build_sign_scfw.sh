#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e
WORKING_DIR=$(pwd)
BUILD_SIGN_DIR=$(pwd)/../..
source $BUILD_SIGN_DIR/../version_5.10
source $BUILD_SIGN_DIR/../build_exports
OUTPUTDIR=$BUILD_SIGN_DIR/../output
# TODO: unpack dir change to a new created dir
UNPACKET_DIR=$WORKING_DIR
SIGN_PLUGIN10_JAR=/usr/local/signature-jenkins-slave/signature.jar
SIGN_PLUGIN20_JAR=/opt/buildtools/signatureclient-5.1.24/signature.jar
SIGN_PLUGIN_CFG=$WORKING_DIR/signconf_soc.xml

FW_PACKET_FILE=""
L0FW_SIGN_CFG_FILE=""
L1FW_SIGN_CFG_FILE=""
L0FW_TARGET_FILE=""
L1FW_TARGET_FILE=""
TARGET_DIR=""
TARGET_DIR_NAME=""
TARGET_FILE=""

build_prepare_sign()
{
    TARGET_DIR=$OUTPUTDIR/fw2
    TARGET_DIR_NAME=fw2
    TARGET_FILE=scfw2_sign.tar.gz

    if [[ "$1" == "debug_fw" ]]; then
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2_debug.tar.gz
	    L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa_debug.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa_debug.cfg
        L0FW_TARGET_FILE=l0fw_rsa_debug.bin
        L1FW_TARGET_FILE=l1fw_rsa_debug.bin
    elif [[ "$1" == "factory_fw" ]]; then
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2_factory.tar.gz
	    L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa_factory.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa_factory.cfg
        L0FW_TARGET_FILE=l0fw_rsa_factory.bin
        L1FW_TARGET_FILE=l1fw_rsa_factory.bin
    else
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2.tar.gz
        L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa.cfg
        L0FW_TARGET_FILE=l0fw_rsa.bin
        L1FW_TARGET_FILE=l1fw_rsa.bin
    fi

    mkdir -p $TARGET_DIR

    tar -zxvf $FW_PACKET_FILE -C $UNPACKET_DIR
}

build_prepare_encrypt()
{
    TARGET_DIR=$OUTPUTDIR/fw2
    TARGET_DIR_NAME=fw2
    TARGET_FILE=scfw2_sign_enc.tar.gz

    if [[ "$1" == "debug_fw" ]]; then
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2_debug.tar.gz
	    L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa_aes_debug.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa_aes_debug.cfg
        L0FW_TARGET_FILE=l0fw_rsa_aes_debug.bin
        L1FW_TARGET_FILE=l1fw_rsa_aes_debug.bin
    elif [[ "$1" == "factory_fw" ]]; then
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2_factory.tar.gz
        L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa_aes_factory.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa_aes_factory.cfg
        L0FW_TARGET_FILE=l0fw_rsa_aes_factory.bin
        L1FW_TARGET_FILE=l1fw_rsa_aes_factory.bin
    else
        FW_PACKET_FILE=$OUTPUTDIR/external_fw2.tar.gz
        L0FW_SIGN_CFG_FILE=cfg/l0fw_rsa_aes.cfg
        L1FW_SIGN_CFG_FILE=cfg/l1fw_rsa_aes.cfg
        L0FW_TARGET_FILE=l0fw_rsa_aes.bin
        L1FW_TARGET_FILE=l1fw_rsa_aes.bin
    fi

    mkdir -p $TARGET_DIR

    tar -zxvf $FW_PACKET_FILE -C $UNPACKET_DIR
}

build_prepare()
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
    echo "Build sign rsa scfw: $1 $2"

    chmod +x prepare_code_sign_data
    chmod +x generate_sign_image

    cp -r l0fw/l0fw.bin ./
    cp -r l1fw/l1fw.bin ./
    cp -r index/index.log ./log_index.bin

    ./prepare_code_sign_data l0fw.bin $L0FW_SIGN_CFG_FILE
    ./prepare_code_sign_data l1fw.bin $L1FW_SIGN_CFG_FILE

    openssl dgst -sha256 -sigopt rsa_padding_mode:pss \
    -sigopt rsa_pss_saltlen:32 -sign signcert_pri.pem \
    -out l0fw_hash_sign.bin.rsa -binary l0fw_hash_sign.bin

    openssl dgst -sha256 -sigopt rsa_padding_mode:pss \
    -sigopt rsa_pss_saltlen:32 -sign signcert_pri.pem \
    -out l1fw_hash_sign.bin.rsa -binary l1fw_hash_sign.bin

    openssl dgst -sha256 -sigopt rsa_padding_mode:pss \
    -sigopt rsa_pss_saltlen:32 -sign signcert_pri.pem \
    -out bsbc_rsa_img_desc.bin.rsa -binary bsbc_rsa_img_desc.bin

    cp l0fw_hash_sign.bin l0fw_hash_sign.bin.bac
    cp l1fw_hash_sign.bin l1fw_hash_sign.bin.bac
    cp bsbc_rsa_img_desc.bin bsbc_rsa_img_desc.bin.bac
    cp l0fw_hash_sign.bin.rsa l0fw_hash_sign.bin.rsa.bac
    cp l1fw_hash_sign.bin.rsa l1fw_hash_sign.bin.rsa.bac
    cp bsbc_rsa_img_desc.bin.rsa bsbc_rsa_img_desc.bin.rsa.bac

    ./generate_sign_image $L0FW_SIGN_CFG_FILE
    ./generate_sign_image $L1FW_SIGN_CFG_FILE
    cp $L0FW_TARGET_FILE $TARGET_DIR
    cp $L1FW_TARGET_FILE $TARGET_DIR

    rm -rf rsacert.cer
}

build_packet()
{
    cd $OUTPUTDIR
    tar -czvf $TARGET_FILE $TARGET_DIR_NAME/*
}

if ls $OUTPUTDIR | grep fw2 >/dev/null 2>&1; then
    build_prepare $@
    build_sign_rsa $@
    build_packet
else
    echo "original fw2 file does not exist"
fi