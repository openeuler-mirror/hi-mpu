ifneq ($(findstring DSDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/init/hilink_init_cfg_h10.o
endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/prbs/hilink_prbs_cfg_h10.o
endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/loopback/hilink_loopback_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/dump/hilink_dump_reg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_FOUR_POINT_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/eye/hilink_4p_eye_diagram_h10.o
    SDS_SDK_OBJLIST += kernel/hilink/h10/eye/hilink_eye_diagram_comm_h10.o

endif

ifneq ($(findstring SDK_ENABLE_FULL_EYE_SCAN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/eye/hilink_full_eye_diagram_h10.o
    SDS_SDK_OBJLIST += kernel/hilink/h10/eye/hilink_eye_diagram_comm_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_MAIN_INFO_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/maininfo/hilink_get_maininfo_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_DS_POWER_STATE, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/power/hilink_get_ds_power_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_DS_POWER_DOWN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/power/hilink_set_ds_powerdown_h10.o

endif

ifneq ($(findstring SDK_ENABLE_LANE_RESET, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/reset/hilink_lane_reset_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/rxcfg/hilink_rx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/rxcfg/hilink_rx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_swing_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_PN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/pn/hilink_pn_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_CTRL_MODE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/ctrlmode/hilink_ctrl_mode_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/fw_version/hilink_fw_version_h10.o

endif

ifneq ($(findstring SDK_ENABLE_ADAPT_NORMAL, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/adapt/hilink_adapt_normal_h10.o

endif

ifneq ($(findstring SDK_ENABLE_DPM_INFO, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/dpm/hilink_get_dpm_h10.o

endif
