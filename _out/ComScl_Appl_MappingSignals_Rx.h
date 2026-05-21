
/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */
/*<VersionHead>
 * This File is generated using BCT Tool (automatically filled in) as listed below.
 *
 * $Generator__: rba_ComScl / AR40.16.0.0 	Module Package Version
 * $Editor_____: Editor version can not be generated! 		Tool Version
 * $Model______: 1.0.0.0 					ECU Parameter Definition Version
 *
 </VersionHead>*/
#ifndef COMSCL_MAPPINGSIGNALS_RX_H
#define COMSCL_MAPPINGSIGNALS_RX_H
/* MANDATORY_INTERFACES:      */
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */
/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_ACC_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ACC01Chksum */
/* SignalName: rba_Nds_Signal_ACC_01_CHK */

#define S_Minimum_NET_SP0_ACC_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_ACC_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_01_CHK; SigMappingKey ACC_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctACC01MsgCnt */
/* SignalName: rba_Nds_Signal_ACC_01_BZ */

#define S_Minimum_NET_SP0_ACC_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_ACC_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_01_BZ; SigMappingKey ACC_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aACCPtdDvtNgv */
/* SignalName: rba_Nds_Signal_ACC_zul_Regelabw_unten */

#define S_Minimum_NET_SP0_ACC_zul_Regelabw_unten_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_zul_Regelabw_unten_u8_Rx (63)
#define S_Minimum_APP_SP0_ACC_zul_Regelabw_unten_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ACC_zul_Regelabw_unten_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_zul_Regelabw_unten; SigMappingKey ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (63 /* MaxPhysicalValue 1.512 */)

// CALCULATED

#define S_ShiftFactor_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (9)
#define S_AFactor_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (0)
#define S_BFactor_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (122880)
#define S_CFactor_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (512)
#define S_DFactor_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ACC_zul_Regelabw_unten_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aACCDes */
/* SignalName: rba_Nds_Signal_ACC_Sollbeschleunigung */

#define S_Minimum_NET_SP0_ACC_Sollbeschleunigung_u16_Rx (0)
#define S_Maximum_NET_SP0_ACC_Sollbeschleunigung_u16_Rx (2046)
#define S_Minimum_APP_SP0_ACC_Sollbeschleunigung_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ACC_Sollbeschleunigung_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_Sollbeschleunigung; SigMappingKey ACC_Sollbeschleunigung_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (0 /* MinPhysicalValue -7.22 */)
#define S_Maximum_NET_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (2046 /* MaxPhysicalValue 3.01 */)

// CALCULATED

#define S_ShiftFactor_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (15)
#define S_AFactor_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (-236584960)
#define S_BFactor_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (163840)
#define S_CFactor_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (32768)
#define S_DFactor_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ACC_Sollbeschleunigung_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aACCPtdDvtPsv */
/* SignalName: rba_Nds_Signal_ACC_zul_Regelabw_oben */

#define S_Minimum_NET_SP0_ACC_zul_Regelabw_oben_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_zul_Regelabw_oben_u8_Rx (31)
#define S_Minimum_APP_SP0_ACC_zul_Regelabw_oben_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ACC_zul_Regelabw_oben_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_zul_Regelabw_oben; SigMappingKey ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (31 /* MaxPhysicalValue 1.9375 */)

// CALCULATED

#define S_ShiftFactor_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (0)
#define S_AFactor_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (0)
#define S_BFactor_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (625)
#define S_CFactor_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (1)
#define S_DFactor_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ACC_zul_Regelabw_oben_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_daACCNgvDes */
/* SignalName: rba_Nds_Signal_ACC_neg_Sollbeschl_Grad */

#define S_Minimum_NET_SP0_ACC_neg_Sollbeschl_Grad_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_neg_Sollbeschl_Grad_u8_Rx (254)
#define S_Minimum_APP_SP0_ACC_neg_Sollbeschl_Grad_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ACC_neg_Sollbeschl_Grad_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_neg_Sollbeschl_Grad; SigMappingKey ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 12.7 */)

// CALCULATED

#define S_ShiftFactor_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_AFactor_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_BFactor_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (5)
#define S_CFactor_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (1)
#define S_DFactor_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ACC_neg_Sollbeschl_Grad_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_daACCPsvDes */
/* SignalName: rba_Nds_Signal_ACC_pos_Sollbeschl_Grad */

#define S_Minimum_NET_SP0_ACC_pos_Sollbeschl_Grad_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_pos_Sollbeschl_Grad_u8_Rx (254)
#define S_Minimum_APP_SP0_ACC_pos_Sollbeschl_Grad_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ACC_pos_Sollbeschl_Grad_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_pos_Sollbeschl_Grad; SigMappingKey ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 12.7 */)

// CALCULATED

#define S_ShiftFactor_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_AFactor_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_BFactor_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (5)
#define S_CFactor_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (1)
#define S_DFactor_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ACC_pos_Sollbeschl_Grad_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACCStop */
/* SignalName: rba_Nds_Signal_ACC_Anhalten */

#define S_Minimum_NET_SP0_ACC_Anhalten_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_Anhalten_u8_Rx (1)
#define S_Minimum_APP_SP0_ACC_Anhalten_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_Anhalten_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_Anhalten; SigMappingKey ACC_Anhalten_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_Anhalten_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ACC_Anhalten_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_Anhalten_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_Anhalten_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACCDyn */
/* SignalName: rba_Nds_Signal_ACC_Dynamik */

#define S_Minimum_NET_SP0_ACC_Dynamik_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_Dynamik_u8_Rx (3)
#define S_Minimum_APP_SP0_ACC_Dynamik_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_Dynamik_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_Dynamik; SigMappingKey ACC_Dynamik_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_Dynamik_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_Dynamik_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_Dynamik_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_Dynamik_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACC */
/* SignalName: rba_Nds_Signal_ACC_Status_ACC */

#define S_Minimum_NET_SP0_ACC_Status_ACC_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_Status_ACC_u8_Rx (7)
#define S_Minimum_APP_SP0_ACC_Status_ACC_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_Status_ACC_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_Status_ACC; SigMappingKey ACC_Status_ACC_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_Status_ACC_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ACC_Status_ACC_SP0_SC0_u8_Rx (7 /* MaxPhysicalValue 7.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_Status_ACC_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_Status_ACC_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACCBrkMin */
/* SignalName: rba_Nds_Signal_ACC_Minimale_Bremsung */

#define S_Minimum_NET_SP0_ACC_Minimale_Bremsung_u8_Rx (0)
#define S_Maximum_NET_SP0_ACC_Minimale_Bremsung_u8_Rx (1)
#define S_Minimum_APP_SP0_ACC_Minimale_Bremsung_u8_Rx (0)
#define S_Maximum_APP_SP0_ACC_Minimale_Bremsung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ACC_Minimale_Bremsung; SigMappingKey ACC_Minimale_Bremsung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ACC_Minimale_Bremsung_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Airbag_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_AIRBG01Chksum */
/* SignalName: rba_Nds_Signal_Airbag_01_CHK */

#define S_Minimum_NET_SP0_Airbag_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_Airbag_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_Airbag_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_Airbag_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Airbag_01_CHK; SigMappingKey Airbag_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Airbag_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Airbag_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Airbag_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Airbag_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctAIRBG01MsgCnt */
/* SignalName: rba_Nds_Signal_Airbag_01_BZ */

#define S_Minimum_NET_SP0_Airbag_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Airbag_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Airbag_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Airbag_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Airbag_01_BZ; SigMappingKey Airbag_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Airbag_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Airbag_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Airbag_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Airbag_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b0 */
/* SignalName: rba_Nds_Signal_AB_Front_Crash */

#define S_Minimum_NET_SP0_AB_Front_Crash_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Front_Crash_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_Front_Crash_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Front_Crash_u8_Rx (255)

#define S_Minimum_NET_AB_Front_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_Front_Crash_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Front_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Front_Crash_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b1 */
/* SignalName: rba_Nds_Signal_AB_Heck_Crash */

#define S_Minimum_NET_SP0_AB_Heck_Crash_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Heck_Crash_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_Heck_Crash_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Heck_Crash_u8_Rx (255)

#define S_Minimum_NET_AB_Heck_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_Heck_Crash_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Heck_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Heck_Crash_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b2 */
/* SignalName: rba_Nds_Signal_AB_SF_Crash */

#define S_Minimum_NET_SP0_AB_SF_Crash_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_SF_Crash_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_SF_Crash_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_SF_Crash_u8_Rx (255)

#define S_Minimum_NET_AB_SF_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_SF_Crash_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_SF_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_SF_Crash_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b3 */
/* SignalName: rba_Nds_Signal_AB_SB_Crash */

#define S_Minimum_NET_SP0_AB_SB_Crash_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_SB_Crash_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_SB_Crash_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_SB_Crash_u8_Rx (255)

#define S_Minimum_NET_AB_SB_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_SB_Crash_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_SB_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_SB_Crash_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b4 */
/* SignalName: rba_Nds_Signal_AB_Rollover_Crash */

#define S_Minimum_NET_SP0_AB_Rollover_Crash_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Rollover_Crash_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_Rollover_Crash_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Rollover_Crash_u8_Rx (255)

#define S_Minimum_NET_AB_Rollover_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_Rollover_Crash_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Rollover_Crash_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Rollover_Crash_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrshIntsty */
/* SignalName: rba_Nds_Signal_AB_Crash_Int */

#define S_Minimum_NET_SP0_AB_Crash_Int_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Crash_Int_u8_Rx (7)
#define S_Minimum_APP_SP0_AB_Crash_Int_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Crash_Int_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_AB_Crash_Int; SigMappingKey AB_Crash_Int_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_AB_Crash_Int_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_AB_Crash_Int_SP0_SC0_u8_Rx (7 /* MaxPhysicalValue 7.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Crash_Int_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Crash_Int_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAirBg_b5 */
/* SignalName: rba_Nds_Signal_AB_Stellgliedtest */

#define S_Minimum_NET_SP0_AB_Stellgliedtest_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Stellgliedtest_u8_Rx (1)
#define S_Minimum_APP_SP0_AB_Stellgliedtest_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Stellgliedtest_u8_Rx (255)

#define S_Minimum_NET_AB_Stellgliedtest_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AB_Stellgliedtest_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Stellgliedtest_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Stellgliedtest_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Airbag_02 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stSeatBeltLckDrv */
/* SignalName: rba_Nds_Signal_AB_Gurtschloss_FA */

#define S_Minimum_NET_SP0_AB_Gurtschloss_FA_u8_Rx (0)
#define S_Maximum_NET_SP0_AB_Gurtschloss_FA_u8_Rx (3)
#define S_Minimum_APP_SP0_AB_Gurtschloss_FA_u8_Rx (0)
#define S_Maximum_APP_SP0_AB_Gurtschloss_FA_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_AB_Gurtschloss_FA; SigMappingKey AB_Gurtschloss_FA_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_AB_Gurtschloss_FA_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_AB_Gurtschloss_FA_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AB_Gurtschloss_FA_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AB_Gurtschloss_FA_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Anhaenger_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctTRLR01MsgCnt */
/* SignalName: rba_Nds_Signal_AAG_BZ */

#define S_Minimum_NET_SP0_AAG_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_AAG_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_AAG_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_AAG_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_AAG_BZ; SigMappingKey AAG_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_AAG_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_AAG_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AAG_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AAG_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTrlr_b0 */
/* SignalName: rba_Nds_Signal_AAG_Bremsl_durch_ECD */

#define S_Minimum_NET_SP0_AAG_Bremsl_durch_ECD_u8_Rx (0)
#define S_Maximum_NET_SP0_AAG_Bremsl_durch_ECD_u8_Rx (1)
#define S_Minimum_APP_SP0_AAG_Bremsl_durch_ECD_u8_Rx (0)
#define S_Maximum_APP_SP0_AAG_Bremsl_durch_ECD_u8_Rx (255)

#define S_Minimum_NET_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AAG_Bremsl_durch_ECD_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTrlr_b1 */
/* SignalName: rba_Nds_Signal_AAG_Anhaenger_erkannt */

#define S_Minimum_NET_SP0_AAG_Anhaenger_erkannt_u8_Rx (0)
#define S_Maximum_NET_SP0_AAG_Anhaenger_erkannt_u8_Rx (1)
#define S_Minimum_APP_SP0_AAG_Anhaenger_erkannt_u8_Rx (0)
#define S_Maximum_APP_SP0_AAG_Anhaenger_erkannt_u8_Rx (255)

#define S_Minimum_NET_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AAG_Anhaenger_erkannt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTrlr_b2 */
/* SignalName: rba_Nds_Signal_AAG_Bremslicht_H_def */

#define S_Minimum_NET_SP0_AAG_Bremslicht_H_def_u8_Rx (0)
#define S_Maximum_NET_SP0_AAG_Bremslicht_H_def_u8_Rx (1)
#define S_Minimum_APP_SP0_AAG_Bremslicht_H_def_u8_Rx (0)
#define S_Maximum_APP_SP0_AAG_Bremslicht_H_def_u8_Rx (255)

#define S_Minimum_NET_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_AAG_Bremslicht_H_def_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_BEM_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_BEM01Chksum */
/* SignalName: rba_Nds_Signal_BEM_01_CHK */

#define S_Minimum_NET_SP0_BEM_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_BEM_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_BEM_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_01_CHK; SigMappingKey BEM_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BEM_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BEM_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BEM_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctBEM01MsgCnt */
/* SignalName: rba_Nds_Signal_BEM_01_BZ */

#define S_Minimum_NET_SP0_BEM_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_BEM_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_BEM_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_01_BZ; SigMappingKey BEM_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BEM_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BEM_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BEM_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_pwrAltDes */
/* SignalName: rba_Nds_Signal_BEM_P_Generator */

#define S_Minimum_NET_SP0_BEM_P_Generator_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_P_Generator_u8_Rx (254)
#define S_Minimum_APP_SP0_BEM_P_Generator_u8_Rx (-32768)
#define S_Maximum_APP_SP0_BEM_P_Generator_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_P_Generator; SigMappingKey BEM_P_Generator_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_P_Generator_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BEM_P_Generator_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 12700.0 */)

// CALCULATED

#define S_ShiftFactor_BEM_P_Generator_SP0_SC0_u8_Rx (18)
#define S_AFactor_BEM_P_Generator_SP0_SC0_u8_Rx (0)
#define S_BFactor_BEM_P_Generator_SP0_SC0_u8_Rx (1390717)
#define S_CFactor_BEM_P_Generator_SP0_SC0_u8_Rx (262144)
#define S_DFactor_BEM_P_Generator_SP0_SC0_u8_Rx (0)
#define S_NET_Type_BEM_P_Generator_SP0_SC0_u8_Rx uint8
#define S_APP_Type_BEM_P_Generator_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_BEM_P_Generator_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_BEM_P_Generator_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stNIdlIncr */
/* SignalName: rba_Nds_Signal_BEM_n_LLA */

#define S_Minimum_NET_SP0_BEM_n_LLA_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_n_LLA_u8_Rx (3)
#define S_Minimum_APP_SP0_BEM_n_LLA_u8_Rx (0)
#define S_Maximum_APP_SP0_BEM_n_LLA_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_n_LLA; SigMappingKey BEM_n_LLA_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_n_LLA_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BEM_n_LLA_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BEM_n_LLA_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BEM_n_LLA_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFanDem */
/* SignalName: rba_Nds_Signal_BEM_Anf_KL */

#define S_Minimum_NET_SP0_BEM_Anf_KL_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_Anf_KL_u8_Rx (1)
#define S_Minimum_APP_SP0_BEM_Anf_KL_u8_Rx (0)
#define S_Maximum_APP_SP0_BEM_Anf_KL_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_Anf_KL; SigMappingKey BEM_Anf_KL_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_Anf_KL_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BEM_Anf_KL_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BEM_Anf_KL_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BEM_Anf_KL_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEEMStrtStop */
/* SignalName: rba_Nds_Signal_BEM_StartStopp_Info */

#define S_Minimum_NET_SP0_BEM_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_BEM_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_BEM_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_BEM_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BEM_StartStopp_Info; SigMappingKey BEM_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BEM_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BEM_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BEM_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BEM_StartStopp_Info_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Charisma_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_CHRSM01Chksum */
/* SignalName: rba_Nds_Signal_CHA_01_CHK */

#define S_Minimum_NET_SP0_CHA_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_CHA_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_CHA_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_CHA_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_CHA_01_CHK; SigMappingKey CHA_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_CHA_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_CHA_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_CHA_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_CHA_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctCHRSM01MsgCnt */
/* SignalName: rba_Nds_Signal_CHA_01_BZ */

#define S_Minimum_NET_SP0_CHA_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_CHA_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_CHA_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_CHA_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_CHA_01_BZ; SigMappingKey CHA_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_CHA_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_CHA_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_CHA_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_CHA_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCoDrvPrg */
/* SignalName: rba_Nds_Signal_CHA_Systemstatus */

#define S_Minimum_NET_SP0_CHA_Systemstatus_u8_Rx (0)
#define S_Maximum_NET_SP0_CHA_Systemstatus_u8_Rx (3)
#define S_Minimum_APP_SP0_CHA_Systemstatus_u8_Rx (0)
#define S_Maximum_APP_SP0_CHA_Systemstatus_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_CHA_Systemstatus; SigMappingKey CHA_Systemstatus_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_CHA_Systemstatus_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_CHA_Systemstatus_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_CHA_Systemstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_CHA_Systemstatus_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_numDrvPrgSwt */
/* SignalName: rba_Nds_Signal_CHA_Ziel_FahrPr_MO */

