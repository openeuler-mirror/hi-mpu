#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved
set -e

PWD=$(pwd)
ROOT_DIR=${PWD}/../..
HI309X_DIR=${HOME}/hi309x_tool
TOOLCHAIN_DIR=${HI309X_DIR}/toolchain
CMAKE_TOOLCHAIN_DIR=${HI309X_DIR}/cmake_toolchain
GCC_TOOLCHAIN_DIR=${HI309X_DIR}/uniproton_arm_toolchain
LLVM_TOOLCHAIN_DIR=${HI309X_DIR}/uniproton_riscv_toolchain

install_toolchain()
{
    if [ ! -d "$TOOLCHAIN_DIR" ]; then
        mkdir -p $TOOLCHAIN_DIR
    fi

    echo "install_toolchain begin"
    # 1 check $TOOLCHAIN_DIR/sysroots is exist
    if [ -d "$TOOLCHAIN_DIR"/sysroots ]; then
        echo "$TOOLCHAIN_DIR/sysroots is exist"
    fi

    # 2 check -toolchain-22.03.sh is exist?
    pushd "${TOOLCHAIN_DIR}"
    if [ ! -e "$TOOLCHAIN_DIR"/openeuler-glibc-x86_64-openeuler-image-aarch64-qemu-aarch64-toolchain-24.03-LTS.sh ]; then
        wget --no-check-certificate https://mirror.truenetwork.ru/openeuler/openEuler-24.03-LTS/embedded_img/aarch64/qemu-aarch64/openeuler-glibc-x86_64-openeuler-image-aarch64-qemu-aarch64-toolchain-24.03-LTS.sh
        sh openeuler-glibc-x86_64-openeuler-image-aarch64-qemu-aarch64-toolchain-24.03-LTS.sh -d ${TOOLCHAIN_DIR} -y
    fi
    popd

    source ${TOOLCHAIN_DIR}/environment-setup-aarch64-openeuler-linux

    echo "install_toolchain end"
}

install_cmake_for_uniproton()
{
    if [ ! -d "$CMAKE_TOOLCHAIN_DIR" ]; then
        mkdir -p $CMAKE_TOOLCHAIN_DIR
    fi

    echo "install_cmake_for_uniproton begin"

    # cmake-3.20.5下载
    if [ ! -e "${CMAKE_TOOLCHAIN_DIR}/cmake-3.20.5/bin/cmake" ]; then
        echo "######################### get toolchains for cmake and gcc #########################"
        cd ${CMAKE_TOOLCHAIN_DIR}
        if [ ! -e "${CMAKE_TOOLCHAIN_DIR}/cmake-3.20.5-linux-x86_64.tar.gz" ]; then
            wget https://github.com/Kitware/CMake/releases/download/v3.20.5/cmake-3.20.5-linux-x86_64.tar.gz --no-check-certificate
        fi
        tar -zxvf cmake-3.20.5-linux-x86_64.tar.gz
        mv cmake-3.20.5-linux-x86_64 cmake-3.20.5
    fi
    echo "install_cmake_for_uniproton end"
}

install_toolchain_for_hi3095a_uniproton()
{
    if [ ! -d "$GCC_TOOLCHAIN_DIR" ]; then
        mkdir -p $GCC_TOOLCHAIN_DIR
    fi

    echo "install_gcc_for_uniproton begin"

    if [ ! -e "${GCC_TOOLCHAIN_DIR}/gcc-arm-10.3-2021.07-x86_64-aarch64-none-elf/bin/aarch64-none-elf-gcc" ]; then
        cd ${GCC_TOOLCHAIN_DIR}
        if [ ! -e "${GCC_TOOLCHAIN_DIR}/gcc-arm-10.3-2021.07-x86_64-aarch64-none-elf.tar.xz" ]; then
            wget https://developer.arm.com/-/media/Files/downloads/gnu-a/10.3-2021.07/binrel/gcc-arm-10.3-2021.07-x86_64-aarch64-none-elf.tar.xz  --no-check-certificate
        fi
        tar -xvf gcc-arm-10.3-2021.07-x86_64-aarch64-none-elf.tar.xz
    fi
    echo "install_gcc_for_uniproton end"
}

install_toolchain
install_cmake_for_uniproton
install_toolchain_for_hi3095a_uniproton
