#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.
#packet hi309x

set -e

echo "begin"
WORKING_DIR=$(pwd)
OUTPUTDIR=$WORKING_DIR/../output

echo $WORKING_DIR
echo $OUTPUTDIR
SYS_TYPE=$1
SDK_PACKET_FILE=$OUTPUTDIR/hi${CHIP_PLATFORM}sdk.tar.gz
CPIO_PACKER_FILE=$OUTPUTDIR/initrd_boot.cpio.gz
SECUREC_PACKER_FILE=$OUTPUTDIR/securec.tar.gz
UIMAGE_FILE=$OUTPUTDIR/uImage
DTB_FILE=$WORKING_DIR/../build_rtos/hi1711_asic.dtb
EXT4CMS_FILE=$WORKING_DIR/../build_sign/Hi${CHIP_PLATFORM}_ext4fs_cms.bin
TARGET_FILE=hi${CHIP_PLATFORM}_ext4.tar.gz
EXT4_TARGET_BIN=$WORKING_DIR/Hi${CHIP_PLATFORM}_ext4fs.img

SDK_UNPACKET_DIR=$WORKING_DIR/hi${CHIP_PLATFORM}sdk
CPIO_UNPACKER_DIR=$WORKING_DIR/cpio_dir
TEMP_CPIO_UNPACKER_DIR=$WORKING_DIR/tmp_cpio_dir
FINAL_CPIO_DIR=$WORKING_DIR/cpio_fs
EXT4CMS_DIR=$WORKING_DIR/../build_sign
BAREMETAL_OUTPUT_DIR=$WORKING_DIR/../build_baremetal/output
UNIPROTON_OUTPUT_DIR=${WORKING_DIR}/../build_uniproton/output
LIBCK_OUTPUT_DIR=${WORKING_DIR}/../build_libck/output
HI309X_OUTPUT_DIR=${WORKING_DIR}/../build_hi309x/output
SECUREC_LIB_OUTPUT_DIR=${WORKING_DIR}/../build_hi309x/output_securec/lib
CUSTOM_DIR=$WORKING_DIR/../../custom
OPEN_SOURCE_MCS_MICACTL=${WORKING_DIR}/../../open_source/mcs/mica/micactl

packet_check()
{
    cd $WORKING_DIR
    echo "packet_check begin"
    # 1 check sdk is exist?
    if [ ! -e "$SDK_PACKET_FILE" ]; then
        echo "$SDK_PACKET_FILE isn't exist"
        exit 1
    fi

    if [ ! -e "$SECUREC_PACKER_FILE" ]; then
        echo "$SECUREC_PACKER_FILE isn't exist"
        exit 1
    fi

    # 2 check cpio is exist?
    if [ ! -e "$CPIO_PACKER_FILE" ]; then
        echo "$CPIO_PACKER_FILE isn't exist"
        exit 1
    fi

    # 3 check uImage is exist?
    if [ ! -e "$UIMAGE_FILE" ]; then
        echo "$UIMAGE_FILE isn't exist"
        exit 1
    fi

    # 4 check dtb is exist?
    if [ ! -e "$DTB_FILE" ]; then
        echo "$DTB_FILE isn't exist"
        exit 1
    fi
    echo "packet_check end"
}

build_tool()
{
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cd $WORKING_DIR/../../tools/coremsg
        if [ -e "coremsg" ]; then
            make clean
        fi
        make
        chmod 777 coremsg
    else
        cd $WORKING_DIR/../../tools/coremsg/hi3095
        if [ -e "coremsg" ]; then
            make clean
        fi
        make
        chmod 777 coremsg
    fi
}

unpacket_sdk()
{
    mkdir -p $SDK_UNPACKET_DIR

    #unpacket hi309xsdk.tar.gz
    tar xzf $SDK_PACKET_FILE -C $SDK_UNPACKET_DIR
    tar xzf $SECUREC_PACKER_FILE -C $SDK_UNPACKET_DIR
}

unpacket_cpio()
{
    #used to initrd.cpio.gz
    if [ -d "${CPIO_UNPACKER_DIR}" ];then
        sudo rm -rf $CPIO_UNPACKER_DIR
    fi
    mkdir -p $CPIO_UNPACKER_DIR
    cd $CPIO_UNPACKER_DIR
    zcat $CPIO_PACKER_FILE | cpio -dim
    cd $WORKING_DIR
    #used to ext4
    if [ -d "${TEMP_CPIO_UNPACKER_DIR}" ];then
        sudo rm -rf $TEMP_CPIO_UNPACKER_DIR
    fi
    mkdir -p $TEMP_CPIO_UNPACKER_DIR

    if [ -d "${FINAL_CPIO_DIR}" ];then
        sudo rm -rf $FINAL_CPIO_DIR
    fi
    cd $TEMP_CPIO_UNPACKER_DIR
    sudo zcat $CPIO_PACKER_FILE | cpio -dim
    cd $WORKING_DIR
}

