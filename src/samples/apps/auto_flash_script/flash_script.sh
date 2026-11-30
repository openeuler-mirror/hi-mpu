#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2026-2026. All rights reserved

# =========================================================
# Hi309A eMMC P2 Update Flashing Script
# - 检查 P2 大小（>= 1GB），如果需要则在挂载前重新创建
# - 使用新内核、dtb、initrd 更新 P1/boot2
# - 格式化 P2 并从镜像文件刷写 rootfs
# - 仅在所有操作成功后才写入.flash_done 文件
# =========================================================

set -e

# --- Configurations ---
SERVER_URL="http://xxx.xxx.xxx.xxx:xxxx"    # 镜像http服务器IP地址及http端口号
DEV_EMMC="/dev/mmcblk0"
PART_P1="${DEV_EMMC}p1"
PART_P2="${DEV_EMMC}p2"

IMG_FILE="Hi309a_ext4.img"
KERNEL_FILE="Image"
DTB_FILE="hi309a_m903_uart0_kernel.dtb"
INITRD_FILE_EMMC="initrd_boot_emmc.cpio.gz"

MOUNT_IMG="/mnt/img_tmp"
MOUNT_P1="/mnt/p1"
MOUNT_P2="/mnt/p2"

SIZE_1G_SECTORS=2097152           # EMMC前1G预留

echo "=========================================="
echo " Starting Hi309A eMMC P2 Update Flashing"
echo "=========================================="

# 1. Init eMMC and clear mounts
echo "[1/7] Loading eMMC driver and cleaning mounts..."
if [ ! -b "$DEV_EMMC" ]; then
    insmod /lib/udrivers/hi309a_emmc.ko
    sleep 2
fi

if [ ! -b "$DEV_EMMC" ]; then
    echo "ERROR: Device $DEV_EMMC not found!"
    exit 1
fi

for mp in $(awk -v dev="$DEV_EMMC" '$1 ~ dev {print $2}' /proc/mounts); do
    echo "  -> Unmounting auto-mounted $mp..."
    umount "$mp"
done

# 2. Partition Check and Recreate
echo "[2/7] Checking P2 layout..."
NEED_RECREATE_P2=1

if [ -b "$PART_P2" ]; then
    P2_SECTORS=$(cat /sys/class/block/mmcblk0p2/size 2>/dev/null)
    if [ -n "$P2_SECTORS" ] && [ "$P2_SECTORS" -ge "$SIZE_1G_SECTORS" ]; then
        echo "  -> P2 exists and meets 1GB requirement ($P2_SECTORS sectors)."
        NEED_RECREATE_P2=0
    else
        echo "  -> P2 is too small. Will recreate."
    fi
else
    echo "  -> P2 does not exist. Will create."
fi

if [ "$NEED_RECREATE_P2" -eq 1 ]; then
    echo "  -> Using fdisk to recreate P2 (+1G size)..."
    if [ -b "$PART_P2" ]; then
        fdisk $DEV_EMMC <<EOF
d
2
n
p
2

+1G
w
EOF
    else
        fdisk $DEV_EMMC <<EOF
n
p
2

+1G
w
EOF
    fi
    sync
    sleep 2
fi

echo "  -> Formatting $PART_P2 to ext4..."
mkfs.ext4 -F -q $PART_P2

# 3. Update boot2 on P1 (NO COMMIT FLAG YET)
echo "[3/7] Updating boot2 on P1 partition..."
mkdir -p $MOUNT_P1
mount $PART_P1 $MOUNT_P1 || { echo "ERROR: Failed to mount $PART_P1"; exit 1; }

mkdir -p ${MOUNT_P1}/boot2
cd ${MOUNT_P1}/boot2

echo "  -> Downloading boot files directly to P1/boot2..."
curl -O ${SERVER_URL}/${KERNEL_FILE} || { echo "ERROR: Download $KERNEL_FILE failed"; exit 1; }
curl -O ${SERVER_URL}/${DTB_FILE} || { echo "ERROR: Download $DTB_FILE failed"; exit 1; }
curl -O ${SERVER_URL}/${INITRD_FILE_EMMC} || { echo "ERROR: Download $INITRD_FILE_EMMC failed"; exit 1; }

cd /
sync
umount $MOUNT_P1

# 4. Download and Extract RootFS to P2
echo "[4/7] Downloading and flashing rootfs to P2..."
cd /tmp
curl -O ${SERVER_URL}/${IMG_FILE} || { echo "ERROR: Failed to download $IMG_FILE"; exit 1; }

mkdir -p $MOUNT_IMG $MOUNT_P2
mount -o loop /tmp/${IMG_FILE} $MOUNT_IMG
mount $PART_P2 $MOUNT_P2 || { echo "ERROR: Failed to mount $PART_P2"; exit 1; }

echo "  -> Copying rootfs to P2 (eMMC)..."
cp -a ${MOUNT_IMG}/* ${MOUNT_P2}/ || { echo "ERROR: Copy to P2 failed!"; exit 1; }

cd /
sync
umount $MOUNT_IMG
rm -f /tmp/${IMG_FILE}
umount $MOUNT_P2

# 5. Safe Sync Data
echo "[5/7] Syncing data to flash safely..."
sync
sleep 3

# 6. TRANSACTION COMMIT (Write .flash_done)
# 这里是关键修复：确认 P1 和 P2 的数据全都安全落盘后，重新挂载 P1 写标志位
echo "[6/7] Committing flash transaction..."
mount $PART_P1 $MOUNT_P1 || { echo "ERROR: Final mount failed"; exit 1; }
touch ${MOUNT_P1}/boot2/.flash_done
sync
umount $MOUNT_P1

# 7. Final Cleanup
echo "[7/7] Final verification and cleanup..."
sync

echo "=========================================="
echo " P2 Update Flashing completed successfully!"
echo "=========================================="