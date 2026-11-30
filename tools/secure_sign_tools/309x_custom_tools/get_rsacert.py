#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os
import argparse
import subprocess
from cryptography import x509
from cryptography.hazmat.backends import default_backend

def main():
    # 清理临时文件
    if os.path.exists("temp_rsacert.cer"):
        os.remove("temp_rsacert.cer")
    if os.path.exists("signature.der"):
        os.remove("signature.der")

    # 参数解析
    parser = argparse.ArgumentParser(description="证书处理工具")
    parser.add_argument("--certfile", default="signcert.der",
                       help="输入二级证书文件路径（DER格式）")
    parser.add_argument("--root-private-key", default="rootca_pri.pem",
                       help="签名根私钥路径（默认：rootca_pri.pem）")
    args = parser.parse_args()

    # 证书处理
    with open(args.certfile, "rb") as f:
        der_data = f.read()

    cert = x509.load_der_x509_certificate(der_data, default_backend())

    # 提取公钥参数
    pub_numbers = cert.public_key().public_numbers()
    M = pub_numbers.n
    E = pub_numbers.e

    # 生成临时证书文件
    with open("temp_rsacert.cer", "wb") as dst:
        header = (
            b'\x01\x00\x00\x00' +
            (0x08010000).to_bytes(4, 'little') +
            (0x95).to_bytes(4, 'little') +
            (0x0).to_bytes(4, 'little') +
            (0x200).to_bytes(4, 'little') * 2
        )
        dst.write(header)
        dst.write(M.to_bytes((M.bit_length() + 7) // 8, 'big'))
        dst.write((b'\x00' * (512 - 3)) + E.to_bytes(3, 'big'))

    # OpenSSL签名
    try:
        subprocess.run([
            "openssl", "dgst", "-sha256",
            "-sigopt", "rsa_padding_mode:pss",
            "-sigopt", "rsa_pss_saltlen:32",
            "-sign", args.root_private_key,
            "-out", "signature.der",
            "-binary", "temp_rsacert.cer"
        ], check=True)
    except subprocess.CalledProcessError as e:
        print(f"签名失败: {e}")
        return 1

    # 打包证书和签名
    with open("rsacert.cer", "wb") as out:
        with open("temp_rsacert.cer", "rb") as orig:
            out.write(orig.read())
        with open("signature.der", "rb") as sig:
            out.write(sig.read())

    # 清理临时文件
    for f in ["temp_rsacert.cer", "signature.der"]:
        if os.path.exists(f):
            os.remove(f)

    print("处理完成：")
    print(f"- 已生成签名证书: rsacert.cer")
    print(f"- 证书大小: {os.path.getsize('rsacert.cer')} 字节")

if __name__ == "__main__":
    main()
