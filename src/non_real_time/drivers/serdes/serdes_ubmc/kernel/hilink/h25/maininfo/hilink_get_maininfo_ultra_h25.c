/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Filename      : hilink_get_maininfo_ultra_h25.c
 * Author        : SerDes cbb group
 * Creation time : 2024/10/24
 * Description   : this file is detail implementation of h25 maininfo func.
 * Version       : 1.0
 */

#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"

static const char *g_prbs_type_str[] = {
    "PRBS7", "PRBS9", "PRBS10","PRBS11",  "PRBS15", "PRBS20", "PRBS23", "PRBS31", "PRBS58", "PRBS63"
};

static u32 hisds_get_dstx_fsm_info_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0, reg_val_4 = 0;
    u32 ret = 0;

    HILINK_DEBUG("DS TXFSM:");
    ret |= hisds_read_reg(chip_info, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, &reg_val_2);
    HILINK_DEBUG(" Tx Event Cmd 0x%x status 0x%x ack %u", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_INIT_STATUSf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_PLL1_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_PLL0_STATUSf, &reg_val_2);
    HILINK_DEBUG(" tx_init_status %u tx_pll1_status %u tx_pll0_status %u ", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_ALL_SLICE_INIT_REQf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_ALL_SLICE_PLL1_REQf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_ALL_SLICE_PLL0_REQf, &reg_val_2);
    HILINK_DEBUG(" tx_all_slice_init_req %u tx_all_slice_pll1_req %u tx_all_slice_pll0_req %u ",
        reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_INIT_REQf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_PLL1_REQf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_PLL0_REQf, &reg_val_2);
    HILINK_DEBUG(" tx_init_req %u tx_pll1_req %u tx_pll0_req %u ", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_FSM_INT2f, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_FSM_INT1f, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR13r, H25_TX_FSM_INT0f, &reg_val_2);
    HILINK_DEBUG(" tx_fsm_int2 %u tx_fsm_int1 %u tx_fsm_int0 %u ", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, TX_CSR7r, H25_TX_FSM_DONEf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR7r, H25_TX_FSM_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR6r, H25_TX_FSM_OPERATE_ADDRf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, TX_CSR7r, H25_TX_FSM_CMDf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, TX_CSR7r, H25_TX_FSM_OPERATE_MASKf, &reg_val_4);
    HILINK_DEBUG(" Done %u Status %u OperateAddr 0x%x Cmd 0x%x Mask %u %u", reg_val_0, reg_val_1, reg_val_2,
        reg_val_3 << 0x2, SERDES_GET_FIELD(reg_val_4, 0, 0x5), SERDES_GET_FIELD(reg_val_4, 0x5, 0x5));

    ret |= hisds_read_reg(chip_info, TX_CSR2r, H25_TX_FSM_SRAM_OFST_ADDRf, &reg_val_0);
    HILINK_DEBUG(" TxSramOftAddr 0x%x", reg_val_0);

    ret |= hisds_read_reg(chip_info, TX_CSR3r, H25_TX_FSM_START_ADDRf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR3r, H25_TX_FSM_STARTf, &reg_val_1);
    HILINK_DEBUG(" TxFsmStartAddr 0x%x Start %u", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR17r, H25_TX_SDPI_EVENT_CMD_PINf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_STATUSf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, &reg_val_3);
    HILINK_DEBUG(" TxEventCmd 0x%x CmdPin 0x%x stauts 0x%x ack %u", reg_val_0, reg_val_1, reg_val_2, reg_val_3);

    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, &reg_val_1);
    HILINK_DEBUG(" pin_en %u event_fsm_en 0x%x", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, TX_CSR27r, H25_TX_DETECTRX_RESULTf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR31r, H25_TX_PA_STARTf, &reg_val_1);
    HILINK_DEBUG(" Detect %u PA Start %u", reg_val_0, reg_val_1);

    return ret;
}

