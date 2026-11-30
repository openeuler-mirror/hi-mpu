#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e
BMC_DIR=$(pwd)/bmc
PROJECT_PATH=$(pwd)/../..
BUILD_SIGN_PATH=$PROJECT_PATH/build/build_sign_3095
OUTPUT=$PROJECT_PATH/build/output
UNPACKET_DIR=$BMC_DIR/unpacket
SFC_PACKET_DIR=$BMC_DIR/sfc_packet
EMMC_PACKET_DIR=$BMC_DIR/emmc_packet

PACKET_IMG_DIR=$BMC_DIR/img
PACKET_SFW2_DIR=$BMC_DIR/signed/fw2
PACKET_SHIBOOT_DIR=$BMC_DIR/signed/hiboot
# like uboot2
BOOT_NAME=hiboot
# like u-boot
PACKET_SIMG_DIR=$BMC_DIR/signed/img

BSBC_FILE=$PACKET_SFW2_DIR/bootrom_fpga_v.bin
SIGN_L0FW_FILE=""
SIGN_L1FW_FILE=""
SIGN_UBOOT_FILE=""
SIGN_ROOTFS_HDR_FILE=""
SIGN_ROOTFS_FILE=""

PACKET_LOG=packet.log

blocksize=1k
SIGN_TYPE="$1"

if [ "$SIGN_TYPE" == "sfc" ]; then
    FS_IMG="hibmc_coresvc_ext4_ramfs.img"
    EXT4_IMG=${OUTPUT}/$FS_IMG
elif [ "$SIGN_TYPE" == "emmc" ]; then
    FS_IMG="hibmc_coresec_ext4_nvfs.img"
    EXT4_IMG=${OUTPUT}/$FS_IMG
else
    echo "invalid type"
    exit 1
fi

packet_prepare()
{
    pushd ${BMC_DIR}
    if [ "$#" != "0" ] && [ "$1" == "boot" ]
    then
        echo "only packet boot firmware"
        source ./hibmc_packet_boot.cfg
    else
        source ./hibmc_packet.cfg
    fi
    popd

    [ -n "$UNPACKET_DIR" ] && rm -rf $UNPACKET_DIR
    mkdir -p $UNPACKET_DIR

    [ -n "$PACKET_LOG" ] && rm -rf $PACKET_LOG
}

