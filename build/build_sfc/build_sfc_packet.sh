#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..
SFC_OUTPUT_PATH=$(pwd)/sfc_output
MOUNT_POINT=fs_mountpoint
DOCKER_FILE_DIR=$PROJECT_PATH/custom/open_euler
SFC_EXT4_PACKET_NAME=Hi3095_flash_ext4.bin

if [ ! -d "sfc_output" ] ; then
    echo "mkdir sfc_output"
    mkdir sfc_output
fi

function append_ddrphy_fw()
{
    echo "[INFO] $FUNCNAME"
    uboot_bin_size=$(stat --format=%s $UBOOT_BIN)
    if [ $uboot_bin_size -gt $(($UBOOT_CNT*$BLOCKSIZE)) ]; then
        echo "$UBOOT_BIN is override, $uboot_bin_size, append ddrphy_fw fail!"
        exit -1
    fi

    echo "ddrphy_fw: bs=$BLOCKSIZE, cnt=$DDRPHY_BIN_CNT, seek=$UBOOT_CNT"
    dd if=$DDRPHY_BIN of=$UBOOT_BIN bs=$BLOCKSIZE count=$DDRPHY_BIN_CNT seek=$UBOOT_CNT
}

function append_atf()
{
    SEEK_CNT=$(expr $UBOOT_CNT + $DDRPHY_BIN_CNT)
    echo "[INFO] $FUNCNAME"
    atf_bin_size=$(stat --format=%s $ATF_BIN)
    if [ $atf_bin_size -gt $(($ATF_CNT*$BLOCKSIZE)) ]; then
        echo "$ATF_BIN is override, $atf_bin_size, append_atf fail!"
        exit -1
    fi

    echo "atf: bs=$BLOCKSIZE, cnt=$ATF_CNT, seek=$SEEK_CNT"
    dd if=$ATF_BIN of=$UBOOT_BIN bs=$BLOCKSIZE count=$ATF_CNT seek=$SEEK_CNT
}

function append_uboot_param()
{
    echo "[INFO] $FUNCNAME"
    SEEK_CNT=$(expr $UBOOT_CNT + $ATF_CNT + $DDRPHY_BIN_CNT)

    echo "uboot_param: bs=$BLOCKSIZE, cnt=$UBOOT_PARAM_CNT, seek=$SEEK_CNT"
    dd if=$UBOOT_PARAM_BIN of=$UBOOT_BIN bs=$BLOCKSIZE count=$UBOOT_PARAM_CNT seek=$SEEK_CNT

    echo "success, outfile:"$TARGET_BIN
}

if [ "$CHIP_PLATFORM" == "3093" ]; then
    #把uboot与atf打包
    cd $SFC_OUTPUT_PATH
    dd if=/dev/zero of=u-boot_new.bin bs=1024 count=1024
    dd if=u-boot.bin of=u-boot_new.bin bs=1024 count=540
    dd if=bl31.bin of=u-boot_new.bin bs=1024 count=100 seek=540
    mv u-boot.bin u-boot_only.bin
    mv u-boot_new.bin u-boot.bin
    chmod 777 *.bin
else
    BLOCKSIZE=1024
    UBOOT_CNT=540
    ATF_CNT=60
    UBOOT_BIN=u-boot.bin
    ATF_BIN=bl31.bin
    UBOOT_PARAM_BIN=uboot_param.bin
    UBOOT_PARAM_CNT=1
    DDRPHY_BIN=ddrphy_fw.bin
    DDRPHY_BIN_CNT=160

    python3 generate_uboot_param.py
    pushd $PROJECT_PATH/build/build_sign_3095/3095_chip/sign_fw
    ./generate_extend_section.sh
    cp $DDRPHY_BIN $SFC_OUTPUT_PATH
    cd ../../
    python3 generate_rootfs_param.py
    popd
    cd $PROJECT_PATH/build/build_sfc
    cp $UBOOT_PARAM_BIN $SFC_OUTPUT_PATH

    cd $SFC_OUTPUT_PATH
    append_ddrphy_fw
    append_atf
    append_uboot_param