static u32 hisds_get_dsrx_fsm_info_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0, reg_val_4 = 0;
    u32 ret = 0;

    HILINK_DEBUG("DS RXFSM:");
    ret |= hisds_read_reg(chip_info, RX_CSR7r, H25_RX_FSM_DONEf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR7r, H25_RX_FSM_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR6r, H25_RX_FSM_OPERATE_ADDRf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, RX_CSR7r, H25_RX_FSM_CMDf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, RX_CSR7r, H25_RX_FSM_OPERATE_MASKf, &reg_val_4);
    HILINK_DEBUG(" Done %u Status %u OperateAddr 0x%x Cmd 0x%x Mask %u %u",
        reg_val_0, reg_val_1, reg_val_2 << 0x2, reg_val_3, SERDES_GET_FIELD(reg_val_4, 0, 0x5),
        SERDES_GET_FIELD(reg_val_4, 0x5, 0x5));

    ret |= hisds_read_reg(chip_info, RX_CSR2r, H25_RX_FSM_SRAM_OFST_ADDRf, &reg_val_0);
    HILINK_DEBUG(" RxSramOftAddr 0x%0x", reg_val_0);

    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_INIT_STATUSf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_PLL1_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_PLL0_STATUSf, &reg_val_2);
    HILINK_DEBUG(" rx_init_status %u rx_pll1_status %u rx_pll0_status %u ", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_FSM_INT3f, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_FSM_INT2f, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_FSM_INT1f, &reg_val_2);
    ret |= hisds_read_reg(chip_info, RX_CSR13r, H25_RX_FSM_INT0f, &reg_val_3);
    HILINK_DEBUG(" rx_fsm_int3 %u rx_fsm_int2 %u rx_fsm_int1 %u rx_fsm_int0 %u ",
        reg_val_0, reg_val_1, reg_val_2, reg_val_3);

    ret |= hisds_read_reg(chip_info, RX_CSR75r, H25_RX_DIG_SPARE0f, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR76r, H25_RX_DIG_SPARE1f, &reg_val_1);
    HILINK_DEBUG(" rx_dig_spare0 0x%x rx_dig_spare1 0x%x", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR16r, H25_RX_SDPI_EVENT_CMD_PINf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_STATUSf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, &reg_val_3);
    HILINK_DEBUG(" RxEventCmd 0x%x CmdPin 0x%x stauts 0x%x ack %u", reg_val_0, reg_val_1, reg_val_2, reg_val_3);

    ret |= hisds_read_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, &reg_val_1);
    HILINK_DEBUG(" pin_en %u event_fsm_en 0x%x", reg_val_0, reg_val_1);

    return ret;
}

static void hisds_get_cs_info_h25_part2(const chip_info_s *chip_info, u32 *ret)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0;

    *ret |= hisds_read_reg(chip_info, CSAPI_CSR1r, H25_CS0_COMMON_REFCLK_MODE_EN_APIf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, CSAPI_CSR3r, H25_CS1_COMMON_REFCLK_MODE_EN_APIf, &reg_val_1);
    HILINK_DEBUG(" Refclk Mode %u %u ", reg_val_0, reg_val_1);

    *ret |= hisds_read_reg(chip_info, CS_CSR51r, H25_CS_DIG_SPARE0f, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, CS_CSR52r, H25_CS_DIG_SPARE1f, &reg_val_1);
    HILINK_DEBUG(" CsDig Spare 0~1 0x%x 0x%x ", reg_val_0, reg_val_1);

    *ret |= hisds_read_reg(chip_info, CS_CSR35r, H25_CS_LLD_REF_FREQf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, CS_CSR34r, H25_CS_LLD_FB_FREQf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, CS_CSR35r, H25_CS_LLD_DIFF_FREQf, &reg_val_2);
    HILINK_DEBUG(" LDD freq ref: 0x%x fb:0x%x diff 0x%x", reg_val_0, reg_val_1, reg_val_2);

    *ret |= hisds_read_reg(chip_info, CS_CSR58r, H25_CS_RCVLDO_VREF_SELf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, CS_CSR61r, H25_CS_HSCLKLDO_VREF_SELf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, CS_CSR59r, H25_LCPLL_DCOLDO_VREF_SELf, &reg_val_2);
    HILINK_DEBUG(" VREG: CS_RCVLDO 0x%x CS_HSCLKLDO 0x%x LCPLL_DCOLDO 0x%x", reg_val_0, reg_val_1, reg_val_2);

    *ret |= hisds_read_reg(chip_info, CS_CSR59r, H25_LCPLL_PFDLDO_VREF_SELf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, CS_CSR59r, H25_LCPLL_DTCLDO_VREF_SELf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, CS_CSR59r, H25_LCPLL_LDOBST_VREF_SELf, &reg_val_2);
    HILINK_DEBUG(" VREG: LCPLL_PFDLDO 0x%x LCPLL_DTCLDO 0x%x LCPLL_LDOBST 0x%x", reg_val_0, reg_val_1, reg_val_2);
}