#
# $1: rsa\sm2\rsa_aes\sm2_sm4
# $2: norm1_ramfs\norm1_nvfs\norm2_ramfs\norm2_nvfs\norm3_ramfs\norm3_nvfs
# $3: debug\factory\release
#
reinit_core_sec_component_name()
{
    SIGN_RAMFS_IMG_HDR=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms.bin
    SIGN_RAMFS_IMG_DEBUG_HDR=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms_debug.bin
    #TODO:此处仅打包了l0fw的各种模式, 后续需要增补
    if [ "$1" == 'rsa' ]; then
        if [ "$3" == 'debug' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa_debug.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa_debug.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa_debug.bin
        elif [ "$3" == 'factory' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa_factory.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa_factory.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa.bin
        elif [ "$3" == 'release' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa.bin
        fi
        if [[ "$4" == 'cms' ]]; then
            if [ "$3" == 'debug' ]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_cms.bin # TODO: confirm the name
            fi
        fi
        if [ "$2" == 'norm1_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm1_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm2_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm2_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm3_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_cms_debug_384.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_cms_384.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm3_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_cms_debug_384.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_cms_384.bin # TODO: confirm the name
            fi
        fi
    elif [ "$1" == 'sm2' ]; then
        if [ "$3" == 'debug' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2_debug.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2_debug.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_debug.bin
        elif [ "$3" == 'factory' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2_factory.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2_factory.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2.bin
        elif [ "$3" == 'release' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2.bin
        fi
        if [[ "$4" == 'cms' ]]; then
            if [ "$3" == 'debug' ]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_cms.bin
            fi
        fi
        if [ "$2" == 'norm1_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm1_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm2_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm2_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm3_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_sm2_cms_debug_384.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_sm2_cms_384.bin
            fi
        elif [ "$2" == 'norm3_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_sm2_cms_debug_384.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_sm2_cms_384.bin
            fi
        fi
    elif [ "$1" == 'rsa_aes' ]; then
        if [ "$3" == 'debug' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa_aes_debug.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa_aes_debug.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa_aes_debug.bin
        elif [ "$3" == 'factory' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa_aes_factory.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa_aes_factory.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa_aes.bin
        elif [ "$3" == 'release' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_rsa_aes.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_rsa_aes.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_rsa_aes.bin
        fi
        if [[ "$4" == 'cms' ]]; then
            if [ "$3" == 'debug' ]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_cms.bin # TODO: confirm the name
            fi
        fi
        if [ "$2" == 'norm1_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm1_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm2_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm2_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_cms_debug.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_cms.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm3_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_cms_debug_384.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_cms_384.bin # TODO: confirm the name
            fi
        elif [ "$2" == 'norm3_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_cms_debug_384.bin # TODO: confirm the name
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_cms_384.bin # TODO: confirm the name
            fi
        fi
    elif [ "$1" == 'sm2_sm4' ]; then
        if [ "$3" == 'debug' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2_sm4_debug.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2_sm4_debug.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_sm4_debug.bin
        elif [ "$3" == 'factory' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2_sm4_factory.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2_sm4_factory.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_sm4.bin
        elif [ "$3" == 'release' ]; then
            SIGN_L0FW_FILE=$PACKET_SFW2_DIR/l0fw_sm2_sm4.bin
            SIGN_L1FW_FILE=$PACKET_SFW2_DIR/l1fw_sm2_sm4.bin
            SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_sm4.bin
        fi
        if [[ "$4" == 'cms' ]]; then
            if [ "$3" == 'debug' ]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_UBOOT_FILE=$PACKET_SHIBOOT_DIR/${BOOT_NAME}_sm2_cms.bin
            fi
        fi
        if [ "$2" == 'norm1_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_ramfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm1_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresvc_ext4_nvfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm2_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_ramfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm2_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_sm2_cms_debug.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_coresec_ext4_nvfs_sm2_cms.bin
            fi
        elif [ "$2" == 'norm3_ramfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_sm2_cms_debug_384.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_ramfs_sm2_cms_384.bin
            fi
        elif [ "$2" == 'norm3_nvfs' ]; then
            if [ "$3" == 'debug' ]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_sm2_cms_debug_384.bin
            elif [[ "$3" == 'factory' || "$3" == 'release' ]]; then
                SIGN_ROOTFS_HDR_FILE=$PACKET_SIMG_DIR/hibmc_ext4_nvfs_sm2_cms_384.bin
            fi
        fi
    else
        echo "invalid param $1"
        exit -1
    fi

    if [ "$2" == 'norm1_ramfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_coresvc_ext4_ramfs.img
    elif [ "$2" == 'norm1_nvfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_coresvc_ext4_nvfs.img
    elif [ "$2" == 'norm2_ramfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_coresec_ext4_ramfs.img
    elif [ "$2" == 'norm2_nvfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_coresec_ext4_nvfs.img
    elif [ "$2" == 'norm3_ramfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_ext4_ramfs_384.img
    elif [ "$2" == 'norm3_nvfs' ]; then
        SIGN_ROOTFS_FILE=$PACKET_IMG_DIR/hibmc_ext4_nvfs_384.img
    fi
}

# |-------------------|
# |  eMMC BOOT0-2MB   |
# |-------------------|
# |    L0FW(256KB)    |
# |    L1FW(1280KB)   |
# |    UBOOT(512KB)   |
# |-------------------|
# |  eMMC BOOT1-2MB   |
# |-------------------|
# |    L0FW(256KB)    |
# |    L1FW(1280KB)   |
# |    UBOOT(512KB)   |
# |-------------------|
packet_core_sec_emmc_boot_bin()
{
    echo "Start packet $1..."

    dd if=$SIGN_L0FW_FILE of=$1.tmp bs=1k count=256
    echo -e "sign l0fw file success"
    dd if=$SIGN_L1FW_FILE of=$1.tmp bs=1k count=1280 seek=256
    echo -e "sign l1fw file success"
    dd if=$SIGN_UBOOT_FILE of=$1.tmp bs=1k count=512 seek=1536
    echo -e "sign uboot success"
    dd if=/dev/zero of=$1.tmp bs=1k count=1 seek=2048

    dd if=$1.tmp of=$1 bs=1k count=2048
    rm $1.tmp
    mv $1 $EMMC_PACKET_DIR

    echo -e "Packet $1 success\n"
}

# |-------------------|
# |   rootfs(379M)    |
# |-------------------|
# |   guest info(1M)  |
# |-------------------|
# |   sub hdr(1M)     |
# |-------------------|
# | GPP boot(3M-512B) |
# |-------------------|
# |   top hdr (512B)  |
# |-------------------|
packet_core_sec_emmc_gpp_bin()
{
    echo "Start packet $1..."

    cp $SIGN_ROOTFS_FILE $1
    dd if=$SIGN_ROOTFS_HDR_FILE of=$1 bs=1k count=1024 seek=$(((744+15+4+1)*1024))
    dd if=$EMMC_PACKET_DIR/$2 of=$1 bs=1k count=4096 seek=$(((744+15+4+1+1)*1024))

    mv $1 $EMMC_PACKET_DIR

    echo -e "Packet $1 success\n"
}

packet_core_sec_emmc_gpp_384_bin()
{
    echo "Start packet $1..."

    cp $SIGN_ROOTFS_FILE $1
    dd if=$SIGN_ROOTFS_HDR_FILE of=$1 bs=1k count=1024 seek=$(((379+1)*1024))
    dd if=$EMMC_PACKET_DIR/$2 of=$1 bs=1k count=4096 seek=$(((379+1+1)*1024))

    mv $1 $EMMC_PACKET_DIR

    echo -e "Packet $1 success\n"
}

packet_core_sec_sfc_bin()
{
    echo "Start packet $1..."

    local target_cnt=$((52*1024))
    if [ $# -ge 2 ] && [ "$2" == 'bsbc' ]; then
        local bsbc_mode='y'
        local bsbc_cnt=$((128))
        local l0fw_cnt=$((128))
    else
        local bsbc_mode='n'
        local bsbc_cnt=$((0))
        local l0fw_cnt=$((256))
    fi

    local l1fw_cnt=$((1280))
    local uboot_cnt=$((512))
    local rsvd_cnt=$((0))
    local gold_cnt=$((2*1024))
    local rsvd1_cnt=$((1*1024))
    local ext4_hdr_cnt=$((1*1024))
    local ext4_cnt=$((46*1024))
    local offset=$((0))

    #生成内容为0的文件
	dd if=/dev/zero of=$1 bs=$blocksize count=$target_cnt
    if [[ "$bsbc_mode" = 'y' ]]; then
        echo "BSBC"  "bs="$blocksize",cnt="$bsbc_cnt",off=0"
        dd if=$BSBC_FILE of=$1 bs=$blocksize count=$bsbc_cnt
    fi
    offset=$(($offset+$bsbc_cnt))
    echo "l0fw"  "bs="$blocksize",cnt="$l0fw_cnt",off="$offset
    dd if=$SIGN_L0FW_FILE of=$1 bs=$blocksize count=$l0fw_cnt seek=$offset

    offset=$(($offset+$l0fw_cnt))
    echo "l1fw"  "bs="$blocksize",cnt="$l1fw_cnt",off="$offset
    dd if=$SIGN_L1FW_FILE of=$1 bs=$blocksize count=$l1fw_cnt seek=$offset

    offset=$(($offset+$l1fw_cnt))
    echo "uboot"  "bs="$blocksize",cnt="$uboot_cnt",off="$offset
    dd if=$SIGN_UBOOT_FILE of=$1 bs=$blocksize count=$uboot_cnt seek=$offset

    offset=$(($offset+$uboot_cnt))
    echo "rsvd"  "bs="$blocksize",cnt="$rsvd_cnt",off="$offset
    dd if=/dev/zero of=$1 bs=$blocksize count=$rsvd_cnt seek=$offset

    offset=$(($offset+$rsvd_cnt))
    echo "gold region"  "bs="$blocksize",cnt="$gold_cnt",off="$offset
    dd if=/dev/zero of=$1 bs=$blocksize count=$gold_cnt seek=$offset

    offset=$(($offset+$gold_cnt))
    echo "rsvd1"  "bs="$blocksize",cnt="$rsvd1_cnt",off="$offset
    dd if=$SIGN_ROOTFS_HDR_FILE of=$1 bs=$blocksize count=$rsvd1_cnt seek=$offset

    offset=$(($offset+$rsvd1_cnt))
    echo "img header"  "bs="$blocksize",cnt="$ext4_hdr_cnt",off="$offset
    dd if=$SIGN_ROOTFS_HDR_FILE of=$1 bs=$blocksize count=$ext4_hdr_cnt seek=$offset

    offset=$(($offset+$ext4_hdr_cnt))
    echo "img"  "bs="$blocksize",cnt="$ext4_cnt",off="$offset
    dd if=$SIGN_ROOTFS_FILE of=$1 bs=$blocksize count=$ext4_cnt seek=$offset
    echo $1
    mv $1 $SFC_PACKET_DIR

    echo -e "Packet $1 success\n"
}

# |***REGION(64MB)****|
# |-------------------|
# |    ACTIVE-2MB     |
# |-------------------|
# |    BSBC(128KB)    |
# |    L0FW(128KB)    |
# |    L1FW(1280KB)   |
# |    UBOOT(512KB)   |
# |-------------------|
# | GOLD-2MB(ONLY PAD)|
# |-------------------|
# |    L0FW(256KB)    |
# |    L1FW(1280KB)   |
# |    UBOOT(512KB)   |
# |-------------------|
# |    RSVD1(1MB)     |
# |-------------------|
# |    OS HEADER(1MB) |
# |-------------------|
# |    OS CODE(46MB)  |
# |-------------------|
# |   RSVD_DATA(12MB) |
# |-------------------|
packet_core_sec_sfc()
{
    if [ "$HIBMC_RSA_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_RSA" != "N" ]; then
            reinit_core_sec_component_name rsa norm1_ramfs debug
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_RSA
        fi
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_RELEASE_RSA" != "N" ]; then
            reinit_core_sec_component_name rsa norm1_ramfs release
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_RELEASE_RSA
        fi
    fi

    if [ "$HIBMC_SM2_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_SM2" != "N" ]; then
            reinit_core_sec_component_name sm2 norm1_ramfs debug
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_SM2 bsbc
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_SM2
        fi
    fi

    if [ "$HIBMC_RSA_AES_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_RSA_AES" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm1_ramfs debug
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_RSA_AES bsbc
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_RSA_AES
        fi
    fi

    if [ "$HIBMC_SM2_SM4_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_SM2_SM4" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm1_ramfs debug
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_SM2_SM4 bsbc
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_SM2_SM4
        fi
    fi

    if [ "$HIBMC_RSA_CMS_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_RSA_CMS" != "N" ]; then
            reinit_core_sec_component_name rsa norm1_ramfs debug cms
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_RSA_CMS
        fi
    fi

    if [ "$HIBMC_SM2_CMS_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_FLASH_RAMFS_BSBC_DEBUG_SM2_CMS" != "N" ]; then
            reinit_core_sec_component_name sm2 norm1_ramfs debug cms
            packet_core_sec_sfc_bin $HIBMC_CORE_SEC_FLASH_RAMFS_DEBUG_SM2_CMS
        fi
    fi
}

packet_core_sec_emmc()
{
    if [ "$HIBMC_RSA_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs debug
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_FACTORY" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs factory
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_FACTORY
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_RELEASE" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs release
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_RELEASE
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_nvfs release
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA $HIBMC_CORE_SEC_EMMC_BOOT_RSA_RELEASE
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_nvfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa norm3_ramfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa norm3_nvfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_DEBUG
        fi
    fi

    if [ "$HIBMC_SM2_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs debug
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_FACTORY" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs factory
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_FACTORY
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_RELEASE" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs release
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_RELEASE
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_nvfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_DEBUG  $HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2 norm3_ramfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2 norm3_nvfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_DEBUG
        fi
    fi

    if [ "$HIBMC_RSA_AES_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm2_ramfs debug
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_FACTORY" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm2_ramfs factory
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_FACTORY
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_RELEASE" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm2_ramfs release
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_RELEASE
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_AES_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm2_ramfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_AES_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_AES_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm2_nvfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_AES_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_AES_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm3_ramfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_AES_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_AES_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa_aes norm3_nvfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_AES_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_AES_DEBUG
        fi
    fi

    if [ "$HIBMC_SM2_SM4_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm2_ramfs debug
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_FACTORY" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm2_ramfs factory
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_FACTORY
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_RELEASE" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm2_ramfs release
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_RELEASE
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_SM4_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm2_ramfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_SM4_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_SM4_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm2_nvfs debug
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_SM4_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_SM4_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm3_ramfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_SM4_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_SM4_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2_sm4 norm3_nvfs debug
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_SM4_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_SM4_DEBUG
        fi
    fi

    if [ "$HIBMC_RSA_CMS_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs debug cms
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_ramfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_CMS_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name rsa norm2_nvfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_CMS_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_CMS_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa norm3_ramfs debug cms
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_RSA_CMS_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_CMS_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name rsa norm3_nvfs debug cms
            packet_core_sec_emmc_gpp_384_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_RSA_CMS_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_RSA_CMS_DEBUG
        fi
    fi

    if [ "$HIBMC_SM2_CMS_MODE" != "N" ]; then
        if [ "$HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs debug cms
            packet_core_sec_emmc_boot_bin $HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_ramfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_CMS_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_CMS_DEBUG" != "N" ]; then
            reinit_core_sec_component_name sm2 norm2_nvfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_CMS_DEBUG $HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_CMS_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2 norm3_ramfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_RAMFS_SM2_CMS_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG
        fi
        if [ "$HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_CMS_DEBUG_384" != "N" ]; then
            reinit_core_sec_component_name sm2 norm3_nvfs debug cms
            packet_core_sec_emmc_gpp_bin $HIBMC_CORE_SEC_EMMC_GPP_NVFS_SM2_CMS_DEBUG_384 $HIBMC_CORE_SEC_EMMC_BOOT_SM2_CMS_DEBUG
        fi
    fi
}

copy_files_for_image_packet()
{
    pushd ${BMC_DIR}
    mkdir -p img signed/fw2 signed/hiboot signed/img
    cp $EXT4_IMG ./img/
    cp ${OUTPUT}/bootrom_fpga_v.bin ./signed/fw2/
    cp ${OUTPUT}/fw2/* ./signed/fw2/
    cp ${OUTPUT}/sign_hiboot/* ./signed/hiboot/
    cp ${OUTPUT}/img/* ./signed/img/
    popd
}

main()
{
    copy_files_for_image_packet
    packet_prepare $@
    if [ "$SIGN_TYPE" == "sfc" ]; then
	    packet_core_sec_sfc
    else
	    packet_core_sec_emmc
    fi

    cd ${BMC_DIR}
    rm -rf img signed

    cd ${BUILD_SIGN_PATH}
    rm l0fw_rsa_debug.bin
}

main $@