#define S_Minimum_NET_SP0_CHA_Ziel_FahrPr_MO_u8_Rx (0)
#define S_Maximum_NET_SP0_CHA_Ziel_FahrPr_MO_u8_Rx (7)
#define S_Minimum_APP_SP0_CHA_Ziel_FahrPr_MO_u8_Rx (0)
#define S_Maximum_APP_SP0_CHA_Ziel_FahrPr_MO_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_CHA_Ziel_FahrPr_MO; SigMappingKey CHA_Ziel_FahrPr_MO_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_CHA_Ziel_FahrPr_MO_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_CHA_Ziel_FahrPr_MO_SP0_SC0_u8_Rx (7 /* MaxPhysicalValue 7.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_CHA_Ziel_FahrPr_MO_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_CHA_Ziel_FahrPr_MO_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Diagnose_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_lMlgDIA */
/* SignalName: rba_Nds_Signal_KBI_Kilometerstand_Diagnose_01 */

#define S_Minimum_NET_SP0_KBI_Kilometerstand_Diagnose_01_u32_Rx (0)
#define S_Maximum_NET_SP0_KBI_Kilometerstand_Diagnose_01_u32_Rx (1048573)
#define S_Minimum_APP_SP0_KBI_Kilometerstand_Diagnose_01_u32_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_SP0_KBI_Kilometerstand_Diagnose_01_u32_Rx (2147483647)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Kilometerstand_Diagnose_01; SigMappingKey KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx*/

#define S_Minimum_NET_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx (1048573 /* MaxPhysicalValue 1048573.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_KBI_Kilometerstand_Diagnose_01_SP0_SC0_u32_Rx (2147483647)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiYear */
/* SignalName: rba_Nds_Signal_UH_Jahr */

#define S_Minimum_NET_SP0_UH_Jahr_u8_Rx (0)
#define S_Maximum_NET_SP0_UH_Jahr_u8_Rx (127)
#define S_Minimum_APP_SP0_UH_Jahr_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Jahr_u8_Rx (65535)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Jahr; SigMappingKey UH_Jahr_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Jahr_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 2000.0 */)
#define S_Maximum_NET_UH_Jahr_SP0_SC0_u8_Rx (127 /* MaxPhysicalValue 2127.0 */)

// CALCULATED

#define S_ShiftFactor_UH_Jahr_SP0_SC0_u8_Rx (0)
#define S_AFactor_UH_Jahr_SP0_SC0_u8_Rx (2000)
#define S_BFactor_UH_Jahr_SP0_SC0_u8_Rx (1)
#define S_CFactor_UH_Jahr_SP0_SC0_u8_Rx (1)
#define S_DFactor_UH_Jahr_SP0_SC0_u8_Rx (0)
#define S_NET_Type_UH_Jahr_SP0_SC0_u8_Rx uint8
#define S_APP_Type_UH_Jahr_SP0_SC0_u8_Rx uint16

#define S_Minimum_APP_UH_Jahr_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Jahr_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiMonth */
/* SignalName: rba_Nds_Signal_UH_Monat */

#define S_Minimum_NET_SP0_UH_Monat_u8_Rx (1)
#define S_Maximum_NET_SP0_UH_Monat_u8_Rx (12)
#define S_Minimum_APP_SP0_UH_Monat_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Monat_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Monat; SigMappingKey UH_Monat_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Monat_SP0_SC0_u8_Rx (1 /* MinPhysicalValue 1.0 */)
#define S_Maximum_NET_UH_Monat_SP0_SC0_u8_Rx (12 /* MaxPhysicalValue 12.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_UH_Monat_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Monat_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiDay */
/* SignalName: rba_Nds_Signal_UH_Tag */

#define S_Minimum_NET_SP0_UH_Tag_u8_Rx (1)
#define S_Maximum_NET_SP0_UH_Tag_u8_Rx (31)
#define S_Minimum_APP_SP0_UH_Tag_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Tag_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Tag; SigMappingKey UH_Tag_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Tag_SP0_SC0_u8_Rx (1 /* MinPhysicalValue 1.0 */)
#define S_Maximum_NET_UH_Tag_SP0_SC0_u8_Rx (31 /* MaxPhysicalValue 31.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_UH_Tag_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Tag_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiHour */
/* SignalName: rba_Nds_Signal_UH_Stunde */

#define S_Minimum_NET_SP0_UH_Stunde_u8_Rx (0)
#define S_Maximum_NET_SP0_UH_Stunde_u8_Rx (23)
#define S_Minimum_APP_SP0_UH_Stunde_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Stunde_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Stunde; SigMappingKey UH_Stunde_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Stunde_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_UH_Stunde_SP0_SC0_u8_Rx (23 /* MaxPhysicalValue 23.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_UH_Stunde_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Stunde_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiMinute */
/* SignalName: rba_Nds_Signal_UH_Minute */

#define S_Minimum_NET_SP0_UH_Minute_u8_Rx (0)
#define S_Maximum_NET_SP0_UH_Minute_u8_Rx (59)
#define S_Minimum_APP_SP0_UH_Minute_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Minute_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Minute; SigMappingKey UH_Minute_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Minute_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_UH_Minute_SP0_SC0_u8_Rx (59 /* MaxPhysicalValue 59.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_UH_Minute_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Minute_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiScnd */
/* SignalName: rba_Nds_Signal_UH_Sekunde */

#define S_Minimum_NET_SP0_UH_Sekunde_u8_Rx (0)
#define S_Maximum_NET_SP0_UH_Sekunde_u8_Rx (59)
#define S_Minimum_APP_SP0_UH_Sekunde_u8_Rx (0)
#define S_Maximum_APP_SP0_UH_Sekunde_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_UH_Sekunde; SigMappingKey UH_Sekunde_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_UH_Sekunde_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_UH_Sekunde_SP0_SC0_u8_Rx (59 /* MaxPhysicalValue 59.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_UH_Sekunde_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_UH_Sekunde_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_EPB_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_EPB01Chksum */
/* SignalName: rba_Nds_Signal_EPB_01_CHK */

#define S_Minimum_NET_SP0_EPB_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_EPB_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_01_CHK; SigMappingKey EPB_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctEPB01MsgCnt */
/* SignalName: rba_Nds_Signal_EPB_01_BZ */

#define S_Minimum_NET_SP0_EPB_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_EPB_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_01_BZ; SigMappingKey EPB_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPhiSlp */
/* SignalName: rba_Nds_Signal_EPB_QBit_Laengsbeschleunigung */

#define S_Minimum_NET_SP0_EPB_QBit_Laengsbeschleunigung_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_QBit_Laengsbeschleunigung_u8_Rx (1)
#define S_Minimum_APP_SP0_EPB_QBit_Laengsbeschleunigung_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_QBit_Laengsbeschleunigung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_QBit_Laengsbeschleunigung; SigMappingKey EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_QBit_Laengsbeschleunigung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stClthPos */
/* SignalName: rba_Nds_Signal_EPB_QBit_Pedalweg_Kuppl */

#define S_Minimum_NET_SP0_EPB_QBit_Pedalweg_Kuppl_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_QBit_Pedalweg_Kuppl_u8_Rx (1)
#define S_Minimum_APP_SP0_EPB_QBit_Pedalweg_Kuppl_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_QBit_Pedalweg_Kuppl_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_QBit_Pedalweg_Kuppl; SigMappingKey EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_QBit_Pedalweg_Kuppl_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEmgcyDeclDem_b1 */
/* SignalName: rba_Nds_Signal_EPB_Freig_Verzoeg_Anf */

#define S_Minimum_NET_SP0_EPB_Freig_Verzoeg_Anf_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_Freig_Verzoeg_Anf_u8_Rx (1)
#define S_Minimum_APP_SP0_EPB_Freig_Verzoeg_Anf_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_Freig_Verzoeg_Anf_u8_Rx (255)

#define S_Minimum_NET_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_Freig_Verzoeg_Anf_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aPhiSlp */
/* SignalName: rba_Nds_Signal_EPB_Laengsbeschleunigung */

#define S_Minimum_NET_SP0_EPB_Laengsbeschleunigung_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_Laengsbeschleunigung_u8_Rx (254)
#define S_Minimum_APP_SP0_EPB_Laengsbeschleunigung_u8_Rx (-32768)
#define S_Maximum_APP_SP0_EPB_Laengsbeschleunigung_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_Laengsbeschleunigung; SigMappingKey EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -128.0 */)
#define S_Maximum_NET_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 126.0 */)

// CALCULATED

#define S_ShiftFactor_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (0)
#define S_AFactor_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (-128000)
#define S_BFactor_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (1000)
#define S_CFactor_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (1)
#define S_DFactor_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (0)
#define S_NET_Type_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx uint8
#define S_APP_Type_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_EPB_Laengsbeschleunigung_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_rClthPos */
/* SignalName: rba_Nds_Signal_EPB_Pedalweg_Kuppl */

#define S_Minimum_NET_SP0_EPB_Pedalweg_Kuppl_u8_Rx (20)
#define S_Maximum_NET_SP0_EPB_Pedalweg_Kuppl_u8_Rx (230)
#define S_Minimum_APP_SP0_EPB_Pedalweg_Kuppl_u8_Rx (-32768)
#define S_Maximum_APP_SP0_EPB_Pedalweg_Kuppl_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_Pedalweg_Kuppl; SigMappingKey EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (20 /* MinPhysicalValue 8.0 */)
#define S_Maximum_NET_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (230 /* MaxPhysicalValue 92.0 */)

// CALCULATED

#define S_ShiftFactor_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (13)
#define S_AFactor_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (0)
#define S_BFactor_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (268435)
#define S_CFactor_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (8192)
#define S_DFactor_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (0)
#define S_NET_Type_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx uint8
#define S_APP_Type_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_EPB_Pedalweg_Kuppl_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEPBErr */
/* SignalName: rba_Nds_Signal_EPB_Fehlerstatus */

#define S_Minimum_NET_SP0_EPB_Fehlerstatus_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_Fehlerstatus_u8_Rx (3)
#define S_Minimum_APP_SP0_EPB_Fehlerstatus_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_Fehlerstatus_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_Fehlerstatus; SigMappingKey EPB_Fehlerstatus_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_Fehlerstatus_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_Fehlerstatus_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_Fehlerstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_Fehlerstatus_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEPBDem */
/* SignalName: rba_Nds_Signal_EPB_Schalterposition */

#define S_Minimum_NET_SP0_EPB_Schalterposition_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_Schalterposition_u8_Rx (3)
#define S_Minimum_APP_SP0_EPB_Schalterposition_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_Schalterposition_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_Schalterposition; SigMappingKey EPB_Schalterposition_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_Schalterposition_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_Schalterposition_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_Schalterposition_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_Schalterposition_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEPBDem01 */
/* SignalName: rba_Nds_Signal_EPB_Schalterposition */

#define S_Minimum_NET_SP1_EPB_Schalterposition_u8_Rx (0)
#define S_Maximum_NET_SP1_EPB_Schalterposition_u8_Rx (3)
#define S_Minimum_APP_SP1_EPB_Schalterposition_u8_Rx (0)
#define S_Maximum_APP_SP1_EPB_Schalterposition_u8_Rx (255)

#define S_Minimum_NET_EPB_Schalterposition_SP1_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_Schalterposition_SP1_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_Schalterposition_SP1_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_Schalterposition_SP1_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEPBDem_b2 */
/* SignalName: rba_Nds_Signal_EPB_QBit_Schalterpos */

#define S_Minimum_NET_SP0_EPB_QBit_Schalterpos_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_QBit_Schalterpos_u8_Rx (1)
#define S_Minimum_APP_SP0_EPB_QBit_Schalterpos_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_QBit_Schalterpos_u8_Rx (255)

#define S_Minimum_NET_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_QBit_Schalterpos_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEPB */
/* SignalName: rba_Nds_Signal_EPB_Status */

#define S_Minimum_NET_SP0_EPB_Status_u8_Rx (0)
#define S_Maximum_NET_SP0_EPB_Status_u8_Rx (3)
#define S_Minimum_APP_SP0_EPB_Status_u8_Rx (0)
#define S_Maximum_APP_SP0_EPB_Status_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_EPB_Status; SigMappingKey EPB_Status_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_EPB_Status_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_EPB_Status_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EPB_Status_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EPB_Status_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_ESP_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ESP01Chksum */
/* SignalName: rba_Nds_Signal_ESP_01_CHK */

#define S_Minimum_NET_SP0_ESP_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_ESP_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_01_CHK; SigMappingKey ESP_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctESP01MsgCnt */
/* SignalName: rba_Nds_Signal_ESP_01_BZ */

#define S_Minimum_NET_SP0_ESP_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_ESP_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_01_BZ; SigMappingKey ESP_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqInrTCSLead */
/* SignalName: rba_Nds_Signal_ASR_Moment_langsam */

#define S_Minimum_NET_SP0_ASR_Moment_langsam_u16_Rx (0)
#define S_Maximum_NET_SP0_ASR_Moment_langsam_u16_Rx (1021)
#define S_Minimum_APP_SP0_ASR_Moment_langsam_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ASR_Moment_langsam_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ASR_Moment_langsam; SigMappingKey ASR_Moment_langsam_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ASR_Moment_langsam_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ASR_Moment_langsam_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 1021.0 */)

// CALCULATED

#define S_ShiftFactor_ASR_Moment_langsam_SP0_SC0_u16_Rx (0)
#define S_AFactor_ASR_Moment_langsam_SP0_SC0_u16_Rx (0)
#define S_BFactor_ASR_Moment_langsam_SP0_SC0_u16_Rx (10)
#define S_CFactor_ASR_Moment_langsam_SP0_SC0_u16_Rx (1)
#define S_DFactor_ASR_Moment_langsam_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ASR_Moment_langsam_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ASR_Moment_langsam_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ASR_Moment_langsam_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ASR_Moment_langsam_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqInrTCSDCSDes */
/* SignalName: rba_Nds_Signal_ASR_MSR_Moment_schnell */

#define S_Minimum_NET_SP0_ASR_MSR_Moment_schnell_u16_Rx (0)
#define S_Maximum_NET_SP0_ASR_MSR_Moment_schnell_u16_Rx (1021)
#define S_Minimum_APP_SP0_ASR_MSR_Moment_schnell_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ASR_MSR_Moment_schnell_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ASR_MSR_Moment_schnell; SigMappingKey ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 1021.0 */)

// CALCULATED

#define S_ShiftFactor_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (0)
#define S_AFactor_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (0)
#define S_BFactor_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (10)
#define S_CFactor_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (1)
#define S_DFactor_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ASR_MSR_Moment_schnell_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vVeh */
/* SignalName: rba_Nds_Signal_ESP_v_Signal */

#define S_Minimum_NET_SP0_ESP_v_Signal_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_v_Signal_u16_Rx (65532)
#define S_Minimum_APP_SP0_ESP_v_Signal_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_v_Signal_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_v_Signal; SigMappingKey ESP_v_Signal_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_v_Signal_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_v_Signal_SP0_SC0_u16_Rx (65532 /* MaxPhysicalValue 655.32 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_v_Signal_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_v_Signal_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b8 */
/* SignalName: rba_Nds_Signal_ASR_Tastung_passiv */

#define S_Minimum_NET_SP0_ASR_Tastung_passiv_u8_Rx (0)
#define S_Maximum_NET_SP0_ASR_Tastung_passiv_u8_Rx (1)
#define S_Minimum_APP_SP0_ASR_Tastung_passiv_u8_Rx (0)
#define S_Maximum_APP_SP0_ASR_Tastung_passiv_u8_Rx (65535)

#define S_Minimum_NET_ASR_Tastung_passiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ASR_Tastung_passiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ASR_Tastung_passiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ASR_Tastung_passiv_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b9 */
/* SignalName: rba_Nds_Signal_ESP_Tastung_passiv */

#define S_Minimum_NET_SP0_ESP_Tastung_passiv_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Tastung_passiv_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Tastung_passiv_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Tastung_passiv_u8_Rx (65535)

#define S_Minimum_NET_ESP_Tastung_passiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Tastung_passiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Tastung_passiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Tastung_passiv_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b6 */
/* SignalName: rba_Nds_Signal_ESP_Systemstatus */

#define S_Minimum_NET_SP0_ESP_Systemstatus_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Systemstatus_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Systemstatus_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Systemstatus_u8_Rx (65535)

#define S_Minimum_NET_ESP_Systemstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Systemstatus_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Systemstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Systemstatus_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlAccLim_b0 */
/* SignalName: rba_Nds_Signal_OBD_Schlechtweg */

#define S_Minimum_NET_SP0_OBD_Schlechtweg_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_Schlechtweg_u8_Rx (1)
#define S_Minimum_APP_SP0_OBD_Schlechtweg_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_Schlechtweg_u8_Rx (255)

#define S_Minimum_NET_OBD_Schlechtweg_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_OBD_Schlechtweg_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_Schlechtweg_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_Schlechtweg_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlAccLim_b1 */
/* SignalName: rba_Nds_Signal_OBD_QBit_Schlechtweg */

#define S_Minimum_NET_SP0_OBD_QBit_Schlechtweg_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_QBit_Schlechtweg_u8_Rx (1)
#define S_Minimum_APP_SP0_OBD_QBit_Schlechtweg_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_QBit_Schlechtweg_u8_Rx (255)

#define S_Minimum_NET_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_QBit_Schlechtweg_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stVehVErr */
/* SignalName: rba_Nds_Signal_ESP_QBit_v_Signal */

