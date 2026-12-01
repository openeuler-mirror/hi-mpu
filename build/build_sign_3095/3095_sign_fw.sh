#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e
WORKING_DIR=$(pwd)
PROJECT_PATH=$WORKING_DIR/../..
OUTPUT=$PROJECT_PATH/build/output
BUILD_SIGN_PATH=$PROJECT_PATH/build/build_sign_3095
CUSTOM_TOOLS_PATH=$PROJECT_PATH/tools/secure_sign_tools/309x_custom_tools
RSA_STANDARD_TOOLS_PATH=$PROJECT_PATH/tools/secure_sign_tools/rsa_standard_tools
SIGN_FW_PATH=$PROJECT_PATH/build/build_sign_3095/3095_chip/sign_fw
HIBOOT_PATH=$PROJECT_PATH/build/build_sign_3095/3095_chip/sign_hiboot
EXT4FS_PATH=$PROJECT_PATH/build/build_sign_3095/3095_chip/sign_ext4fs
SECUREC_M3_PATH=$PROJECT_PATH/platform/securec_m3
SECUREC_FIRMWARE_PATH=$PROJECT_PATH/platform/firmware
SFC_PACKET_DIR=$WORKING_DIR/bmc/sfc_packet
EMMC_PACKET_DIR=$WORKING_DIR/bmc/emmc_packet
SIGN_TYPE="$1"

if [ "$1" != "sfc" ] && [ "$1" != "emmc" ]; then
    echo "error: invalid type!"
    echo "usage: $0 <sfc|emmc>"
    exit 1
fi

if [ "$SIGN_TYPE" == "sfc" ]; then
	FS_IMG="hibmc_coresvc_ext4_ramfs.img"
    FS_IMG_G2_CMS="hibmc_coresvc_ext4_ramfs.img.g2.cms"
    EXT4_IMG=${OUTPUT}/$FS_IMG
elif [ "$SIGN_TYPE" == "emmc" ]; then
	FS_IMG="hibmc_coresec_ext4_nvfs.img"
    FS_IMG_G2_CMS="hibmc_coresec_ext4_nvfs.img.g2.cms"
    EXT4_IMG=${OUTPUT}/$FS_IMG
else
    echo "invalid type"
    exit 1
fi

export SIGN_TYPE
export BOOT_TYPE=uboot

check_file_sign=("$FS_IMG_G2_CMS" "host_rsa_rtpubk_4096_C.bin" "guest_rsa_rtpubk_4096_C.bin" "host_cms_root_cert_g2.bin" \
                "guest_cms_root_cert_g2.bin" "rsacert.cer" "signcert_pri.pem" "crldata_g2.crl")
check_file_external=("external_fw2_debug.tar.gz" "external_fw2.tar.gz" "external_hiboot_debug.tar.gz" "external_hiboot.tar.gz")
check_file_fw=("ddrphy_fw.bin" "hilink_fw.bin")
check_file_img_g2=("$FS_IMG" "$FS_IMG_G2_CMS")
check_file_verify=("verify_sign.py")

function file_check()
{
	local files=("$@")
    for file in "${files[@]}"; do
        if [ ! -f "$file" ]; then
            echo "文件 $file 不存在。"
            exit 1
        fi
    done
}

function cleanup()
{
    set +e
    cd $BUILD_SIGN_PATH
    for file in "${check_file_sign[@]}"; do
        rm -f "$file"
    done

    cd $SIGN_FW_PATH
    ls | grep -v -E 'cfg|build_sign_scfw.sh|generate_extend_section.sh' | xargs rm -rf

    cd $EXT4FS_PATH
    ls | grep -v -E 'cfg|build_sign_ext4fs.sh' | xargs rm -rf

    cd $HIBOOT_PATH
    ls | grep -v -E 'cfg|build_sign_hiboot.sh' | xargs rm -rf

    cd $OUTPUT
    for file in "${check_file_external[@]}"; do
        rm -f "$file"
    done
    set -e
}

trap cleanup EXIT INT TERM

uboot_console_config() {
    local mode=$1
    local cfg="$PROJECT_PATH/open_source/u-boot/u-boot2407/configs/hi3095_secboot_defconfig"

    if [ ! -f "$cfg" ]; then
        echo "Config file not found: $cfg"
        exit 1
    fi

    sed -i '/CONFIG_CONSOLE_HI309x/d' "$cfg"

    if [ "$mode" = "debug" ]; then
        echo "[DEBUG] Enable CONFIG_CONSOLE_HI309x"
        echo 'CONFIG_CONSOLE_HI309x=y' >> "$cfg"

    elif [ "$mode" = "release" ]; then
        echo "[RELEASE] Disable CONFIG_CONSOLE_HI309x"
        echo '# CONFIG_CONSOLE_HI309x is not set' >> "$cfg"

    else
        echo "Usage: $0 [debug|release]"
        exit 1
    fi
}

