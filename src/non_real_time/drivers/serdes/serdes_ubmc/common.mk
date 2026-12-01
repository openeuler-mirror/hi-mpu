ifneq ($(findstring DSDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/init/hilink_cmd_macro_init.o \
                       kernel/api/init/hilink_macro_init.o

endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/prbs/hilink_cmd_prbs.o \
                       kernel/api/prbs/hilink_prbs.o

endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/loopback/hilink_cmd_loopback.o \
                       kernel/api/loopback/hilink_loopback.o

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/dump/hilink_cmd_dump.o \
                       kernel/api/dump/hilink_dump_reg.o

endif

ifneq ($(findstring SDK_ENABLE_FOUR_POINT_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/eye/hilink_cmd_eye_four.o \
                       kernel/api/eye/hilink_4p_eye_diagram.o

endif

ifneq ($(findstring SDK_ENABLE_FULL_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/eye/hilink_cmd_eye_full.o \
                       kernel/api/eye/hilink_full_eye_diagram.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_MAIN_INFO_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/maininfo/hilink_cmd_maininfo.o \
                       kernel/api/maininfo/hilink_maininfo.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_DS_POWER_STATE, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/power/hilink_cmd_get_ds_power.o \
                       kernel/api/power/hilink_get_ds_power.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_DS_POWER_DOWN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/power/hilink_cmd_ds_powerdown.o \
                       kernel/api/power/hilink_set_ds_powerdown.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_READ_BY_ADDR, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_read_reg_by_addr.o \
                       kernel/api/reg/hilink_readreg_by_addr.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_READ_BY_NAME, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_read_reg_by_name.o \
                       kernel/api/reg/hilink_readreg_by_name.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_WRITE_BY_ADDR, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_write_reg_by_addr.o \
                       kernel/api/reg/hilink_writereg_by_addr.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_WRITE_BY_NAME, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_write_reg_by_name.o \
                       kernel/api/reg/hilink_writereg_by_name.o \

endif

ifneq ($(findstring SDK_ENABLE_LANE_RESET, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reset/hilink_cmd_lane_reset.o \
                       kernel/api/reset/hilink_lane_reset.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/rxcfg/hilink_cmd_get_rxcfg.o \
                       kernel/api/rxcfg/hilink_get_rx_cfg.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/rxcfg/hilink_cmd_set_rxcfg.o \
                       kernel/api/rxcfg/hilink_set_rx_cfg.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/txcfg/hilink_cmd_get_txcfg.o \
                       kernel/api/txcfg/hilink_get_tx_cfg.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/txcfg/hilink_cmd_set_txcfg.o \
                       kernel/api/txcfg/hilink_set_tx_cfg.o \
                       kernel/api/txcfg/hilink_set_tx_swing.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/txcfg/hilink_cmd_set_txcfg.o \
                       kernel/api/txcfg/hilink_set_tx_cfg.o \
                       kernel/api/txcfg/hilink_set_tx_swing.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_PN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/pn/hilink_cmd_get_pn.o\
                       kernel/api/pn/hilink_get_pn.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_PN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/pn/hilink_cmd_set_pn.o \
                       kernel/api/pn/hilink_set_pn.o \

endif

ifneq ($(findstring SDK_ENABLE_SSC, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/ssc/hilink_cmd_ssc.o \
                       kernel/api/ssc/hilink_ssc.o \

endif

ifneq ($(findstring SDK_ENABLE_DATA_RATE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/rate_switch/hilink_cmd_rate_switch.o \
                       kernel/api/rate_switch/hilink_data_rate_switch.o \

endif

ifneq ($(findstring SDK_ENABLE_CTRL_MODE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/ctrlmode/hilink_cmd_ctrl_mode.o \
                       kernel/api/ctrlmode/hilink_ctrl_mode.o

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/fw_version/hilink_cmd_fw.o \
                       kernel/api/fw_version/hilink_fw_version.o
endif

ifneq ($(findstring SDK_ENABLE_ADAPT_NORMAL, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/adapt/hilink_cmd_normal_adapt.o \
                       kernel/api/adapt/hilink_adapt_normal.o
endif

ifneq ($(findstring SDK_ENABLE_DPM_INFO, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/dpm/hilink_cmd_dpm.o \
                       kernel/api/dpm/hilink_dpm.o
endif