#define S_Minimum_NET_SP0_ESP_QBit_v_Signal_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_QBit_v_Signal_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_QBit_v_Signal_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_QBit_v_Signal_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_QBit_v_Signal; SigMappingKey ESP_QBit_v_Signal_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_QBit_v_Signal_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_QBit_v_Signal_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_QBit_v_Signal_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_QBit_v_Signal_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b2 */
/* SignalName: rba_Nds_Signal_ABS_Bremsung */

#define S_Minimum_NET_SP0_ABS_Bremsung_u8_Rx (0)
#define S_Maximum_NET_SP0_ABS_Bremsung_u8_Rx (1)
#define S_Minimum_APP_SP0_ABS_Bremsung_u8_Rx (0)
#define S_Maximum_APP_SP0_ABS_Bremsung_u8_Rx (65535)

#define S_Minimum_NET_ABS_Bremsung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ABS_Bremsung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ABS_Bremsung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ABS_Bremsung_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stESPDem_b0 */
/* SignalName: rba_Nds_Signal_ASR_Anf */

#define S_Minimum_NET_SP0_ASR_Anf_u8_Rx (0)
#define S_Maximum_NET_SP0_ASR_Anf_u8_Rx (1)
#define S_Minimum_APP_SP0_ASR_Anf_u8_Rx (0)
#define S_Maximum_APP_SP0_ASR_Anf_u8_Rx (255)

#define S_Minimum_NET_ASR_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ASR_Anf_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ASR_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ASR_Anf_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stESPDem_b1 */
/* SignalName: rba_Nds_Signal_MSR_Anf */

#define S_Minimum_NET_SP0_MSR_Anf_u8_Rx (0)
#define S_Maximum_NET_SP0_MSR_Anf_u8_Rx (1)
#define S_Minimum_APP_SP0_MSR_Anf_u8_Rx (0)
#define S_Maximum_APP_SP0_MSR_Anf_u8_Rx (255)

#define S_Minimum_NET_MSR_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_MSR_Anf_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_MSR_Anf_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_MSR_Anf_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b7 */
/* SignalName: rba_Nds_Signal_EBV_Eingriff */

#define S_Minimum_NET_SP0_EBV_Eingriff_u8_Rx (0)
#define S_Maximum_NET_SP0_EBV_Eingriff_u8_Rx (1)
#define S_Minimum_APP_SP0_EBV_Eingriff_u8_Rx (0)
#define S_Maximum_APP_SP0_EBV_Eingriff_u8_Rx (65535)

#define S_Minimum_NET_EBV_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EBV_Eingriff_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EBV_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EBV_Eingriff_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b3 */
/* SignalName: rba_Nds_Signal_EDS_Eingriff */

#define S_Minimum_NET_SP0_EDS_Eingriff_u8_Rx (0)
#define S_Maximum_NET_SP0_EDS_Eingriff_u8_Rx (1)
#define S_Minimum_APP_SP0_EDS_Eingriff_u8_Rx (0)
#define S_Maximum_APP_SP0_EDS_Eingriff_u8_Rx (65535)

#define S_Minimum_NET_EDS_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_EDS_Eingriff_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_EDS_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_EDS_Eingriff_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrk_b4 */
/* SignalName: rba_Nds_Signal_ESP_Eingriff */

#define S_Minimum_NET_SP0_ESP_Eingriff_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Eingriff_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Eingriff_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Eingriff_u8_Rx (65535)

#define S_Minimum_NET_ESP_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Eingriff_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Eingriff_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stASPActv */
/* SignalName: rba_Nds_Signal_ESP_ASP */

#define S_Minimum_NET_SP0_ESP_ASP_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_ASP_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_ASP_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_ASP_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_ASP; SigMappingKey ESP_ASP_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_ASP_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_ASP_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_ASP_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_ASP_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_ESP_02 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ESP02Chksum */
/* SignalName: rba_Nds_Signal_ESP_02_CHK */

#define S_Minimum_NET_SP0_ESP_02_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_02_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_ESP_02_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_02_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_02_CHK; SigMappingKey ESP_02_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_02_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_02_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_02_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_02_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctESP02MsgCnt */
/* SignalName: rba_Nds_Signal_ESP_02_BZ */

#define S_Minimum_NET_SP0_ESP_02_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_02_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_ESP_02_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_02_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_02_BZ; SigMappingKey ESP_02_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_02_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_02_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_02_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_02_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stALng */
/* SignalName: rba_Nds_Signal_ESP_QBit_Laengsbeschl */

#define S_Minimum_NET_SP0_ESP_QBit_Laengsbeschl_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_QBit_Laengsbeschl_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_QBit_Laengsbeschl_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_QBit_Laengsbeschl_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_QBit_Laengsbeschl; SigMappingKey ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_QBit_Laengsbeschl_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTrnvrsAcc_b0 */
/* SignalName: rba_Nds_Signal_ESP_QBit_Querb */

#define S_Minimum_NET_SP0_ESP_QBit_Querb_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_QBit_Querb_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_QBit_Querb_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_QBit_Querb_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_QBit_Querb; SigMappingKey ESP_QBit_Querb_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_QBit_Querb_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_QBit_Querb_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_QBit_Querb_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_QBit_Querb_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stHalt */
/* SignalName: rba_Nds_Signal_ESP_Stillstandsflag */

#define S_Minimum_NET_SP0_ESP_Stillstandsflag_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Stillstandsflag_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Stillstandsflag_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Stillstandsflag_u8_Rx (255)

#define S_Minimum_NET_ESP_Stillstandsflag_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Stillstandsflag_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Stillstandsflag_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Stillstandsflag_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aTrnvrs */
/* SignalName: rba_Nds_Signal_ESP_Querbeschleunigung */

#define S_Minimum_NET_SP0_ESP_Querbeschleunigung_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Querbeschleunigung_u8_Rx (254)
#define S_Minimum_APP_SP0_ESP_Querbeschleunigung_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_Querbeschleunigung_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Querbeschleunigung; SigMappingKey ESP_Querbeschleunigung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -1.27 */)
#define S_Maximum_NET_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 1.27 */)

// CALCULATED

#define S_ShiftFactor_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (22)
#define S_AFactor_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (-532676612)
#define S_BFactor_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (4194304)
#define S_CFactor_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (4194304)
#define S_DFactor_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ESP_Querbeschleunigung_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ESP_Querbeschleunigung_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ESP_Querbeschleunigung_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aLng */
/* SignalName: rba_Nds_Signal_ESP_Laengsbeschl */

#define S_Minimum_NET_SP0_ESP_Laengsbeschl_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_Laengsbeschl_u16_Rx (1021)
#define S_Minimum_APP_SP0_ESP_Laengsbeschl_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_Laengsbeschl_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Laengsbeschl; SigMappingKey ESP_Laengsbeschl_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_Laengsbeschl_SP0_SC0_u16_Rx (0 /* MinPhysicalValue -16.0 */)
#define S_Maximum_NET_ESP_Laengsbeschl_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 15.90625 */)

// CALCULATED

#define S_ShiftFactor_ESP_Laengsbeschl_SP0_SC0_u16_Rx (2)
#define S_AFactor_ESP_Laengsbeschl_SP0_SC0_u16_Rx (-64000)
#define S_BFactor_ESP_Laengsbeschl_SP0_SC0_u16_Rx (125)
#define S_CFactor_ESP_Laengsbeschl_SP0_SC0_u16_Rx (4)
#define S_DFactor_ESP_Laengsbeschl_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_Laengsbeschl_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_Laengsbeschl_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_Laengsbeschl_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_Laengsbeschl_SP0_SC0_u16_Rx (32767)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_ESP_03 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ESP03Chksum */
/* SignalName: rba_Nds_Signal_ESP_03_CHK */

#define S_Minimum_NET_SP0_ESP_03_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_03_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_ESP_03_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_03_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_03_CHK; SigMappingKey ESP_03_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_03_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_03_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_03_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_03_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctESP03MsgCnt */
/* SignalName: rba_Nds_Signal_ESP_03_BZ */

#define S_Minimum_NET_SP0_ESP_03_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_03_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_ESP_03_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_03_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_03_BZ; SigMappingKey ESP_03_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_03_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_03_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_03_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_03_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlDir_b0 */
/* SignalName: rba_Nds_Signal_ESP_VL_FR */

#define S_Minimum_NET_SP0_ESP_VL_FR_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_VL_FR_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_VL_FR_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_VL_FR_u8_Rx (255)

#define S_Minimum_NET_ESP_VL_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_VL_FR_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_VL_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_VL_FR_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlDir_b1 */
/* SignalName: rba_Nds_Signal_ESP_VR_FR */

#define S_Minimum_NET_SP0_ESP_VR_FR_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_VR_FR_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_VR_FR_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_VR_FR_u8_Rx (255)

#define S_Minimum_NET_ESP_VR_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_VR_FR_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_VR_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_VR_FR_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlDir_b2 */
/* SignalName: rba_Nds_Signal_ESP_HL_FR */

#define S_Minimum_NET_SP0_ESP_HL_FR_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_HL_FR_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_HL_FR_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_HL_FR_u8_Rx (255)

#define S_Minimum_NET_ESP_HL_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_HL_FR_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_HL_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_HL_FR_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlDir_b3 */
/* SignalName: rba_Nds_Signal_ESP_HR_FR */

#define S_Minimum_NET_SP0_ESP_HR_FR_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_HR_FR_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_HR_FR_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_HR_FR_u8_Rx (255)

#define S_Minimum_NET_ESP_HR_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_HR_FR_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_HR_FR_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_HR_FR_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vWhlFrtL */
/* SignalName: rba_Nds_Signal_ESP_VL_Radgeschw */

#define S_Minimum_NET_SP0_ESP_VL_Radgeschw_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_VL_Radgeschw_u16_Rx (4092)
#define S_Minimum_APP_SP0_ESP_VL_Radgeschw_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_VL_Radgeschw_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_VL_Radgeschw; SigMappingKey ESP_VL_Radgeschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (4092 /* MaxPhysicalValue 409.2 */)

// CALCULATED

#define S_ShiftFactor_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (12)
#define S_AFactor_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (40960)
#define S_CFactor_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (4096)
#define S_DFactor_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_VL_Radgeschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_VL_Radgeschw_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_VL_Radgeschw_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vWhlFrtR */
/* SignalName: rba_Nds_Signal_ESP_VR_Radgeschw */

#define S_Minimum_NET_SP0_ESP_VR_Radgeschw_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_VR_Radgeschw_u16_Rx (4092)
#define S_Minimum_APP_SP0_ESP_VR_Radgeschw_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_VR_Radgeschw_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_VR_Radgeschw; SigMappingKey ESP_VR_Radgeschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (4092 /* MaxPhysicalValue 409.2 */)

// CALCULATED

#define S_ShiftFactor_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (12)
#define S_AFactor_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (40960)
#define S_CFactor_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (4096)
#define S_DFactor_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_VR_Radgeschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_VR_Radgeschw_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_VR_Radgeschw_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vWhlRrL */
/* SignalName: rba_Nds_Signal_ESP_HL_Radgeschw */

#define S_Minimum_NET_SP0_ESP_HL_Radgeschw_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_HL_Radgeschw_u16_Rx (4092)
#define S_Minimum_APP_SP0_ESP_HL_Radgeschw_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_HL_Radgeschw_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_HL_Radgeschw; SigMappingKey ESP_HL_Radgeschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (4092 /* MaxPhysicalValue 409.2 */)

// CALCULATED

#define S_ShiftFactor_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (12)
#define S_AFactor_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (40960)
#define S_CFactor_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (4096)
#define S_DFactor_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_HL_Radgeschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_HL_Radgeschw_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_HL_Radgeschw_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vWhlRrR */
/* SignalName: rba_Nds_Signal_ESP_HR_Radgeschw */

#define S_Minimum_NET_SP0_ESP_HR_Radgeschw_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_HR_Radgeschw_u16_Rx (4092)
#define S_Minimum_APP_SP0_ESP_HR_Radgeschw_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_HR_Radgeschw_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_HR_Radgeschw; SigMappingKey ESP_HR_Radgeschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (4092 /* MaxPhysicalValue 409.2 */)

// CALCULATED

#define S_ShiftFactor_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (12)
#define S_AFactor_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (40960)
#define S_CFactor_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (4096)
#define S_DFactor_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_HR_Radgeschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_HR_Radgeschw_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_HR_Radgeschw_SP0_SC0_u16_Rx (32767)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_ESP_05 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ESP05Chksum */
/* SignalName: rba_Nds_Signal_ESP_05_CHK */

#define S_Minimum_NET_SP0_ESP_05_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_05_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_ESP_05_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_05_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_05_CHK; SigMappingKey ESP_05_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_05_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_05_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_05_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_05_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctESP05MsgCnt */
/* SignalName: rba_Nds_Signal_ESP_05_BZ */

#define S_Minimum_NET_SP0_ESP_05_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_05_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_ESP_05_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_05_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_05_BZ; SigMappingKey ESP_05_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_05_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_05_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_05_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_05_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPBrk */
/* SignalName: rba_Nds_Signal_ESP_QBit_Bremsdruck */

#define S_Minimum_NET_SP0_ESP_QBit_Bremsdruck_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_QBit_Bremsdruck_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_QBit_Bremsdruck_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_QBit_Bremsdruck_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_QBit_Bremsdruck; SigMappingKey ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_QBit_Bremsdruck_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b7 */
/* SignalName: rba_Nds_Signal_ESP_QBit_Fahrer_bremst */

#define S_Minimum_NET_SP0_ESP_QBit_Fahrer_bremst_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_QBit_Fahrer_bremst_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_QBit_Fahrer_bremst_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_QBit_Fahrer_bremst_u8_Rx (255)

#define S_Minimum_NET_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_QBit_Fahrer_bremst_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkBstLP */
/* SignalName: rba_Nds_Signal_ESP_Schwelle_Unterdruck */

#define S_Minimum_NET_SP0_ESP_Schwelle_Unterdruck_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Schwelle_Unterdruck_u8_Rx (3)
#define S_Minimum_APP_SP0_ESP_Schwelle_Unterdruck_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Schwelle_Unterdruck_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Schwelle_Unterdruck; SigMappingKey ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Schwelle_Unterdruck_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_pBrkWiSign */
/* SignalName: rba_Nds_Signal_ESP_Bremsdruck */

#define S_Minimum_NET_SP0_ESP_Bremsdruck_u16_Rx (0)
#define S_Maximum_NET_SP0_ESP_Bremsdruck_u16_Rx (1022)
#define S_Minimum_APP_SP0_ESP_Bremsdruck_u16_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_Bremsdruck_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Bremsdruck; SigMappingKey ESP_Bremsdruck_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_ESP_Bremsdruck_SP0_SC0_u16_Rx (0 /* MinPhysicalValue -30.0 */)
#define S_Maximum_NET_ESP_Bremsdruck_SP0_SC0_u16_Rx (1022 /* MaxPhysicalValue 276.6 */)

// CALCULATED

#define S_ShiftFactor_ESP_Bremsdruck_SP0_SC0_u16_Rx (11)
#define S_AFactor_ESP_Bremsdruck_SP0_SC0_u16_Rx (-6144000)
#define S_BFactor_ESP_Bremsdruck_SP0_SC0_u16_Rx (61440)
#define S_CFactor_ESP_Bremsdruck_SP0_SC0_u16_Rx (2048)
#define S_DFactor_ESP_Bremsdruck_SP0_SC0_u16_Rx (0)
#define S_NET_Type_ESP_Bremsdruck_SP0_SC0_u16_Rx uint16
#define S_APP_Type_ESP_Bremsdruck_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_ESP_Bremsdruck_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_ESP_Bremsdruck_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b3 */
/* SignalName: rba_Nds_Signal_ESP_Fahrer_bremst */

#define S_Minimum_NET_SP0_ESP_Fahrer_bremst_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Fahrer_bremst_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Fahrer_bremst_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Fahrer_bremst_u8_Rx (255)

#define S_Minimum_NET_ESP_Fahrer_bremst_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Fahrer_bremst_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Fahrer_bremst_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Fahrer_bremst_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b0 */
/* SignalName: rba_Nds_Signal_ESP_Verz_TSK_aktiv */

#define S_Minimum_NET_SP0_ESP_Verz_TSK_aktiv_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Verz_TSK_aktiv_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Verz_TSK_aktiv_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Verz_TSK_aktiv_u8_Rx (255)

#define S_Minimum_NET_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Verz_TSK_aktiv_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stADSActv */
/* SignalName: rba_Nds_Signal_ESP_Lenkeingriff_ADS */

#define S_Minimum_NET_SP0_ESP_Lenkeingriff_ADS_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Lenkeingriff_ADS_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Lenkeingriff_ADS_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Lenkeingriff_ADS_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Lenkeingriff_ADS; SigMappingKey ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Lenkeingriff_ADS_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b4 */
/* SignalName: rba_Nds_Signal_ESP_Konsistenz_TSK */

#define S_Minimum_NET_SP0_ESP_Konsistenz_TSK_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Konsistenz_TSK_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Konsistenz_TSK_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Konsistenz_TSK_u8_Rx (255)

#define S_Minimum_NET_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Konsistenz_TSK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAWV2Actv */
/* SignalName: rba_Nds_Signal_ESP_Bremsruck_AWV2 */

#define S_Minimum_NET_SP0_ESP_Bremsruck_AWV2_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Bremsruck_AWV2_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Bremsruck_AWV2_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Bremsruck_AWV2_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Bremsruck_AWV2; SigMappingKey ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Bremsruck_AWV2_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b6 */
/* SignalName: rba_Nds_Signal_ECD_Fehler */

