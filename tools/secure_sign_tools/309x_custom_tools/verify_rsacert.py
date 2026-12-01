#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import argparse
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import padding, rsa
from cryptography.hazmat.backends import default_backend
import sys

def verify_certificate(rotpuk, rsacert):
    try:
        # 1. 解析根公钥
        with open(rotpuk, "rb") as f:
            f.seek(8)
            m_bytes = f.read(512)  # 提取前512字节作为M
            e_bytes = f.read(512)
        e_int = 0x10001  # 固定E值
        m_int = int.from_bytes(m_bytes, byteorder='big')

        # 构建RSA公钥对象
        public_key = rsa.RSAPublicNumbers(e_int, m_int).public_key(default_backend())

        # 2. 解析二级证书
        with open(rsacert, "rb") as f:
            M_data = f.read(536)
            E_data = f.read(512)
            raw_data = M_data + E_data
            signature = f.read(512)  # 后512字节为签名

        # 3. 签名验证
        public_key.verify(
            signature,
            raw_data,
            padding.PSS(
                mgf=padding.MGF1(hashes.SHA256()),
                salt_length=32
            ),
            hashes.SHA256()
        )
        print("验证通过")
    except Exception as e:
        print(f"验证失败: {str(e)}")

# 读取参数（如脚本运行参数）
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="证书处理工具")
    parser.add_argument("--rotpuk", default="host_rsa_rtpubk_4096_C.bin",
                       help="输入根公钥路径（DER格式）")
    parser.add_argument("--rsacert", default="rsacert.cer",
                       help="输入自制二级证书路径（DER格式）")
    args = parser.parse_args()
    verify_certificate(args.rotpuk, args.rsacert)
