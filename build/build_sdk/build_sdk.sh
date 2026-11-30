#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.
current_path=$(pwd)
set -e
CHIP_PLATFORM=$1
SYS_TYPE=$2
BUILD_FLAG=$3

if [[ "$CHIP_PLATFORM" != "3095" ]]; then
    echo "Error: This version only supports the Hi3095 chip platform!"
    exit 1
fi

./build_securec.sh
./build.sh ${CHIP_PLATFORM} ${SYS_TYPE} ${BUILD_FLAG}
./packet.sh
./clean_sdk.sh