#define S_Minimum_NET_SP0_ECD_Fehler_u8_Rx (0)
#define S_Maximum_NET_SP0_ECD_Fehler_u8_Rx (1)
#define S_Minimum_APP_SP0_ECD_Fehler_u8_Rx (0)
#define S_Maximum_APP_SP0_ECD_Fehler_u8_Rx (255)

#define S_Minimum_NET_ECD_Fehler_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ECD_Fehler_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ECD_Fehler_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ECD_Fehler_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b5 */
/* SignalName: rba_Nds_Signal_ECD_nicht_verfuegbar */

#define S_Minimum_NET_SP0_ECD_nicht_verfuegbar_u8_Rx (0)
#define S_Maximum_NET_SP0_ECD_nicht_verfuegbar_u8_Rx (1)
#define S_Minimum_APP_SP0_ECD_nicht_verfuegbar_u8_Rx (0)
#define S_Maximum_APP_SP0_ECD_nicht_verfuegbar_u8_Rx (255)

#define S_Minimum_NET_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ECD_nicht_verfuegbar_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b1 */
/* SignalName: rba_Nds_Signal_ESP_Status_Bremsentemp */

#define S_Minimum_NET_SP0_ESP_Status_Bremsentemp_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Status_Bremsentemp_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Status_Bremsentemp_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Status_Bremsentemp_u8_Rx (255)

#define S_Minimum_NET_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Status_Bremsentemp_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stHDCActv */
/* SignalName: rba_Nds_Signal_ESP_HDC_Standby */

#define S_Minimum_NET_SP0_ESP_HDC_Standby_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_HDC_Standby_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_HDC_Standby_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_HDC_Standby_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_HDC_Standby; SigMappingKey ESP_HDC_Standby_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_HDC_Standby_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_HDC_Standby_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_HDC_Standby_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_HDC_Standby_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRevDrv */
/* SignalName: rba_Nds_Signal_ESP_Rueckwaertsfahrt_erkannt */

#define S_Minimum_NET_SP0_ESP_Rueckwaertsfahrt_erkannt_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Rueckwaertsfahrt_erkannt_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Rueckwaertsfahrt_erkannt_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Rueckwaertsfahrt_erkannt_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Rueckwaertsfahrt_erkannt; SigMappingKey ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Rueckwaertsfahrt_erkannt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkStrtStop */
/* SignalName: rba_Nds_Signal_ESP_StartStopp_Info */

#define S_Minimum_NET_SP0_ESP_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_ESP_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_StartStopp_Info; SigMappingKey ESP_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_pBrkBstLP */
/* SignalName: rba_Nds_Signal_ESP_BKV_Unterdruck */

#define S_Minimum_NET_SP0_ESP_BKV_Unterdruck_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_BKV_Unterdruck_u8_Rx (64)
#define S_Minimum_APP_SP0_ESP_BKV_Unterdruck_u8_Rx (-32768)
#define S_Maximum_APP_SP0_ESP_BKV_Unterdruck_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_BKV_Unterdruck; SigMappingKey ESP_BKV_Unterdruck_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (64 /* MaxPhysicalValue 256.0 */)

// CALCULATED

#define S_ShiftFactor_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (0)
#define S_AFactor_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (0)
#define S_BFactor_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (4)
#define S_CFactor_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (1)
#define S_DFactor_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (0)
#define S_NET_Type_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx uint8
#define S_APP_Type_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_ESP_BKV_Unterdruck_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stHydAutoHld */
/* SignalName: rba_Nds_Signal_ESP_Autohold_aktiv */

#define S_Minimum_NET_SP0_ESP_Autohold_aktiv_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Autohold_aktiv_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Autohold_aktiv_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Autohold_aktiv_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Autohold_aktiv; SigMappingKey ESP_Autohold_aktiv_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Autohold_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Autohold_aktiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Autohold_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Autohold_aktiv_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECDBrkLght */
/* SignalName: rba_Nds_Signal_ECD_Bremslicht */

#define S_Minimum_NET_SP0_ECD_Bremslicht_u8_Rx (0)
#define S_Maximum_NET_SP0_ECD_Bremslicht_u8_Rx (1)
#define S_Minimum_APP_SP0_ECD_Bremslicht_u8_Rx (0)
#define S_Maximum_APP_SP0_ECD_Bremslicht_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ECD_Bremslicht; SigMappingKey ECD_Bremslicht_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ECD_Bremslicht_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ECD_Bremslicht_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ECD_Bremslicht_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ECD_Bremslicht_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stECD_b2 */
/* SignalName: rba_Nds_Signal_ESP_Status_Bremsdruck */

#define S_Minimum_NET_SP0_ESP_Status_Bremsdruck_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Status_Bremsdruck_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_Status_Bremsdruck_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Status_Bremsdruck_u8_Rx (255)

#define S_Minimum_NET_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Status_Bremsdruck_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Einheiten_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stMlgDsplUn */
/* SignalName: rba_Nds_Signal_KBI_Einheit_Streckenanz */

#define S_Minimum_NET_SP0_KBI_Einheit_Streckenanz_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Einheit_Streckenanz_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Einheit_Streckenanz_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Einheit_Streckenanz_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Einheit_Streckenanz; SigMappingKey KBI_Einheit_Streckenanz_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Einheit_Streckenanz_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Einheit_Streckenanz_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Einheit_Streckenanz_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Einheit_Streckenanz_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Gateway_05 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b0 */
/* SignalName: rba_Nds_Signal_BCM1_02_alt */

#define S_Minimum_NET_SP0_BCM1_02_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_02_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_02_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_02_alt_u8_Rx (255)

#define S_Minimum_NET_BCM1_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_02_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_02_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_BCM1_02_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_BCM1_02_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_02_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_BCM1_02_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b3 */
/* SignalName: rba_Nds_Signal_Wischer_01_alt */

#define S_Minimum_NET_SP0_Wischer_01_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_Wischer_01_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_Wischer_01_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_Wischer_01_alt_u8_Rx (255)

#define S_Minimum_NET_Wischer_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_Wischer_01_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Wischer_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Wischer_01_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_Wischer_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_Wischer_01_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Wischer_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_Wischer_01_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b5 */
/* SignalName: rba_Nds_Signal_BCM1_01_alt */

#define S_Minimum_NET_SP0_BCM1_01_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_01_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_01_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_01_alt_u8_Rx (255)

#define S_Minimum_NET_BCM1_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_01_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_01_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_BCM1_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_BCM1_01_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_BCM1_01_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b4 */
/* SignalName: rba_Nds_Signal_ESP_07_alt */

#define S_Minimum_NET_SP0_ESP_07_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_07_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_ESP_07_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_07_alt_u8_Rx (255)

#define S_Minimum_NET_ESP_07_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ESP_07_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_07_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_07_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_ESP_07_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_ESP_07_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_07_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_ESP_07_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTSGTOut_b0 */
/* SignalName: rba_Nds_Signal_TSG_BT_1_alt */

#define S_Minimum_NET_SP0_TSG_BT_1_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_TSG_BT_1_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_TSG_BT_1_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_TSG_BT_1_alt_u8_Rx (255)

#define S_Minimum_NET_TSG_BT_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_TSG_BT_1_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_TSG_BT_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_TSG_BT_1_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTSGTOut_b1 */
/* SignalName: rba_Nds_Signal_TSG_HL_1_alt */

#define S_Minimum_NET_SP0_TSG_HL_1_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_TSG_HL_1_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_TSG_HL_1_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_TSG_HL_1_alt_u8_Rx (255)

#define S_Minimum_NET_TSG_HL_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_TSG_HL_1_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_TSG_HL_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_TSG_HL_1_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTSGTOut_b2 */
/* SignalName: rba_Nds_Signal_TSG_HR_1_alt */

#define S_Minimum_NET_SP0_TSG_HR_1_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_TSG_HR_1_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_TSG_HR_1_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_TSG_HR_1_alt_u8_Rx (255)

#define S_Minimum_NET_TSG_HR_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_TSG_HR_1_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_TSG_HR_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_TSG_HR_1_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b1 */
/* SignalName: rba_Nds_Signal_Klima_Sensor_02_alt */

#define S_Minimum_NET_SP0_Klima_Sensor_02_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_Klima_Sensor_02_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_Klima_Sensor_02_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_Klima_Sensor_02_alt_u8_Rx (255)

#define S_Minimum_NET_Klima_Sensor_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_Klima_Sensor_02_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Klima_Sensor_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Klima_Sensor_02_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_Klima_Sensor_02_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_Klima_Sensor_02_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Klima_Sensor_02_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_Klima_Sensor_02_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b2 */
/* SignalName: rba_Nds_Signal_TSG_FT_1_alt */

#define S_Minimum_NET_SP0_TSG_FT_1_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_TSG_FT_1_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_TSG_FT_1_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_TSG_FT_1_alt_u8_Rx (255)

#define S_Minimum_NET_TSG_FT_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_TSG_FT_1_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_TSG_FT_1_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_TSG_FT_1_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_TSG_FT_1_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_TSG_FT_1_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_TSG_FT_1_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_TSG_FT_1_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stQSPTOut */
/* SignalName: rba_Nds_Signal_QSP_01_alt */

#define S_Minimum_NET_SP0_QSP_01_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_QSP_01_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_QSP_01_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_QSP_01_alt_u8_Rx (255)

#define S_Minimum_NET_QSP_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_QSP_01_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_QSP_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_QSP_01_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_QSP_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_QSP_01_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_QSP_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_QSP_01_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b6 */
/* SignalName: rba_Nds_Signal_Parkhilfe_01_alt */

#define S_Minimum_NET_SP0_Parkhilfe_01_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_Parkhilfe_01_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_Parkhilfe_01_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_Parkhilfe_01_alt_u8_Rx (255)

#define S_Minimum_NET_Parkhilfe_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_Parkhilfe_01_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Parkhilfe_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Parkhilfe_01_alt_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_Parkhilfe_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_Parkhilfe_01_alt_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Parkhilfe_01_alt_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_Parkhilfe_01_alt_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFATOut_b1 */
/* SignalName: rba_Nds_Signal_Fahrwerk_02_alt */

#define S_Minimum_NET_SP0_Fahrwerk_02_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_Fahrwerk_02_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_Fahrwerk_02_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_Fahrwerk_02_alt_u8_Rx (255)

#define S_Minimum_NET_Fahrwerk_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_Fahrwerk_02_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Fahrwerk_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Fahrwerk_02_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stHood_b0 */
/* SignalName: rba_Nds_Signal_BCM1_MH_WIV_Schalter */

#define S_Minimum_NET_SP0_BCM1_MH_WIV_Schalter_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_MH_WIV_Schalter_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_MH_WIV_Schalter_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_MH_WIV_Schalter_u8_Rx (255)

#define S_Minimum_NET_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_MH_WIV_Schalter_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWiper */
/* SignalName: rba_Nds_Signal_Wischer_vorne_aktiv */

#define S_Minimum_NET_SP0_Wischer_vorne_aktiv_u8_Rx (0)
#define S_Maximum_NET_SP0_Wischer_vorne_aktiv_u8_Rx (1)
#define S_Minimum_APP_SP0_Wischer_vorne_aktiv_u8_Rx (0)
#define S_Maximum_APP_SP0_Wischer_vorne_aktiv_u8_Rx (255)

#define S_Minimum_NET_Wischer_vorne_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_Wischer_vorne_aktiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Wischer_vorne_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Wischer_vorne_aktiv_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGearRvs */
/* SignalName: rba_Nds_Signal_BCM1_Rueckfahrlicht_Schalter */

#define S_Minimum_NET_SP0_BCM1_Rueckfahrlicht_Schalter_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_Rueckfahrlicht_Schalter_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_Rueckfahrlicht_Schalter_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_Rueckfahrlicht_Schalter_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BCM1_Rueckfahrlicht_Schalter; SigMappingKey BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_Rueckfahrlicht_Schalter_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stADS */
/* SignalName: rba_Nds_Signal_ESP_Codierung_ADS */

#define S_Minimum_NET_SP0_ESP_Codierung_ADS_u8_Rx (0)
#define S_Maximum_NET_SP0_ESP_Codierung_ADS_u8_Rx (3)
#define S_Minimum_APP_SP0_ESP_Codierung_ADS_u8_Rx (0)
#define S_Maximum_APP_SP0_ESP_Codierung_ADS_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_ESP_Codierung_ADS; SigMappingKey ESP_Codierung_ADS_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_ESP_Codierung_ADS_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_ESP_Codierung_ADS_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ESP_Codierung_ADS_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ESP_Codierung_ADS_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stQSPStrtStop */
/* SignalName: rba_Nds_Signal_QSP_StartStopp_Info */

#define S_Minimum_NET_SP0_QSP_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_QSP_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_QSP_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_QSP_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_QSP_StartStopp_Info; SigMappingKey QSP_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_QSP_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_QSP_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_QSP_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_QSP_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFAStrtStop */
/* SignalName: rba_Nds_Signal_FA_StartStopp_Info */

#define S_Minimum_NET_SP0_FA_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_FA_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_FA_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_FA_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_FA_StartStopp_Info; SigMappingKey FA_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_FA_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_FA_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_FA_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_FA_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stParkAsstStrtStop */
/* SignalName: rba_Nds_Signal_PH_StartStopp_Info */

#define S_Minimum_NET_SP0_PH_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_PH_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_PH_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_PH_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_PH_StartStopp_Info; SigMappingKey PH_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_PH_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_PH_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_PH_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_PH_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDoor_b0 */
/* SignalName: rba_Nds_Signal_FT_Tuer_geoeffnet */

#define S_Minimum_NET_SP0_FT_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_NET_SP0_FT_Tuer_geoeffnet_u8_Rx (1)
#define S_Minimum_APP_SP0_FT_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_APP_SP0_FT_Tuer_geoeffnet_u8_Rx (255)

#define S_Minimum_NET_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_FT_Tuer_geoeffnet_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDoorLckDrv_b0 */
/* SignalName: rba_Nds_Signal_FT_Sperrklinke */

#define S_Minimum_NET_SP0_FT_Sperrklinke_u8_Rx (0)
#define S_Maximum_NET_SP0_FT_Sperrklinke_u8_Rx (1)
#define S_Minimum_APP_SP0_FT_Sperrklinke_u8_Rx (0)
#define S_Maximum_APP_SP0_FT_Sperrklinke_u8_Rx (255)

#define S_Minimum_NET_FT_Sperrklinke_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_FT_Sperrklinke_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_FT_Sperrklinke_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_FT_Sperrklinke_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_FT_Sperrklinke_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_FT_Sperrklinke_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_FT_Sperrklinke_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_FT_Sperrklinke_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEnvTErr */
/* SignalName: rba_Nds_Signal_BCM1_OBD_FStatus_ATemp */

#define S_Minimum_NET_SP0_BCM1_OBD_FStatus_ATemp_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_OBD_FStatus_ATemp_u8_Rx (15)
#define S_Minimum_APP_SP0_BCM1_OBD_FStatus_ATemp_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_OBD_FStatus_ATemp_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BCM1_OBD_FStatus_ATemp; SigMappingKey BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_OBD_FStatus_ATemp_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tEnvTUnFlt */
/* SignalName: rba_Nds_Signal_BCM1_Aussen_Temp_ungef */

#define S_Minimum_NET_SP0_BCM1_Aussen_Temp_ungef_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_Aussen_Temp_ungef_u8_Rx (252)
#define S_Minimum_APP_SP0_BCM1_Aussen_Temp_ungef_u8_Rx (-32768)
#define S_Maximum_APP_SP0_BCM1_Aussen_Temp_ungef_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BCM1_Aussen_Temp_ungef; SigMappingKey BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -50.0 */)
#define S_Maximum_NET_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (252 /* MaxPhysicalValue 76.0 */)

// CALCULATED

#define S_ShiftFactor_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (16)
#define S_AFactor_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (146237030)
#define S_BFactor_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (327680)
#define S_CFactor_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (65536)
#define S_DFactor_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (0)
#define S_NET_Type_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx uint8
#define S_APP_Type_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_BCM1_Aussen_Temp_ungef_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stOilPres_b1 */
/* SignalName: rba_Nds_Signal_BCM1_Oeldruck_Schalter */

#define S_Minimum_NET_SP0_BCM1_Oeldruck_Schalter_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_Oeldruck_Schalter_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_Oeldruck_Schalter_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_Oeldruck_Schalter_u8_Rx (255)

#define S_Minimum_NET_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_Oeldruck_Schalter_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDoor_b1 */
/* SignalName: rba_Nds_Signal_BT_Tuer_geoeffnet */

#define S_Minimum_NET_SP0_BT_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_NET_SP0_BT_Tuer_geoeffnet_u8_Rx (1)
#define S_Minimum_APP_SP0_BT_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_APP_SP0_BT_Tuer_geoeffnet_u8_Rx (255)

#define S_Minimum_NET_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BT_Tuer_geoeffnet_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDoor_b2 */
/* SignalName: rba_Nds_Signal_HL_Tuer_geoeffnet */

#define S_Minimum_NET_SP0_HL_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_NET_SP0_HL_Tuer_geoeffnet_u8_Rx (1)
#define S_Minimum_APP_SP0_HL_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_APP_SP0_HL_Tuer_geoeffnet_u8_Rx (255)

#define S_Minimum_NET_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_HL_Tuer_geoeffnet_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDoor_b3 */
/* SignalName: rba_Nds_Signal_HR_Tuer_geoeffnet */

#define S_Minimum_NET_SP0_HR_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_NET_SP0_HR_Tuer_geoeffnet_u8_Rx (1)
#define S_Minimum_APP_SP0_HR_Tuer_geoeffnet_u8_Rx (0)
#define S_Maximum_APP_SP0_HR_Tuer_geoeffnet_u8_Rx (255)

