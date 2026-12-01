#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os
import struct

# Define the rootfs_param structure
class RootfsParam:
    def __init__(self, magic_num, struct_version, reserved0, revoked_mode, secure_version, revoked_ver_mask):
        self.magic_num = magic_num
        self.struct_version = struct_version
        self.reserved0 = reserved0
        self.revoked_mode = revoked_mode
        self.secure_version = secure_version
        self.revoked_ver_mask = revoked_ver_mask
        self.reserved1 = bytearray(4060)  # Initialize reserved1 field with 4060 zero bytes

    def to_bytes(self):
        # Use struct module to convert the structure to binary data
        return struct.pack('<IIIII4I4060s',
                           self.magic_num,
                           self.struct_version,
                           self.reserved0,
                           self.revoked_mode,
                           self.secure_version,
                           *self.revoked_ver_mask,
                           self.reserved1)

# Initialize the rootfs_param structure
rootfs_param = RootfsParam(
    magic_num=0xDA7AB10C,
    struct_version=1,
    reserved0=0,
    revoked_mode=0,
    secure_version=1,
    revoked_ver_mask=[0, 0, 0, 0]
)

# Generate the binary file
with open('rootfs_param.bin', 'wb') as f:
    f.write(rootfs_param.to_bytes())

# Set file permissions to 755 (read, write, execute for owner; read, execute for group and others)
os.chmod('rootfs_param.bin', 0o744)

print("Binary file generated successfully.")