static u32 hisds_get_cs_info_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 reg_val_4 = 0, reg_val_5 = 0;
    u32 ret = 0;

    HILINK_DEBUG("CS Part:");
    ret |= hisds_read_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_LOCK_FLAGf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CS_CSR26r, H25_LCPLL_SSC_STARTf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CS_CSR26r, H25_LCPLL_SSC_MODEf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, CSAPI_CSR1r, H25_CS0_SSC_TYPE_APIf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, CSAPI_CSR3r, H25_CS1_SSC_TYPE_APIf, &reg_val_4);
    HILINK_DEBUG(" PLL %s SSCStatus %s SSCMode %u SSCType %u %u", reg_val_0 == 0x1 ? "lock" : "outoflock",
        reg_val_1 == 0x1 ? "open" : "close", reg_val_2, reg_val_3, reg_val_4);

    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x0);
    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x1);
    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x0);
    ret |= hisds_read_reg(chip_info, CS_CSR28r, H25_LCPLL_FCW_CFGf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CS_CSR16r, H25_LCPLL_REG_PHEf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CS_CSR19r, H25_LCPLL_PBANK_CODEf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, CS_CSR30r, H25_LCPLL_PBANK_CODE_CFGf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, CS_CSR19r, H25_LCPLL_ABANK_CODEf, &reg_val_4);
    ret |= hisds_read_reg(chip_info, CS_CSR30r, H25_LCPLL_ABANK_CODE_CFGf, &reg_val_5);
    HILINK_DEBUG(" FCW 0x%x PLL PHE 0x%x Pbank 0x%x[0x%x] Abank %u[%u] ", reg_val_0, reg_val_1, reg_val_2, reg_val_3,
        reg_val_4, reg_val_5);

    ret |= hisds_read_reg(chip_info, CS_CSR18r, H25_LCPLL_KP_COARSEf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CS_CSR18r, H25_LCPLL_KI_COARSEf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CS_CSR26r, H25_LCPLL_SSC_STARTf, &reg_val_2);
    if (reg_val_2 == 0x1) {
        ret |= hisds_read_reg(chip_info, CS_CSR17r, H25_LCPLL_KP_FINE_SSCf, &reg_val_3);
        ret |= hisds_read_reg(chip_info, CS_CSR17r, H25_LCPLL_KI_FINE_SSCf, &reg_val_4);
    } else {
        ret |= hisds_read_reg(chip_info, CS_CSR17r, H25_LCPLL_KP_FINEf, &reg_val_3);
        ret |= hisds_read_reg(chip_info, CS_CSR17r, H25_LCPLL_KI_FINEf, &reg_val_4);
    }
    HILINK_DEBUG(" KpCoarse 0x%x KiCoarse 0x%x KpFine 0x%x KiFine 0x%x", reg_val_0, reg_val_1, reg_val_3, reg_val_4);

    hisds_get_cs_info_h25_part2(chip_info, &ret);

    return ret;
}