#define S_Minimum_NET_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_HR_Tuer_geoeffnet_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stStrtStopSwt */
/* SignalName: rba_Nds_Signal_BCM1_Schalter_StartStopp */

#define S_Minimum_NET_SP0_BCM1_Schalter_StartStopp_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_Schalter_StartStopp_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_Schalter_StartStopp_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_Schalter_StartStopp_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_BCM1_Schalter_StartStopp; SigMappingKey BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_Schalter_StartStopp_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Gateway_11 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stSMLS01FrmTO */
/* SignalName: rba_Nds_Signal_SMLS_01_alt */

#define S_Minimum_NET_SP0_SMLS_01_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_SMLS_01_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_SMLS_01_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_SMLS_01_alt_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_SMLS_01_alt; SigMappingKey SMLS_01_alt_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_SMLS_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_SMLS_01_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_SMLS_01_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_SMLS_01_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stRtdFrmTO_b7 */
/* SignalName: rba_Nds_Signal_BCM1_02_alt_Gateway_11 */

#define S_Minimum_NET_SP0_BCM1_02_alt_Gateway_11_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_02_alt_Gateway_11_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_02_alt_Gateway_11_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_02_alt_Gateway_11_u8_Rx (255)

#define S_Minimum_NET_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_02_alt_Gateway_11_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_BCM1_02_alt_Gateway_11_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBCMFrmTOut_b3 */
/* SignalName: rba_Nds_Signal_BCM2_02_alt */

#define S_Minimum_NET_SP0_BCM2_02_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM2_02_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM2_02_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM2_02_alt_u8_Rx (255)

#define S_Minimum_NET_BCM2_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM2_02_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM2_02_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM2_02_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stElecDrvReqTOut */
/* SignalName: rba_Nds_Signal_HYB_Anf_E_Mode_alt */

#define S_Minimum_NET_SP0_HYB_Anf_E_Mode_alt_u8_Rx (0)
#define S_Maximum_NET_SP0_HYB_Anf_E_Mode_alt_u8_Rx (1)
#define S_Minimum_APP_SP0_HYB_Anf_E_Mode_alt_u8_Rx (0)
#define S_Maximum_APP_SP0_HYB_Anf_E_Mode_alt_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_HYB_Anf_E_Mode_alt; SigMappingKey HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_HYB_Anf_E_Mode_alt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDirInd_b0 */
/* SignalName: rba_Nds_Signal_BH_Blinker_li */

#define S_Minimum_NET_SP0_BH_Blinker_li_u8_Rx (0)
#define S_Maximum_NET_SP0_BH_Blinker_li_u8_Rx (1)
#define S_Minimum_APP_SP0_BH_Blinker_li_u8_Rx (0)
#define S_Maximum_APP_SP0_BH_Blinker_li_u8_Rx (255)

#define S_Minimum_NET_BH_Blinker_li_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BH_Blinker_li_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BH_Blinker_li_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BH_Blinker_li_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stDirInd_b1 */
/* SignalName: rba_Nds_Signal_BH_Blinker_re */

#define S_Minimum_NET_SP0_BH_Blinker_re_u8_Rx (0)
#define S_Maximum_NET_SP0_BH_Blinker_re_u8_Rx (1)
#define S_Minimum_APP_SP0_BH_Blinker_re_u8_Rx (0)
#define S_Maximum_APP_SP0_BH_Blinker_re_u8_Rx (255)

#define S_Minimum_NET_BH_Blinker_re_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BH_Blinker_re_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BH_Blinker_re_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BH_Blinker_re_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stHood_b1 */
/* SignalName: rba_Nds_Signal_BCM1_MH_Schalter */

#define S_Minimum_NET_SP0_BCM1_MH_Schalter_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM1_MH_Schalter_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM1_MH_Schalter_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM1_MH_Schalter_u8_Rx (255)

#define S_Minimum_NET_BCM1_MH_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM1_MH_Schalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM1_MH_Schalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM1_MH_Schalter_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stElecDrvReq */
/* SignalName: rba_Nds_Signal_HYB_Anf_E_Mode */

#define S_Minimum_NET_SP0_HYB_Anf_E_Mode_u8_Rx (0)
#define S_Maximum_NET_SP0_HYB_Anf_E_Mode_u8_Rx (1)
#define S_Minimum_APP_SP0_HYB_Anf_E_Mode_u8_Rx (0)
#define S_Maximum_APP_SP0_HYB_Anf_E_Mode_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_HYB_Anf_E_Mode; SigMappingKey HYB_Anf_E_Mode_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_HYB_Anf_E_Mode_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_HYB_Anf_E_Mode_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_HYB_Anf_E_Mode_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_HYB_Anf_E_Mode_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Getriebe_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_GBX01Chksum */
/* SignalName: rba_Nds_Signal_Getriebe_01_CHK */

#define S_Minimum_NET_SP0_Getriebe_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_Getriebe_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_01_CHK; SigMappingKey Getriebe_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctGBX01MsgCnt */
/* SignalName: rba_Nds_Signal_Getriebe_01_BZ */

#define S_Minimum_NET_SP0_Getriebe_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Getriebe_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_01_BZ; SigMappingKey Getriebe_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbx */
/* SignalName: rba_Nds_Signal_GE_Schaltvorgang */

#define S_Minimum_NET_SP0_GE_Schaltvorgang_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Schaltvorgang_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Schaltvorgang_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Schaltvorgang_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Schaltvorgang; SigMappingKey GE_Schaltvorgang_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Schaltvorgang_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Schaltvorgang_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Schaltvorgang_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Schaltvorgang_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stConvClth */
/* SignalName: rba_Nds_Signal_GE_Status_Kupplung */

#define S_Minimum_NET_SP0_GE_Status_Kupplung_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Status_Kupplung_u8_Rx (3)
#define S_Minimum_APP_SP0_GE_Status_Kupplung_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Status_Kupplung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Status_Kupplung; SigMappingKey GE_Status_Kupplung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Status_Kupplung_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Status_Kupplung_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Status_Kupplung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Status_Kupplung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxFadeOutPhd_b0 */
/* SignalName: rba_Nds_Signal_GE_Verbot_Ausblendung */

#define S_Minimum_NET_SP0_GE_Verbot_Ausblendung_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Verbot_Ausblendung_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Verbot_Ausblendung_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Verbot_Ausblendung_u8_Rx (255)

#define S_Minimum_NET_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Verbot_Ausblendung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqGbxIntv */
/* SignalName: rba_Nds_Signal_GE_MMom_Soll */

#define S_Minimum_NET_SP0_GE_MMom_Soll_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_MMom_Soll_u16_Rx (1021)
#define S_Minimum_APP_SP0_GE_MMom_Soll_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_MMom_Soll_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_MMom_Soll; SigMappingKey GE_MMom_Soll_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_MMom_Soll_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_MMom_Soll_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 1021.0 */)

// CALCULATED

#define S_ShiftFactor_GE_MMom_Soll_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_MMom_Soll_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_MMom_Soll_SP0_SC0_u16_Rx (10)
#define S_CFactor_GE_MMom_Soll_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_MMom_Soll_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_MMom_Soll_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_MMom_Soll_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_MMom_Soll_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_MMom_Soll_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxIntv */
/* SignalName: rba_Nds_Signal_GE_MMom_Status */

#define S_Minimum_NET_SP0_GE_MMom_Status_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_MMom_Status_u8_Rx (3)
#define S_Minimum_APP_SP0_GE_MMom_Status_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_MMom_Status_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_MMom_Status; SigMappingKey GE_MMom_Status_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_MMom_Status_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_MMom_Status_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_MMom_Status_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_MMom_Status_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqGbxAdv */
/* SignalName: rba_Nds_Signal_GE_MMom_Vorhalt */

#define S_Minimum_NET_SP0_GE_MMom_Vorhalt_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_MMom_Vorhalt_u16_Rx (1021)
#define S_Minimum_APP_SP0_GE_MMom_Vorhalt_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_MMom_Vorhalt_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_MMom_Vorhalt; SigMappingKey GE_MMom_Vorhalt_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 1021.0 */)

// CALCULATED

#define S_ShiftFactor_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (10)
#define S_CFactor_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_MMom_Vorhalt_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_MMom_Vorhalt_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_MMom_Vorhalt_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxTrqAdv_b0 */
/* SignalName: rba_Nds_Signal_GE_Freig_MMom_Vorhalt */

#define S_Minimum_NET_SP0_GE_Freig_MMom_Vorhalt_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Freig_MMom_Vorhalt_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Freig_MMom_Vorhalt_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Freig_MMom_Vorhalt_u8_Rx (255)

#define S_Minimum_NET_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Freig_MMom_Vorhalt_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Getriebe_02 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_GBX02Chksum */
/* SignalName: rba_Nds_Signal_Getriebe_02_CHK */

#define S_Minimum_NET_SP0_Getriebe_02_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_02_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_Getriebe_02_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_02_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_02_CHK; SigMappingKey Getriebe_02_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_02_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_02_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_02_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_02_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctGBX02MsgCnt */
/* SignalName: rba_Nds_Signal_Getriebe_02_BZ */

#define S_Minimum_NET_SP0_Getriebe_02_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_02_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Getriebe_02_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_02_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_02_BZ; SigMappingKey Getriebe_02_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_02_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_02_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_02_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_02_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_nASTDes */
/* SignalName: rba_Nds_Signal_GE_Synchro_Wunschdrehz */

#define S_Minimum_NET_SP0_GE_Synchro_Wunschdrehz_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_Synchro_Wunschdrehz_u16_Rx (510)
#define S_Minimum_APP_SP0_GE_Synchro_Wunschdrehz_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Synchro_Wunschdrehz_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Synchro_Wunschdrehz; SigMappingKey GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (510 /* MaxPhysicalValue 12750.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (50)
#define S_CFactor_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_Synchro_Wunschdrehz_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiASTDes */
/* SignalName: rba_Nds_Signal_GE_Synchro_Zeit */

#define S_Minimum_NET_SP0_GE_Synchro_Zeit_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Synchro_Zeit_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Synchro_Zeit_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Synchro_Zeit_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Synchro_Zeit; SigMappingKey GE_Synchro_Zeit_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Synchro_Zeit_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Synchro_Zeit_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 5080.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Synchro_Zeit_SP0_SC0_u8_Rx (0)
#define S_AFactor_GE_Synchro_Zeit_SP0_SC0_u8_Rx (0)
#define S_BFactor_GE_Synchro_Zeit_SP0_SC0_u8_Rx (2)
#define S_CFactor_GE_Synchro_Zeit_SP0_SC0_u8_Rx (1)
#define S_DFactor_GE_Synchro_Zeit_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Synchro_Zeit_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Synchro_Zeit_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Synchro_Zeit_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Synchro_Zeit_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_dtrqTSCLim */
/* SignalName: rba_Nds_Signal_GE_Mom_Begr_Gradient */

#define S_Minimum_NET_SP0_GE_Mom_Begr_Gradient_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Mom_Begr_Gradient_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Mom_Begr_Gradient_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Mom_Begr_Gradient_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Mom_Begr_Gradient; SigMappingKey GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 2540.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (0)
#define S_AFactor_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (0)
#define S_BFactor_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (10)
#define S_CFactor_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (1)
#define S_DFactor_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Mom_Begr_Gradient_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_nIdlDes */
/* SignalName: rba_Nds_Signal_GE_Anheb_Solldrehz_Leerlauf */

#define S_Minimum_NET_SP0_GE_Anheb_Solldrehz_Leerlauf_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Anheb_Solldrehz_Leerlauf_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Anheb_Solldrehz_Leerlauf_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Anheb_Solldrehz_Leerlauf_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Anheb_Solldrehz_Leerlauf; SigMappingKey GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 2540.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (0)
#define S_AFactor_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (0)
#define S_BFactor_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (20)
#define S_CFactor_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (1)
#define S_DFactor_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Anheb_Solldrehz_Leerlauf_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqPreCtl */
/* SignalName: rba_Nds_Signal_GE_Vorsteuermoment */

#define S_Minimum_NET_SP0_GE_Vorsteuermoment_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_Vorsteuermoment_u16_Rx (509)
#define S_Minimum_APP_SP0_GE_Vorsteuermoment_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Vorsteuermoment_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Vorsteuermoment; SigMappingKey GE_Vorsteuermoment_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_Vorsteuermoment_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Vorsteuermoment_SP0_SC0_u16_Rx (509 /* MaxPhysicalValue 509.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Vorsteuermoment_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_Vorsteuermoment_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_Vorsteuermoment_SP0_SC0_u16_Rx (10)
#define S_CFactor_GE_Vorsteuermoment_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_Vorsteuermoment_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_Vorsteuermoment_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_Vorsteuermoment_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_Vorsteuermoment_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_Vorsteuermoment_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stNDynReq */
/* SignalName: rba_Nds_Signal_GE_Drehzahlmesser_Daempfung */

#define S_Minimum_NET_SP0_GE_Drehzahlmesser_Daempfung_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Drehzahlmesser_Daempfung_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Drehzahlmesser_Daempfung_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Drehzahlmesser_Daempfung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Drehzahlmesser_Daempfung; SigMappingKey GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Drehzahlmesser_Daempfung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stOvrRstrtActv */
/* SignalName: rba_Nds_Signal_GE_Schubabschalt_Unt */

#define S_Minimum_NET_SP0_GE_Schubabschalt_Unt_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Schubabschalt_Unt_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Schubabschalt_Unt_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Schubabschalt_Unt_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Schubabschalt_Unt; SigMappingKey GE_Schubabschalt_Unt_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Schubabschalt_Unt_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAST */
/* SignalName: rba_Nds_Signal_GE_Freigabe_Synchro */

#define S_Minimum_NET_SP0_GE_Freigabe_Synchro_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Freigabe_Synchro_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Freigabe_Synchro_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Freigabe_Synchro_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Freigabe_Synchro; SigMappingKey GE_Freigabe_Synchro_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Freigabe_Synchro_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Freigabe_Synchro_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Freigabe_Synchro_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Freigabe_Synchro_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stSlipStrtSpdIntv */
/* SignalName: rba_Nds_Signal_GE_HYB_DZ_Eingriff */

#define S_Minimum_NET_SP0_GE_HYB_DZ_Eingriff_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_HYB_DZ_Eingriff_u8_Rx (3)
#define S_Minimum_APP_SP0_GE_HYB_DZ_Eingriff_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_HYB_DZ_Eingriff_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_HYB_DZ_Eingriff; SigMappingKey GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_HYB_DZ_Eingriff_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Getriebe_03 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_GBX03Chksum */
/* SignalName: rba_Nds_Signal_Getriebe_03_CHK */

#define S_Minimum_NET_SP0_Getriebe_03_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_03_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_Getriebe_03_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_03_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_03_CHK; SigMappingKey Getriebe_03_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_03_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_03_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_03_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_03_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctGBX03MsgCnt */
/* SignalName: rba_Nds_Signal_Getriebe_03_BZ */

#define S_Minimum_NET_SP0_Getriebe_03_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Getriebe_03_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Getriebe_03_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Getriebe_03_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Getriebe_03_BZ; SigMappingKey Getriebe_03_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Getriebe_03_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Getriebe_03_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Getriebe_03_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Getriebe_03_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTraPrt_b1 */
/* SignalName: rba_Nds_Signal_GE_Freig_Langfr_Schutzmom */

#define S_Minimum_NET_SP0_GE_Freig_Langfr_Schutzmom_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Freig_Langfr_Schutzmom_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Freig_Langfr_Schutzmom_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Freig_Langfr_Schutzmom_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Freig_Langfr_Schutzmom; SigMappingKey GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Freig_Langfr_Schutzmom_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_rTra */
/* SignalName: rba_Nds_Signal_GE_Uefkt */

#define S_Minimum_NET_SP0_GE_Uefkt_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_Uefkt_u16_Rx (1022)
#define S_Minimum_APP_SP0_GE_Uefkt_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Uefkt_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Uefkt; SigMappingKey GE_Uefkt_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_Uefkt_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Uefkt_SP0_SC0_u16_Rx (1022 /* MaxPhysicalValue 102.2 */)

// CALCULATED

#define S_ShiftFactor_GE_Uefkt_SP0_SC0_u16_Rx (14)
#define S_AFactor_GE_Uefkt_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_Uefkt_SP0_SC0_u16_Rx (163840)
#define S_CFactor_GE_Uefkt_SP0_SC0_u16_Rx (16384)
#define S_DFactor_GE_Uefkt_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_Uefkt_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_Uefkt_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_Uefkt_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_Uefkt_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGear */
/* SignalName: rba_Nds_Signal_GE_Zielgang */

#define S_Minimum_NET_SP0_GE_Zielgang_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Zielgang_u8_Rx (15)
#define S_Minimum_APP_SP0_GE_Zielgang_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Zielgang_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Zielgang; SigMappingKey GE_Zielgang_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Zielgang_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Zielgang_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Zielgang_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Zielgang_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxStrtStop */
/* SignalName: rba_Nds_Signal_GE_StartStopp_Info */

#define S_Minimum_NET_SP0_GE_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_GE_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_StartStopp_Info; SigMappingKey GE_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqPrt */
/* SignalName: rba_Nds_Signal_GE_Langfr_Schutzmom */