fi

if [ "$1" == "fastboot" ]; then
    EXT4_SIZE=20k
    INITRD_FILE=initrd_boot_fastboot.cpio.gz
else
    EXT4_SIZE=46k
    INITRD_FILE=initrd_boot.cpio.gz
fi

#生成内容为0的ext4文件
cd $SFC_OUTPUT_PATH
dd if=/dev/zero of=ext4.bin bs=1024 count=$EXT4_SIZE
mkfs.ext4 ext4.bin
if [ ! -d "$MOUNT_POINT" ] ; then
    mkdir $MOUNT_POINT
fi
sudo rm -rf fs_mountpoint/*
sudo mount -t ext4 -o loop ext4.bin fs_mountpoint/
cd fs_mountpoint
sudo mkdir boot
cd boot
#制作内核镜像
pushd "${DOCKER_FILE_DIR}"
if [ "$CHIP_PLATFORM" == "3093" ]; then
    ./mkimage -A arm -O linux -T kernel -C none -a 0x98280000 -e 0x98280040 -n linux-5.10.0 -d $ZIMAGE_FILE uImage
else
    ./mkimage -A arm -O linux -T kernel -C none -a 0x98480000 -e 0x98480040 -n linux-5.10.0 -d $ZIMAGE_FILE uImage
fi
popd

if [ ! -e "$DOCKER_FILE_DIR"/uImage ]; then
    echo "make_uimage failed"
    exit 1
fi

#拷贝内核镜像
sudo mv $DOCKER_FILE_DIR/uImage .
#拷贝dtb
if [ "$CHIP_PLATFORM" == "3093" ]; then
    mv $SFC_OUTPUT_PATH/hi171x_asic.dtb $SFC_OUTPUT_PATH/hi1711_asic.dtb
    sudo cp $SFC_OUTPUT_PATH/hi1711_asic.dtb .
    SFC_EXT4_PACKET_NAME=Hi3093_flash_ext4.bin
else
    mv $SFC_OUTPUT_PATH/hi171x_asic.dtb $SFC_OUTPUT_PATH/hi1712_asic.dtb
    sudo cp $SFC_OUTPUT_PATH/hi1712_asic.dtb .
    SFC_EXT4_PACKET_NAME=Hi3095_flash_ext4.bin
fi

#拷贝内存文件系统asd
set +e

file_size=$(stat -c %s $SFC_OUTPUT_PATH/$INITRD_FILE)
if [ "$file_size" -lt 27262976 ]; then
    echo "File size is less than 27,262,976 bytes.Success!"
else
    echo "initrd_boot.cpio.gz size is not less than 27262976 bytes. Error!"
    exit 1
fi

REMAINING_SPACE=$(df -B 1 ./ | awk 'NR==2 {print $4}')
sudo cp $SFC_OUTPUT_PATH/$INITRD_FILE ./initrd_boot.cpio.gz
if [ $? -ne 0 ]; then
    echo "Copy initrd_boot.cpio.gz failed!"
    echo "Remaining space before copy: $REMAINING_SPACE bytes"
    echo "File(initrd_boot.cpio.gz) size: $(stat -c %s "$SFC_OUTPUT_PATH/$INITRD_FILE") bytes"
    cd ../../
    sudo umount fs_mountpoint
    exit 1
else
    echo "Copy initrd_boot.cpio.gz success!"
    echo "Remaining space: $(df -B 1 ./ | awk 'NR==2 {print $4}') bytes"
fi
set -e

cd ../../
sudo umount fs_mountpoint

#uboot0
dd if=u-boot.bin of=$SFC_EXT4_PACKET_NAME bs=1024 count=2048
#ext4fs
dd if=ext4.bin of=$SFC_EXT4_PACKET_NAME bs=1024 count=$EXT4_SIZE seek=4096
cp ext4.bin hibmc_coresvc_ext4_ramfs.img
dd if=$PROJECT_PATH/build/build_sign_3095/rootfs_param.bin of=hibmc_coresvc_ext4_ramfs.img seek=47100 bs=1024 count=4