static u32 hisds_get_top_status_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 ret = 0;

    HILINK_DEBUG("TOP STATUS:");
    ret |= hisds_read_reg(chip_info, CS_CSR52r, H25_CS_DIG_SPARE1f, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR18r, H25_CP_SPARE0f, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR19r, H25_CP_SPARE1f, &reg_val_2);
    ret |= hisds_read_reg(chip_info, CP_CSR20r, H25_CP_SPARE2f, &reg_val_3);
    HILINK_DEBUG(" RV Temp %u CPSPARE 0~2 0x%x 0x%x 0x%x",
        SERDES_GET_FIELD(reg_val_0, 0x17, 0x9), reg_val_1, reg_val_2, reg_val_3);
    HILINK_DEBUG(" CP_RV_SLEEP_INT_BYPASS %u ", SERDES_GET_FIELD(reg_val_1, 0, 1));
    HILINK_DEBUG(" CS0_CURR_MODE %u CS1_CURR_MODE %u CALIB_STATUS %u", SERDES_GET_FIELD(reg_val_3, 0xe, 0x4),
        SERDES_GET_FIELD(reg_val_3, 0x12, 0x4), SERDES_GET_FIELD(reg_val_3, 0x16, 1));

    ret |= hisds_read_reg(chip_info, CP_CSR21r, H25_MCLK_SOURCE_SELf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR21r, H25_MCLK_CLK_SELf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR21r, H25_PHY_MCLK_DIVf, &reg_val_2);
    HILINK_DEBUG(" MCLK_SOURCE_SEL0~1 %u %u MCLK_CLK_SEL0~1 %u %u phy_mclk_div0~1 %u %u",
        SERDES_GET_FIELD(reg_val_0, 0, 1), SERDES_GET_FIELD(reg_val_0, 1, 1),
        SERDES_GET_FIELD(reg_val_1, 0, 1), SERDES_GET_FIELD(reg_val_1, 1, 1),
        SERDES_GET_FIELD(reg_val_2, 0, 0x2), SERDES_GET_FIELD(reg_val_2, 0x2, 0x2));

    ret |= hisds_read_reg(chip_info, MACROAPI_CSR1r, H25_TOP_INIT_STATUS_APIf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, MACROAPI_CSR1r, H25_PCIE_DS_LINK_MODE_APIf, &reg_val_1);
    HILINK_DEBUG(" TOP_INIT_STATUS_API %u Link Mode %u", reg_val_0, reg_val_1);

    return ret;
}

static u32 hisds_get_top_fsm_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 reg_val_4 = 0, reg_val_5 = 0;
    u32 ret = 0;

    HILINK_DEBUG("TOP FSM:");
    ret |= hisds_read_reg(chip_info, CP_CSR7r, H25_TOP_FSM_DONEf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_TOP_FSM_CURR_FWf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR7r, H25_TOP_FSM_STATUSf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, CP_CSR6r, H25_TOP_FSM_OPERATE_ADDRf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, CP_CSR7r, H25_TOP_FSM_CMDf, &reg_val_4);
    ret |= hisds_read_reg(chip_info, CP_CSR7r, H25_TOP_FSM_OPERATE_MASKf, &reg_val_5);
    HILINK_DEBUG(" Done %u CurrFW %u Status %u OperateAddr 0x%x Cmd 0x%x Mask %u %u", reg_val_0, reg_val_1, reg_val_2,
        reg_val_3 << 0x2, reg_val_4, SERDES_GET_FIELD(reg_val_5, 0, 0x5), SERDES_GET_FIELD(reg_val_5, 0x5, 0x5));

    ret |= hisds_read_reg(chip_info, CP_CSR2r, H25_TOP_FSM_SRAM_OFST_ADDRf, &reg_val_0);
    HILINK_DEBUG(" SramOftAddr 0x%0x", reg_val_0);

    ret |= hisds_read_reg(chip_info, CP_CSR3r, H25_TOP_FSM_START_ADDRf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR3r, H25_TOP_FSM_STARTf, &reg_val_1);
    HILINK_DEBUG(" StartAddr 0x%x TopFsmStart %u", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, CP_CSR14r, H25_INIT_REQ_ENf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR14r, H25_PLL1_REQ_ENf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR14r, H25_PLL0_REQ_ENf, &reg_val_2);
    HILINK_DEBUG(" init_req_en %u pll1_req_en %u pll0_req_en %u", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_RV_INIT_REQ_INTf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_RV_PLL1_REQ_INTf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_RV_PLL0_REQ_INTf, &reg_val_2);
    HILINK_DEBUG(" rv_init_req_int %u rv_pll1_req_int %u rv_pll0_req_int %u", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_ALL_SLICE_INIT_REQf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_ALL_SLICE_PLL1_REQf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_ALL_SLICE_PLL0_REQf, &reg_val_2);
    HILINK_DEBUG(" all_slice_init_req %u all_slice_pll1_req %u all_slice_pll0_req %u", reg_val_0, reg_val_1, reg_val_2);

    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_TOP_CURR_RXX_FSM_INT1f, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR15r, H25_TOP_CURR_TXX_FSM_INT0f, &reg_val_1);
    HILINK_DEBUG(" top_curr_rxx_fsm_int1 %u top_curr_txx_fsm_int0 %u", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, CP_CSR17r, H25_RV_CP_FSM_INTf, &reg_val_0);
    HILINK_DEBUG(" RV INT %u ", reg_val_0);

    return ret;
}