#define S_Minimum_NET_SP0_GE_Langfr_Schutzmom_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_Langfr_Schutzmom_u16_Rx (1021)
#define S_Minimum_APP_SP0_GE_Langfr_Schutzmom_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Langfr_Schutzmom_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Langfr_Schutzmom; SigMappingKey GE_Langfr_Schutzmom_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (1021 /* MaxPhysicalValue 1021.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (10)
#define S_CFactor_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_Langfr_Schutzmom_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGearLvr */
/* SignalName: rba_Nds_Signal_GE_Waehlhebel */

#define S_Minimum_NET_SP0_GE_Waehlhebel_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Waehlhebel_u8_Rx (15)
#define S_Minimum_APP_SP0_GE_Waehlhebel_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Waehlhebel_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Waehlhebel; SigMappingKey GE_Waehlhebel_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Waehlhebel_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Waehlhebel_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Waehlhebel_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Waehlhebel_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_nTrbn */
/* SignalName: rba_Nds_Signal_GE_Eingangsdrehz */

#define S_Minimum_NET_SP0_GE_Eingangsdrehz_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_Eingangsdrehz_u16_Rx (16381)
#define S_Minimum_APP_SP0_GE_Eingangsdrehz_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Eingangsdrehz_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Eingangsdrehz; SigMappingKey GE_Eingangsdrehz_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_Eingangsdrehz_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Eingangsdrehz_SP0_SC0_u16_Rx (16381 /* MaxPhysicalValue 16381.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Eingangsdrehz_SP0_SC0_u16_Rx (0)
#define S_AFactor_GE_Eingangsdrehz_SP0_SC0_u16_Rx (0)
#define S_BFactor_GE_Eingangsdrehz_SP0_SC0_u16_Rx (2)
#define S_CFactor_GE_Eingangsdrehz_SP0_SC0_u16_Rx (1)
#define S_DFactor_GE_Eingangsdrehz_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_Eingangsdrehz_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_Eingangsdrehz_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_Eingangsdrehz_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_Eingangsdrehz_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTSC1_b5 */
/* SignalName: rba_Nds_Signal_GE_Notlauf */

#define S_Minimum_NET_SP0_GE_Notlauf_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Notlauf_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_Notlauf_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Notlauf_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Notlauf; SigMappingKey GE_Notlauf_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Notlauf_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_Notlauf_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Notlauf_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Notlauf_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Getriebe_04 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_rDrvRstn */
/* SignalName: rba_Nds_Signal_GE_Index_Fahrwid */

#define S_Minimum_NET_SP0_GE_Index_Fahrwid_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Index_Fahrwid_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Index_Fahrwid_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Index_Fahrwid_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Index_Fahrwid; SigMappingKey GE_Index_Fahrwid_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Index_Fahrwid_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -31.623 */)
#define S_Maximum_NET_GE_Index_Fahrwid_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 31.623 */)

// CALCULATED

#define S_ShiftFactor_GE_Index_Fahrwid_SP0_SC0_u8_Rx (7)
#define S_AFactor_GE_Index_Fahrwid_SP0_SC0_u8_Rx (-4047744)
#define S_BFactor_GE_Index_Fahrwid_SP0_SC0_u8_Rx (31872)
#define S_CFactor_GE_Index_Fahrwid_SP0_SC0_u8_Rx (128)
#define S_DFactor_GE_Index_Fahrwid_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Index_Fahrwid_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Index_Fahrwid_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Index_Fahrwid_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Index_Fahrwid_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxHtgReq */
/* SignalName: rba_Nds_Signal_GE_Heizwunsch */

#define S_Minimum_NET_SP0_GE_Heizwunsch_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Heizwunsch_u8_Rx (3)
#define S_Minimum_APP_SP0_GE_Heizwunsch_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_Heizwunsch_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Heizwunsch; SigMappingKey GE_Heizwunsch_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Heizwunsch_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Heizwunsch_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_Heizwunsch_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_Heizwunsch_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stMILReq */
/* SignalName: rba_Nds_Signal_GE_OBD_Status */

#define S_Minimum_NET_SP0_GE_OBD_Status_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_OBD_Status_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_OBD_Status_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_OBD_Status_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_OBD_Status; SigMappingKey GE_OBD_Status_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_OBD_Status_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_OBD_Status_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_OBD_Status_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_OBD_Status_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stTrqFrcAdap */
/* SignalName: rba_Nds_Signal_GE_LFR_Adaption */

#define S_Minimum_NET_SP0_GE_LFR_Adaption_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_LFR_Adaption_u8_Rx (1)
#define S_Minimum_APP_SP0_GE_LFR_Adaption_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_LFR_Adaption_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_LFR_Adaption; SigMappingKey GE_LFR_Adaption_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_LFR_Adaption_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_GE_LFR_Adaption_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_LFR_Adaption_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_LFR_Adaption_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stGbxOBDCutOffVlv */
/* SignalName: rba_Nds_Signal_GE_OBD_AbsperrVent */

#define S_Minimum_NET_SP0_GE_OBD_AbsperrVent_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_OBD_AbsperrVent_u8_Rx (15)
#define S_Minimum_APP_SP0_GE_OBD_AbsperrVent_u8_Rx (0)
#define S_Maximum_APP_SP0_GE_OBD_AbsperrVent_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_OBD_AbsperrVent; SigMappingKey GE_OBD_AbsperrVent_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_GE_OBD_AbsperrVent_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqConvLos */
/* SignalName: rba_Nds_Signal_GE_Verlustmoment */

#define S_Minimum_NET_SP0_GE_Verlustmoment_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Verlustmoment_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Verlustmoment_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Verlustmoment_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Verlustmoment; SigMappingKey GE_Verlustmoment_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Verlustmoment_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_GE_Verlustmoment_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 254.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Verlustmoment_SP0_SC0_u8_Rx (0)
#define S_AFactor_GE_Verlustmoment_SP0_SC0_u8_Rx (0)
#define S_BFactor_GE_Verlustmoment_SP0_SC0_u8_Rx (10)
#define S_CFactor_GE_Verlustmoment_SP0_SC0_u8_Rx (1)
#define S_DFactor_GE_Verlustmoment_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Verlustmoment_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Verlustmoment_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Verlustmoment_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Verlustmoment_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_aGbxMax */
/* SignalName: rba_Nds_Signal_GE_amax_moeglich */

#define S_Minimum_NET_SP0_GE_amax_moeglich_u16_Rx (0)
#define S_Maximum_NET_SP0_GE_amax_moeglich_u16_Rx (510)
#define S_Minimum_APP_SP0_GE_amax_moeglich_u16_Rx (-32768)
#define S_Maximum_APP_SP0_GE_amax_moeglich_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_amax_moeglich; SigMappingKey GE_amax_moeglich_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_GE_amax_moeglich_SP0_SC0_u16_Rx (0 /* MinPhysicalValue -2.016 */)
#define S_Maximum_NET_GE_amax_moeglich_SP0_SC0_u16_Rx (510 /* MaxPhysicalValue 10.224 */)

// CALCULATED

#define S_ShiftFactor_GE_amax_moeglich_SP0_SC0_u16_Rx (12)
#define S_AFactor_GE_amax_moeglich_SP0_SC0_u16_Rx (-8257536)
#define S_BFactor_GE_amax_moeglich_SP0_SC0_u16_Rx (98304)
#define S_CFactor_GE_amax_moeglich_SP0_SC0_u16_Rx (4096)
#define S_DFactor_GE_amax_moeglich_SP0_SC0_u16_Rx (0)
#define S_NET_Type_GE_amax_moeglich_SP0_SC0_u16_Rx uint16
#define S_APP_Type_GE_amax_moeglich_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_GE_amax_moeglich_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_GE_amax_moeglich_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tGbx */
/* SignalName: rba_Nds_Signal_GE_Sumpftemperatur */

#define S_Minimum_NET_SP0_GE_Sumpftemperatur_u8_Rx (0)
#define S_Maximum_NET_SP0_GE_Sumpftemperatur_u8_Rx (254)
#define S_Minimum_APP_SP0_GE_Sumpftemperatur_u8_Rx (-32768)
#define S_Maximum_APP_SP0_GE_Sumpftemperatur_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_GE_Sumpftemperatur; SigMappingKey GE_Sumpftemperatur_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_GE_Sumpftemperatur_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -58.0 */)
#define S_Maximum_NET_GE_Sumpftemperatur_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 196.0 */)

// CALCULATED

#define S_ShiftFactor_GE_Sumpftemperatur_SP0_SC0_u8_Rx (15)
#define S_AFactor_GE_Sumpftemperatur_SP0_SC0_u8_Rx (70497075)
#define S_BFactor_GE_Sumpftemperatur_SP0_SC0_u8_Rx (327680)
#define S_CFactor_GE_Sumpftemperatur_SP0_SC0_u8_Rx (32768)
#define S_DFactor_GE_Sumpftemperatur_SP0_SC0_u8_Rx (0)
#define S_NET_Type_GE_Sumpftemperatur_SP0_SC0_u8_Rx uint8
#define S_APP_Type_GE_Sumpftemperatur_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_GE_Sumpftemperatur_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_GE_Sumpftemperatur_SP0_SC0_u8_Rx (32767)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Kessy_02 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stKessyStrtStop */
/* SignalName: rba_Nds_Signal_KY_StartStopp_Info */

#define S_Minimum_NET_SP0_KY_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_KY_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_KY_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_KY_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KY_StartStopp_Info; SigMappingKey KY_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KY_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KY_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KY_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KY_StartStopp_Info_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Klemmen_Status_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_STIGN01Chksum */
/* SignalName: rba_Nds_Signal_Klemmen_Status_01_CHK */

#define S_Minimum_NET_SP0_Klemmen_Status_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_Klemmen_Status_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_Klemmen_Status_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_Klemmen_Status_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Klemmen_Status_01_CHK; SigMappingKey Klemmen_Status_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Klemmen_Status_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctSTIGN01MsgCnt */
/* SignalName: rba_Nds_Signal_Klemmen_Status_01_BZ */

#define S_Minimum_NET_SP0_Klemmen_Status_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Klemmen_Status_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Klemmen_Status_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Klemmen_Status_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Klemmen_Status_01_BZ; SigMappingKey Klemmen_Status_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Klemmen_Status_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stIgn_b0 */
/* SignalName: rba_Nds_Signal_ZAS_Kl_15 */

#define S_Minimum_NET_SP0_ZAS_Kl_15_u8_Rx (0)
#define S_Maximum_NET_SP0_ZAS_Kl_15_u8_Rx (1)
#define S_Minimum_APP_SP0_ZAS_Kl_15_u8_Rx (0)
#define S_Maximum_APP_SP0_ZAS_Kl_15_u8_Rx (255)

#define S_Minimum_NET_ZAS_Kl_15_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ZAS_Kl_15_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ZAS_Kl_15_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ZAS_Kl_15_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_ZAS_Kl_15_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_ZAS_Kl_15_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ZAS_Kl_15_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_ZAS_Kl_15_SP0_SC1_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stIgn_b1 */
/* SignalName: rba_Nds_Signal_ZAS_Kl_50 */

#define S_Minimum_NET_SP0_ZAS_Kl_50_u8_Rx (0)
#define S_Maximum_NET_SP0_ZAS_Kl_50_u8_Rx (1)
#define S_Minimum_APP_SP0_ZAS_Kl_50_u8_Rx (0)
#define S_Maximum_APP_SP0_ZAS_Kl_50_u8_Rx (255)

#define S_Minimum_NET_ZAS_Kl_50_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_ZAS_Kl_50_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ZAS_Kl_50_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_ZAS_Kl_50_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_ZAS_Kl_50_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_ZAS_Kl_50_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_ZAS_Kl_50_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_ZAS_Kl_50_SP0_SC1_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Klima_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b1 */
/* SignalName: rba_Nds_Signal_KL_Drehz_Anh */

#define S_Minimum_NET_SP0_KL_Drehz_Anh_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Drehz_Anh_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_Drehz_Anh_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Drehz_Anh_u8_Rx (255)

#define S_Minimum_NET_KL_Drehz_Anh_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Drehz_Anh_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Drehz_Anh_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Drehz_Anh_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b5 */
/* SignalName: rba_Nds_Signal_KL_Vorwarn_Komp_ein */

#define S_Minimum_NET_SP0_KL_Vorwarn_Komp_ein_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Vorwarn_Komp_ein_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_Vorwarn_Komp_ein_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Vorwarn_Komp_ein_u8_Rx (255)

#define S_Minimum_NET_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Vorwarn_Komp_ein_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b3 */
/* SignalName: rba_Nds_Signal_KL_Vorwarn_HHS_ein */

#define S_Minimum_NET_SP0_KL_Vorwarn_HHS_ein_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Vorwarn_HHS_ein_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_Vorwarn_HHS_ein_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Vorwarn_HHS_ein_u8_Rx (255)

#define S_Minimum_NET_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Vorwarn_HHS_ein_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b4 */
/* SignalName: rba_Nds_Signal_KL_Vorwarn_HFS_ein */

#define S_Minimum_NET_SP0_KL_Vorwarn_HFS_ein_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Vorwarn_HFS_ein_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_Vorwarn_HFS_ein_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Vorwarn_HFS_ein_u8_Rx (255)

#define S_Minimum_NET_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Vorwarn_HFS_ein_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_trqACCmpr */
/* SignalName: rba_Nds_Signal_KL_Last_Kompr */

#define S_Minimum_NET_SP0_KL_Last_Kompr_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Last_Kompr_u8_Rx (254)
#define S_Minimum_APP_SP0_KL_Last_Kompr_u8_Rx (-32768)
#define S_Maximum_APP_SP0_KL_Last_Kompr_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_Last_Kompr; SigMappingKey KL_Last_Kompr_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_Last_Kompr_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KL_Last_Kompr_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 63.5 */)

// CALCULATED

#define S_ShiftFactor_KL_Last_Kompr_SP0_SC0_u8_Rx (1)
#define S_AFactor_KL_Last_Kompr_SP0_SC0_u8_Rx (0)
#define S_BFactor_KL_Last_Kompr_SP0_SC0_u8_Rx (5)
#define S_CFactor_KL_Last_Kompr_SP0_SC0_u8_Rx (2)
#define S_DFactor_KL_Last_Kompr_SP0_SC0_u8_Rx (0)
#define S_NET_Type_KL_Last_Kompr_SP0_SC0_u8_Rx uint8
#define S_APP_Type_KL_Last_Kompr_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_KL_Last_Kompr_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_KL_Last_Kompr_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_rClgFan */
/* SignalName: rba_Nds_Signal_KL_Anf_KL */

#define S_Minimum_NET_SP0_KL_Anf_KL_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Anf_KL_u8_Rx (254)
#define S_Minimum_APP_SP0_KL_Anf_KL_u8_Rx (-32768)
#define S_Maximum_APP_SP0_KL_Anf_KL_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_Anf_KL; SigMappingKey KL_Anf_KL_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_Anf_KL_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KL_Anf_KL_SP0_SC0_u8_Rx (254 /* MaxPhysicalValue 101.6 */)

// CALCULATED

#define S_ShiftFactor_KL_Anf_KL_SP0_SC0_u8_Rx (12)
#define S_AFactor_KL_Anf_KL_SP0_SC0_u8_Rx (0)
#define S_BFactor_KL_Anf_KL_SP0_SC0_u8_Rx (134218)
#define S_CFactor_KL_Anf_KL_SP0_SC0_u8_Rx (4096)
#define S_DFactor_KL_Anf_KL_SP0_SC0_u8_Rx (0)
#define S_NET_Type_KL_Anf_KL_SP0_SC0_u8_Rx uint8
#define S_APP_Type_KL_Anf_KL_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_KL_Anf_KL_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_KL_Anf_KL_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b7 */
/* SignalName: rba_Nds_Signal_KL_4_Zonen */

#define S_Minimum_NET_SP0_KL_4_Zonen_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_4_Zonen_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_4_Zonen_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_4_Zonen_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_4_Zonen; SigMappingKey KL_4_Zonen_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_4_Zonen_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_4_Zonen_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_4_Zonen_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_4_Zonen_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAC_b0 */
/* SignalName: rba_Nds_Signal_KL_Zustand */

#define S_Minimum_NET_SP0_KL_Zustand_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Zustand_u8_Rx (1)
#define S_Minimum_APP_SP0_KL_Zustand_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Zustand_u8_Rx (255)

#define S_Minimum_NET_KL_Zustand_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Zustand_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Zustand_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Zustand_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stThmMng */
/* SignalName: rba_Nds_Signal_KL_Thermomanagement */

#define S_Minimum_NET_SP0_KL_Thermomanagement_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Thermomanagement_u8_Rx (3)
#define S_Minimum_APP_SP0_KL_Thermomanagement_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Thermomanagement_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_Thermomanagement; SigMappingKey KL_Thermomanagement_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_Thermomanagement_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KL_Thermomanagement_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Thermomanagement_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Thermomanagement_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACStrtStop */
/* SignalName: rba_Nds_Signal_KL_StartStopp_Info */

#define S_Minimum_NET_SP0_KL_StartStopp_Info_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_StartStopp_Info_u8_Rx (3)
#define S_Minimum_APP_SP0_KL_StartStopp_Info_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_StartStopp_Info_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_StartStopp_Info; SigMappingKey KL_StartStopp_Info_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_StartStopp_Info_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KL_StartStopp_Info_SP0_SC0_u8_Rx (3 /* MaxPhysicalValue 3.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_StartStopp_Info_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_StartStopp_Info_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWtHtrStp */
/* SignalName: rba_Nds_Signal_KL_el_Zuheizer_Stufe */

