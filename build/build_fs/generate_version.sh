#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2026-2026. All rights reserved.

set -e

# 根文件系统目标目录
ROOTFS_DIR="$1"

# 检查路径是否有效
if [ -z "$ROOTFS_DIR" ] || [ ! -d "$ROOTFS_DIR" ]; then
    echo "错误：必须提供有效的根文件系统目录"
    exit 1
fi

# 定义SDK版本信息
SDK_VERSION="HiSolarA2RT V100R002C00SPC002B060"
BUILD_DATE=$(date "+%F %T")
GIT_COMMIT=$(git rev-parse --short HEAD 2>/dev/null || echo "unknown")

# 创建版本信息文件
sudo mkdir -p ${ROOTFS_DIR}/etc
sudo cat > ${ROOTFS_DIR}/etc/sdk-version << EOF
# 开发包版本信息
SDK_VERSION=${SDK_VERSION}
BUILD_DATE=${BUILD_DATE}
GIT_COMMIT=${GIT_COMMIT}
EOF

# 同时添加到os-release文件以保持兼容性
if [ -f ${ROOTFS_DIR}/etc/os-release ]; then
    # 备份原文件
    sudo cp ${ROOTFS_DIR}/etc/os-release ${ROOTFS_DIR}/etc/os-release.orig
    # 添加SDK信息
    sudo grep -q "SDK_VERSION" ${ROOTFS_DIR}/etc/os-release || echo "SDK_VERSION=${SDK_VERSION}" >> ${ROOTFS_DIR}/etc/os-release
else
    # 创建基本的os-release文件
    sudo cat > ${ROOTFS_DIR}/etc/os-release << EOF_O
NAME="Custom Linux"
ID=custom
SDK_VERSION=${SDK_VERSION}
EOF_O
fi

# 创建版本查看工具
sudo mkdir -p ${ROOTFS_DIR}/usr/bin
sudo cat > ${ROOTFS_DIR}/usr/bin/sdk-version << 'EOF'
#!/bin/sh
echo "SDK Version Information:"
echo "========================="
if [ -f /etc/sdk-version ]; then
    cat /etc/sdk-version
else
    echo "Warning: SDK version file not found!"
    if [ -f /etc/os-release ]; then
        echo "Checking /etc/os-release..."
        grep -E "(SDK_|VERSION)" /etc/os-release
    fi
fi
EOF

# 设置执行权限
sudo chmod +x ${ROOTFS_DIR}/usr/bin/sdk-version

echo "SDK version information has been embedded into the filesystem"