generate_cms_bin()
{
    cd $EXT4CMS_DIR
    # check ext4cms is exist?
    if [ -e "$EXT4CMS_FILE" ]; then
        echo "$EXT4CMS_FILE is exist"
        rm Hi${CHIP_PLATFORM}_ext4fs_cms.bin
        rm Hi${CHIP_PLATFORM}_ext4fs.img
        rm Hi${CHIP_PLATFORM}_ext4fs.img.g1.cms
        rm Hi${CHIP_PLATFORM}_ext4fs.img.g2.cms
        rm crldata_g1.crl
    fi

    cp $EXT4_TARGET_BIN $EXT4CMS_DIR
    echo "Hi3093" >> Hi${CHIP_PLATFORM}_ext4fs.img.g1.cms
    echo "Hi3093" >> Hi${CHIP_PLATFORM}_ext4fs.img.g2.cms
    echo "Hi3093" >> crldata_g1.crl
    ./generate_sign_image rootfs_cms.cfg
    dd if=Hi${CHIP_PLATFORM}_ext4fs_cms.img of=Hi${CHIP_PLATFORM}_ext4fs_cms.bin bs=1k count=36
    echo "generate_cms_bin end"
    cd $WORKING_DIR
}

update_cpio()
{
    echo "update_cpio begin"

    # === 处理 busybox 环境下的 fdisk ===
    echo "Setting up fdisk symlink for busybox in initrd..."
    
    # 1. 确保 /sbin 目录存在
    mkdir -p $CPIO_UNPACKER_DIR/sbin
    
    # 2. 检查 initrd 中是否已有 busybox
    if [ -f "$CPIO_UNPACKER_DIR/bin/busybox" ]; then
        busybox_path="../bin/busybox"
        echo "✓ Found busybox at $CPIO_UNPACKER_DIR/bin/busybox"
    elif [ -f "$CPIO_UNPACKER_DIR/bin/busybox.nosuid" ]; then
        busybox_path="../bin/busybox.nosuid"
        echo "✓ Found busybox.nosuid at $CPIO_UNPACKER_DIR/bin/busybox.nosuid"
    elif [ -f "$CPIO_UNPACKER_DIR/sbin/busybox" ]; then
        busybox_path="../sbin/busybox"
        echo "✓ Found busybox at $CPIO_UNPACKER_DIR/sbin/busybox"
    else
        echo "✗ ERROR: No busybox found in initrd!"
        echo "Please check if busybox is included in your build system."
        echo "Common locations to check:"
        echo "  $CPIO_UNPACKER_DIR/bin/busybox"
        echo "  $CPIO_UNPACKER_DIR/bin/busybox.nosuid"
        echo "  $CPIO_UNPACKER_DIR/sbin/busybox"
        exit 1
    fi
    
    # 3. 创建 fdisk 符号链接（使用相对路径）
    ln -sf $busybox_path $CPIO_UNPACKER_DIR/sbin/fdisk
    echo "✓ Created fdisk symlink: $CPIO_UNPACKER_DIR/sbin/fdisk -> $busybox_path"
    
    # 4. 验证符号链接
    if [ -L "$CPIO_UNPACKER_DIR/sbin/fdisk" ]; then
        echo "✓ fdisk symlink created successfully"
        ls -la $CPIO_UNPACKER_DIR/sbin/fdisk
    else
        echo "✗ Failed to create fdisk symlink!"
        exit 1
    fi

    mkdir -p $CPIO_UNPACKER_DIR/lib/net
    #cp ko

    rm $CPIO_UNPACKER_DIR/init
    cp $SDK_UNPACKET_DIR/securec_ko/ksecurec.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/log_drv.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/comm_drv.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/io_config_drv.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/mdio_drv.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/usb-common.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/udc-core.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/configfs.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/libcomposite.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/mmc_core.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/mmc_block.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/emmc_drv.ko $CPIO_UNPACKER_DIR/lib/net
    cp $SDK_UNPACKET_DIR/ko/localbus_drv.ko $CPIO_UNPACKER_DIR/lib/net

    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $WORKING_DIR/script_3093/init $CPIO_UNPACKER_DIR
        cp $SDK_UNPACKET_DIR/ko/hw_lock_drv.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/msg_scm3_drv.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/usb_drv_v1.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/dwc3.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/sdio_drv.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/devmem_drv.ko $CPIO_UNPACKER_DIR/lib/net
    else
        if [ "$SYS_TYPE" == "oe_openubmc" ]; then
            cp $WORKING_DIR/script_3095/init_openubmc $CPIO_UNPACKER_DIR/init
        else
            cp $WORKING_DIR/script_3095/init $CPIO_UNPACKER_DIR/
        fi
        cp $SDK_UNPACKET_DIR/ko/usb_drv_v2.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/serdes_drv.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/scene_mgmt_drv.ko $CPIO_UNPACKER_DIR/lib/net
        cp $SDK_UNPACKET_DIR/ko/devmem_drv.ko $CPIO_UNPACKER_DIR/lib/net

        grep "hi3093" -rli $CPIO_UNPACKER_DIR/etc/hostname | xargs -r sed -i "s/hi3093/hi3095/g"
    fi

    #cp tools
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $WORKING_DIR/../../tools/coremsg/coremsg $CPIO_UNPACKER_DIR/bin
    else
        cp $WORKING_DIR/../../tools/coremsg/hi3095/coremsg $CPIO_UNPACKER_DIR/bin
    fi
    #mkdir newroot
    mkdir -p $CPIO_UNPACKER_DIR/mnt/newroot

    #rm unused file
    sudo rm -rf $CPIO_UNPACKER_DIR/boot/* $CPIO_UNPACKER_DIR/usr/lib64/*

    libtirpc=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libtirpc.so.*' -type f)
    cp $libtirpc $CPIO_UNPACKER_DIR/usr/lib64

    libpcre=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libpcre.so.*' -type f)
    if [ -n "$libpcre" ]; then
        cp $libpcre $CPIO_UNPACKER_DIR/usr/lib64
        libpcre_base=$(basename $libpcre)
    fi

    libpcre2=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libpcre2-8.so.*' -type f)
    if [ -n "$libpcre2" ]; then
        cp $libpcre2 $CPIO_UNPACKER_DIR/usr/lib64
        libpcre_base=$(basename $libpcre2)
    fi

    libreadline=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libreadline.so.*' -type f)
    cp $libreadline $CPIO_UNPACKER_DIR/usr/lib64

    libglib=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libglib-2.0.so.*' -type f)
    cp $libglib $CPIO_UNPACKER_DIR/usr/lib64

    liblzma=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'liblzma.so.*' -type f)
    cp $liblzma $CPIO_UNPACKER_DIR/usr/lib64

    libuuid=$(find $TEMP_CPIO_UNPACKER_DIR/usr/lib64 -name 'libuuid.so.*' -type f)
    cp $libuuid $CPIO_UNPACKER_DIR/usr/lib64

    chmod 755 $CPIO_UNPACKER_DIR/sbin/mkfs.ext4

    pushd $CPIO_UNPACKER_DIR/usr/lib64
    if [[ "$libpcre_base" == libpcre.so.* && ! -e libpcre.so.1 ]]; then
        ln -s $libpcre_base libpcre.so.1
    elif [[ "$libpcre_base" == libpcre2-8.so.* && ! -e libpcre2-8.so.0 ]]; then
        ln -s $libpcre_base libpcre2-8.so.0
    fi
    ln -s $(basename $libtirpc) libtirpc.so.3
    ln -s $(basename $libreadline) libreadline.so.8
    ln -s $(basename $libglib) libglib-2.0.so.0
    ln -s $(basename $liblzma) liblzma.so.5
    ln -s $(basename $libuuid) libuuid.so.1
    popd

    cd $CPIO_UNPACKER_DIR/usr
    sudo rm -rf bin/ games/ include/ lib/ libexec/ share/
    cd $CPIO_UNPACKER_DIR/lib
    sudo rm -rf depmod.d/ modprobe.d/ modules/
    cd $CPIO_UNPACKER_DIR
    sed -i 's/^mmcblk\[0-9\].* 0:0 660 \*\/etc\/mdev\/mdev-mount.sh/mmcblk[0-9]p[0-9] 0:0 660 *\/etc\/mdev\/mdev-mount.sh/' ./etc/mdev.conf

    find . | cpio -H newc -o | gzip -c > ../initrd_boot.cpio.gz
    cd $WORKING_DIR
    echo "update_cpio end"
}

update_cpio_for_uniproton()
{
    #copy mcs_km.ko
    pushd $TEMP_CPIO_UNPACKER_DIR/lib/modules/6.6.0-openeuler/extra
    cp $UNIPROTON_OUTPUT_DIR/common/mcs_km.ko .
    popd

    #copy micad
    pushd $TEMP_CPIO_UNPACKER_DIR/usr/bin
    if [ -f "micad" ]; then
        rm -f micad
    fi
    cp $UNIPROTON_OUTPUT_DIR/hi3095a/bin/micad ./
    chmod u+x micad

    #copy sample_pfp
    if [ ! -f "sample_pfp" ]; then
        rm -f sample_pfp
    fi

    #copy mica.py
    if [ ! -f "mica" ]; then
        rm -f mica
    fi
    cp $OPEN_SOURCE_MCS_MICACTL/mica.py ./mica
    # 设置可执行权限
    chmod u+x mica
    popd

    pushd $TEMP_CPIO_UNPACKER_DIR/usr/lib64
    # 复制文件前先检查源文件是否存在
    if [[ -f "${UNIPROTON_OUTPUT_DIR}/common/lib64/libopen_amp.so.1.3.1" ]]; then
        cp "${UNIPROTON_OUTPUT_DIR}/common/lib64/libopen_amp.so.1.3.1" .
        # 创建软链接
        if [[ ! -e libopen_amp.so.1 ]]; then
            ln -sf libopen_amp.so.1.3.1 libopen_amp.so.1
        fi
    else
        echo "Warning: ${UNIPROTON_OUTPUT_DIR}/common/lib64/libopen_amp.so.1.3.1 not found"
        exit 1
    fi
    popd
}

update_cpio_for_ext4()
{
    echo "update_cpio_for_ext4 begin"

    # 确保临时目录存在
    mkdir -p "${TEMP_CPIO_UNPACKER_DIR}"

    # 调用并传入目标路径
    if [ -f "${WORKING_DIR}/generate_version.sh" ]; then
        # 检查执行权限
        if [ ! -x "${WORKING_DIR}/generate_version.sh" ]; then
            chmod +x "${WORKING_DIR}/generate_version.sh" || {
                echo "[ERROR] Failed to add execute permissions to generate_version.sh"
                exit 1
            }
        fi
        # 使用绝对路径调用
        "${WORKING_DIR}/generate_version.sh" "${TEMP_CPIO_UNPACKER_DIR}" || {
            echo "[ERROR] Failed to execute generate_version.sh"
            exit 1
        }
    else
        echo "[ERROR] generate_version.sh script not found, please check the path"
        exit 1
    fi

    #Use /bin/lsmod
    pushd $TEMP_CPIO_UNPACKER_DIR/sbin
    rm -f lsmod*

    #Copy fw_printenv
    cp $OUTPUTDIR/fw_printenv ./
    sudo chmod u+x fw_printenv
    ln -sf fw_printenv fw_setenv
    popd

    #copy fw_env.config
    pushd $TEMP_CPIO_UNPACKER_DIR/etc
    cp $OUTPUTDIR/fw_env.config ./
    popd

    #copy uniproton lib and tool
    if [ "$SYS_TYPE" == "oe_uniproton" ]; then
        update_cpio_for_uniproton
    fi

    #create symbolic link
    pushd $TEMP_CPIO_UNPACKER_DIR/usr/lib64
    if [[ -n "$libpcre" && ! -e libpcre2-8.so.0 ]]; then
        ln -s $libpcre_base libpcre2-8.so.0
    fi

    if [[ -f "${SECUREC_LIB_OUTPUT_DIR}/libsecurec.so" ]]; then
        cp -f "${SECUREC_LIB_OUTPUT_DIR}/libsecurec.so" .
    else
        echo "Warning: ${SECUREC_LIB_OUTPUT_DIR}/libsecurec.so not found"
        exit 1
    fi
    popd

    pushd $TEMP_CPIO_UNPACKER_DIR/lib64
    libncursesw=$(find $TEMP_CPIO_UNPACKER_DIR/lib64 -name 'libncursesw.so*' -type f)
    if [[ ! -e libncurses.so.5 ]]; then
        ln -s "$(basename $libncursesw)" libncurses.so.5
    fi
    popd

    #cp ko
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $SDK_UNPACKET_DIR/ko/gmac_drv.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        cp $SDK_UNPACKET_DIR/ko/peci_drv.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        cp $SDK_UNPACKET_DIR/ko/pci_fix_drv.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        cp $SDK_UNPACKET_DIR/ko/pcie_hisi02_drv.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules

        cp $WORKING_DIR/script_3093/hi3093_init.sh $TEMP_CPIO_UNPACKER_DIR
        cp $WORKING_DIR/script_3093/hi3093_upgrade.sh $TEMP_CPIO_UNPACKER_DIR
        cp $WORKING_DIR/script_3093/link_emmc_devs $TEMP_CPIO_UNPACKER_DIR
    else
        mkdir -p $TEMP_CPIO_UNPACKER_DIR/lib/modules/hi309x
        cp $SDK_UNPACKET_DIR/ko/* $TEMP_CPIO_UNPACKER_DIR/lib/modules/hi309x
        #cp upgrade
        cp $WORKING_DIR/script_3095/hi3095_upgrade.sh $TEMP_CPIO_UNPACKER_DIR/
        cp $WORKING_DIR/script_3095/link_emmc_devs $TEMP_CPIO_UNPACKER_DIR/

        if [ "$SYS_TYPE" == "oe_ubmc" -o "$SYS_TYPE" == "oe_openubmc" -o "$SYS_TYPE" == "oe_general" ]; then
            cp $WORKING_DIR/script_3095/hi3095_ubmc_init.sh $TEMP_CPIO_UNPACKER_DIR/hi3095_init.sh
        else
            cp $WORKING_DIR/script_3095/hi3095_init.sh $TEMP_CPIO_UNPACKER_DIR/hi3095_init.sh
        fi
    fi

    #cp tools
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $WORKING_DIR/../../tools/coremsg/coremsg $TEMP_CPIO_UNPACKER_DIR/bin
    else
        cp $WORKING_DIR/../../tools/coremsg/hi3095/coremsg $TEMP_CPIO_UNPACKER_DIR/bin
    fi

    cp $WORKING_DIR/initrd_boot.cpio.gz $TEMP_CPIO_UNPACKER_DIR/boot
    cp $UIMAGE_FILE $TEMP_CPIO_UNPACKER_DIR/boot
    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $DTB_FILE $TEMP_CPIO_UNPACKER_DIR/boot/hi1711_asic.dtb
    else
        cp $DTB_FILE $TEMP_CPIO_UNPACKER_DIR/boot/hi1712_asic.dtb
    fi

    #cp custom file
    if [ -d "${CUSTOM_DIR}/usr" ]; then
        cp -r $CUSTOM_DIR/usr $TEMP_CPIO_UNPACKER_DIR
    fi
    if [ -e "$CUSTOM_DIR/hi3093_product.sh" ]; then
        cp $CUSTOM_DIR/hi3093_product.sh $TEMP_CPIO_UNPACKER_DIR
    fi

    cd $TEMP_CPIO_UNPACKER_DIR

    if [ "$SYS_TYPE" == "bm" ] ; then
        echo "cp Baremetal Special file"
    elif [ "$SYS_TYPE" == "oe_bm" ]; then
        echo "cp openEuler+Baremetal(2+2) Special file"
        if [ -e "$BAREMETAL_OUTPUT_DIR"/mcs_rpmsg/mcs_km.ko ]; then
            cp $BAREMETAL_OUTPUT_DIR/mcs_rpmsg/mcs_km.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        else
            echo "mcs_km.ko isn't exit"
        fi
    elif [ "$SYS_TYPE" == "oe_libck" ]; then
        echo "cp openEuler+Libck(3+1) Special file"
        if [ -e "$LIBCK_OUTPUT_DIR"/mcs_rpmsg/mcs_km.ko ]; then
            cp $LIBCK_OUTPUT_DIR/mcs_rpmsg/mcs_km.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        else
            echo "mcs_km.ko isn't exit"
        fi
    elif [ "$SYS_TYPE" == "oe_uniproton" ]; then
        echo "cp openEuler+Uniproton(3+1) Special file"
        if [ -e "$UNIPROTON_OUTPUT_DIR"/common/mcs_km.ko ]; then
            cp $UNIPROTON_OUTPUT_DIR/common/mcs_km.ko $TEMP_CPIO_UNPACKER_DIR/lib/modules
        else
            echo "mcs_km.ko isn't exit"
        fi
    else
        echo "cp openEuler Special file"
    fi

    if grep -q "ttyAMA0::respawn:/sbin/getty 115200 ttyAMA0" "$TEMP_CPIO_UNPACKER_DIR/etc/inittab"; then
        sed -i "s/115200 ttyAMA0/115200 ttyS0 xterm/g" "$TEMP_CPIO_UNPACKER_DIR/etc/inittab"
        sed -i "s/ttyAMA0:/ttyS0:/g" "$TEMP_CPIO_UNPACKER_DIR/etc/inittab"
    fi

    cd $TEMP_CPIO_UNPACKER_DIR
    sed -i 's/^mmcblk\[0-9\].* 0:0 660 \*\/etc\/mdev\/mdev-mount.sh/mmcblk[0-9]p[0-9] 0:0 660 *\/etc\/mdev\/mdev-mount.sh/' ./etc/mdev.conf

    if [ "$CHIP_PLATFORM" == "3093" ]; then
        sed -i '$a\sh /hi3093_init.sh' etc/init.d/rc.sysinit
    else
        sed -i '$a\sh /hi3095_init.sh' etc/init.d/rc.sysinit
        grep "hi3093" -rli $TEMP_CPIO_UNPACKER_DIR/etc/hostname | xargs -r sed -i "s/hi3093/hi3095/g"
    fi
    cd $WORKING_DIR
    echo "update_cpio_for_ext4 end"
}

if [ "$CHIP_PLATFORM" == "3093" ]; then
    EXT4_CNT=378k
else
    EXT4_CNT=743k
fi
BLOCKSIZE=1024
EXT4_IMAGE_MOUNT_DIR=$WORKING_DIR/temp_mount
make_ext4_image()
{
    dd if=/dev/zero of=$EXT4_TARGET_BIN bs=$BLOCKSIZE count=$EXT4_CNT
    mkfs.ext4 -b 4096 $EXT4_TARGET_BIN
    if [ -d "$EXT4_IMAGE_MOUNT_DIR" ];then
        rm -rf $EXT4_IMAGE_MOUNT_DIR
    fi

    #mount ext4
    sudo mkdir -p $EXT4_IMAGE_MOUNT_DIR
    ls -l
    sudo mount -t ext4 -o loop $EXT4_TARGET_BIN $EXT4_IMAGE_MOUNT_DIR
    sudo cp -r $TEMP_CPIO_UNPACKER_DIR/* $EXT4_IMAGE_MOUNT_DIR
    sudo umount $EXT4_IMAGE_MOUNT_DIR
}

image_pack()
{
    if [ -e "$WORKING_DIR"/output ]; then
        rm -rf $WORKING_DIR/output
    fi
    mkdir -p $WORKING_DIR/output
    cp $EXT4_TARGET_BIN $WORKING_DIR/output

    if [ "$CHIP_PLATFORM" == "3093" ]; then
        cp $EXT4CMS_FILE $WORKING_DIR/output
    fi

    cd $WORKING_DIR/output
    tar -czvf $TARGET_FILE * --format=gnu
    mv $TARGET_FILE $OUTPUTDIR
    cd $WORKING_DIR
}

# ===== 只读根 + 状态分区（无 overlay）=====
# 每个 sed 后面都跟断言：OEE rootfs 换版本导致匹配失效时，构建直接失败，
# 而不是产出一个"根又能被写"的镜像。
assert_ro_grep()   { grep -q "$1" "$2" || { echo "[ro-rootfs] ASSERT FAIL: '$1' 不存在于 $2" >&2; exit 1; }; }
assert_ro_absent() { ! grep -q "$1" "$2" || { echo "[ro-rootfs] ASSERT FAIL: '$1' 仍存在于 $2" >&2; exit 1; }; }

prepare_readonly_rootfs()
{
	echo "prepare_readonly_rootfs begin"
	pushd "$TEMP_CPIO_UNPACKER_DIR"

	# 能力判定：本方案依赖 openEuler 的 sysvinit/rcS 与 PAM 结构，与 SYS_TYPE 名称无关。
	# 结构不符（如纯 RTOS/无 init 的镜像）时给出明确错误，而不是静默产出半套镜像。
	for _f in etc/inittab etc/rcS.d etc/init.d/checkroot.sh etc/pam.d; do
		[ -e "$_f" ] || {
			echo "[ro-rootfs] 当前 rootfs 缺少 $_f，不是 openEuler sysvinit 结构，无法应用只读根方案" >&2
			exit 1
		}
	done

	# 基线锚点：rootfs 换版本后 md5 会变，提示人工复核断言
	if [ -f "$CUSTOM_DIR"/open_euler/openeuler-image-*.rootfs.cpio.gz ]; then
		md5sum "$CUSTOM_DIR"/open_euler/openeuler-image-*.rootfs.cpio.gz \
			> "$WORKING_DIR/../output/ro-rootfs-baseline.txt"
		echo "[ro-rootfs] baseline: $(cat "$WORKING_DIR/../output/ro-rootfs-baseline.txt")"
	fi

	# 1) 只读根开关
	sed -i 's/^ROOTFS_READ_ONLY=.*/ROOTFS_READ_ONLY=yes/' etc/default/rcS
	assert_ro_grep '^ROOTFS_READ_ONLY=yes' etc/default/rcS

	# 2) 去掉 inittab 的 remount,rw /
	sed -i '\#mount -o remount,rw /#d' etc/inittab
	assert_ro_absent 'remount,rw /' etc/inittab

	# getty 换成包装脚本：首启先引导设置 root 口令
	sed -i 's#^ttyS0::respawn:/sbin/getty#ttyS0::respawn:/usr/sbin/state-getty#' etc/inittab
	assert_ro_grep 'state-getty' etc/inittab

	# 3) checkroot 强制 ro（仅安全启动；非安全启动根保持 rw）
	if ! grep -q 'force ro root' etc/init.d/checkroot.sh; then
		sed -i '/^exec 0>&9 9>&-$/a [ "$ROOTFS_READ_ONLY" = "yes" ] \&\& _bc_sec=$(cat /proc/device-tree/boot_core/secure 2>/dev/null) \&\& [ "$_bc_sec" != "0" ] \&\& rootmode=ro   # force ro root (secure only)' \
			etc/init.d/checkroot.sh
	fi
	assert_ro_grep 'force ro root' etc/init.d/checkroot.sh
	assert_ro_grep 'boot_core/secure' etc/init.d/checkroot.sh

	# 4) 摘掉 volatile / postinst 机制（它们默认根可写）
	rm -f etc/rcS.d/S29read-only-rootfs-hook.sh
	rm -f etc/rcS.d/S37populate-volatile.sh
	rm -f etc/rcS.d/S99populate-openeuler-volatile.sh
	rm -f etc/rcS.d/S99run-postinsts
	if ls etc/rcS.d/ | grep -Eq 'S29read-only|S37populate|S99populate|S99run-postinsts'; then
		echo "[ro-rootfs] ASSERT FAIL: volatile/postinst 链接未清理干净" >&2
		exit 1
	fi

	rm -rf etc/rpm-postinsts/*
	if [ -n "$(ls -A etc/rpm-postinsts 2>/dev/null)" ]; then
		echo "[ro-rootfs] ASSERT FAIL: /etc/rpm-postinsts 未清空" >&2
		exit 1
	fi

	# 5) mdev 不再自动挂载 mmc 分区
	sed -i '/mdev-mount.sh/d' etc/mdev.conf
	assert_ro_absent 'mdev-mount' etc/mdev.conf

	# 6) 状态挂载脚本挂到 rcS.d 前段
	ln -sf /usr/sbin/state-setup etc/rcS.d/S10state
	[ -L etc/rcS.d/S10state ] || { echo "[ro-rootfs] ASSERT FAIL: S10state 未创建" >&2; exit 1; }

	# 6.5) networking / sshd 挂回启动序列（去 overlay 后必须显式补回，否则网口不可达）
	ln -sf ../init.d/networking etc/rcS.d/S40networking
	ln -sf ../init.d/sshd etc/rcS.d/S41sshd
	[ -L etc/rcS.d/S40networking ] || { echo "[ro-rootfs] ASSERT FAIL: S40networking 未创建" >&2; exit 1; }
	[ -L etc/rcS.d/S41sshd ] || { echo "[ro-rootfs] ASSERT FAIL: S41sshd 未创建" >&2; exit 1; }

	mkdir -p data

	# 7) sshd：host key 放状态区，允许口令登录
	sed -i -e '/^[[:space:]]*HostKey[[:space:]]/d' \
	       -e '/^[[:space:]]*PermitRootLogin[[:space:]]/d' \
	       -e '/^[[:space:]]*PasswordAuthentication[[:space:]]/d' \
	       -e '/^[[:space:]]*UsePAM[[:space:]]/d' etc/ssh/sshd_config
	cat >> etc/ssh/sshd_config <<'SSHD'

# 本内核未编译 IPv6：sshd 默认 AddressFamily=any 会尝试绑定 IPv6 套接字，
# 报 "socket: Address family not supported by protocol" 后直接退出。
# 显式限定 IPv4，避免 sshd 起不来。
AddressFamily inet

# 本板 PAM 的 pam_setcred() 对 root 返回 EACCES，keyboard-interactive 认证
# 通过后 sshd 会 fatal 并掐断会话；password 走原生 shadow 路径正常。
# 禁用键盘交互认证，强制客户端走 password。
KbdInteractiveAuthentication no
ChallengeResponseAuthentication no

# host keys live on the state partition
HostKey /data/ssh/ssh_host_ed25519_key
HostKey /data/ssh/ssh_host_rsa_key
PermitRootLogin yes
PasswordAuthentication yes
UsePAM yes
SSHD
	assert_ro_grep '^AddressFamily inet' etc/ssh/sshd_config
	assert_ro_grep '^KbdInteractiveAuthentication no' etc/ssh/sshd_config
	assert_ro_grep '^HostKey /data/ssh/ssh_host_ed25519_key' etc/ssh/sshd_config

	# 7.6) sshd 启动方式：start-stop-daemon -b 后台化 + sshd -D 前台运行。
	# 板上实测：sshd 自带 fork 后台化后进程消失（ps 不可见），而 -D 前台可正常监听；
	# 改由 start-stop-daemon -b 负责后台化并写 pidfile，-E 把错误落到 tmpfs，
	# 避免“启动打印 done 但进程已死”的静默失败。
	sed -i 's|start-stop-daemon -S -p $PIDFILE -x /usr/sbin/sshd -- $SSHD_OPTS|start-stop-daemon -S -b -m -p $PIDFILE -x /usr/sbin/sshd -- $SSHD_OPTS -D -E /var/run/sshd.log|g' etc/init.d/sshd
	assert_ro_grep 'start-stop-daemon -S -b -m -p $PIDFILE' etc/init.d/sshd
	assert_ro_grep '^PasswordAuthentication yes' etc/ssh/sshd_config
	assert_ro_absent '^PasswordAuthentication no' etc/ssh/sshd_config


	# 7.5) 网络默认模板：eth1 加 auto（保持 dhcp 环境无关；
	# 需要静态 IP 的环境改一次 /data/etc/interfaces 即持久）
	if grep -q '^iface eth1 inet dhcp' etc/network/interfaces; then
		sed -i '/^iface eth1 inet dhcp/i auto eth1' etc/network/interfaces
	fi
	assert_ro_grep '^auto eth1' etc/network/interfaces

	# 8) 生成身份模板（root 置空；软链由 state.conf 建立）
	mkdir -p etc/identity.tmpl
	cp -p etc/passwd  etc/identity.tmpl/passwd
	cp -p etc/shadow  etc/identity.tmpl/shadow
	cp -p etc/group   etc/identity.tmpl/group
	cp -p etc/gshadow etc/identity.tmpl/gshadow 2>/dev/null || : > etc/identity.tmpl/gshadow

	# root 置空：首启由 state-getty 引导设置口令
	awk -F: 'BEGIN{OFS=":"} { if ($1=="root") { $2=""; $3=0; $4=0; $5=99999; $6=7 } print }' \
		etc/identity.tmpl/shadow > etc/identity.tmpl/shadow.new
	mv -f etc/identity.tmpl/shadow.new etc/identity.tmpl/shadow
	chmod 600 etc/identity.tmpl/*
	rm -f "$WORKING_DIR/../output/test_root_password.txt"
	echo "==== initial root password: <empty>; set at first boot ===="

	# 9) 安装运行期脚本并应用状态映射
	. "$WORKING_DIR/state/state-config.sh"
	for _s in state-lib.sh state-init state-setup state-getty state-passwd state-audit; do
		_mode=755; [ "$_s" = "state-lib.sh" ] && _mode=644
		install -m $_mode "$WORKING_DIR/state/$_s" "$TEMP_CPIO_UNPACKER_DIR/usr/sbin/$_s" || exit 1
	done
	state_apply_build "$TEMP_CPIO_UNPACKER_DIR" "$WORKING_DIR/state/state.conf" || exit 1

	# 生成根基线清单（随镜像签名），供板端 state-audit 自证
	sudo find . -xdev \( -path ./var/lib -o -path ./root -o -path ./data \) -prune -o \
		-type f ! -name 'rootfs.manifest' ! -name 'rootfs.manifest.tmp' -print0 \
		| LC_ALL=C sort -z | sudo xargs -0 sha256sum > rootfs.manifest.tmp
	[ -s rootfs.manifest.tmp ] || { echo "[ro-rootfs] ASSERT FAIL: manifest empty" >&2; exit 1; }
	chmod 644 rootfs.manifest.tmp
	mv -f rootfs.manifest.tmp rootfs.manifest
	echo "[ro-rootfs] manifest: $(wc -l < rootfs.manifest) files"

	popd
	echo "prepare_readonly_rootfs end"
}

delete_temp_file()
{
    rm Hi${CHIP_PLATFORM}_ext4fs.img
    rm initrd_boot.cpio.gz
    sudo rm -rf cpio_dir/ hi${CHIP_PLATFORM}sdk/ temp_mount/
    mv tmp_cpio_dir cpio_fs
}

#main process
build_tool
packet_check
unpacket_sdk
unpacket_cpio
update_cpio
update_cpio_for_ext4
# 所有走 eMMC/GPP ext4 打包的构建类型统一应用；结构差异由函数内的能力判定拦截
prepare_readonly_rootfs
make_ext4_image
if [ "$CHIP_PLATFORM" == "3093" ]; then
    generate_cms_bin
fi
image_pack
delete_temp_file

exit 0