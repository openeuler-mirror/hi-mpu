#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os
import struct
import argparse
from cryptography import x509
from cryptography.hazmat.backends import default_backend

def process_root_certificate(cert_path):
    # 删除旧文件，创建空文件
    output_file = "host_rsa_rtpubk_4096_C.bin"
    if os.path.exists(output_file):
        os.remove(output_file)
    with open(output_file, "wb") as f:
        pass

    # 读取证书文件，提取参数
    with open(cert_path, "rb") as f:
        der_data = f.read()

    cert = x509.load_der_x509_certificate(der_data, backend=default_backend())
    public_key = cert.public_key()

    public_numbers = public_key.public_numbers()
    n = public_numbers.n  # 模数（M）
    e = public_numbers.e  # 指数（E）

    # 存储E值为512字节（大端，前面补零）
    e_bytes = e.to_bytes((e.bit_length() + 7) // 8, byteorder='big')
    E_bin = e_bytes.rjust(512, b'\x00')

    with open("E.bin", "wb") as f:
        f.write(E_bin)

    # 存储M值
    n_bytes = n.to_bytes((n.bit_length() + 7) // 8, byteorder='big')
    with open("M.bin", "wb") as f:
        f.write(n_bytes)

    # 构建目标二进制文件
    with open(output_file, "ab") as f:
        f.write(struct.pack('<I', 0))
        f.write(struct.pack('<I', 0x400))
        with open("M.bin", "rb") as m_file:
            f.write(m_file.read())
        with open("E.bin", "rb") as e_file:
            f.write(e_file.read())

    print("根证书 {} 已生成".format(output_file))

    # 删除临时文件
    if os.path.exists("M.bin"):
        os.remove("M.bin")
    if os.path.exists("E.bin"):
        os.remove("E.bin")

# 读取参数（如脚本运行参数）
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="证书处理工具")
    parser.add_argument("--root-certfile", default="rootca.der",
                       help="输入证书文件路径（DER格式）")
    args = parser.parse_args()
    process_root_certificate(args.root_certfile)