static void hisds_get_dsrx_info_h25_part2(const chip_info_s *chip_info, u32 *ret)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 reg_val_4 = 0, reg_val_5 = 0;
    s32 s_reg_val_0 = 0, s_reg_val_1 = 0;

    *ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RXCTLE_VGA1_GAIN_GRAYf, &reg_val_0);
    HILINK_DEBUG(" Gain: %u", reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR90r, H25_RXCTLE_EQ1_LFBOOST_GRAYf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR91r, H25_RXCTLE_EQ2_LFBOOST_GRAYf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, RX_CSR90r, H25_RXCTLE_EQ1_HFBOOST_GRAYf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, RX_CSR91r, H25_RXCTLE_EQ2_HFBOOST_GRAYf, &reg_val_3);
    HILINK_DEBUG(" Boost: %u %u %u %u", reg_val_0, reg_val_1, reg_val_2, reg_val_3);
    *ret |= hisds_read_reg(chip_info, RX_CSR90r, H25_RXCTLE_EQ1_SQUELCH_GRAYf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR91r, H25_RXCTLE_EQ2_SQUELCH_GRAYf, &reg_val_1);
    HILINK_DEBUG(" Sqch: %u %u", reg_val_0, reg_val_1);
    *ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RXCTLE_MIDBAND_FREQ_GRAYf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RXCTLE_MIDBAND_MFBOOST_GRAYf, &reg_val_1);
    HILINK_DEBUG(" MidBand: %u %u", reg_val_0, reg_val_1);
    *ret |= hisds_read_reg(chip_info, RX_CSR43r, H25_RX_CEN_DLEVf, &reg_val_0);
    *ret |= hisds_read_reg_with_sign(chip_info, RX_CSR43r, H25_RX_CEN_TAP1f, &s_reg_val_0);
    *ret |= hisds_read_reg_with_sign(chip_info, RX_CSR43r, H25_RX_CEN_TAP2f, &s_reg_val_1);
    HILINK_DEBUG(" Dlev: %u TAP1~2 %d %d", reg_val_0, s_reg_val_0, s_reg_val_1);

    *ret |= hisds_read_reg(chip_info, DSAPI_CSR10r, H25_DS_TOP_FSM_APIf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR10r, H25_DS_SUB0_FSM_APIf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR10r, H25_DS_SUB1_FSM_APIf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR10r, H25_DS_SUB2_FSM_APIf, &reg_val_3);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR10r, H25_DS_SUB3_FSM_APIf, &reg_val_4);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR0r, H25_DS_CONT_ADAPT_EN_APIf, &reg_val_5);
    HILINK_DEBUG(" RVFSM %u-%u-%u-%u-%u CONT ADAPT %u ", reg_val_0, reg_val_1, reg_val_2, reg_val_3,
        reg_val_4, reg_val_5);

    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_COARSETUNE_DONE_STATUS_APIf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_FINETUNE_DONE_STATUS_APIf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_DONE_STATUS_APIf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf, &reg_val_3);
    HILINK_DEBUG(" Coarse %u Fine %u DSDONE %u INITDONE %u", reg_val_0, reg_val_1, reg_val_2, reg_val_3);
}