prepare_sign_file()
{
    python3 generate_rootfs_param.py
    python3 generate_padding.py
    pushd $CUSTOM_TOOLS_PATH
    cp host_rsa_rtpubk_4096_C.bin guest_rsa_rtpubk_4096_C.bin host_cms_root_cert_g2.bin guest_cms_root_cert_g2.bin rsacert.cer $BUILD_SIGN_PATH
    popd

    pushd $RSA_STANDARD_TOOLS_PATH
    cp signcert_pri.pem crldata_g2.crl $BUILD_SIGN_PATH
    cp crldata_g2.crl $BUILD_SIGN_PATH
    popd

    pushd $SIGN_FW_PATH
    chmod +x generate_extend_section.sh
    ./generate_extend_section.sh
    popd

    if [ "$BOOT_TYPE" == "uboot" ]; then
        # prepare
        pushd $PROJECT_PATH/build
        source build_prepare.sh
        source build_exports
        source /${HOME}/hi309x_tool/toolchain/environment-setup-aarch64-openeuler-linux
        popd

        # prepare uboot/hiboot
        pushd $PROJECT_PATH/build/build_uboot
        chmod +x build_uboot.sh
        uboot_console_config release
        ./build_uboot.sh secboot
        popd

        pushd $SECUREC_M3_PATH
        mv ${OUTPUT}/hiboot.bin ./
        tar -cvzf external_uboot.tar.gz hiboot.bin
        popd

        # prepare uboot/hiboot
        pushd $PROJECT_PATH/build/build_uboot
        uboot_console_config debug
        ./build_uboot.sh secboot
        popd

        pushd $SECUREC_M3_PATH
        mv ${OUTPUT}/hiboot.bin ./
        tar -cvzf external_uboot_debug.tar.gz hiboot.bin
        popd
    fi

    pushd $OUTPUT
    cp $FS_IMG_G2_CMS $BUILD_SIGN_PATH
    cp $SECUREC_M3_PATH/* ./
    file_check "${check_file_external[@]}"
    file_check "${check_file_img_g2[@]}"
    tar -xzf external_fw2.tar.gz > /dev/null
    cp ./index/index.log ./index/log_index.bin
    cp ./index/log_index.bin $SIGN_FW_PATH
    popd
}

sign_fw()
{
    pushd $SIGN_FW_PATH
    file_check "${check_file_fw[@]}"
    chmod +x build_sign_scfw.sh
    ./build_sign_scfw.sh release_fw sign
    ./build_sign_scfw.sh debug_fw sign
    popd

    pushd $HIBOOT_PATH
    chmod +x build_sign_hiboot.sh
    ./build_sign_hiboot.sh release_fw sign
    ./build_sign_hiboot.sh debug_fw sign
    popd

    pushd $EXT4FS_PATH
    chmod +x build_sign_ext4fs.sh
    ./build_sign_ext4fs.sh
    popd
}

check_sign_fw()
{
    pushd $SIGN_FW_PATH
    cp ${CUSTOM_TOOLS_PATH}/verify_sign.py ./
    cp ${CUSTOM_TOOLS_PATH}/rsacert.cer ./

    python3 verify_sign.py --test-file l0fw_hash_sign.bin.bac --sign-file l0fw_hash_sign.bin.rsa.bac
    python3 verify_sign.py --test-file l1fw_hash_sign.bin.bac --sign-file l1fw_hash_sign.bin.rsa.bac
    python3 verify_sign.py --test-file bsbc_rsa_img_desc.bin.bac --sign-file bsbc_rsa_img_desc.bin.rsa.bac
    popd
}

function process_rsa_table() {
    local input_bin="$1"
    local output_txt="$2"

    if [[ ! -f "$input_bin" ]]; then
        echo "错误: 输入文件 '$input_bin' 不存在。"
        echo "用法: $0 <pubkey_table.bin> <output.txt>"
        return 1
    fi

    chmod +x process_rsa_table.py
    # 调用独立的 Python 脚本处理 RSA 表
    python3 process_rsa_table.py "$input_bin" "$output_txt"
}

efuse_ready()
{
    pushd ${BUILD_SIGN_PATH}/bmc
    mkdir -p img signed/fw2 signed/hiboot signed/img
    cp ${OUTPUT}/fw2/l0fw_rsa_debug.bin ${BUILD_SIGN_PATH}
    popd

    if [ "$SIGN_TYPE" == "sfc" ]; then
        [ -n "$SFC_PACKET_DIR" ] && rm -rf $SFC_PACKET_DIR
        mkdir -p $SFC_PACKET_DIR
	    process_rsa_table l0fw_rsa_debug.bin ${BUILD_SIGN_PATH}/bmc/sfc_packet/efuse.txt
    else
        [ -n "$EMMC_PACKET_DIR" ] && rm -rf $EMMC_PACKET_DIR
        mkdir -p $EMMC_PACKET_DIR
	    process_rsa_table l0fw_rsa_debug.bin ${BUILD_SIGN_PATH}/bmc/emmc_packet/efuse.txt
    fi
}

prepare_sign_file
sign_fw
check_sign_fw
efuse_ready