#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.

import os

# Open the file in binary write mode
with open('padding.bin', 'wb') as file:
    # Generate 1024 zero bytes
    zero_bytes = bytes(1024)
    # Write the zero bytes to the file
    file.write(zero_bytes)

# Set file permissions to 755 (read, write, execute for owner; read, execute for group and others)
os.chmod('padding.bin', 0o744)