static u32 hisds_get_dsrx_info_h25_part3(const chip_info_s *chip_info, u32 *ret)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 reg_val_4 = 0, reg_val_5 = 0, reg_val_6 = 0, reg_val_7 = 0;
    const char *loop_type_str[] = {
        "CLOSE", "TX2RX_SER", "RX2TX_PAR", "TX2RX_PAR"
    };
    u32 loop_type = 0;

    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_LOS_DET_STATUS_APIf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_HFLOS_STATUS_APIf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_DLOS_STATUS_APIf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_EYELOS_STATUS_APIf, &reg_val_3);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_PPLOS_STATUS_APIf, &reg_val_4);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_LFLOS_STATUS_APIf, &reg_val_5);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_PCS_SYMBOL_LOS_STATUS_APIf, &reg_val_6);
    *ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_PCS_EIOS_LOS_STATUS_APIf, &reg_val_7);
    HILINK_DEBUG(" LOS %u HF %u D %u EYE %u PP %u LF %u PCSSYSMBOL %u EIOS %u",
        reg_val_0, reg_val_1, reg_val_2, reg_val_3, reg_val_4, reg_val_5, reg_val_6, reg_val_7);

    *ret |= hisds_read_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ENf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR23r, H25_RX_PRBS_PATT_SELf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, TX_CSR31r, H25_TX_RX2TX_PARLPBK_ENf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, TX_CSR31r, H25_TX_TX2RX_PARLPBK_ENf, &reg_val_3);
    *ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RXCTLE_LPBK_ENf, &reg_val_4);
    if (reg_val_4 == 1) {
        loop_type = 1;
    } else if (reg_val_2 == 1) {
        loop_type = 0x2;
    } else if (reg_val_3 == 1) {
        loop_type = 0x3;
    }
    HILINK_CHECK_PARA(reg_val_1 >= HILINK_ARRAY_CNT(g_prbs_type_str), HILINK_ERR_CODE_01);
    HILINK_DEBUG(" Rx PRBS Chk en %u pattern %s Lpbk %s",
        reg_val_0, g_prbs_type_str[reg_val_1], loop_type_str[loop_type & 0x3]);

    *ret |= hisds_read_reg(chip_info, RX_CSR27r, H25_RX_TERM_CTRLf, &reg_val_0);
    *ret |= hisds_read_reg(chip_info, RX_CSR24r, H25_RX_LFLOS_DETf, &reg_val_1);
    *ret |= hisds_read_reg(chip_info, RX_CSR21r, H25_RX_OCLK_ENf, &reg_val_2);
    *ret |= hisds_read_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, &reg_val_3);
    HILINK_DEBUG(" Rx term %u lflos %u oclk %u wclk %u", reg_val_0, reg_val_1, reg_val_2, reg_val_3);

    return 0;
}

static u32 hisds_get_dsrx_info_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0;
    u32 reg_val_4 = 0, reg_val_5 = 0, reg_val_6 = 0;
    const char *rx_mode_str[] = {"full", "half", "quarter", "octal"};
    u32 ret = 0;

    HILINK_DEBUG("DS RX:");
    ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_CURR_RATE_STATUSf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_CURR_POWER_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR76r, H25_RX_CSR76_ALLf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, RX_CSR21r, H25_RX_SPINECLK_SELf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_MODEf, &reg_val_4);
    ret |= hisds_read_reg(chip_info, DSAPI_CSR1r, H25_DS_PCIE_LINK_MAPPING_APIf, &reg_val_5);
    ret |= hisds_read_reg(chip_info, RX_CSR86r, H25_RX_MODEf, &reg_val_6);
    HILINK_DEBUG(" RxRate %u Power %u RVRate %u CsId %u SDPI %u LinkMapping %u RateMode %s",
        reg_val_0, reg_val_1, SERDES_GET_FIELD(reg_val_2, 0x1C, 0x4),
        reg_val_3, reg_val_4, reg_val_5, rx_mode_str[reg_val_6 & 0x3]);

    ret |= hisds_read_reg(chip_info, RX_CSR28r, H25_RX_CDR_CE_PHS_OFSTf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, RX_CSR32r, H25_RX_CDR_KP_COARSEf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, RX_CSR31r, H25_RX_CDR_KI_COARSEf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, RX_CSR32r, H25_RX_CDR_KP_FINEf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, RX_CSR31r, H25_RX_CDR_KI_FINEf, &reg_val_4);
    HILINK_DEBUG(" Cdr ce_phs_ofst 0x%x KpCoarse 0x%x KiCoarse 0x%x KpFine 0x%x KiFine 0x%x",
        reg_val_0, reg_val_1, reg_val_2, reg_val_3, reg_val_4);

    hisds_get_dsrx_info_h25_part2(chip_info, &ret);
    if (hisds_get_dsrx_info_h25_part3(chip_info, &ret) != 0) {
        return (u32)HILINK_ERR_CODE_01;
    }

    return ret;
}

