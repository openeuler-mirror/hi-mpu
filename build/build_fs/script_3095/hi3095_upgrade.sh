#!/bin/sh
BLK_SIZE=1024k

set -e

if [ $# -ge 1 ] && [ $1 == "debug" ];then
        VERSION='_debug'
        echo 'update debug version'
else
        VERSION=''
fi

UPDATE_FILE='rsa'

function update_temp_gpp()
{
        if [ -f "hibmc_core_sec_gpp_nv_rootfs_${UPDATE_FILE}${VERSION}.bin" ]
        then
                echo "update hibmc_core_sec_gpp_nv_rootfs_${UPDATE_FILE}${VERSION}.bin..."
                dd if=hibmc_core_sec_gpp_nv_rootfs_${UPDATE_FILE}${VERSION}.bin of=/dev/nvm_temp bs=$BLK_SIZE
        else
                echo "update hibmc_core_sec_gpp_nv_rootfs_${UPDATE_FILE}${VERSION}.bin not found. no update."
        fi
}

#get temp_gpp
sh /link_emmc_devs

#write data to temp_gpp
update_temp_gpp

if [ ! -d /sys/module/msg_mailbox_drv ]; then
	insmod /lib/modules/hi309x/msg_mailbox_drv.ko
else
    echo "msg_mailbox_drv already loaded, skip"
fi
if [ ! -d /sys/module/msg_sc_comm_drv ]; then
    insmod /lib/modules/hi309x/msg_sc_comm_drv.ko
else
    echo "msg_sc_comm_drv already loaded, skip"
fi

modprobe sha256_generic
#set update flag
/bin/coremsg updFlag 0xF
OVERLAY_SYSTEM_PATH="/data/overlay/system"
mkdir -p "$OVERLAY_SYSTEM_PATH"
echo 1 > "$OVERLAY_SYSTEM_PATH/clean_overlay.flag"

#reboot
echo "emmc update success, please reboot your board..."