#define S_Minimum_NET_SP0_KL_el_Zuheizer_Stufe_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_el_Zuheizer_Stufe_u8_Rx (7)
#define S_Minimum_APP_SP0_KL_el_Zuheizer_Stufe_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_el_Zuheizer_Stufe_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KL_el_Zuheizer_Stufe; SigMappingKey KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx (7 /* MaxPhysicalValue 7.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_el_Zuheizer_Stufe_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_abe3782a_b2e0_44bf_b4a9_5e4c61934230 */
/* SignalName: rba_Nds_Signal_KL_Diag_Absperrvent */

#define S_Minimum_NET_SP0_KL_Diag_Absperrvent_u8_Rx (0)
#define S_Maximum_NET_SP0_KL_Diag_Absperrvent_u8_Rx (15)
#define S_Minimum_APP_SP0_KL_Diag_Absperrvent_u8_Rx (0)
#define S_Maximum_APP_SP0_KL_Diag_Absperrvent_u8_Rx (255)

#define S_Minimum_NET_KL_Diag_Absperrvent_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KL_Diag_Absperrvent_SP0_SC0_u8_Rx (15)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KL_Diag_Absperrvent_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KL_Diag_Absperrvent_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Kombi_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPreGlwLmp */
/* SignalName: rba_Nds_Signal_KBI_Vorglueh_System_Lampe */

#define S_Minimum_NET_SP0_KBI_Vorglueh_System_Lampe_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Vorglueh_System_Lampe_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Vorglueh_System_Lampe_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Vorglueh_System_Lampe_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Vorglueh_System_Lampe; SigMappingKey KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Vorglueh_System_Lampe_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlTnkWarn */
/* SignalName: rba_Nds_Signal_KBI_Tankwarnung */

#define S_Minimum_NET_SP0_KBI_Tankwarnung_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Tankwarnung_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Tankwarnung_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Tankwarnung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Tankwarnung; SigMappingKey KBI_Tankwarnung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Tankwarnung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Tankwarnung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Tankwarnung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Tankwarnung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stVelInMilesDrvSel */
/* SignalName: rba_Nds_Signal_KBI_MFA_v_Einheit_01 */

#define S_Minimum_NET_SP0_KBI_MFA_v_Einheit_01_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_MFA_v_Einheit_01_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_MFA_v_Einheit_01_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_MFA_v_Einheit_01_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_MFA_v_Einheit_01; SigMappingKey KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_MFA_v_Einheit_01_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_vVehDspl */
/* SignalName: rba_Nds_Signal_KBI_angez_Geschw */

#define S_Minimum_NET_SP0_KBI_angez_Geschw_u16_Rx (0)
#define S_Maximum_NET_SP0_KBI_angez_Geschw_u16_Rx (1016)
#define S_Minimum_APP_SP0_KBI_angez_Geschw_u16_Rx (-32768)
#define S_Maximum_APP_SP0_KBI_angez_Geschw_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_angez_Geschw; SigMappingKey KBI_angez_Geschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_KBI_angez_Geschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KBI_angez_Geschw_SP0_SC0_u16_Rx (1016 /* MaxPhysicalValue 325.12 */)

// CALCULATED

#define S_ShiftFactor_KBI_angez_Geschw_SP0_SC0_u16_Rx (11)
#define S_AFactor_KBI_angez_Geschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_KBI_angez_Geschw_SP0_SC0_u16_Rx (65536)
#define S_CFactor_KBI_angez_Geschw_SP0_SC0_u16_Rx (2048)
#define S_DFactor_KBI_angez_Geschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_KBI_angez_Geschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_KBI_angez_Geschw_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_KBI_angez_Geschw_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_KBI_angez_Geschw_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stVelInMiles */
/* SignalName: rba_Nds_Signal_KBI_Einheit_Tacho */

#define S_Minimum_NET_SP0_KBI_Einheit_Tacho_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Einheit_Tacho_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Einheit_Tacho_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Einheit_Tacho_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Einheit_Tacho; SigMappingKey KBI_Einheit_Tacho_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Einheit_Tacho_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Einheit_Tacho_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Einheit_Tacho_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Einheit_Tacho_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stACCDsplErr */
/* SignalName: rba_Nds_Signal_KBI_Fehler_Anzeige_ACC */

#define S_Minimum_NET_SP0_KBI_Fehler_Anzeige_ACC_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Fehler_Anzeige_ACC_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Fehler_Anzeige_ACC_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Fehler_Anzeige_ACC_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Fehler_Anzeige_ACC; SigMappingKey KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Fehler_Anzeige_ACC_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Kombi_02 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tiT15Off */
/* SignalName: rba_Nds_Signal_KBI_Standzeit */

#define S_Minimum_NET_SP0_KBI_Standzeit_u16_Rx (0)
#define S_Maximum_NET_SP0_KBI_Standzeit_u16_Rx (32767)
#define S_Minimum_APP_SP0_KBI_Standzeit_u16_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_SP0_KBI_Standzeit_u16_Rx (2147483647)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Standzeit; SigMappingKey KBI_Standzeit_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_KBI_Standzeit_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KBI_Standzeit_SP0_SC0_u16_Rx (32767 /* MaxPhysicalValue 131068.0 */)

// CALCULATED

#define S_ShiftFactor_KBI_Standzeit_SP0_SC0_u16_Rx (0)
#define S_AFactor_KBI_Standzeit_SP0_SC0_u16_Rx (0)
#define S_BFactor_KBI_Standzeit_SP0_SC0_u16_Rx (400)
#define S_CFactor_KBI_Standzeit_SP0_SC0_u16_Rx (1)
#define S_DFactor_KBI_Standzeit_SP0_SC0_u16_Rx (0)
#define S_NET_Type_KBI_Standzeit_SP0_SC0_u16_Rx uint16
#define S_APP_Type_KBI_Standzeit_SP0_SC0_u16_Rx sint32

#define S_Minimum_APP_KBI_Standzeit_SP0_SC0_u16_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_KBI_Standzeit_SP0_SC0_u16_Rx (2147483647)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stT15Off */
/* SignalName: rba_Nds_Signal_KBI_Reset_Standzeit */

#define S_Minimum_NET_SP0_KBI_Reset_Standzeit_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Reset_Standzeit_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_Reset_Standzeit_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_Reset_Standzeit_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Reset_Standzeit; SigMappingKey KBI_Reset_Standzeit_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Reset_Standzeit_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_Reset_Standzeit_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_Reset_Standzeit_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_Reset_Standzeit_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_volFlTnkQnt */
/* SignalName: rba_Nds_Signal_KBI_Inhalt_Tank */

#define S_Minimum_NET_SP0_KBI_Inhalt_Tank_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Inhalt_Tank_u8_Rx (126)
#define S_Minimum_APP_SP0_KBI_Inhalt_Tank_u8_Rx (-32768)
#define S_Maximum_APP_SP0_KBI_Inhalt_Tank_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Inhalt_Tank; SigMappingKey KBI_Inhalt_Tank_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (126 /* MaxPhysicalValue 126.0 */)

// CALCULATED

#define S_ShiftFactor_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (0)
#define S_AFactor_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (0)
#define S_BFactor_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (100)
#define S_CFactor_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (1)
#define S_DFactor_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (0)
#define S_NET_Type_KBI_Inhalt_Tank_SP0_SC0_u8_Rx uint8
#define S_APP_Type_KBI_Inhalt_Tank_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_KBI_Inhalt_Tank_SP0_SC0_u8_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlTnkErr */
/* SignalName: rba_Nds_Signal_KBI_FStatus_Tank */

#define S_Minimum_NET_SP0_KBI_FStatus_Tank_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_FStatus_Tank_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_FStatus_Tank_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_FStatus_Tank_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_FStatus_Tank; SigMappingKey KBI_FStatus_Tank_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_FStatus_Tank_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_FStatus_Tank_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_FStatus_Tank_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_FStatus_Tank_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stEnvT */
/* SignalName: rba_Nds_Signal_KBI_QBit_Aussen_Temp_gef */

#define S_Minimum_NET_SP0_KBI_QBit_Aussen_Temp_gef_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_QBit_Aussen_Temp_gef_u8_Rx (1)
#define S_Minimum_APP_SP0_KBI_QBit_Aussen_Temp_gef_u8_Rx (0)
#define S_Maximum_APP_SP0_KBI_QBit_Aussen_Temp_gef_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_QBit_Aussen_Temp_gef; SigMappingKey KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_KBI_QBit_Aussen_Temp_gef_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_tEnvT */
/* SignalName: rba_Nds_Signal_KBI_Aussen_Temp_gef */

#define S_Minimum_NET_SP0_KBI_Aussen_Temp_gef_u8_Rx (0)
#define S_Maximum_NET_SP0_KBI_Aussen_Temp_gef_u8_Rx (250)
#define S_Minimum_APP_SP0_KBI_Aussen_Temp_gef_u8_Rx (-32768)
#define S_Maximum_APP_SP0_KBI_Aussen_Temp_gef_u8_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_KBI_Aussen_Temp_gef; SigMappingKey KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (0 /* MinPhysicalValue -50.0 */)
#define S_Maximum_NET_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (250 /* MaxPhysicalValue 75.0 */)

// CALCULATED

#define S_ShiftFactor_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (16)
#define S_AFactor_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (146237030)
#define S_BFactor_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (327680)
#define S_CFactor_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (65536)
#define S_DFactor_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (0)
#define S_NET_Type_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx uint8
#define S_APP_Type_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx sint16

#define S_Minimum_APP_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (-32768)
#define S_Maximum_APP_KBI_Aussen_Temp_gef_SP0_SC0_u8_Rx (32767)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_LS_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_LS01Chksum */
/* SignalName: rba_Nds_Signal_LS_01_CHK */

#define S_Minimum_NET_SP0_LS_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_LS_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LS_01_CHK; SigMappingKey LS_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LS_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LS_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctLS01MsgCnt */
/* SignalName: rba_Nds_Signal_LS_01_BZ */

#define S_Minimum_NET_SP0_LS_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_LS_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LS_01_BZ; SigMappingKey LS_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LS_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LS_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b0 */
/* SignalName: rba_Nds_Signal_LS_Hauptschalter */

#define S_Minimum_NET_SP0_LS_Hauptschalter_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Hauptschalter_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Hauptschalter_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Hauptschalter_u8_Rx (65535)

#define S_Minimum_NET_LS_Hauptschalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Hauptschalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Hauptschalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Hauptschalter_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b1 */
/* SignalName: rba_Nds_Signal_LS_Abbrechen */

#define S_Minimum_NET_SP0_LS_Abbrechen_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Abbrechen_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Abbrechen_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Abbrechen_u8_Rx (65535)

#define S_Minimum_NET_LS_Abbrechen_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Abbrechen_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Abbrechen_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Abbrechen_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b14 */
/* SignalName: rba_Nds_Signal_LS_Typ_Hauptschalter */

#define S_Minimum_NET_SP0_LS_Typ_Hauptschalter_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Typ_Hauptschalter_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Typ_Hauptschalter_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Typ_Hauptschalter_u8_Rx (65535)

#define S_Minimum_NET_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Typ_Hauptschalter_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b12 */
/* SignalName: rba_Nds_Signal_LS_Limiter */

#define S_Minimum_NET_SP0_LS_Limiter_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Limiter_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Limiter_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Limiter_u8_Rx (65535)

#define S_Minimum_NET_LS_Limiter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Limiter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Limiter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Limiter_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b6 */
/* SignalName: rba_Nds_Signal_LS_Tip_Setzen */

#define S_Minimum_NET_SP0_LS_Tip_Setzen_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Tip_Setzen_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Tip_Setzen_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Tip_Setzen_u8_Rx (65535)

#define S_Minimum_NET_LS_Tip_Setzen_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Tip_Setzen_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Tip_Setzen_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Tip_Setzen_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b3 */
/* SignalName: rba_Nds_Signal_LS_Tip_Hoch */

#define S_Minimum_NET_SP0_LS_Tip_Hoch_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Tip_Hoch_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Tip_Hoch_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Tip_Hoch_u8_Rx (65535)

#define S_Minimum_NET_LS_Tip_Hoch_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Tip_Hoch_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Tip_Hoch_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Tip_Hoch_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b2 */
/* SignalName: rba_Nds_Signal_LS_Tip_Runter */

#define S_Minimum_NET_SP0_LS_Tip_Runter_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Tip_Runter_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Tip_Runter_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Tip_Runter_u8_Rx (65535)

#define S_Minimum_NET_LS_Tip_Runter_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Tip_Runter_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Tip_Runter_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Tip_Runter_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b7 */
/* SignalName: rba_Nds_Signal_LS_Tip_Wiederaufnahme */

#define S_Minimum_NET_SP0_LS_Tip_Wiederaufnahme_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Tip_Wiederaufnahme_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Tip_Wiederaufnahme_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Tip_Wiederaufnahme_u8_Rx (65535)

#define S_Minimum_NET_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Tip_Wiederaufnahme_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b13 */
/* SignalName: rba_Nds_Signal_LS_Fehler */

#define S_Minimum_NET_SP0_LS_Fehler_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Fehler_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Fehler_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Fehler_u8_Rx (65535)

#define S_Minimum_NET_LS_Fehler_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Fehler_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Fehler_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Fehler_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPanCod */
/* SignalName: rba_Nds_Signal_LS_Codierung */

#define S_Minimum_NET_SP0_LS_Codierung_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Codierung_u8_Rx (7)
#define S_Minimum_APP_SP0_LS_Codierung_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Codierung_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LS_Codierung; SigMappingKey LS_Codierung_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LS_Codierung_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LS_Codierung_SP0_SC0_u8_Rx (7 /* MaxPhysicalValue 7.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Codierung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Codierung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b11 */
/* SignalName: rba_Nds_Signal_LS_Tip_Stufe_2 */

#define S_Minimum_NET_SP0_LS_Tip_Stufe_2_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_Tip_Stufe_2_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_Tip_Stufe_2_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_Tip_Stufe_2_u8_Rx (65535)

#define S_Minimum_NET_LS_Tip_Stufe_2_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_Tip_Stufe_2_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_Tip_Stufe_2_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_Tip_Stufe_2_SP0_SC0_u8_Rx (65535)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stCrCtlPan_b10 */
/* SignalName: rba_Nds_Signal_LS_GRA_ACC_2stufig */

#define S_Minimum_NET_SP0_LS_GRA_ACC_2stufig_u8_Rx (0)
#define S_Maximum_NET_SP0_LS_GRA_ACC_2stufig_u8_Rx (1)
#define S_Minimum_APP_SP0_LS_GRA_ACC_2stufig_u8_Rx (0)
#define S_Maximum_APP_SP0_LS_GRA_ACC_2stufig_u8_Rx (65535)

#define S_Minimum_NET_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LS_GRA_ACC_2stufig_SP0_SC0_u8_Rx (65535)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_LWI_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_LWI01Chksum */
/* SignalName: rba_Nds_Signal_LWI_01_CHK */

#define S_Minimum_NET_SP0_LWI_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_LWI_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_01_CHK; SigMappingKey LWI_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LWI_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LWI_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctLWI01MsgCnt */
/* SignalName: rba_Nds_Signal_LWI_01_BZ */

#define S_Minimum_NET_SP0_LWI_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_LWI_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_01_BZ; SigMappingKey LWI_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LWI_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LWI_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlSens */
/* SignalName: rba_Nds_Signal_LWI_Sensorstatus */

#define S_Minimum_NET_SP0_LWI_Sensorstatus_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_Sensorstatus_u8_Rx (1)
#define S_Minimum_APP_SP0_LWI_Sensorstatus_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_Sensorstatus_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_Sensorstatus; SigMappingKey LWI_Sensorstatus_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LWI_Sensorstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LWI_Sensorstatus_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_Sensorstatus_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_Sensorstatus_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPhiWhl */
/* SignalName: rba_Nds_Signal_LWI_QBit_Lenkradwinkel */

#define S_Minimum_NET_SP0_LWI_QBit_Lenkradwinkel_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_QBit_Lenkradwinkel_u8_Rx (1)
#define S_Minimum_APP_SP0_LWI_QBit_Lenkradwinkel_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_QBit_Lenkradwinkel_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_QBit_Lenkradwinkel; SigMappingKey LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_QBit_Lenkradwinkel_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_phiWhlAg */
/* SignalName: rba_Nds_Signal_LWI_Lenkradwinkel */

#define S_Minimum_NET_SP0_LWI_Lenkradwinkel_u16_Rx (0)
#define S_Maximum_NET_SP0_LWI_Lenkradwinkel_u16_Rx (8000)
#define S_Minimum_APP_SP0_LWI_Lenkradwinkel_u16_Rx (-32768)
#define S_Maximum_APP_SP0_LWI_Lenkradwinkel_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_Lenkradwinkel; SigMappingKey LWI_Lenkradwinkel_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (8000 /* MaxPhysicalValue 800.0 */)

// CALCULATED

#define S_ShiftFactor_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (15)
#define S_AFactor_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (0)
#define S_BFactor_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (74898)
#define S_CFactor_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (32768)
#define S_DFactor_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (0)
#define S_NET_Type_LWI_Lenkradwinkel_SP0_SC0_u16_Rx uint16
#define S_APP_Type_LWI_Lenkradwinkel_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_LWI_Lenkradwinkel_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPhiWhlSign */
/* SignalName: rba_Nds_Signal_LWI_VZ_Lenkradwinkel */

#define S_Minimum_NET_SP0_LWI_VZ_Lenkradwinkel_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_VZ_Lenkradwinkel_u8_Rx (1)
#define S_Minimum_APP_SP0_LWI_VZ_Lenkradwinkel_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_VZ_Lenkradwinkel_u8_Rx (255)