static u32 hisds_get_dstx_info_h25(const chip_info_s *chip_info)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0, reg_val_3 = 0, reg_val_4 = 0;
    u32 ret = 0;

    HILINK_DEBUG("DS TX:");
    ret |= hisds_read_reg(chip_info, TX_CSR21r, H25_TX_CURR_RATE_STATUSf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR21r, H25_TX_CURR_POWER_STATUSf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_DSCP_SPINECLK_SELf, &reg_val_2);
    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_MODEf, &reg_val_3);
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_TXCP_PREDIV_SELf, &reg_val_4);
    HILINK_DEBUG(" TxRate %u Power %u CsId %u SDPI %u TX pre-divider %u",
        reg_val_0, reg_val_1, reg_val_2, reg_val_3, reg_val_4);

    ret |= hisds_read_reg(chip_info, TX_CSR28r, H25_TX_DEEMPHf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR28r, H25_TX_MARGINf, &reg_val_1);
    HILINK_DEBUG(" Tx Deemph 0x%x Margin 0x%x", reg_val_0, reg_val_1);

    ret |= hisds_read_reg(chip_info, TX_CSR32r, H25_TX_PRBS_ENf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR32r, H25_TX_PRBS_PATT_SELf, &reg_val_1);
    HILINK_CHECK_PARA(reg_val_1 >= HILINK_ARRAY_CNT(g_prbs_type_str), HILINK_ERR_CODE_02);
    HILINK_DEBUG(" PRBS Gen %u pattern %s", reg_val_0, (reg_val_1 & 0x10) == 0 ? g_prbs_type_str[reg_val_1] : "CUSTOM");

    ret |= hisds_read_reg(chip_info, TX_CSR25r, H25_TX_ELECIDLE_PIN_ENf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, TX_CSR25r, H25_TX_ELECIDLE_PIN_STf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, TX_CSR25r, H25_TX_ELECIDLEf, &reg_val_2);
    HILINK_DEBUG(" Elecidle_pin_en %u pin 0x%x reg %u", reg_val_0, reg_val_1, reg_val_2);

    return ret;
}

u32 hisds_get_maininfo_ultra_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 reg_val_0 = 0, reg_val_1 = 0, reg_val_2 = 0;
    u32 ret = 0;

    HILINK_DEBUG("25CC Serdes Macro id %u Lane %u", chip_info->macro_id, chip_info->csds_id);

    ret |= hisds_read_reg(chip_info, CP_CSR28r, H25_POR_RST_PCf, &reg_val_0);
    ret |= hisds_read_reg(chip_info, CP_CSR32r, H25_CORE_PCf, &reg_val_1);
    ret |= hisds_read_reg(chip_info, CP_CSR13r, H25_CORE_FREQf, &reg_val_2);
    HILINK_DEBUG("StartPC 0x%x RealtimePC 0x%x CoreFreq 0x%x", reg_val_0, reg_val_1, reg_val_2);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_get_top_fsm_h25(chip_info), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_get_top_status_h25(chip_info), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_get_cs_info_h25(chip_info), HILINK_ERR_CODE_03);
    HILINK_CHK_RET(hisds_get_dsrx_info_h25(chip_info), HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hisds_get_dsrx_fsm_info_h25(chip_info), HILINK_ERR_CODE_05);
    HILINK_CHK_RET(hisds_get_dstx_info_h25(chip_info), HILINK_ERR_CODE_06);
    HILINK_CHK_RET(hisds_get_dstx_fsm_info_h25(chip_info), HILINK_ERR_CODE_07);

    return SERDES_OK;
}

