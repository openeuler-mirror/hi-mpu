// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_I2C_H
#define I3C_MASTER_I2C_H

s32 i3c_master_i2c_adapter_xfer(hibmc_i3c_master *master, struct i2c_msg *xfers, u32 nxfer);
void i3c_master_detach_i2c_dev(struct i2c_dev_desc *dev);
s32 i3c_master_init_i2cdev(struct i3c_master_controller *controller, struct device *dev);
void i3c_master_free_i2c_dev(struct i2c_dev_desc *dev);
#endif /* I3C_MASTER_I2C_H */