#define S_Minimum_NET_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_VZ_Lenkradwinkel_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stWhlSpdSign */
/* SignalName: rba_Nds_Signal_LWI_VZ_Lenkradw_Geschw */

#define S_Minimum_NET_SP0_LWI_VZ_Lenkradw_Geschw_u8_Rx (0)
#define S_Maximum_NET_SP0_LWI_VZ_Lenkradw_Geschw_u8_Rx (1)
#define S_Minimum_APP_SP0_LWI_VZ_Lenkradw_Geschw_u8_Rx (0)
#define S_Maximum_APP_SP0_LWI_VZ_Lenkradw_Geschw_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_VZ_Lenkradw_Geschw; SigMappingKey LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LWI_VZ_Lenkradw_Geschw_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_dphiWhlSpd */
/* SignalName: rba_Nds_Signal_LWI_Lenkradw_Geschw */

#define S_Minimum_NET_SP0_LWI_Lenkradw_Geschw_u16_Rx (0)
#define S_Maximum_NET_SP0_LWI_Lenkradw_Geschw_u16_Rx (500)
#define S_Minimum_APP_SP0_LWI_Lenkradw_Geschw_u16_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_SP0_LWI_Lenkradw_Geschw_u16_Rx (2147483647)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_LWI_Lenkradw_Geschw; SigMappingKey LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (500 /* MaxPhysicalValue 2500.0 */)

// CALCULATED

#define S_ShiftFactor_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (8)
#define S_AFactor_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (0)
#define S_BFactor_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (29257)
#define S_CFactor_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (256)
#define S_DFactor_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (0)
#define S_NET_Type_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx uint16
#define S_APP_Type_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx sint32

#define S_Minimum_APP_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_LWI_Lenkradw_Geschw_SP0_SC0_u16_Rx (2147483647)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_Licht_hinten_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctLH01MsgCnt */
/* SignalName: rba_Nds_Signal_Licht_hinten_01_BZ */

#define S_Minimum_NET_SP0_Licht_hinten_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_Licht_hinten_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_Licht_hinten_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_Licht_hinten_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_Licht_hinten_01_BZ; SigMappingKey Licht_hinten_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_Licht_hinten_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Licht_hinten_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_Licht_hinten_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_Licht_hinten_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkECD_b0 */
/* SignalName: rba_Nds_Signal_BCM2_Bremsl_durch_ECD */

#define S_Minimum_NET_SP0_BCM2_Bremsl_durch_ECD_u8_Rx (0)
#define S_Maximum_NET_SP0_BCM2_Bremsl_durch_ECD_u8_Rx (1)
#define S_Minimum_APP_SP0_BCM2_Bremsl_durch_ECD_u8_Rx (0)
#define S_Maximum_APP_SP0_BCM2_Bremsl_durch_ECD_u8_Rx (255)

#define S_Minimum_NET_BCM2_Bremsl_durch_ECD_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_BCM2_Bremsl_durch_ECD_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_BCM2_Bremsl_durch_ECD_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_BCM2_Bremsl_durch_ECD_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkLghtRr_b0 */
/* SignalName: rba_Nds_Signal_LH_3_Bremsl_def */

#define S_Minimum_NET_SP0_LH_3_Bremsl_def_u8_Rx (0)
#define S_Maximum_NET_SP0_LH_3_Bremsl_def_u8_Rx (1)
#define S_Minimum_APP_SP0_LH_3_Bremsl_def_u8_Rx (0)
#define S_Maximum_APP_SP0_LH_3_Bremsl_def_u8_Rx (255)

#define S_Minimum_NET_LH_3_Bremsl_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LH_3_Bremsl_def_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LH_3_Bremsl_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LH_3_Bremsl_def_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkLghtRr_b1 */
/* SignalName: rba_Nds_Signal_LH_Bremsl_li_ges_def */

#define S_Minimum_NET_SP0_LH_Bremsl_li_ges_def_u8_Rx (0)
#define S_Maximum_NET_SP0_LH_Bremsl_li_ges_def_u8_Rx (1)
#define S_Minimum_APP_SP0_LH_Bremsl_li_ges_def_u8_Rx (0)
#define S_Maximum_APP_SP0_LH_Bremsl_li_ges_def_u8_Rx (255)

#define S_Minimum_NET_LH_Bremsl_li_ges_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LH_Bremsl_li_ges_def_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LH_Bremsl_li_ges_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LH_Bremsl_li_ges_def_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stBrkLghtRr_b2 */
/* SignalName: rba_Nds_Signal_LH_Bremsl_re_ges_def */

#define S_Minimum_NET_SP0_LH_Bremsl_re_ges_def_u8_Rx (0)
#define S_Maximum_NET_SP0_LH_Bremsl_re_ges_def_u8_Rx (1)
#define S_Minimum_APP_SP0_LH_Bremsl_re_ges_def_u8_Rx (0)
#define S_Maximum_APP_SP0_LH_Bremsl_re_ges_def_u8_Rx (255)

#define S_Minimum_NET_LH_Bremsl_re_ges_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_LH_Bremsl_re_ges_def_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_LH_Bremsl_re_ges_def_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_LH_Bremsl_re_ges_def_SP0_SC0_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_OBD_Tankgeber_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlSysErr1 */
/* SignalName: rba_Nds_Signal_OBD_TG_F_Status_1 */

#define S_Minimum_NET_SP0_OBD_TG_F_Status_1_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_F_Status_1_u8_Rx (15)
#define S_Minimum_APP_SP0_OBD_TG_F_Status_1_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_TG_F_Status_1_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_1; SigMappingKey OBD_TG_F_Status_1_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_OBD_TG_F_Status_1_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_F_Status_1_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_TG_F_Status_1_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_TG_F_Status_1_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlSysErr2 */
/* SignalName: rba_Nds_Signal_OBD_TG_F_Status_2 */

#define S_Minimum_NET_SP0_OBD_TG_F_Status_2_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_F_Status_2_u8_Rx (15)
#define S_Minimum_APP_SP0_OBD_TG_F_Status_2_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_TG_F_Status_2_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_2; SigMappingKey OBD_TG_F_Status_2_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_OBD_TG_F_Status_2_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_F_Status_2_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_TG_F_Status_2_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_TG_F_Status_2_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlSysErr3 */
/* SignalName: rba_Nds_Signal_OBD_TG_F_Status_3 */

#define S_Minimum_NET_SP0_OBD_TG_F_Status_3_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_F_Status_3_u8_Rx (15)
#define S_Minimum_APP_SP0_OBD_TG_F_Status_3_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_TG_F_Status_3_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_3; SigMappingKey OBD_TG_F_Status_3_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_OBD_TG_F_Status_3_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_F_Status_3_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_TG_F_Status_3_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_TG_F_Status_3_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlSysErr4 */
/* SignalName: rba_Nds_Signal_OBD_TG_F_Status_4 */

#define S_Minimum_NET_SP0_OBD_TG_F_Status_4_u8_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_F_Status_4_u8_Rx (15)
#define S_Minimum_APP_SP0_OBD_TG_F_Status_4_u8_Rx (0)
#define S_Maximum_APP_SP0_OBD_TG_F_Status_4_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_F_Status_4; SigMappingKey OBD_TG_F_Status_4_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_OBD_TG_F_Status_4_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_F_Status_4_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_OBD_TG_F_Status_4_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_OBD_TG_F_Status_4_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_resFlSysRaw1 */
/* SignalName: rba_Nds_Signal_OBD_TG_Sens_Rohwert_1 */

#define S_Minimum_NET_SP0_OBD_TG_Sens_Rohwert_1_u16_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_Sens_Rohwert_1_u16_Rx (4095)
#define S_Minimum_APP_SP0_OBD_TG_Sens_Rohwert_1_u16_Rx (-32768)
#define S_Maximum_APP_SP0_OBD_TG_Sens_Rohwert_1_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_1; SigMappingKey OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (4095 /* MaxPhysicalValue 2047.5 */)

// CALCULATED

#define S_ShiftFactor_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (0)
#define S_AFactor_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (0)
#define S_BFactor_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (5)
#define S_CFactor_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (1)
#define S_DFactor_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (0)
#define S_NET_Type_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx uint16
#define S_APP_Type_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_OBD_TG_Sens_Rohwert_1_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_resFlSysRaw2 */
/* SignalName: rba_Nds_Signal_OBD_TG_Sens_Rohwert_2 */

#define S_Minimum_NET_SP0_OBD_TG_Sens_Rohwert_2_u16_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_Sens_Rohwert_2_u16_Rx (4095)
#define S_Minimum_APP_SP0_OBD_TG_Sens_Rohwert_2_u16_Rx (-32768)
#define S_Maximum_APP_SP0_OBD_TG_Sens_Rohwert_2_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_2; SigMappingKey OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (4095 /* MaxPhysicalValue 2047.5 */)

// CALCULATED

#define S_ShiftFactor_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (0)
#define S_AFactor_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (0)
#define S_BFactor_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (5)
#define S_CFactor_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (1)
#define S_DFactor_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (0)
#define S_NET_Type_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx uint16
#define S_APP_Type_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_OBD_TG_Sens_Rohwert_2_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_resFlSysRaw3 */
/* SignalName: rba_Nds_Signal_OBD_TG_Sens_Rohwert_3 */

#define S_Minimum_NET_SP0_OBD_TG_Sens_Rohwert_3_u16_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_Sens_Rohwert_3_u16_Rx (4095)
#define S_Minimum_APP_SP0_OBD_TG_Sens_Rohwert_3_u16_Rx (-32768)
#define S_Maximum_APP_SP0_OBD_TG_Sens_Rohwert_3_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_3; SigMappingKey OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (4095 /* MaxPhysicalValue 2047.5 */)

// CALCULATED

#define S_ShiftFactor_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (0)
#define S_AFactor_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (0)
#define S_BFactor_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (5)
#define S_CFactor_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (1)
#define S_DFactor_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (0)
#define S_NET_Type_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx uint16
#define S_APP_Type_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_OBD_TG_Sens_Rohwert_3_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_resFlSysRaw4 */
/* SignalName: rba_Nds_Signal_OBD_TG_Sens_Rohwert_4 */

#define S_Minimum_NET_SP0_OBD_TG_Sens_Rohwert_4_u16_Rx (0)
#define S_Maximum_NET_SP0_OBD_TG_Sens_Rohwert_4_u16_Rx (4095)
#define S_Minimum_APP_SP0_OBD_TG_Sens_Rohwert_4_u16_Rx (-32768)
#define S_Maximum_APP_SP0_OBD_TG_Sens_Rohwert_4_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_OBD_TG_Sens_Rohwert_4; SigMappingKey OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (4095 /* MaxPhysicalValue 2047.5 */)

// CALCULATED

#define S_ShiftFactor_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (0)
#define S_AFactor_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (0)
#define S_BFactor_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (5)
#define S_CFactor_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (1)
#define S_DFactor_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (0)
#define S_NET_Type_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx uint16
#define S_APP_Type_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_OBD_TG_Sens_Rohwert_4_SP0_SC0_u16_Rx (32767)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_SCU_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_SCU01Chksum */
/* SignalName: rba_Nds_Signal_SCU_01_CHK */

#define S_Minimum_NET_SP0_SCU_01_CHK_u8_Rx (0)
#define S_Maximum_NET_SP0_SCU_01_CHK_u8_Rx (255)
#define S_Minimum_APP_SP0_SCU_01_CHK_u8_Rx (0)
#define S_Maximum_APP_SP0_SCU_01_CHK_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_SCU_01_CHK; SigMappingKey SCU_01_CHK_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_SCU_01_CHK_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_SCU_01_CHK_SP0_SC0_u8_Rx (255 /* MaxPhysicalValue 255.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_SCU_01_CHK_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_SCU_01_CHK_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_ctSCU01MsgCnt */
/* SignalName: rba_Nds_Signal_SCU_01_BZ */

#define S_Minimum_NET_SP0_SCU_01_BZ_u8_Rx (0)
#define S_Maximum_NET_SP0_SCU_01_BZ_u8_Rx (15)
#define S_Minimum_APP_SP0_SCU_01_BZ_u8_Rx (0)
#define S_Maximum_APP_SP0_SCU_01_BZ_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_SCU_01_BZ; SigMappingKey SCU_01_BZ_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_SCU_01_BZ_SP0_SC0_u8_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_SCU_01_BZ_SP0_SC0_u8_Rx (15 /* MaxPhysicalValue 15.0 */)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_SCU_01_BZ_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_SCU_01_BZ_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_phiWhlAgADS */
/* SignalName: rba_Nds_Signal_SCU_Ue_Winkel_ADS */

#define S_Minimum_NET_SP0_SCU_Ue_Winkel_ADS_u16_Rx (0)
#define S_Maximum_NET_SP0_SCU_Ue_Winkel_ADS_u16_Rx (4093)
#define S_Minimum_APP_SP0_SCU_Ue_Winkel_ADS_u16_Rx (-32768)
#define S_Maximum_APP_SP0_SCU_Ue_Winkel_ADS_u16_Rx (32767)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_SCU_Ue_Winkel_ADS; SigMappingKey SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx*/

#define S_Minimum_NET_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (4093 /* MaxPhysicalValue 409.3 */)

// CALCULATED

#define S_ShiftFactor_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (16)
#define S_AFactor_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (0)
#define S_BFactor_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (149797)
#define S_CFactor_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (65536)
#define S_DFactor_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (0)
#define S_NET_Type_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx uint16
#define S_APP_Type_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx sint16

#define S_Minimum_APP_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (-32768)
#define S_Maximum_APP_SCU_Ue_Winkel_ADS_SP0_SC0_u16_Rx (32767)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stPhiWhlSignADS */
/* SignalName: rba_Nds_Signal_SCU_VZ_Ue_Winkel_ADS */

#define S_Minimum_NET_SP0_SCU_VZ_Ue_Winkel_ADS_u8_Rx (0)
#define S_Maximum_NET_SP0_SCU_VZ_Ue_Winkel_ADS_u8_Rx (1)
#define S_Minimum_APP_SP0_SCU_VZ_Ue_Winkel_ADS_u8_Rx (0)
#define S_Maximum_APP_SP0_SCU_VZ_Ue_Winkel_ADS_u8_Rx (255)

#define S_Minimum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC0_u8_Rx (255)

// WARNING: No SignalConversion is defined, but there are more than one ApplicationRepresentations assigned to the ReceiveApplicationPort
//          If the minimum/maximum input values are not correctly configured this can lead to unexpected behaviours

#define S_Minimum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx (0)
#define S_Maximum_NET_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx (0)
#define S_Maximum_APP_SCU_VZ_Ue_Winkel_ADS_SP0_SC1_u8_Rx (255)

/***************************************************************************/
/* PduName  : rba_Nds_ReceivePdu_STH_01 */
/***************************************************************************/

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAuxHtg_b2 */
/* SignalName: rba_Nds_Signal_STH_LED */

#define S_Minimum_NET_SP0_STH_LED_u8_Rx (0)
#define S_Maximum_NET_SP0_STH_LED_u8_Rx (1)
#define S_Minimum_APP_SP0_STH_LED_u8_Rx (0)
#define S_Maximum_APP_SP0_STH_LED_u8_Rx (255)

#define S_Minimum_NET_STH_LED_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_STH_LED_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_STH_LED_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_STH_LED_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stFlPmpReq */
/* SignalName: rba_Nds_Signal_STH_EKP_Anst */

#define S_Minimum_NET_SP0_STH_EKP_Anst_u8_Rx (0)
#define S_Maximum_NET_SP0_STH_EKP_Anst_u8_Rx (1)
#define S_Minimum_APP_SP0_STH_EKP_Anst_u8_Rx (0)
#define S_Maximum_APP_SP0_STH_EKP_Anst_u8_Rx (255)

/*  ReceiveSignalConversion rba_Nds_ReceiveSignalConversion_STH_EKP_Anst; SigMappingKey STH_EKP_Anst_SP0_SC0_u8_Rx*/

#define S_Minimum_NET_STH_EKP_Anst_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_STH_EKP_Anst_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_STH_EKP_Anst_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_STH_EKP_Anst_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAuxHtg_b1 */
/* SignalName: rba_Nds_Signal_STH_Motorvorwaermung */

#define S_Minimum_NET_SP0_STH_Motorvorwaermung_u8_Rx (0)
#define S_Maximum_NET_SP0_STH_Motorvorwaermung_u8_Rx (1)
#define S_Minimum_APP_SP0_STH_Motorvorwaermung_u8_Rx (0)
#define S_Maximum_APP_SP0_STH_Motorvorwaermung_u8_Rx (255)

#define S_Minimum_NET_STH_Motorvorwaermung_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_STH_Motorvorwaermung_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_STH_Motorvorwaermung_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_STH_Motorvorwaermung_SP0_SC0_u8_Rx (255)

/* ReceiveSignalProcessing: rba_Nds_ReceiveSignalProcessing_Com_stAuxHtg_b0 */
/* SignalName: rba_Nds_Signal_STH_war_aktiv */

#define S_Minimum_NET_SP0_STH_war_aktiv_u8_Rx (0)
#define S_Maximum_NET_SP0_STH_war_aktiv_u8_Rx (1)
#define S_Minimum_APP_SP0_STH_war_aktiv_u8_Rx (0)
#define S_Maximum_APP_SP0_STH_war_aktiv_u8_Rx (255)

#define S_Minimum_NET_STH_war_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_NET_STH_war_aktiv_SP0_SC0_u8_Rx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_APP_STH_war_aktiv_SP0_SC0_u8_Rx (0)
#define S_Maximum_APP_STH_war_aktiv_SP0_SC0_u8_Rx (255)

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/
#endif