#define HEALTH_DETECT_INFO_MAX_MEN 1024
u32 hisds_get_health_detect_info_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0, offset = 0;
    u32 reg_val, i;
    char health_detect_info[HEALTH_DETECT_INFO_MAX_MEN] = {0};
    serdes_reg_field_s reg_lists[] = {
        {RX_CSR15r, H25_RX_CURR_RATE_STATUSf},
        {TX_CSR21r, H25_TX_CURR_RATE_STATUSf},
        {CS_CSR3r, H25_LCPLL_ADPLL_LOCK_FLAGf},
        {RX_CSR31r, H25_RX_CDR_F_INTG_MSB_6BITf},
        {DSAPI_CSR11r, H25_DS_INIT_ADAPT_SUCCESS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_COARSETUNE_DONE_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_FINETUNE_DONE_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_LOS_DET_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_HFLOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_DLOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_EYELOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_PPLOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_LFLOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_PCS_SYMBOL_LOS_STATUS_APIf},
        {DSAPI_CSR11r, H25_DS_PCS_EIOS_LOS_STATUS_APIf},
        {CSAPI_CSR5r, H25_CS_DONE_STATUS_APIf},
        {CSAPI_CSR6r, H25_CS_WARNING_MSG_APIf},
        {CSAPI_CSR6r, H25_CS_ERR_MSG_APIf},
        {CS_CSR58r, H25_CS_RCVLDO_VREF_SELf},
        {CS_CSR61r, H25_CS_HSCLKLDO_VREF_SELf},
        {CS_CSR59r, H25_LCPLL_DCOLDO_VREF_SELf},
        {CS_CSR59r, H25_LCPLL_PFDLDO_VREF_SELf},
        {CS_CSR59r, H25_LCPLL_DTCLDO_VREF_SELf},
        {CS_CSR59r, H25_LCPLL_LDOBST_VREF_SELf},
        {RX_CSR106r, H25_RXSUMMER_I_OFST_GRAYf},
        {RX_CSR107r, H25_RXSUMMER_Q_OFST_GRAYf},
    };

    for (i = 0; i < HILINK_ARRAY_CNT(reg_lists); i++) {
        ret |= hisds_read_reg(chip_info, reg_lists[i].reg_id, reg_lists[i].field_id, &reg_val);
        offset += (u32)sprintf_s(health_detect_info + offset, HEALTH_DETECT_INFO_MAX_MEN - offset, "0x%x, ", reg_val);
    }

    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x0);
    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x1);
    ret |= hisds_read_reg(chip_info, CS_CSR19r, H25_LCPLL_PBANK_CODEf, &reg_val);
    offset += (u32)sprintf_s(health_detect_info + offset, HEALTH_DETECT_INFO_MAX_MEN - offset, "0x%x, ", reg_val);
    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x0);
    ret |= hisds_write_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_RO_REFRESHf, 0x1);
    ret |= hisds_read_reg(chip_info, CS_CSR19r, H25_LCPLL_ABANK_CODEf, &reg_val);
    offset += (u32)sprintf_s(health_detect_info + offset, HEALTH_DETECT_INFO_MAX_MEN - offset, "0x%x, ", reg_val);

    ret |= hisds_read_reg(chip_info, RX_CSR28r, H25_RX_CDR_CE_PHS_OFSTf, &reg_val);
    offset += (u32)sprintf_s(health_detect_info + offset, HEALTH_DETECT_INFO_MAX_MEN - offset, "0x%x", reg_val);

    HILINK_ERROR("%s", health_detect_info);

    return ret;
}
