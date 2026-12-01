#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import subprocess
import binascii
import hashlib
import sys
import os

def crc16_ibm3740(data: bytes):
    crc = 0xFFFF
    poly = 0x1021
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ poly) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc

def process_rsa_table(input_bin, output_txt):
    # 检查输入文件是否存在
    if not os.path.isfile(input_bin):
        print(f"错误: 输入文件 '{input_bin}' 不存在。")
        print("用法: python3 process_rsa_table.py <pubkey_table.bin> <output.txt>")
        return 1

    # 提取RSA表
    rsa_table = "rsa_table.bin"
    subprocess.run(
        [
            "dd",
            f"if={input_bin}",
            f"of={rsa_table}",
            "skip=14464",
            "bs=1",
            "count=2048"
        ],
        stderr=subprocess.DEVNULL
    )

    # 计算SHA512哈希
    with open(rsa_table, "rb") as f:
        rsa_data = f.read()
        hash_hex = hashlib.sha512(rsa_data).hexdigest()
    print(f"SHA512: {hash_hex}")

    # 生成hash512.bin文件
    with open("hash512.bin", "wb") as f:
        f.write(binascii.unhexlify(hash_hex))

    # 计算CRC-16/IBM-3740
    with open("hash512.bin", "rb") as f:
        data = f.read()
        crc = crc16_ibm3740(data)
        crc16 = f"{crc:04X}"
    print(f"CRC-16/IBM-3740: {crc16}")

    # 生成小端序的SHA512哈希
    hash_le = binascii.hexlify(binascii.unhexlify(hash_hex)[::-1]).decode().upper()
    print(f"SHA512 小端序: {hash_le}")

    # 生成输出文件
    with open(output_txt, "w") as f:
        f.write(f"[4]\n")
        f.write(f"rotpk:\n[{hash_le}]\n")
        f.write(f"rotpk_crc:\n[{crc16}]\n")
        f.write("subkey_category:\n[95]\n")
        f.write("ns_forbid:\n[5a5a5a5a]\n")

    # 删除临时文件
    os.remove(rsa_table)
    os.remove("hash512.bin")

    print(f"已生成: {output_txt}")
    return 0

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("用法: python3 process_rsa_table.py <pubkey_table.bin> <output.txt>")
        sys.exit(1)
    input_bin = sys.argv[1]
    output_txt = sys.argv[2]
    process_rsa_table(input_bin, output_txt)
