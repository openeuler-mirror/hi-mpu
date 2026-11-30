#
# (C) Copyright 2000-2004
# Wolfgang Denk, DENX Software Engineering, wd@denx.de.
#
# SPDX-License-Identifier:	GPL-2.0+
#

obj-$(CONFIG_TARGET_HI309x) := hi309x.o pcie_init.o uart.o uart_core.o

obj-$(CONFIG_TARGET_HI309x) += ddr2.o ddr2_phy.o ddr2_top.o ddr2_exmbist_algo.o ddr2_exmbist_comm.o ddr2_exmbist.o\
                                ddr2_iecc.o ddr2_dmc.o ddr2_rasc.o pll_v2.o ddr_addr_matrix.o ddr_info.o

obj-$(CONFIG_TARGET_HI309x) += fdt_fix.o atf_boot.o hi309x_pm.o bd_info.o dboot.o