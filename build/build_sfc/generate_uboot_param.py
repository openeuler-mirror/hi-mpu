#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os
import struct

# Define the uboot_param structure
class ubootParam:
    def __init__(self, magic_num, secure_version, revoked_ver_mask, reversed):
        self.magic_num = magic_num
        self.secure_version = secure_version
        self.revoked_ver_mask = revoked_ver_mask
        self.reversed = reversed

    def to_bytes(self):
        # Use struct module to convert the structure to binary data
        return struct.pack('<III1012s', self.magic_num, self.secure_version, self.revoked_ver_mask, self.reversed)

# Initialize the uboot_param structure
reversed_data = bytearray(1012)
reversed_data[:16] = b'\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00'

uboot_param = ubootParam(
    magic_num=0xEA7AB10C,
    secure_version=1,
    revoked_ver_mask=0,
    reversed=reversed_data
)

# Generate the binary file
with open('uboot_param.bin', 'wb') as f:
    f.write(uboot_param.to_bytes())

# Set file permissions to 755 (read, write, execute for owner; read, execute for group and others)
os.chmod('uboot_param.bin', 0o744)

print("Binary file generated successfully.")
