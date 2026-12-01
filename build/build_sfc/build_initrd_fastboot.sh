#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..
INITRD_PATH=$(pwd)/initrd
INITRD_FASTBOOT_PATH=$(pwd)/initrd_fastboot
DOCKER_FILE_DIR=$PROJECT_PATH/custom/open_euler
OUTPUTDIR=$PROJECT_PATH/build/build_sfc/sfc_output

if [ ! -d "sfc_output" ] ; then
    echo "please run build_sfc.sh first!"
fi

if [ ! -d "$INITRD_FASTBOOT_PATH" ];
then
    echo "make initrd_fastboot directory"
    mkdir initrd_fastboot
fi
sudo rm -rf initrd_fastboot/*
cp $OUTPUTDIR/initrd_boot.cpio.gz ./
cd initrd_fastboot
zcat ../initrd_boot.cpio.gz | cpio -dim
cd $INITRD_FASTBOOT_PATH/../
#对initrd进行裁剪
function copy_ko()
{
    mkdir -p $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
    sudo rm -rf $INITRD_FASTBOOT_PATH/lib/modules/hi309x/*
    sudo cp $OUTPUTDIR/ko/ksecurec.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
    sudo cp $OUTPUTDIR/ko/log_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
    sudo cp $OUTPUTDIR/ko/comm_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
	sudo cp $OUTPUTDIR/ko/io_config_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x
    sudo cp $OUTPUTDIR/ko/mdio_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
    sudo cp $OUTPUTDIR/ko/gmac_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/
    sudo cp $OUTPUTDIR/ko/devmem_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x/

	if [ "$CHIP_PLATFORM" == "3095" ]; then
        cp $OUTPUTDIR/ko/serdes_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x
        cp $OUTPUTDIR/ko/scene_mgmt_drv.ko $INITRD_FASTBOOT_PATH/lib/modules/hi309x
    fi
    sudo chmod 777 $INITRD_FASTBOOT_PATH/lib/modules/hi309x/*
}

function change_lib()
{
    sudo rm -r $INITRD_FASTBOOT_PATH/lib/modules/*
}

function change_bin()
{
    sudo rm $INITRD_FASTBOOT_PATH/bin/watch.procps
    sudo rm $INITRD_FASTBOOT_PATH/bin/*.coreutils
    cp $INITRD_PATH/usr/bin/scp.openssh $INITRD_FASTBOOT_PATH/bin/
    cd $INITRD_FASTBOOT_PATH/bin/
    ln -s scp.openssh scp
    cd ../../
}

function change_etc()
{
    sudo cp $INITRD_FASTBOOT_PATH/../init/hi3095_init_fastboot.sh $INITRD_FASTBOOT_PATH/hi3095_init.sh

    sudo rm $INITRD_FASTBOOT_PATH/etc/rcS.d/S99run-postinsts
    pushd $INITRD_FASTBOOT_PATH

    grep "hi3093" -rli ./etc/hostname | xargs -r sed -i "s/hi3093/hi3095/g"
    #删除rcS脚本的执行
    sed -i '/rcS/d' ./etc/inittab

    sed -i '/start-stop-daemon.*sshd/s/$/ \&/' $INITRD_FASTBOOT_PATH/etc/init.d/sshd

    popd
}

function change_lib64()
{
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libblkid.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libext2fs.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libfdisk.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libmount.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libncurses.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libncursesw.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libselinux.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libsepol.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libusb-1.0.so*
    sudo rm -f $INITRD_FASTBOOT_PATH/lib64/libsmartcols*
}

function change_sbin()
{
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/e2fsck
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/fsck.ext*
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/ip.iproute2
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/ldconfig
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/load_policy
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/semodule
    sudo rm -f $INITRD_FASTBOOT_PATH/sbin/sestatus
}

function change_usr_bin()
{
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/bin/*
    cp -a $INITRD_PATH/usr/bin/ssh* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/find* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/unzip* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/du* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/xargs* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/dirname* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/readlink* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/awk* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/uniq* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/cut* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/sort* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/wc* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/id* $INITRD_FASTBOOT_PATH/usr/bin/
    cp -a $INITRD_PATH/usr/bin/tr* $INITRD_FASTBOOT_PATH/usr/bin/
    cd $INITRD_FASTBOOT_PATH/usr/bin/
    cd $INITRD_FASTBOOT_PATH/../
}

function change_usr_lib()
{
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/lib/*
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/libexec/bluetooth*
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/libexec/mc*
}

function change_usr_lib64()
{
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/lib64/*
    cp -a $INITRD_PATH/usr/lib64/libpwquality* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/libtirpc.so* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/libcrypto.so* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/libpcre* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/liblzma* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/libattr* $INITRD_FASTBOOT_PATH/usr/lib64/
    cp -a $INITRD_PATH/usr/lib64/libacl.so* $INITRD_FASTBOOT_PATH/usr/lib64/
}

function change_usr_sbin()
{
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/sbin/*
    cp $INITRD_PATH/usr/sbin/sshd $INITRD_FASTBOOT_PATH/usr/sbin/
}

function change_usr_share()
{
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/gdb
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/hwdata
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/info
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/lxc
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/man
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/misc
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/screen
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/tabset
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/terminfo
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/udhcpc
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/zoneinfo
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/pki
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/fonts
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/X11
    sudo rm -rf $INITRD_FASTBOOT_PATH/usr/share/mc
}

change_lib
change_bin
change_etc
change_lib64
change_sbin
change_usr_bin
change_usr_lib
change_usr_lib64
change_usr_sbin
change_usr_share
copy_ko


cd $INITRD_FASTBOOT_PATH
find . | cpio -H newc -o | gzip -c > ../zfgemb.initrd
cd ..
ls -lh zfgemb.initrd
mv zfgemb.initrd initrd_boot_fastboot.cpio.gz
mv initrd_boot_fastboot.cpio.gz $INITRD_FASTBOOT_PATH/../sfc_output/
echo "initrd_fastboot make done"