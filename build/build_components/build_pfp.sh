#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

CUR_DIR=$(pwd)
ROOT_DIR=${CUR_DIR}/../../
OUTPUT_DIR=${CUR_DIR}/output/pfp
PFP_COMPONENT_DIR=${ROOT_DIR}/src/non_real_time/components/pfp

set -e
 
# 创建日志函数
log() {
    echo "[$(date +'%Y-%m-%d %H:%M:%S')] $*"
}
 
# build
log "Building project..."
pushd ${ROOT_DIR}/build
source build_exports
source build_prepare.sh
popd
 
# 处理输出目录
log "Preparing output directory..."
if [ -d "${OUTPUT_DIR}" ]; then
    log "Output directory exists, removing it..."
    rm -rf "${OUTPUT_DIR}"
fi
 
log "Creating output directory..."
mkdir -p "${OUTPUT_DIR}"
 
log "Building PFP component..."
pushd ${PFP_COMPONENT_DIR}
if [ "${BOARD_TYPE}" == "hi3095v" ]; then
    make
else
    make BOARD_COMPILE_TYPE=HI3095A
fi
 
log "Copying build output..."
# 检查源目录是否存在
if [ -d "output" ]; then
    # 检查源目录是否为空
    if [ "$(ls -A output)" ]; then
        cp -r output/* "${OUTPUT_DIR}"/
        log "Build output copied successfully to ${OUTPUT_DIR}"
    else
        log "Warning: output directory is empty"
    fi
else
    log "Error: output directory not found in ${PFP_COMPONENT_DIR}"
    exit 1
fi
 
log "Cleaning up..."
make distclean
popd
 
log "Build completed successfully!"