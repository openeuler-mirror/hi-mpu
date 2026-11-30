ifneq ($(findstring DSDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/init/hilink_init_cfg_h25.o
endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/prbs/hilink_prbs_cfg_h25.o
endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/loopback/hilink_loopback_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/dump/hilink_dump_reg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_FOUR_POINT_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/eye/hilink_4p_eye_diagram_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/eye/hilink_eye_diagram_comm_h25.o

endif

ifneq ($(findstring SDK_ENABLE_FULL_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/eye/hilink_full_eye_diagram_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/eye/hilink_eye_diagram_comm_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_MAIN_INFO_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/maininfo/hilink_get_maininfo_adapt_log_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/maininfo/hilink_get_maininfo_ultra_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/maininfo/hilink_get_maininfo_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_DS_POWER_STATE, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/power/hilink_get_ds_power_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_DS_POWER_DOWN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/power/hilink_set_ds_powerdown_h25.o

endif

ifneq ($(findstring SDK_ENABLE_LANE_RESET, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/reset/hilink_lane_reset_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rxcfg/hilink_rx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rxcfg/hilink_rx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_swing_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_PN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/pn/hilink_pn_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_DATA_RATE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rate_switch/hilink_data_rate_switch_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SSC, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/ssc/hilink_ssc_cfg_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/ssc/hilink_ssc_en_h25.o
endif

ifneq ($(findstring SDK_ENABLE_CTRL_MODE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/ctrlmode/hilink_ctrl_mode_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/fw_version/hilink_fw_version_h25.o

endif

ifneq ($(findstring SDK_ENABLE_ADAPT_NORMAL, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/adapt/hilink_adapt_normal_h25.o

endif
