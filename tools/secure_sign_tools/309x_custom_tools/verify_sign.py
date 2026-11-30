#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os
import argparse
import subprocess
from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import padding
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.backends import default_backend

def create_test_file(filename):
    """创建测试文件"""
    with open(filename, 'w') as f:
        f.write("This is a test message for RSA-PSS signature verification.\n")
        f.write("Current date: 2025-05-26\n")

def extract_rsa_params(cert_file):
    """从证书提取M值和E值"""
    with open(cert_file, 'rb') as f:
        data = f.read()
        M = int.from_bytes(data[24:536], 'big')  # 24-535字节
        E = int.from_bytes(data[536:1048], 'big') # 536-1027字节
    return M, E

def verify_signature(public_numbers, message_file, signature_file):
    """验证签名"""
    from cryptography.hazmat.primitives.asymmetric import rsa
    public_key = rsa.RSAPublicNumbers(public_numbers[1], public_numbers[0]).public_key(default_backend())

    with open(message_file, 'rb') as f:
        message = f.read()
    with open(signature_file, 'rb') as f:
        signature = f.read()

    try:
        public_key.verify(
            signature,
            message,
            padding.PSS(
                mgf=padding.MGF1(hashes.SHA256()),
                salt_length=32
            ),
            hashes.SHA256()
        )
        return True
    except Exception:
        return False

def main():
    parser = argparse.ArgumentParser(description="证书处理工具")
    parser.add_argument("--cert-file", default="rsacert.cer",
                       help="输入对应二级证书")
    parser.add_argument("--test-file", default="sign_test.txt",
                       help="输入对应二级证书")
    parser.add_argument("--sign-file", default="sign_file",
                       help="输入对应二级证书")
    args = parser.parse_args()

    test_file = args.test_file
    sig_file = args.sign_file

    # 3. 提取参数并验证
    M, E = extract_rsa_params(args.cert_file)
    if verify_signature((M, E), test_file, sig_file):
        print("验证通过")
    else:
        print("验证失败")

    # 清理临时文件
    # for f in [test_file, sig_file]:
    #     if os.path.exists(f):
    #         os.remove(f)

if __name__ == "__main__":
    main()