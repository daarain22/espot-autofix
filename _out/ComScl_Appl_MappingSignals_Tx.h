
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
#ifndef COMSCL_MAPPINGSIGNALS_TX_H
#define COMSCL_MAPPINGSIGNALS_TX_H
/* MANDATORY_INTERFACES:      */
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */
/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_01 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENG01Chksum */
/* SignalName: rba_Nds_Signal_Motor_01_CHK */

#define S_Minimum_APP_SP0_Motor_01_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_01_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_01_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_01_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_01_CHK; SigMappingKey Motor_01_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_01_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_01_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_01_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_01_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENG01MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_01_BZ */

#define S_Minimum_APP_SP0_Motor_01_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_01_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_01_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_01_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_01_BZ; SigMappingKey Motor_01_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_01_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_01_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_01_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_01_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqInrEngNoExtDem */
/* SignalName: rba_Nds_Signal_MO_Mom_o_ex */

#define S_Minimum_APP_SP0_MO_Mom_o_ex_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_o_ex_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_o_ex_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_o_ex_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_o_ex; SigMappingKey MO_Mom_o_ex_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_o_ex_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_o_ex_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_o_ex_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_o_ex_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_o_ex_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_o_ex_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_o_ex_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_o_ex_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_o_ex_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_o_ex_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_o_ex_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqInrEng */
/* SignalName: rba_Nds_Signal_MO_Mom_m_ex */

#define S_Minimum_APP_SP0_MO_Mom_m_ex_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_m_ex_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_m_ex_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_m_ex_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_m_ex; SigMappingKey MO_Mom_m_ex_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_m_ex_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_m_ex_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_m_ex_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_m_ex_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_m_ex_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_m_ex_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_m_ex_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_m_ex_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_m_ex_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_m_ex_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_m_ex_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqFrc */
/* SignalName: rba_Nds_Signal_MO_Mom_Verlust */

#define S_Minimum_APP_SP0_MO_Mom_Verlust_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Verlust_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Verlust_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Verlust_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Verlust; SigMappingKey MO_Mom_Verlust_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_Verlust_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Verlust_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_Verlust_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_Verlust_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_Verlust_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_Verlust_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_Verlust_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_Verlust_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_Verlust_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_Verlust_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Verlust_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqLim */
/* SignalName: rba_Nds_Signal_MO_Mom_Begrenzung */

#define S_Minimum_APP_SP0_MO_Mom_Begrenzung_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Begrenzung_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Begrenzung_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Begrenzung_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Begrenzung; SigMappingKey MO_Mom_Begrenzung_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_Begrenzung_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_Begrenzung_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Begrenzung_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqDrvDem */
/* SignalName: rba_Nds_Signal_MO_Mom_Fahrerwunsch */

#define S_Minimum_APP_SP0_MO_Mom_Fahrerwunsch_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Fahrerwunsch_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Fahrerwunsch_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Fahrerwunsch_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Fahrerwunsch; SigMappingKey MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Fahrerwunsch_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stKD */
/* SignalName: rba_Nds_Signal_MO_Kickdown */

#define S_Minimum_APP_SP0_MO_Kickdown_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Kickdown_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Kickdown_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Kickdown_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Kickdown; SigMappingKey MO_Kickdown_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Kickdown_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Kickdown_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Kickdown_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Kickdown_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stDFESEntry */
/* SignalName: rba_Nds_Signal_MO_KD_Fehler */

#define S_Minimum_APP_SP0_MO_KD_Fehler_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_KD_Fehler_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_KD_Fehler_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_KD_Fehler_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_KD_Fehler; SigMappingKey MO_KD_Fehler_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_KD_Fehler_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_KD_Fehler_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_KD_Fehler_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_KD_Fehler_SP0_SC0_u8_Tx (1)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_02 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENG02Chksum */
/* SignalName: rba_Nds_Signal_Motor_02_CHK */

#define S_Minimum_APP_SP0_Motor_02_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_02_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_02_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_02_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_02_CHK; SigMappingKey Motor_02_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_02_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_02_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_02_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_02_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENG02MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_02_BZ */

#define S_Minimum_APP_SP0_Motor_02_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_02_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_02_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_02_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_02_BZ; SigMappingKey Motor_02_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_02_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_02_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_02_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_02_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqMin */
/* SignalName: rba_Nds_Signal_MO_Mom_ZWR */

#define S_Minimum_APP_SP0_MO_Mom_ZWR_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_ZWR_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_ZWR_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_ZWR_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_ZWR; SigMappingKey MO_Mom_ZWR_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_ZWR_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_ZWR_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_ZWR_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_ZWR_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_ZWR_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_ZWR_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_ZWR_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_ZWR_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_ZWR_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_ZWR_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_ZWR_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqGbxDes */
/* SignalName: rba_Nds_Signal_MO_Mom_Soll */

#define S_Minimum_APP_SP0_MO_Mom_Soll_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Soll_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Soll_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Soll_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Soll; SigMappingKey MO_Mom_Soll_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_Soll_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Soll_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_Soll_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_Soll_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_Soll_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_Soll_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_Soll_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_Soll_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_Soll_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_Soll_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Soll_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_trqGbxCurr */
/* SignalName: rba_Nds_Signal_MO_Mom_Ist */

#define S_Minimum_APP_SP0_MO_Mom_Ist_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Ist_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Ist_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Ist_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Ist; SigMappingKey MO_Mom_Ist_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Mom_Ist_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Ist_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Mom_Ist_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Mom_Ist_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Mom_Ist_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Mom_Ist_SP0_SC0_u16_Tx (327680)
#define S_DFactor_MO_Mom_Ist_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Mom_Ist_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Mom_Ist_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Mom_Ist_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Ist_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 1021.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stCylShOff_Zylabschalt_01 */
/* SignalName: rba_Nds_Signal_MO_Status_Zylabschalt_01 */

#define S_Minimum_APP_SP0_MO_Status_Zylabschalt_01_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Status_Zylabschalt_01_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Status_Zylabschalt_01_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Status_Zylabschalt_01_u8_Tx (1)

#define S_Minimum_APP_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Status_Zylabschalt_01_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stEng_b0_Normalbetrieb_01 */
/* SignalName: rba_Nds_Signal_MO_Status_Normalbetrieb_01_Motor_02 */

#define S_Minimum_APP_SP0_MO_Status_Normalbetrieb_01_Motor_02_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Status_Normalbetrieb_01_Motor_02_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Status_Normalbetrieb_01_Motor_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Status_Normalbetrieb_01_Motor_02_u8_Tx (1)

#define S_Minimum_APP_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Status_Normalbetrieb_01_Motor_02_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_numGearPos */
/* SignalName: rba_Nds_Signal_MO_Gangposition */

#define S_Minimum_APP_SP0_MO_Gangposition_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Gangposition_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Gangposition_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Gangposition_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Gangposition; SigMappingKey MO_Gangposition_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Gangposition_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Gangposition_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Gangposition_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Gangposition_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_rIncrRmn */
/* SignalName: rba_Nds_Signal_MO_Momentenintegral */

#define S_Minimum_APP_SP0_MO_Momentenintegral_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Momentenintegral_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Momentenintegral_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Momentenintegral_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Momentenintegral; SigMappingKey MO_Momentenintegral_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Momentenintegral_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Momentenintegral_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Momentenintegral_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Momentenintegral_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Momentenintegral_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Momentenintegral_SP0_SC0_u8_Tx (1052535)
#define S_DFactor_MO_Momentenintegral_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Momentenintegral_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Momentenintegral_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Momentenintegral_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Momentenintegral_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 99.9855 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_03 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENG03ChkSum */
/* SignalName: rba_Nds_Signal_Motor_03_CHK */

#define S_Minimum_APP_SP0_Motor_03_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_03_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_03_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_03_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_03_CHK; SigMappingKey Motor_03_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_03_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_03_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_03_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_03_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENG03MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_03_BZ */

#define S_Minimum_APP_SP0_Motor_03_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_03_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_03_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_03_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_03_BZ; SigMappingKey Motor_03_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_03_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_03_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_03_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_03_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Fahrpedalwerte_01 */
/* SignalName: rba_Nds_Signal_MO_QBit_Fahrpedalwerte_01 */

#define S_Minimum_APP_SP0_MO_QBit_Fahrpedalwerte_01_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Fahrpedalwerte_01_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Fahrpedalwerte_01_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Fahrpedalwerte_01_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Fahrpedalwerte_01_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stTRQ_b0 */
/* SignalName: rba_Nds_Signal_MO_QBit_Motormomente */

#define S_Minimum_APP_SP0_MO_QBit_Motormomente_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Motormomente_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_QBit_Motormomente_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Motormomente_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Motormomente_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Motormomente_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Motormomente_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Motormomente_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Brk_stExt_b2 */
/* SignalName: rba_Nds_Signal_MO_QBit_Fahrer_bremst */

#define S_Minimum_APP_SP0_MO_QBit_Fahrer_bremst_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Fahrer_bremst_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_QBit_Fahrer_bremst_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Fahrer_bremst_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Fahrer_bremst_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Drehzahl_01 */
/* SignalName: rba_Nds_Signal_MO_QBit_Drehzahl_01 */

#define S_Minimum_APP_SP0_MO_QBit_Drehzahl_01_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Drehzahl_01_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Drehzahl_01_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Drehzahl_01_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Drehzahl_01_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Epm_nEng */
/* SignalName: rba_Nds_Signal_MO_Drehzahl_01 */

#define S_Minimum_APP_SP0_MO_Drehzahl_01_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Drehzahl_01_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Drehzahl_01_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Drehzahl_01_u16_Tx (65532)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Drehzahl_01; SigMappingKey MO_Drehzahl_01_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Drehzahl_01_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Drehzahl_01_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Drehzahl_01_SP0_SC0_u16_Tx (1)
#define S_AFactor_MO_Drehzahl_01_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Drehzahl_01_SP0_SC0_u16_Tx (2)
#define S_CFactor_MO_Drehzahl_01_SP0_SC0_u16_Tx (1)
#define S_DFactor_MO_Drehzahl_01_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Drehzahl_01_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Drehzahl_01_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Drehzahl_01_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Drehzahl_01_SP0_SC0_u16_Tx (65532 /* MaxPhysicalValue 16383.0 */)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Drehzahl_02; SigMappingKey MO_Drehzahl_01_SP0_SC1_u16_Tx*/

#define S_Minimum_APP_MO_Drehzahl_01_SP0_SC1_u16_Tx (-32768)
#define S_Maximum_APP_MO_Drehzahl_01_SP0_SC1_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Drehzahl_01_SP0_SC1_u16_Tx (1)
#define S_AFactor_MO_Drehzahl_01_SP0_SC1_u16_Tx (0)
#define S_BFactor_MO_Drehzahl_01_SP0_SC1_u16_Tx (2)
#define S_CFactor_MO_Drehzahl_01_SP0_SC1_u16_Tx (1)
#define S_DFactor_MO_Drehzahl_01_SP0_SC1_u16_Tx (0)
#define S_NET_Type_MO_Drehzahl_01_SP0_SC1_u16_Tx uint16
#define S_APP_Type_MO_Drehzahl_01_SP0_SC1_u16_Tx sint16

#define S_Minimum_NET_MO_Drehzahl_01_SP0_SC1_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Drehzahl_01_SP0_SC1_u16_Tx (65532 /* MaxPhysicalValue 16383.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Epm_nEng_MO_Drehzahl_01 */
/* SignalName: rba_Nds_Signal_MO_Drehzahl_01 */

#define S_Minimum_APP_SP1_MO_Drehzahl_01_u16_Tx (-32768)
#define S_Maximum_APP_SP1_MO_Drehzahl_01_u16_Tx (32767)

#define S_Minimum_NET_SP1_MO_Drehzahl_01_u16_Tx (0)
#define S_Maximum_NET_SP1_MO_Drehzahl_01_u16_Tx (65532)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Drehzahl_01; SigMappingKey MO_Drehzahl_01_SP1_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Drehzahl_01_SP1_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Drehzahl_01_SP1_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Drehzahl_01_SP1_SC0_u16_Tx (1)
#define S_AFactor_MO_Drehzahl_01_SP1_SC0_u16_Tx (0)
#define S_BFactor_MO_Drehzahl_01_SP1_SC0_u16_Tx (2)
#define S_CFactor_MO_Drehzahl_01_SP1_SC0_u16_Tx (1)
#define S_DFactor_MO_Drehzahl_01_SP1_SC0_u16_Tx (0)
#define S_NET_Type_MO_Drehzahl_01_SP1_SC0_u16_Tx uint16
#define S_APP_Type_MO_Drehzahl_01_SP1_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Drehzahl_01_SP1_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Drehzahl_01_SP1_SC0_u16_Tx (65532 /* MaxPhysicalValue 16383.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stAPPLowIdl */
/* SignalName: rba_Nds_Signal_MO_Moment_im_Leerlauf */

#define S_Minimum_APP_SP0_MO_Moment_im_Leerlauf_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Moment_im_Leerlauf_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Moment_im_Leerlauf_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Moment_im_Leerlauf_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Moment_im_Leerlauf; SigMappingKey MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Moment_im_Leerlauf_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stIntrLck */
/* SignalName: rba_Nds_Signal_MO_Interlock */

#define S_Minimum_APP_SP0_MO_Interlock_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Interlock_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Interlock_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Interlock_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Interlock; SigMappingKey MO_Interlock_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Interlock_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Interlock_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Interlock_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Interlock_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Brk_stExt_b0 */
/* SignalName: rba_Nds_Signal_MO_BLS */

#define S_Minimum_APP_SP0_MO_BLS_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_BLS_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_BLS_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_BLS_u8_Tx (1)

#define S_Minimum_APP_MO_BLS_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_BLS_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_BLS_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_BLS_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Brk_stExt_b1 */
/* SignalName: rba_Nds_Signal_MO_Fahrer_bremst */

#define S_Minimum_APP_SP0_MO_Fahrer_bremst_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Fahrer_bremst_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Fahrer_bremst_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Fahrer_bremst_u8_Tx (1)

#define S_Minimum_APP_MO_Fahrer_bremst_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Fahrer_bremst_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Fahrer_bremst_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Fahrer_bremst_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Brk_stExt_b3 */
/* SignalName: rba_Nds_Signal_MO_Konsistenz_Bremsped */

#define S_Minimum_APP_SP0_MO_Konsistenz_Bremsped_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Konsistenz_Bremsped_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Konsistenz_Bremsped_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Konsistenz_Bremsped_u8_Tx (1)

#define S_Minimum_APP_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Konsistenz_Bremsped_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stClthOut */
/* SignalName: rba_Nds_Signal_MO_Kuppl_schalter */

#define S_Minimum_APP_SP0_MO_Kuppl_schalter_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Kuppl_schalter_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Kuppl_schalter_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Kuppl_schalter_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Kuppl_schalter; SigMappingKey MO_Kuppl_schalter_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Kuppl_schalter_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Kuppl_schalter_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Kuppl_schalter_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Kuppl_schalter_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stBrkTOut */
/* SignalName: rba_Nds_Signal_MO_Timeout_ESP */

#define S_Minimum_APP_SP0_MO_Timeout_ESP_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Timeout_ESP_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Timeout_ESP_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Timeout_ESP_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Timeout_ESP; SigMappingKey MO_Timeout_ESP_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Timeout_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Timeout_ESP_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Timeout_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Timeout_ESP_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stEng_b1 */
/* SignalName: rba_Nds_Signal_MO_Motor_laeuft */

#define S_Minimum_APP_SP0_MO_Motor_laeuft_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Motor_laeuft_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Motor_laeuft_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Motor_laeuft_u8_Tx (1)

#define S_Minimum_APP_MO_Motor_laeuft_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Motor_laeuft_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Motor_laeuft_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Motor_laeuft_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_HLSDem_nSetPLo */
/* SignalName: rba_Nds_Signal_MO_Solldrehz_Leerlauf */

#define S_Minimum_APP_SP0_MO_Solldrehz_Leerlauf_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Solldrehz_Leerlauf_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Solldrehz_Leerlauf_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Solldrehz_Leerlauf_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Solldrehz_Leerlauf; SigMappingKey MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (655360)
#define S_DFactor_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Solldrehz_Leerlauf_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 2540.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_APP_rUnFlt */
/* SignalName: rba_Nds_Signal_MO_Fahrpedalrohwert_01 */

#define S_Minimum_APP_SP0_MO_Fahrpedalrohwert_01_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Fahrpedalrohwert_01_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Fahrpedalrohwert_01_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Fahrpedalrohwert_01_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_01; SigMappingKey MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (1073742)
#define S_DFactor_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Fahrpedalrohwert_01_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 101.6 */)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_02; SigMappingKey MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx*/

#define S_Minimum_APP_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (-32768)
#define S_Maximum_APP_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (15)
#define S_AFactor_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (0)
#define S_BFactor_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (32768)
#define S_CFactor_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (1073742)
#define S_DFactor_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (0)
#define S_NET_Type_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx uint8
#define S_APP_Type_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx sint16

#define S_Minimum_NET_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Fahrpedalrohwert_01_SP0_SC1_u8_Tx (254 /* MaxPhysicalValue 101.6 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_APP_rUnFlt_MO_Fahrpedalrohwert_01 */
/* SignalName: rba_Nds_Signal_MO_Fahrpedalrohwert_01 */

#define S_Minimum_APP_SP1_MO_Fahrpedalrohwert_01_u8_Tx (-32768)
#define S_Maximum_APP_SP1_MO_Fahrpedalrohwert_01_u8_Tx (32767)

#define S_Minimum_NET_SP1_MO_Fahrpedalrohwert_01_u8_Tx (0)
#define S_Maximum_NET_SP1_MO_Fahrpedalrohwert_01_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_01; SigMappingKey MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (15)
#define S_AFactor_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (0)
#define S_BFactor_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (32768)
#define S_CFactor_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (1073742)
#define S_DFactor_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (0)
#define S_NET_Type_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx uint8
#define S_APP_Type_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Fahrpedalrohwert_01_SP1_SC0_u8_Tx (254 /* MaxPhysicalValue 101.6 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stTRQ_b1 */
/* SignalName: rba_Nds_Signal_MO_erste_Ungenauschwelle */

#define S_Minimum_APP_SP0_MO_erste_Ungenauschwelle_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_erste_Ungenauschwelle_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_erste_Ungenauschwelle_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_erste_Ungenauschwelle_u8_Tx (1)

#define S_Minimum_APP_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_erste_Ungenauschwelle_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_True_cb_MO_QBit_Stressfaktor */
/* SignalName: rba_Nds_Signal_MO_QBit_Stressfaktor */

#define S_Minimum_APP_SP0_MO_QBit_Stressfaktor_u8_Tx (1)
#define S_Maximum_APP_SP0_MO_QBit_Stressfaktor_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_QBit_Stressfaktor_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Stressfaktor_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx (1)
#define S_Maximum_APP_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Stressfaktor_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_0x00 */
/* SignalName: rba_Nds_Signal_MO_Stressfaktor */

#define S_Minimum_APP_SP0_MO_Stressfaktor_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Stressfaktor_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_Stressfaktor_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Stressfaktor_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Stressfaktor; SigMappingKey MO_Stressfaktor_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Stressfaktor_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Stressfaktor_SP0_SC0_u8_Tx (0)

// CALCULATED

#define S_ShiftFactor_MO_Stressfaktor_SP0_SC0_u8_Tx (3)
#define S_AFactor_MO_Stressfaktor_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Stressfaktor_SP0_SC0_u8_Tx (8)
#define S_CFactor_MO_Stressfaktor_SP0_SC0_u8_Tx (13)
#define S_DFactor_MO_Stressfaktor_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Stressfaktor_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Stressfaktor_SP0_SC0_u8_Tx uint8

#define S_Minimum_NET_MO_Stressfaktor_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Stressfaktor_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 100.8 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_04 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_NEngInd_nOpt */
/* SignalName: rba_Nds_Signal_MO_Anzeigedrehz */

#define S_Minimum_APP_SP0_MO_Anzeigedrehz_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Anzeigedrehz_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Anzeigedrehz_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Anzeigedrehz_u16_Tx (4094)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Anzeigedrehz; SigMappingKey MO_Anzeigedrehz_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Anzeigedrehz_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Anzeigedrehz_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Anzeigedrehz_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Anzeigedrehz_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Anzeigedrehz_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Anzeigedrehz_SP0_SC0_u16_Tx (196608)
#define S_DFactor_MO_Anzeigedrehz_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Anzeigedrehz_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Anzeigedrehz_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Anzeigedrehz_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Anzeigedrehz_SP0_SC0_u16_Tx (4094 /* MaxPhysicalValue 12282.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_pCACDs */
/* SignalName: rba_Nds_Signal_MO_Ladedruck */

#define S_Minimum_APP_SP0_MO_Ladedruck_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Ladedruck_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Ladedruck_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Ladedruck_u16_Tx (510)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Ladedruck; SigMappingKey MO_Ladedruck_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Ladedruck_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Ladedruck_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Ladedruck_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Ladedruck_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Ladedruck_SP0_SC0_u16_Tx (33)
#define S_CFactor_MO_Ladedruck_SP0_SC0_u16_Tx (328)
#define S_DFactor_MO_Ladedruck_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Ladedruck_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Ladedruck_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Ladedruck_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Ladedruck_SP0_SC0_u16_Tx (510 /* MaxPhysicalValue 5.1 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_FlSys_volFlConsDspl */
/* SignalName: rba_Nds_Signal_MO_KVS */

#define S_Minimum_APP_SP0_MO_KVS_u16_Tx (0)
#define S_Maximum_APP_SP0_MO_KVS_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_KVS_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_KVS_u16_Tx (32767)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_KVS; SigMappingKey MO_KVS_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_KVS_SP0_SC0_u16_Tx (0)
#define S_Maximum_APP_MO_KVS_SP0_SC0_u16_Tx (32767)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_KVS_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_KVS_SP0_SC0_u16_Tx (32767 /* MaxPhysicalValue 32767.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stFlConsOvrFlw */
/* SignalName: rba_Nds_Signal_MO_KVS_Ueberlauf */

#define S_Minimum_APP_SP0_MO_KVS_Ueberlauf_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_KVS_Ueberlauf_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_KVS_Ueberlauf_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_KVS_Ueberlauf_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_KVS_Ueberlauf; SigMappingKey MO_KVS_Ueberlauf_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_KVS_Ueberlauf_SP0_SC0_u8_Tx (1)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_05 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENG05ChkSum */
/* SignalName: rba_Nds_Signal_Motor_05_CHK */

#define S_Minimum_APP_SP0_Motor_05_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_05_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_05_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_05_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_05_CHK; SigMappingKey Motor_05_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_05_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_05_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_05_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_05_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENG05MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_05_BZ */

#define S_Minimum_APP_SP0_Motor_05_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_05_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_05_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_05_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_05_BZ; SigMappingKey Motor_05_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_05_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_05_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_05_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_05_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_AirC_stCmprRedTrq */
/* SignalName: rba_Nds_Signal_MO_EKlKomLeiRed */

#define S_Minimum_APP_SP0_MO_EKlKomLeiRed_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_EKlKomLeiRed_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_EKlKomLeiRed_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_EKlKomLeiRed_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_EKlKomLeiRed; SigMappingKey MO_EKlKomLeiRed_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_EKlKomLeiRed_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_EKlKomLeiRed_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_EKlKomLeiRed_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_EKlKomLeiRed_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CoESS_stRcpt */
/* SignalName: rba_Nds_Signal_MO_Freig_Reku */

#define S_Minimum_APP_SP0_MO_Freig_Reku_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Freig_Reku_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Freig_Reku_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Freig_Reku_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Freig_Reku; SigMappingKey MO_Freig_Reku_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Freig_Reku_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Freig_Reku_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Freig_Reku_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Freig_Reku_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CoESS_stRcpt01 */
/* SignalName: rba_Nds_Signal_MO_Freig_Reku */

#define S_Minimum_APP_SP1_MO_Freig_Reku_u8_Tx (0)
#define S_Maximum_APP_SP1_MO_Freig_Reku_u8_Tx (255)

#define S_Minimum_NET_SP1_MO_Freig_Reku_u8_Tx (0)
#define S_Maximum_NET_SP1_MO_Freig_Reku_u8_Tx (3)

#define S_Minimum_APP_MO_Freig_Reku_SP1_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Freig_Reku_SP1_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Freig_Reku_SP1_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Freig_Reku_SP1_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stAirCIntv */
/* SignalName: rba_Nds_Signal_MO_Klima_Eingr */

#define S_Minimum_APP_SP0_MO_Klima_Eingr_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Klima_Eingr_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Klima_Eingr_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Klima_Eingr_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Klima_Eingr; SigMappingKey MO_Klima_Eingr_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Klima_Eingr_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Klima_Eingr_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Klima_Eingr_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Klima_Eingr_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stEng_b0_Normalbetrieb_02 */
/* SignalName: rba_Nds_Signal_MO_Status_Normalbetrieb_02 */

#define S_Minimum_APP_SP0_MO_Status_Normalbetrieb_02_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Status_Normalbetrieb_02_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Status_Normalbetrieb_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Status_Normalbetrieb_02_u8_Tx (1)

#define S_Minimum_APP_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Status_Normalbetrieb_02_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_EngDem_stErr_b0 */
/* SignalName: rba_Nds_Signal_MO_Schaltbeeinfl_Leistungsbegr */

#define S_Minimum_APP_SP0_MO_Schaltbeeinfl_Leistungsbegr_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Schaltbeeinfl_Leistungsbegr_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Schaltbeeinfl_Leistungsbegr_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Schaltbeeinfl_Leistungsbegr_u8_Tx (1)

#define S_Minimum_APP_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Schaltbeeinfl_Leistungsbegr_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stTraOvrd_b1 */
/* SignalName: rba_Nds_Signal_MO_Schaltbeeinfl_Partikelfilter */

#define S_Minimum_APP_SP0_MO_Schaltbeeinfl_Partikelfilter_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Schaltbeeinfl_Partikelfilter_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Schaltbeeinfl_Partikelfilter_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Schaltbeeinfl_Partikelfilter_u8_Tx (1)

#define S_Minimum_APP_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Schaltbeeinfl_Partikelfilter_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stEGT */
/* SignalName: rba_Nds_Signal_MO_Prio_MIN_Wunschdrehzahl */

#define S_Minimum_APP_SP0_MO_Prio_MIN_Wunschdrehzahl_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Prio_MIN_Wunschdrehzahl_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Prio_MIN_Wunschdrehzahl_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Prio_MIN_Wunschdrehzahl_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Prio_MIN_Wunschdrehzahl; SigMappingKey MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Prio_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_StSys_stStrtRlsFrm */
/* SignalName: rba_Nds_Signal_MO_Freig_Anlass */

#define S_Minimum_APP_SP0_MO_Freig_Anlass_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Freig_Anlass_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Freig_Anlass_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Freig_Anlass_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Freig_Anlass; SigMappingKey MO_Freig_Anlass_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Freig_Anlass_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Freig_Anlass_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Freig_Anlass_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Freig_Anlass_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_StSys_stStrtDisengaFrm */
/* SignalName: rba_Nds_Signal_MO_Aussp_Anlass */

#define S_Minimum_APP_SP0_MO_Aussp_Anlass_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Aussp_Anlass_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Aussp_Anlass_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Aussp_Anlass_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Aussp_Anlass; SigMappingKey MO_Aussp_Anlass_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Aussp_Anlass_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Aussp_Anlass_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Aussp_Anlass_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Aussp_Anlass_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_nEngDes */
/* SignalName: rba_Nds_Signal_MO_MAX_Wunschdrehzahl */

#define S_Minimum_APP_SP0_MO_MAX_Wunschdrehzahl_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_MAX_Wunschdrehzahl_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_MAX_Wunschdrehzahl_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_MAX_Wunschdrehzahl_u16_Tx (510)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_MAX_Wunschdrehzahl; SigMappingKey MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (1638400)
#define S_DFactor_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_MAX_Wunschdrehzahl_SP0_SC0_u16_Tx (510 /* MaxPhysicalValue 12750.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_EngDem_stErr_b3 */
/* SignalName: rba_Nds_Signal_MO_Prio_MAX_Wunschdrehzahl */

#define S_Minimum_APP_SP0_MO_Prio_MAX_Wunschdrehzahl_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Prio_MAX_Wunschdrehzahl_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Prio_MAX_Wunschdrehzahl_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Prio_MAX_Wunschdrehzahl_u8_Tx (1)

#define S_Minimum_APP_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Prio_MAX_Wunschdrehzahl_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stGbxIntvLeadActv */
/* SignalName: rba_Nds_Signal_MO_Luftpfad_aktiv */

#define S_Minimum_APP_SP0_MO_Luftpfad_aktiv_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Luftpfad_aktiv_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Luftpfad_aktiv_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Luftpfad_aktiv_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Luftpfad_aktiv; SigMappingKey MO_Luftpfad_aktiv_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Luftpfad_aktiv_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_VehMot_stPrpLLim */
/* SignalName: rba_Nds_Signal_MO_v_Begrenz_Aktiv */

#define S_Minimum_APP_SP0_MO_v_Begrenz_Aktiv_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_v_Begrenz_Aktiv_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_v_Begrenz_Aktiv_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_v_Begrenz_Aktiv_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_v_Begrenz_Aktiv; SigMappingKey MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_v_Begrenz_Aktiv_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_LLim_stMaxActvLvlECU */
/* SignalName: rba_Nds_Signal_MO_v_Begrenz_Aktivierbar */

#define S_Minimum_APP_SP0_MO_v_Begrenz_Aktivierbar_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_v_Begrenz_Aktivierbar_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_v_Begrenz_Aktivierbar_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_v_Begrenz_Aktivierbar_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_v_Begrenz_Aktivierbar; SigMappingKey MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_v_Begrenz_Aktivierbar_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_StrtCtl_stT75 */
/* SignalName: rba_Nds_Signal_MO_Anf_KL75 */

#define S_Minimum_APP_SP0_MO_Anf_KL75_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Anf_KL75_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Anf_KL75_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Anf_KL75_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Anf_KL75; SigMappingKey MO_Anf_KL75_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Anf_KL75_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Anf_KL75_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Anf_KL75_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Anf_KL75_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_DrvPrgSwt_numCurrCAN */
/* SignalName: rba_Nds_Signal_MO_Charisma_FahrPr */

#define S_Minimum_APP_SP0_MO_Charisma_FahrPr_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Charisma_FahrPr_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Charisma_FahrPr_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Charisma_FahrPr_u8_Tx (7)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Charisma_FahrPr; SigMappingKey MO_Charisma_FahrPr_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Charisma_FahrPr_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Charisma_FahrPr_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Charisma_FahrPr_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Charisma_FahrPr_SP0_SC0_u8_Tx (7 /* MaxPhysicalValue 7.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_DrvPrgSwt_st */
/* SignalName: rba_Nds_Signal_MO_Charisma_Status */

#define S_Minimum_APP_SP0_MO_Charisma_Status_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Charisma_Status_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Charisma_Status_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Charisma_Status_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Charisma_Status; SigMappingKey MO_Charisma_Status_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Charisma_Status_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Charisma_Status_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Charisma_Status_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Charisma_Status_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stDrvPrgSwtAvl */
/* SignalName: rba_Nds_Signal_MO_Charisma_Umschaltung */

#define S_Minimum_APP_SP0_MO_Charisma_Umschaltung_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Charisma_Umschaltung_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Charisma_Umschaltung_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Charisma_Umschaltung_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Charisma_Umschaltung; SigMappingKey MO_Charisma_Umschaltung_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Charisma_Umschaltung_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_PspCtl_stFlPmpAct */
/* SignalName: rba_Nds_Signal_MO_Handshake_STH_Motor_05 */

#define S_Minimum_APP_SP0_MO_Handshake_STH_Motor_05_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Handshake_STH_Motor_05_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Handshake_STH_Motor_05_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Handshake_STH_Motor_05_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Handshake_STH_Motor_05; SigMappingKey MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Handshake_STH_Motor_05_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_nEngMin */
/* SignalName: rba_Nds_Signal_MO_MIN_Wunschdrehzahl */

#define S_Minimum_APP_SP0_MO_MIN_Wunschdrehzahl_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_MIN_Wunschdrehzahl_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_MIN_Wunschdrehzahl_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_MIN_Wunschdrehzahl_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_MIN_Wunschdrehzahl; SigMappingKey MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (1638400)
#define S_DFactor_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_MIN_Wunschdrehzahl_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 6350.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_rNOvrd */
/* SignalName: rba_Nds_Signal_MO_Drehzahlbeeinflussung */

#define S_Minimum_APP_SP0_MO_Drehzahlbeeinflussung_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Drehzahlbeeinflussung_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Drehzahlbeeinflussung_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Drehzahlbeeinflussung_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Drehzahlbeeinflussung; SigMappingKey MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (1046898)
#define S_DFactor_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Drehzahlbeeinflussung_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 99.45 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_06_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_07 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Ansaugluft_Temp */
/* SignalName: rba_Nds_Signal_MO_QBit_Ansaugluft_Temp */

#define S_Minimum_APP_SP0_MO_QBit_Ansaugluft_Temp_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Ansaugluft_Temp_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Ansaugluft_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Ansaugluft_Temp_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Ansaugluft_Temp_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Oel_Temp */
/* SignalName: rba_Nds_Signal_MO_QBit_Oel_Temp */

#define S_Minimum_APP_SP0_MO_QBit_Oel_Temp_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Oel_Temp_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Oel_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Oel_Temp_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Oel_Temp_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stEngTQBit */
/* SignalName: rba_Nds_Signal_MO_QBit_Kuehlmittel_Temp */

#define S_Minimum_APP_SP0_MO_QBit_Kuehlmittel_Temp_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Kuehlmittel_Temp_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_QBit_Kuehlmittel_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Kuehlmittel_Temp_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_QBit_Kuehlmittel_Temp; SigMappingKey MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Kuehlmittel_Temp_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stSoundActr */
/* SignalName: rba_Nds_Signal_MO_Stellgliedtest_Soundaktuator */

#define S_Minimum_APP_SP0_MO_Stellgliedtest_Soundaktuator_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Stellgliedtest_Soundaktuator_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Stellgliedtest_Soundaktuator_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Stellgliedtest_Soundaktuator_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Stellgliedtest_Soundaktuator; SigMappingKey MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Stellgliedtest_Soundaktuator_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stHEV_b5 */
/* SignalName: rba_Nds_Signal_MO_HYB_Fehler_HV_Netz */

#define S_Minimum_APP_SP0_MO_HYB_Fehler_HV_Netz_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_HYB_Fehler_HV_Netz_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_HYB_Fehler_HV_Netz_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_HYB_Fehler_HV_Netz_u8_Tx (1)

#define S_Minimum_APP_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_HYB_Fehler_HV_Netz_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_SwsVW_bVlvGbxClgPrs */
/* SignalName: rba_Nds_Signal_MO_aktives_Getriebeheizen */

#define S_Minimum_APP_SP0_MO_aktives_Getriebeheizen_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_aktives_Getriebeheizen_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_aktives_Getriebeheizen_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_aktives_Getriebeheizen_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_aktives_Getriebeheizen; SigMappingKey MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_aktives_Getriebeheizen_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_SwsVW_stVlvHeat */
/* SignalName: rba_Nds_Signal_MO_Absperrventil_oeffnen */

#define S_Minimum_APP_SP0_MO_Absperrventil_oeffnen_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Absperrventil_oeffnen_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Absperrventil_oeffnen_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Absperrventil_oeffnen_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Absperrventil_oeffnen; SigMappingKey MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Absperrventil_oeffnen_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Air_tCACDs */
/* SignalName: rba_Nds_Signal_MO_Ansaugluft_Temp */

#define S_Minimum_APP_SP0_MO_Ansaugluft_Temp_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Ansaugluft_Temp_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Ansaugluft_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Ansaugluft_Temp_u8_Tx (253)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Ansaugluft_Temp; SigMappingKey MO_Ansaugluft_Temp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (0)
#define S_AFactor_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (480)
#define S_BFactor_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (131108)
#define S_CFactor_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (8)
#define S_DFactor_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (2049)
#define S_NET_Type_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (0 /* MinPhysicalValue -48.0 */)
#define S_Maximum_NET_MO_Ansaugluft_Temp_SP0_SC0_u8_Tx (253 /* MaxPhysicalValue 141.75 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Oil_tPULS */
/* SignalName: rba_Nds_Signal_MO_Oel_Temp */

#define S_Minimum_APP_SP0_MO_Oel_Temp_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Oel_Temp_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Oel_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Oel_Temp_u8_Tx (253)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Oel_Temp; SigMappingKey MO_Oel_Temp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Oel_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Oel_Temp_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Oel_Temp_SP0_SC0_u8_Tx (0)
#define S_AFactor_MO_Oel_Temp_SP0_SC0_u8_Tx (600)
#define S_BFactor_MO_Oel_Temp_SP0_SC0_u8_Tx (163885)
#define S_CFactor_MO_Oel_Temp_SP0_SC0_u8_Tx (10)
#define S_DFactor_MO_Oel_Temp_SP0_SC0_u8_Tx (2731)
#define S_NET_Type_MO_Oel_Temp_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Oel_Temp_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Oel_Temp_SP0_SC0_u8_Tx (0 /* MinPhysicalValue -60.0 */)
#define S_Maximum_NET_MO_Oel_Temp_SP0_SC0_u8_Tx (253 /* MaxPhysicalValue 193.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_tEngT */
/* SignalName: rba_Nds_Signal_MO_Kuehlmittel_Temp */

#define S_Minimum_APP_SP0_MO_Kuehlmittel_Temp_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Kuehlmittel_Temp_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Kuehlmittel_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Kuehlmittel_Temp_u8_Tx (253)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Kuehlmittel_Temp; SigMappingKey MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (-73773875)
#define S_BFactor_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (245760)
#define S_DFactor_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (0 /* MinPhysicalValue -48.0 */)
#define S_Maximum_NET_MO_Kuehlmittel_Temp_SP0_SC0_u8_Tx (253 /* MaxPhysicalValue 141.75 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_EnvP_p */
/* SignalName: rba_Nds_Signal_MO_Hoeheninfo */

#define S_Minimum_APP_SP0_MO_Hoeheninfo_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Hoeheninfo_u8_Tx (3500)

#define S_Minimum_NET_SP0_MO_Hoeheninfo_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Hoeheninfo_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Hoeheninfo; SigMappingKey MO_Hoeheninfo_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Hoeheninfo_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Hoeheninfo_SP0_SC0_u8_Tx (3500)

// CALCULATED

#define S_ShiftFactor_MO_Hoeheninfo_SP0_SC0_u8_Tx (5)
#define S_AFactor_MO_Hoeheninfo_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Hoeheninfo_SP0_SC0_u8_Tx (32)
#define S_CFactor_MO_Hoeheninfo_SP0_SC0_u8_Tx (0)
#define S_DFactor_MO_Hoeheninfo_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Hoeheninfo_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Hoeheninfo_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Hoeheninfo_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Hoeheninfo_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 1.98374 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_FanCtl_stOk */
/* SignalName: rba_Nds_Signal_MO_Kennfeldk */

#define S_Minimum_APP_SP0_MO_Kennfeldk_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Kennfeldk_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Kennfeldk_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Kennfeldk_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Kennfeldk; SigMappingKey MO_Kennfeldk_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Kennfeldk_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Kennfeldk_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Kennfeldk_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Kennfeldk_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dCANVer */
/* SignalName: rba_Nds_Signal_MO_Versionsinfo */

#define S_Minimum_APP_SP0_MO_Versionsinfo_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Versionsinfo_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Versionsinfo_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Versionsinfo_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Versionsinfo; SigMappingKey MO_Versionsinfo_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Versionsinfo_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Versionsinfo_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Versionsinfo_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Versionsinfo_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 63.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_SwsVW_bVlvGbxClg */
/* SignalName: rba_Nds_Signal_MO_Getriebe_kuehlen */

#define S_Minimum_APP_SP0_MO_Getriebe_kuehlen_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Getriebe_kuehlen_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Getriebe_kuehlen_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Getriebe_kuehlen_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Getriebe_kuehlen; SigMappingKey MO_Getriebe_kuehlen_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Getriebe_kuehlen_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_PhyMod_moiEng */
/* SignalName: rba_Nds_Signal_MO_Mom_Traegheit_02 */

#define S_Minimum_APP_SP0_MO_Mom_Traegheit_02_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Mom_Traegheit_02_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Mom_Traegheit_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Mom_Traegheit_02_u8_Tx (31)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Mom_Traegheit_02; SigMappingKey MO_Mom_Traegheit_02_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx (32767)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Mom_Traegheit_02_SP0_SC0_u8_Tx (31 /* MaxPhysicalValue 0.31 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_SwsVW_rWaPmpHeat */
/* SignalName: rba_Nds_Signal_MO_Heizungspumpenansteuerung */

#define S_Minimum_APP_SP0_MO_Heizungspumpenansteuerung_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Heizungspumpenansteuerung_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Heizungspumpenansteuerung_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Heizungspumpenansteuerung_u8_Tx (10)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Heizungspumpenansteuerung; SigMappingKey MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (26843546)
#define S_DFactor_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Heizungspumpenansteuerung_SP0_SC0_u8_Tx (10 /* MaxPhysicalValue 100.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CoESS_stRcpt_b2 */
/* SignalName: rba_Nds_Signal_MO_SpannungsAnf */

#define S_Minimum_APP_SP0_MO_SpannungsAnf_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_SpannungsAnf_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_SpannungsAnf_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_SpannungsAnf_u8_Tx (1)

#define S_Minimum_APP_MO_SpannungsAnf_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_SpannungsAnf_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_SpannungsAnf_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_SpannungsAnf_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_tiHtgPmpPostDrv */
/* SignalName: rba_Nds_Signal_MO_Nachlaufzeit_Heizungspumpe */

#define S_Minimum_APP_SP0_MO_Nachlaufzeit_Heizungspumpe_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Nachlaufzeit_Heizungspumpe_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Nachlaufzeit_Heizungspumpe_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Nachlaufzeit_Heizungspumpe_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Nachlaufzeit_Heizungspumpe; SigMappingKey MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (491520)
#define S_DFactor_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Nachlaufzeit_Heizungspumpe_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 945.0 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_08 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENG08ChkSum */
/* SignalName: rba_Nds_Signal_Motor_08_CHK */

#define S_Minimum_APP_SP0_Motor_08_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_08_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_08_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_08_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_08_CHK; SigMappingKey Motor_08_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_08_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_08_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_08_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_08_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENG08MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_08_BZ */

#define S_Minimum_APP_SP0_Motor_08_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_08_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_08_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_08_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_08_BZ; SigMappingKey Motor_08_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_08_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_08_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_08_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_08_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Drehzahl_02 */
/* SignalName: rba_Nds_Signal_MO_QBit_Drehzahl_02 */

#define S_Minimum_APP_SP0_MO_QBit_Drehzahl_02_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Drehzahl_02_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Drehzahl_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Drehzahl_02_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Drehzahl_02_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Frm_False_cb_MO_QBit_Fahrpedalwerte_02 */
/* SignalName: rba_Nds_Signal_MO_QBit_Fahrpedalwerte_02 */

#define S_Minimum_APP_SP0_MO_QBit_Fahrpedalwerte_02_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_QBit_Fahrpedalwerte_02_u8_Tx (0)

#define S_Minimum_NET_SP0_MO_QBit_Fahrpedalwerte_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_QBit_Fahrpedalwerte_02_u8_Tx (1)

#define S_Minimum_APP_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx (0)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_QBit_Fahrpedalwerte_02_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stCylShOff_Zylabschalt_02 */
/* SignalName: rba_Nds_Signal_MO_Status_Zylabschalt_02 */

#define S_Minimum_APP_SP0_MO_Status_Zylabschalt_02_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Status_Zylabschalt_02_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Status_Zylabschalt_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Status_Zylabschalt_02_u8_Tx (1)

#define S_Minimum_APP_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Status_Zylabschalt_02_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Epm_nEng_MO_Drehzahl_02 */
/* SignalName: rba_Nds_Signal_MO_Drehzahl_02 */

#define S_Minimum_APP_SP0_MO_Drehzahl_02_u16_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Drehzahl_02_u16_Tx (32767)

#define S_Minimum_NET_SP0_MO_Drehzahl_02_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Drehzahl_02_u16_Tx (65532)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Drehzahl_02; SigMappingKey MO_Drehzahl_02_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Drehzahl_02_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_MO_Drehzahl_02_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Drehzahl_02_SP0_SC0_u16_Tx (1)
#define S_AFactor_MO_Drehzahl_02_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Drehzahl_02_SP0_SC0_u16_Tx (2)
#define S_CFactor_MO_Drehzahl_02_SP0_SC0_u16_Tx (1)
#define S_DFactor_MO_Drehzahl_02_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Drehzahl_02_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Drehzahl_02_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_MO_Drehzahl_02_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Drehzahl_02_SP0_SC0_u16_Tx (65532 /* MaxPhysicalValue 16383.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_APP_rUnFlt_MO_Fahrpedalrohwert_02 */
/* SignalName: rba_Nds_Signal_MO_Fahrpedalrohwert_02 */

#define S_Minimum_APP_SP0_MO_Fahrpedalrohwert_02_u8_Tx (-32768)
#define S_Maximum_APP_SP0_MO_Fahrpedalrohwert_02_u8_Tx (32767)

#define S_Minimum_NET_SP0_MO_Fahrpedalrohwert_02_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Fahrpedalrohwert_02_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Fahrpedalrohwert_02; SigMappingKey MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (1073742)
#define S_DFactor_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Fahrpedalrohwert_02_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 101.6 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_09_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_Motor_Code_01 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ENGCOD01ChkSum */
/* SignalName: rba_Nds_Signal_Motor_Code_01_CHK */

#define S_Minimum_APP_SP0_Motor_Code_01_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_Code_01_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_Code_01_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_Code_01_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_Code_01_CHK; SigMappingKey Motor_Code_01_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_Code_01_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_Code_01_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_Code_01_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_Code_01_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctENGCOD01MsgCnt */
/* SignalName: rba_Nds_Signal_Motor_Code_01_BZ */

#define S_Minimum_APP_SP0_Motor_Code_01_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_Motor_Code_01_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_Motor_Code_01_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_Motor_Code_01_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_Motor_Code_01_BZ; SigMappingKey Motor_Code_01_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_Motor_Code_01_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_Motor_Code_01_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_Motor_Code_01_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_Motor_Code_01_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_facTrq */
/* SignalName: rba_Nds_Signal_MO_Faktor_Momente */

#define S_Minimum_APP_SP0_MO_Faktor_Momente_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Faktor_Momente_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Faktor_Momente_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Faktor_Momente_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Faktor_Momente; SigMappingKey MO_Faktor_Momente_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Faktor_Momente_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Faktor_Momente_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Faktor_Momente_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Faktor_Momente_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dHEVTyp */
/* SignalName: rba_Nds_Signal_MO_Hybridfahrzeug */

#define S_Minimum_APP_SP0_MO_Hybridfahrzeug_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Hybridfahrzeug_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Hybridfahrzeug_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Hybridfahrzeug_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Hybridfahrzeug; SigMappingKey MO_Hybridfahrzeug_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Hybridfahrzeug_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Hybridfahrzeug_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Hybridfahrzeug_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Hybridfahrzeug_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dEngCod */
/* SignalName: rba_Nds_Signal_MO_Code */

#define S_Minimum_APP_SP0_MO_Code_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Code_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Code_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Code_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Code; SigMappingKey MO_Code_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Code_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Code_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Code_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Code_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dGbxCod */
/* SignalName: rba_Nds_Signal_MO_Getriebe_Code */

#define S_Minimum_APP_SP0_MO_Getriebe_Code_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Getriebe_Code_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Getriebe_Code_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Getriebe_Code_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Getriebe_Code; SigMappingKey MO_Getriebe_Code_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Getriebe_Code_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Getriebe_Code_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Getriebe_Code_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Getriebe_Code_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 63.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_numCyl */
/* SignalName: rba_Nds_Signal_MO_Anzahl_Zyl */

#define S_Minimum_APP_SP0_MO_Anzahl_Zyl_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Anzahl_Zyl_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Anzahl_Zyl_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Anzahl_Zyl_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Anzahl_Zyl; SigMappingKey MO_Anzahl_Zyl_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Anzahl_Zyl_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Anzahl_Zyl_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Anzahl_Zyl_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Anzahl_Zyl_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dEngTyp */
/* SignalName: rba_Nds_Signal_MO_Kraftstoffart */

#define S_Minimum_APP_SP0_MO_Kraftstoffart_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Kraftstoffart_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Kraftstoffart_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Kraftstoffart_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Kraftstoffart; SigMappingKey MO_Kraftstoffart_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Kraftstoffart_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Kraftstoffart_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Kraftstoffart_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Kraftstoffart_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_volCubCap */
/* SignalName: rba_Nds_Signal_MO_Hubraum */

#define S_Minimum_APP_SP0_MO_Hubraum_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Hubraum_u8_Tx (65535)

#define S_Minimum_NET_SP0_MO_Hubraum_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Hubraum_u8_Tx (127)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Hubraum; SigMappingKey MO_Hubraum_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Hubraum_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Hubraum_SP0_SC0_u8_Tx (65535)

// CALCULATED

#define S_ShiftFactor_MO_Hubraum_SP0_SC0_u8_Tx (15)
#define S_AFactor_MO_Hubraum_SP0_SC0_u8_Tx (0)
#define S_BFactor_MO_Hubraum_SP0_SC0_u8_Tx (32768)
#define S_CFactor_MO_Hubraum_SP0_SC0_u8_Tx (327680)
#define S_DFactor_MO_Hubraum_SP0_SC0_u8_Tx (0)
#define S_NET_Type_MO_Hubraum_SP0_SC0_u8_Tx uint8
#define S_APP_Type_MO_Hubraum_SP0_SC0_u8_Tx uint16

#define S_Minimum_NET_MO_Hubraum_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Hubraum_SP0_SC0_u8_Tx (127 /* MaxPhysicalValue 12.7 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dAirIndSys */
/* SignalName: rba_Nds_Signal_MO_Ansaugsystem */

#define S_Minimum_APP_SP0_MO_Ansaugsystem_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Ansaugsystem_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Ansaugsystem_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Ansaugsystem_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Ansaugsystem; SigMappingKey MO_Ansaugsystem_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Ansaugsystem_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Ansaugsystem_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Ansaugsystem_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Ansaugsystem_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_pwrEngMax */
/* SignalName: rba_Nds_Signal_MO_Leistung */

#define S_Minimum_APP_SP0_MO_Leistung_u16_Tx (0)
#define S_Maximum_APP_SP0_MO_Leistung_u16_Tx (65535)

#define S_Minimum_NET_SP0_MO_Leistung_u16_Tx (0)
#define S_Maximum_NET_SP0_MO_Leistung_u16_Tx (511)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Leistung; SigMappingKey MO_Leistung_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_MO_Leistung_SP0_SC0_u16_Tx (0)
#define S_Maximum_APP_MO_Leistung_SP0_SC0_u16_Tx (65535)

// CALCULATED

#define S_ShiftFactor_MO_Leistung_SP0_SC0_u16_Tx (15)
#define S_AFactor_MO_Leistung_SP0_SC0_u16_Tx (0)
#define S_BFactor_MO_Leistung_SP0_SC0_u16_Tx (32768)
#define S_CFactor_MO_Leistung_SP0_SC0_u16_Tx (3276800)
#define S_DFactor_MO_Leistung_SP0_SC0_u16_Tx (0)
#define S_NET_Type_MO_Leistung_SP0_SC0_u16_Tx uint16
#define S_APP_Type_MO_Leistung_SP0_SC0_u16_Tx uint16

#define S_Minimum_NET_MO_Leistung_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Leistung_SP0_SC0_u16_Tx (511 /* MaxPhysicalValue 511.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dExhTyp */
/* SignalName: rba_Nds_Signal_MO_Abgastyp */

#define S_Minimum_APP_SP0_MO_Abgastyp_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Abgastyp_u8_Tx (255)

#define S_Minimum_NET_SP0_MO_Abgastyp_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Abgastyp_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Abgastyp; SigMappingKey MO_Abgastyp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Abgastyp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Abgastyp_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Abgastyp_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_MO_Abgastyp_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 63.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dInjTyp */
/* SignalName: rba_Nds_Signal_MO_Einspritzart */

#define S_Minimum_APP_SP0_MO_Einspritzart_u8_Tx (0)
#define S_Maximum_APP_SP0_MO_Einspritzart_u8_Tx (1)

#define S_Minimum_NET_SP0_MO_Einspritzart_u8_Tx (0)
#define S_Maximum_NET_SP0_MO_Einspritzart_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_MO_Einspritzart; SigMappingKey MO_Einspritzart_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_MO_Einspritzart_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_MO_Einspritzart_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_MO_Einspritzart_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_MO_Einspritzart_SP0_SC0_u8_Tx (1)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_OBD_01 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_dEngCT */
/* SignalName: rba_Nds_Signal_OBD_Eng_Cool_Temp */

#define S_Minimum_APP_SP0_OBD_Eng_Cool_Temp_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Eng_Cool_Temp_u8_Tx (255)

#define S_Minimum_NET_SP0_OBD_Eng_Cool_Temp_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Eng_Cool_Temp_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_OBD_Eng_Cool_Temp; SigMappingKey OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (255)

// CALCULATED

#define S_ShiftFactor_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (0)
#define S_AFactor_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (40)
#define S_BFactor_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (1)
#define S_CFactor_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (1)
#define S_DFactor_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (0)
#define S_NET_Type_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx uint8
#define S_APP_Type_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx uint8

#define S_Minimum_NET_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Eng_Cool_Temp_SP0_SC0_u8_Tx (255)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stOBDMinTrp */
/* SignalName: rba_Nds_Signal_OBD_Minimum_Trip */

#define S_Minimum_APP_SP0_OBD_Minimum_Trip_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Minimum_Trip_u8_Tx (1)

#define S_Minimum_NET_SP0_OBD_Minimum_Trip_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Minimum_Trip_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_OBD_Minimum_Trip; SigMappingKey OBD_Minimum_Trip_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_OBD_Minimum_Trip_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Minimum_Trip_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_OBD_Minimum_Trip_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Minimum_Trip_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stCycl_b1 */
/* SignalName: rba_Nds_Signal_OBD_Driving_Cycle */

#define S_Minimum_APP_SP0_OBD_Driving_Cycle_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Driving_Cycle_u8_Tx (1)

#define S_Minimum_NET_SP0_OBD_Driving_Cycle_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Driving_Cycle_u8_Tx (1)

#define S_Minimum_APP_OBD_Driving_Cycle_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Driving_Cycle_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_OBD_Driving_Cycle_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Driving_Cycle_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stCycl_b0 */
/* SignalName: rba_Nds_Signal_OBD_Warm_Up_Cycle */

#define S_Minimum_APP_SP0_OBD_Warm_Up_Cycle_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Warm_Up_Cycle_u8_Tx (1)

#define S_Minimum_NET_SP0_OBD_Warm_Up_Cycle_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Warm_Up_Cycle_u8_Tx (1)

#define S_Minimum_APP_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Warm_Up_Cycle_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stCycl_b2 */
/* SignalName: rba_Nds_Signal_OBD_Normed_Trip */

#define S_Minimum_APP_SP0_OBD_Normed_Trip_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Normed_Trip_u8_Tx (1)

#define S_Minimum_NET_SP0_OBD_Normed_Trip_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Normed_Trip_u8_Tx (1)

#define S_Minimum_APP_OBD_Normed_Trip_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Normed_Trip_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_OBD_Normed_Trip_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Normed_Trip_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_46162082_7db7_4d97_8435_3848ac6b451d */
/* SignalName: rba_Nds_Signal_OBD_Abs_Throttle_Pos */

#define S_Minimum_APP_SP0_OBD_Abs_Throttle_Pos_u8_Tx (0)
#define S_Maximum_APP_SP0_OBD_Abs_Throttle_Pos_u8_Tx (255)

#define S_Minimum_NET_SP0_OBD_Abs_Throttle_Pos_u8_Tx (0)
#define S_Maximum_NET_SP0_OBD_Abs_Throttle_Pos_u8_Tx (255)

#define S_Minimum_APP_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (255)

// CALCULATED

#define S_ShiftFactor_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (20)
#define S_AFactor_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (0)
#define S_BFactor_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (1048576)
#define S_CFactor_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (411206)
#define S_DFactor_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (0)
#define S_NET_Type_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx uint8
#define S_APP_Type_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx uint8

#define S_Minimum_NET_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_OBD_Abs_Throttle_Pos_SP0_SC0_u8_Tx (255.00000000000003f)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_TSK_01 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_TSK01ChkSum */
/* SignalName: rba_Nds_Signal_TSK_01_CHK */

#define S_Minimum_APP_SP0_TSK_01_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_01_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_01_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_01_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_01_CHK; SigMappingKey TSK_01_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_01_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_01_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_01_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_01_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctTSK01MsgCnt */
/* SignalName: rba_Nds_Signal_TSK_01_BZ */

#define S_Minimum_APP_SP0_TSK_01_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_01_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_01_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_01_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_01_BZ; SigMappingKey TSK_01_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_01_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_01_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_01_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_01_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stRSlpRoad */
/* SignalName: rba_Nds_Signal_TSK_QBit_Steigung */

#define S_Minimum_APP_SP0_TSK_QBit_Steigung_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_QBit_Steigung_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_QBit_Steigung_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_QBit_Steigung_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_QBit_Steigung; SigMappingKey TSK_QBit_Steigung_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_QBit_Steigung_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_QBit_Steigung_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_QBit_Steigung_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_QBit_Steigung_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stDrvTrnCoShOff */
/* SignalName: rba_Nds_Signal_TSK_Status_AB */

#define S_Minimum_APP_SP0_TSK_Status_AB_u32_Tx (0)
#define S_Maximum_APP_SP0_TSK_Status_AB_u32_Tx (2147483647)

#define S_Minimum_NET_SP0_TSK_Status_AB_u32_Tx (0)
#define S_Maximum_NET_SP0_TSK_Status_AB_u32_Tx (16777215)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Status_AB; SigMappingKey TSK_Status_AB_SP0_SC0_u32_Tx*/

#define S_Minimum_APP_TSK_Status_AB_SP0_SC0_u32_Tx (0)
#define S_Maximum_APP_TSK_Status_AB_SP0_SC0_u32_Tx (4294967295)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Status_AB_SP0_SC0_u32_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Status_AB_SP0_SC0_u32_Tx (16777215 /* MaxPhysicalValue 1.6777215E7 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_rSlpRoad */
/* SignalName: rba_Nds_Signal_TSK_Steigung */

#define S_Minimum_APP_SP0_TSK_Steigung_u8_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_Steigung_u8_Tx (32767)

#define S_Minimum_NET_SP0_TSK_Steigung_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Steigung_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Steigung; SigMappingKey TSK_Steigung_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Steigung_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_TSK_Steigung_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_Steigung_SP0_SC0_u8_Tx (15)
#define S_AFactor_TSK_Steigung_SP0_SC0_u8_Tx (272730423)
#define S_BFactor_TSK_Steigung_SP0_SC0_u8_Tx (32768)
#define S_CFactor_TSK_Steigung_SP0_SC0_u8_Tx (2147484)
#define S_DFactor_TSK_Steigung_SP0_SC0_u8_Tx (0)
#define S_NET_Type_TSK_Steigung_SP0_SC0_u8_Tx uint8
#define S_APP_Type_TSK_Steigung_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_TSK_Steigung_SP0_SC0_u8_Tx (0 /* MinPhysicalValue -101.6 */)
#define S_Maximum_NET_TSK_Steigung_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 101.6 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Gbx_aMax */
/* SignalName: rba_Nds_Signal_TSK_amax_moeglich */

#define S_Minimum_APP_SP0_TSK_amax_moeglich_u16_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_amax_moeglich_u16_Tx (32767)

#define S_Minimum_NET_SP0_TSK_amax_moeglich_u16_Tx (0)
#define S_Maximum_NET_SP0_TSK_amax_moeglich_u16_Tx (510)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_amax_moeglich; SigMappingKey TSK_amax_moeglich_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_TSK_amax_moeglich_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_TSK_amax_moeglich_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_amax_moeglich_SP0_SC0_u16_Tx (15)
#define S_AFactor_TSK_amax_moeglich_SP0_SC0_u16_Tx (66060288)
#define S_BFactor_TSK_amax_moeglich_SP0_SC0_u16_Tx (32768)
#define S_CFactor_TSK_amax_moeglich_SP0_SC0_u16_Tx (786432)
#define S_DFactor_TSK_amax_moeglich_SP0_SC0_u16_Tx (0)
#define S_NET_Type_TSK_amax_moeglich_SP0_SC0_u16_Tx uint16
#define S_APP_Type_TSK_amax_moeglich_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_TSK_amax_moeglich_SP0_SC0_u16_Tx (0 /* MinPhysicalValue -2.016 */)
#define S_Maximum_NET_TSK_amax_moeglich_SP0_SC0_u16_Tx (510 /* MaxPhysicalValue 10.224 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stTSKGbxInfo */
/* SignalName: rba_Nds_Signal_TSK_Getriebeinfo */

#define S_Minimum_APP_SP0_TSK_Getriebeinfo_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Getriebeinfo_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_Getriebeinfo_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Getriebeinfo_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Getriebeinfo; SigMappingKey TSK_Getriebeinfo_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Getriebeinfo_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Getriebeinfo_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Getriebeinfo_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Getriebeinfo_SP0_SC0_u8_Tx (255)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_TSK_02 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_TSK02ChkSum */
/* SignalName: rba_Nds_Signal_TSK_02_CHK */

#define S_Minimum_APP_SP0_TSK_02_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_02_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_02_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_02_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_02_CHK; SigMappingKey TSK_02_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_02_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_02_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_02_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_02_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctTSK02MsgCnt */
/* SignalName: rba_Nds_Signal_TSK_02_BZ */

#define S_Minimum_APP_SP0_TSK_02_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_02_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_02_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_02_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_02_BZ; SigMappingKey TSK_02_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_02_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_02_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_02_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_02_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_bACCStp */
/* SignalName: rba_Nds_Signal_TSK_Anhalten */

#define S_Minimum_APP_SP0_TSK_Anhalten_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Anhalten_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Anhalten_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Anhalten_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Anhalten; SigMappingKey TSK_Anhalten_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Anhalten_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Anhalten_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Anhalten_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Anhalten_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stCrCtl */
/* SignalName: rba_Nds_Signal_TSK_Status_GRA_ACC_01 */

#define S_Minimum_APP_SP0_TSK_Status_GRA_ACC_01_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Status_GRA_ACC_01_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_Status_GRA_ACC_01_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Status_GRA_ACC_01_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_01; SigMappingKey TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Status_GRA_ACC_01_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_02; SigMappingKey TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx*/

#define S_Minimum_APP_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx (0)
#define S_Maximum_APP_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Status_GRA_ACC_01_SP0_SC1_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stCrCtl_GRA_ACC_01 */
/* SignalName: rba_Nds_Signal_TSK_Status_GRA_ACC_01 */

#define S_Minimum_APP_SP1_TSK_Status_GRA_ACC_01_u8_Tx (0)
#define S_Maximum_APP_SP1_TSK_Status_GRA_ACC_01_u8_Tx (255)

#define S_Minimum_NET_SP1_TSK_Status_GRA_ACC_01_u8_Tx (0)
#define S_Maximum_NET_SP1_TSK_Status_GRA_ACC_01_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_01; SigMappingKey TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Status_GRA_ACC_01_SP1_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_mVehHi */
/* SignalName: rba_Nds_Signal_TSK_Fahrzeugmasse */

#define S_Minimum_APP_SP0_TSK_Fahrzeugmasse_u8_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_Fahrzeugmasse_u8_Tx (32767)

#define S_Minimum_NET_SP0_TSK_Fahrzeugmasse_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Fahrzeugmasse_u8_Tx (30)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Fahrzeugmasse; SigMappingKey TSK_Fahrzeugmasse_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (15)
#define S_AFactor_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (-16384000)
#define S_BFactor_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (32768)
#define S_CFactor_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (6553600)
#define S_DFactor_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (0)
#define S_NET_Type_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx uint8
#define S_APP_Type_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 500.0 */)
#define S_Maximum_NET_TSK_Fahrzeugmasse_SP0_SC0_u8_Tx (30 /* MaxPhysicalValue 6500.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stMVeh */
/* SignalName: rba_Nds_Signal_TSK_QBit_Fahrzeugmasse */

#define S_Minimum_APP_SP0_TSK_QBit_Fahrzeugmasse_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_QBit_Fahrzeugmasse_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_QBit_Fahrzeugmasse_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_QBit_Fahrzeugmasse_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_QBit_Fahrzeugmasse; SigMappingKey TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_QBit_Fahrzeugmasse_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_MoF_trqBrkAbs */
/* SignalName: rba_Nds_Signal_TSK_Radbremsmom */

#define S_Minimum_APP_SP0_TSK_Radbremsmom_u16_Tx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_SP0_TSK_Radbremsmom_u16_Tx (2147483647)

#define S_Minimum_NET_SP0_TSK_Radbremsmom_u16_Tx (0)
#define S_Maximum_NET_SP0_TSK_Radbremsmom_u16_Tx (4094)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Radbremsmom; SigMappingKey TSK_Radbremsmom_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_TSK_Radbremsmom_SP0_SC0_u16_Tx ((sint32)0x80000000 /* using directly the value -2147483648 causes a compiler error*/)
#define S_Maximum_APP_TSK_Radbremsmom_SP0_SC0_u16_Tx (2147483647)

// CALCULATED

#define S_ShiftFactor_TSK_Radbremsmom_SP0_SC0_u16_Tx (0)
#define S_AFactor_TSK_Radbremsmom_SP0_SC0_u16_Tx (0)
#define S_BFactor_TSK_Radbremsmom_SP0_SC0_u16_Tx (1)
#define S_CFactor_TSK_Radbremsmom_SP0_SC0_u16_Tx (80)
#define S_DFactor_TSK_Radbremsmom_SP0_SC0_u16_Tx (0)
#define S_NET_Type_TSK_Radbremsmom_SP0_SC0_u16_Tx uint16
#define S_APP_Type_TSK_Radbremsmom_SP0_SC0_u16_Tx sint32

#define S_Minimum_NET_TSK_Radbremsmom_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Radbremsmom_SP0_SC0_u16_Tx (4094 /* MaxPhysicalValue 32752.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_MoF_stDemEnBrkDemRls_b0 */
/* SignalName: rba_Nds_Signal_TSK_Standby_Anf_ESP */

#define S_Minimum_APP_SP0_TSK_Standby_Anf_ESP_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Standby_Anf_ESP_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Standby_Anf_ESP_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Standby_Anf_ESP_u8_Tx (1)

#define S_Minimum_APP_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Standby_Anf_ESP_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_bCorCodTSK */
/* SignalName: rba_Nds_Signal_TSK_Codierung_ACC */

#define S_Minimum_APP_SP0_TSK_Codierung_ACC_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Codierung_ACC_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Codierung_ACC_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Codierung_ACC_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Codierung_ACC; SigMappingKey TSK_Codierung_ACC_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Codierung_ACC_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Codierung_ACC_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Codierung_ACC_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Codierung_ACC_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stActESP */
/* SignalName: rba_Nds_Signal_TSK_Zwangszusch_ESP */

#define S_Minimum_APP_SP0_TSK_Zwangszusch_ESP_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Zwangszusch_ESP_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Zwangszusch_ESP_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Zwangszusch_ESP_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Zwangszusch_ESP; SigMappingKey TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Zwangszusch_ESP_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_MoF_stDemEnBrkDemRls_b1 */
/* SignalName: rba_Nds_Signal_TSK_Freig_Verzoeg_Anf */

#define S_Minimum_APP_SP0_TSK_Freig_Verzoeg_Anf_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Freig_Verzoeg_Anf_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Freig_Verzoeg_Anf_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Freig_Verzoeg_Anf_u8_Tx (1)

#define S_Minimum_APP_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Freig_Verzoeg_Anf_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_aSetBrkDem */
/* SignalName: rba_Nds_Signal_TSK_Verzoeg_Anf */

#define S_Minimum_APP_SP0_TSK_Verzoeg_Anf_u8_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_Verzoeg_Anf_u8_Tx (32767)

#define S_Minimum_NET_SP0_TSK_Verzoeg_Anf_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Verzoeg_Anf_u8_Tx (254)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Verzoeg_Anf; SigMappingKey TSK_Verzoeg_Anf_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (15)
#define S_AFactor_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (130547713)
#define S_BFactor_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (32768)
#define S_CFactor_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (786432)
#define S_DFactor_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (0)
#define S_NET_Type_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx uint8
#define S_APP_Type_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (0 /* MinPhysicalValue -3.984 */)
#define S_Maximum_NET_TSK_Verzoeg_Anf_SP0_SC0_u8_Tx (254 /* MaxPhysicalValue 2.112 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_TSK_03 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_TSK03ChkSum */
/* SignalName: rba_Nds_Signal_TSK_03_CHK */

#define S_Minimum_APP_SP0_TSK_03_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_03_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_03_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_03_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_03_CHK; SigMappingKey TSK_03_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_03_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_03_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_03_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_03_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctTSK03MsgCnt */
/* SignalName: rba_Nds_Signal_TSK_03_BZ */

#define S_Minimum_APP_SP0_TSK_03_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_03_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_03_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_03_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_03_BZ; SigMappingKey TSK_03_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_03_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_03_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_03_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_03_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CrCtl_vDesDspl */
/* SignalName: rba_Nds_Signal_FAS_Wunschgeschw */

#define S_Minimum_APP_SP0_FAS_Wunschgeschw_u16_Tx (-32768)
#define S_Maximum_APP_SP0_FAS_Wunschgeschw_u16_Tx (32767)

#define S_Minimum_NET_SP0_FAS_Wunschgeschw_u16_Tx (0)
#define S_Maximum_NET_SP0_FAS_Wunschgeschw_u16_Tx (1021)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_FAS_Wunschgeschw; SigMappingKey FAS_Wunschgeschw_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_FAS_Wunschgeschw_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_FAS_Wunschgeschw_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_FAS_Wunschgeschw_SP0_SC0_u16_Tx (15)
#define S_AFactor_FAS_Wunschgeschw_SP0_SC0_u16_Tx (0)
#define S_BFactor_FAS_Wunschgeschw_SP0_SC0_u16_Tx (32768)
#define S_CFactor_FAS_Wunschgeschw_SP0_SC0_u16_Tx (1048576)
#define S_DFactor_FAS_Wunschgeschw_SP0_SC0_u16_Tx (0)
#define S_NET_Type_FAS_Wunschgeschw_SP0_SC0_u16_Tx uint16
#define S_APP_Type_FAS_Wunschgeschw_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_FAS_Wunschgeschw_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_FAS_Wunschgeschw_SP0_SC0_u16_Tx (1021 /* MaxPhysicalValue 326.72 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CrCtl_numSymbol */
/* SignalName: rba_Nds_Signal_FAS_Status_Prim_Anz */

#define S_Minimum_APP_SP0_FAS_Status_Prim_Anz_u8_Tx (0)
#define S_Maximum_APP_SP0_FAS_Status_Prim_Anz_u8_Tx (255)

#define S_Minimum_NET_SP0_FAS_Status_Prim_Anz_u8_Tx (0)
#define S_Maximum_NET_SP0_FAS_Status_Prim_Anz_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_FAS_Status_Prim_Anz; SigMappingKey FAS_Status_Prim_Anz_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_FAS_Status_Prim_Anz_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CrCtl_numTxt */
/* SignalName: rba_Nds_Signal_FAS_Texte_Primaeranz */

#define S_Minimum_APP_SP0_FAS_Texte_Primaeranz_u8_Tx (0)
#define S_Maximum_APP_SP0_FAS_Texte_Primaeranz_u8_Tx (255)

#define S_Minimum_NET_SP0_FAS_Texte_Primaeranz_u8_Tx (0)
#define S_Maximum_NET_SP0_FAS_Texte_Primaeranz_u8_Tx (127)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_FAS_Texte_Primaeranz; SigMappingKey FAS_Texte_Primaeranz_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_FAS_Texte_Primaeranz_SP0_SC0_u8_Tx (127 /* MaxPhysicalValue 127.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_CrCtl_stDspl */
/* SignalName: rba_Nds_Signal_FAS_Status_Anzeige */

#define S_Minimum_APP_SP0_FAS_Status_Anzeige_u8_Tx (0)
#define S_Maximum_APP_SP0_FAS_Status_Anzeige_u8_Tx (255)

#define S_Minimum_NET_SP0_FAS_Status_Anzeige_u8_Tx (0)
#define S_Maximum_NET_SP0_FAS_Status_Anzeige_u8_Tx (7)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_FAS_Status_Anzeige; SigMappingKey FAS_Status_Anzeige_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_FAS_Status_Anzeige_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_FAS_Status_Anzeige_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_FAS_Status_Anzeige_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_FAS_Status_Anzeige_SP0_SC0_u8_Tx (7 /* MaxPhysicalValue 7.0 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_TSK_04 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_TSK04ChkSum */
/* SignalName: rba_Nds_Signal_TSK_04_CHK */

#define S_Minimum_APP_SP0_TSK_04_CHK_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_04_CHK_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_04_CHK_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_04_CHK_u8_Tx (255)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_04_CHK; SigMappingKey TSK_04_CHK_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_04_CHK_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_04_CHK_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_04_CHK_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_04_CHK_SP0_SC0_u8_Tx (255 /* MaxPhysicalValue 255.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_ctTSK04MsgCnt */
/* SignalName: rba_Nds_Signal_TSK_04_BZ */

#define S_Minimum_APP_SP0_TSK_04_BZ_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_04_BZ_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_04_BZ_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_04_BZ_u8_Tx (15)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_04_BZ; SigMappingKey TSK_04_BZ_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_04_BZ_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_04_BZ_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_04_BZ_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_04_BZ_SP0_SC0_u8_Tx (15 /* MaxPhysicalValue 15.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_aTolNgv */
/* SignalName: rba_Nds_Signal_TSK_zul_Regelabw */

#define S_Minimum_APP_SP0_TSK_zul_Regelabw_u8_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_zul_Regelabw_u8_Tx (32767)

#define S_Minimum_NET_SP0_TSK_zul_Regelabw_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_zul_Regelabw_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_zul_Regelabw; SigMappingKey TSK_zul_Regelabw_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_zul_Regelabw_SP0_SC0_u8_Tx (-32768)
#define S_Maximum_APP_TSK_zul_Regelabw_SP0_SC0_u8_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_zul_Regelabw_SP0_SC0_u8_Tx (15)
#define S_AFactor_TSK_zul_Regelabw_SP0_SC0_u8_Tx (0)
#define S_BFactor_TSK_zul_Regelabw_SP0_SC0_u8_Tx (32768)
#define S_CFactor_TSK_zul_Regelabw_SP0_SC0_u8_Tx (786432)
#define S_DFactor_TSK_zul_Regelabw_SP0_SC0_u8_Tx (0)
#define S_NET_Type_TSK_zul_Regelabw_SP0_SC0_u8_Tx uint8
#define S_APP_Type_TSK_zul_Regelabw_SP0_SC0_u8_Tx sint16

#define S_Minimum_NET_TSK_zul_Regelabw_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_zul_Regelabw_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 1.512 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_aGbxSet */
/* SignalName: rba_Nds_Signal_TSK_ax_Getriebe */

#define S_Minimum_APP_SP0_TSK_ax_Getriebe_u16_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_ax_Getriebe_u16_Tx (32767)

#define S_Minimum_NET_SP0_TSK_ax_Getriebe_u16_Tx (0)
#define S_Maximum_NET_SP0_TSK_ax_Getriebe_u16_Tx (510)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_ax_Getriebe; SigMappingKey TSK_ax_Getriebe_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_TSK_ax_Getriebe_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_TSK_ax_Getriebe_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_ax_Getriebe_SP0_SC0_u16_Tx (15)
#define S_AFactor_TSK_ax_Getriebe_SP0_SC0_u16_Tx (66060288)
#define S_BFactor_TSK_ax_Getriebe_SP0_SC0_u16_Tx (32768)
#define S_CFactor_TSK_ax_Getriebe_SP0_SC0_u16_Tx (786432)
#define S_DFactor_TSK_ax_Getriebe_SP0_SC0_u16_Tx (0)
#define S_NET_Type_TSK_ax_Getriebe_SP0_SC0_u16_Tx uint16
#define S_APP_Type_TSK_ax_Getriebe_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_TSK_ax_Getriebe_SP0_SC0_u16_Tx (0 /* MinPhysicalValue -2.016 */)
#define S_Maximum_NET_TSK_ax_Getriebe_SP0_SC0_u16_Tx (510 /* MaxPhysicalValue 10.224 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_rTrqDrgDes */
/* SignalName: rba_Nds_Signal_TSK_Wunsch_Uebersetz */

#define S_Minimum_APP_SP0_TSK_Wunsch_Uebersetz_u16_Tx (-32768)
#define S_Maximum_APP_SP0_TSK_Wunsch_Uebersetz_u16_Tx (32767)

#define S_Minimum_NET_SP0_TSK_Wunsch_Uebersetz_u16_Tx (1)
#define S_Maximum_NET_SP0_TSK_Wunsch_Uebersetz_u16_Tx (1023)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Wunsch_Uebersetz; SigMappingKey TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx*/

#define S_Minimum_APP_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (-32768)
#define S_Maximum_APP_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (32767)

// CALCULATED

#define S_ShiftFactor_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (15)
#define S_AFactor_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (0)
#define S_BFactor_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (32768)
#define S_CFactor_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (80282)
#define S_DFactor_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (0)
#define S_NET_Type_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx uint16
#define S_APP_Type_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx sint16

#define S_Minimum_NET_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (1 /* MinPhysicalValue 0.0245 */)
#define S_Maximum_NET_TSK_Wunsch_Uebersetz_SP0_SC0_u16_Tx (1023 /* MaxPhysicalValue 25.0635 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_stRatTrqDrgDes */
/* SignalName: rba_Nds_Signal_TSK_Freig_WU */

#define S_Minimum_APP_SP0_TSK_Freig_WU_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Freig_WU_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Freig_WU_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Freig_WU_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Freig_WU; SigMappingKey TSK_Freig_WU_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Freig_WU_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Freig_WU_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Freig_WU_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Freig_WU_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_LLim_stReqCAN */
/* SignalName: rba_Nds_Signal_TSK_Limiter_aktiv */

#define S_Minimum_APP_SP0_TSK_Limiter_aktiv_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Limiter_aktiv_u8_Tx (1)

#define S_Minimum_NET_SP0_TSK_Limiter_aktiv_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Limiter_aktiv_u8_Tx (1)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Limiter_aktiv; SigMappingKey TSK_Limiter_aktiv_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Limiter_aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Limiter_aktiv_SP0_SC0_u8_Tx (1)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Limiter_aktiv_SP0_SC0_u8_Tx (0)
#define S_Maximum_NET_TSK_Limiter_aktiv_SP0_SC0_u8_Tx (1)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_ACCI_stCrCtl_GRA_ACC_02 */
/* SignalName: rba_Nds_Signal_TSK_Status_GRA_ACC_02 */

#define S_Minimum_APP_SP0_TSK_Status_GRA_ACC_02_u8_Tx (0)
#define S_Maximum_APP_SP0_TSK_Status_GRA_ACC_02_u8_Tx (255)

#define S_Minimum_NET_SP0_TSK_Status_GRA_ACC_02_u8_Tx (0)
#define S_Maximum_NET_SP0_TSK_Status_GRA_ACC_02_u8_Tx (3)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_TSK_Status_GRA_ACC_02; SigMappingKey TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_TSK_Status_GRA_ACC_02_SP0_SC0_u8_Tx (3 /* MaxPhysicalValue 3.0 */)

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_WBA_01_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PduName  : rba_Nds_TransmitPdu_WIV_01 */
/***************************************************************************/

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_tiSrvIntrvMin */
/* SignalName: rba_Nds_Signal_WIV_t_min */

#define S_Minimum_APP_SP0_WIV_t_min_u8_Tx (0)
#define S_Maximum_APP_SP0_WIV_t_min_u8_Tx (255)

#define S_Minimum_NET_SP0_WIV_t_min_u8_Tx (0)
#define S_Maximum_NET_SP0_WIV_t_min_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_WIV_t_min; SigMappingKey WIV_t_min_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_WIV_t_min_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_WIV_t_min_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_WIV_t_min_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_WIV_t_min_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 63.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_tiSrvIntrvMax */
/* SignalName: rba_Nds_Signal_WIV_t_max */

#define S_Minimum_APP_SP0_WIV_t_max_u8_Tx (0)
#define S_Maximum_APP_SP0_WIV_t_max_u8_Tx (255)

#define S_Minimum_NET_SP0_WIV_t_max_u8_Tx (0)
#define S_Maximum_NET_SP0_WIV_t_max_u8_Tx (63)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_WIV_t_max; SigMappingKey WIV_t_max_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_WIV_t_max_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_WIV_t_max_SP0_SC0_u8_Tx (255)

// IN_DIRECT_OUT_DIRECT

#define S_Minimum_NET_WIV_t_max_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_WIV_t_max_SP0_SC0_u8_Tx (63 /* MaxPhysicalValue 63.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_lSrvIntrvMin */
/* SignalName: rba_Nds_Signal_WIV_W_min */

#define S_Minimum_APP_SP0_WIV_W_min_u8_Tx (0)
#define S_Maximum_APP_SP0_WIV_W_min_u8_Tx (255)

#define S_Minimum_NET_SP0_WIV_W_min_u8_Tx (0)
#define S_Maximum_NET_SP0_WIV_W_min_u8_Tx (127)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_WIV_W_min; SigMappingKey WIV_W_min_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_WIV_W_min_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_WIV_W_min_SP0_SC0_u8_Tx (255)

// CALCULATED

#define S_ShiftFactor_WIV_W_min_SP0_SC0_u8_Tx (1)
#define S_AFactor_WIV_W_min_SP0_SC0_u8_Tx (0)
#define S_BFactor_WIV_W_min_SP0_SC0_u8_Tx (2)
#define S_CFactor_WIV_W_min_SP0_SC0_u8_Tx (4)
#define S_DFactor_WIV_W_min_SP0_SC0_u8_Tx (0)
#define S_NET_Type_WIV_W_min_SP0_SC0_u8_Tx uint8
#define S_APP_Type_WIV_W_min_SP0_SC0_u8_Tx uint8

#define S_Minimum_NET_WIV_W_min_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_WIV_W_min_SP0_SC0_u8_Tx (127 /* MaxPhysicalValue 127000.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_Com_lSrvIntrvMax */
/* SignalName: rba_Nds_Signal_WIV_W_max */

#define S_Minimum_APP_SP0_WIV_W_max_u8_Tx (0)
#define S_Maximum_APP_SP0_WIV_W_max_u8_Tx (255)

#define S_Minimum_NET_SP0_WIV_W_max_u8_Tx (0)
#define S_Maximum_NET_SP0_WIV_W_max_u8_Tx (127)

/*  TransmitSignalConversion rba_Nds_TransmitSignalConversion_WIV_W_max; SigMappingKey WIV_W_max_SP0_SC0_u8_Tx*/

#define S_Minimum_APP_WIV_W_max_SP0_SC0_u8_Tx (0)
#define S_Maximum_APP_WIV_W_max_SP0_SC0_u8_Tx (255)

// CALCULATED

#define S_ShiftFactor_WIV_W_max_SP0_SC0_u8_Tx (1)
#define S_AFactor_WIV_W_max_SP0_SC0_u8_Tx (0)
#define S_BFactor_WIV_W_max_SP0_SC0_u8_Tx (2)
#define S_CFactor_WIV_W_max_SP0_SC0_u8_Tx (4)
#define S_DFactor_WIV_W_max_SP0_SC0_u8_Tx (0)
#define S_NET_Type_WIV_W_max_SP0_SC0_u8_Tx uint8
#define S_APP_Type_WIV_W_max_SP0_SC0_u8_Tx uint8

#define S_Minimum_NET_WIV_W_max_SP0_SC0_u8_Tx (0 /* MinPhysicalValue 0.0 */)
#define S_Maximum_NET_WIV_W_max_SP0_SC0_u8_Tx (127 /* MaxPhysicalValue 127000.0 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_7b3904a9_db27_4a6a_be9d_74851d5670b5 */
/* SignalName: rba_Nds_Signal_WIV_Russindex */

#define S_Minimum_APP_SP0_WIV_Russindex_u16_Tx (0)
#define S_Maximum_APP_SP0_WIV_Russindex_u16_Tx (65535)

#define S_Minimum_NET_SP0_WIV_Russindex_u16_Tx (0)
#define S_Maximum_NET_SP0_WIV_Russindex_u16_Tx (65534)

#define S_Minimum_APP_WIV_Russindex_SP0_SC0_u16_Tx (0)
#define S_Maximum_APP_WIV_Russindex_SP0_SC0_u16_Tx (65535)

// CALCULATED

#define S_ShiftFactor_WIV_Russindex_SP0_SC0_u16_Tx (0)
#define S_AFactor_WIV_Russindex_SP0_SC0_u16_Tx (0)
#define S_BFactor_WIV_Russindex_SP0_SC0_u16_Tx (1)
#define S_CFactor_WIV_Russindex_SP0_SC0_u16_Tx (0)
#define S_DFactor_WIV_Russindex_SP0_SC0_u16_Tx (0)
#define S_NET_Type_WIV_Russindex_SP0_SC0_u16_Tx uint16
#define S_APP_Type_WIV_Russindex_SP0_SC0_u16_Tx uint16

#define S_Minimum_NET_WIV_Russindex_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0 */)
#define S_Maximum_NET_WIV_Russindex_SP0_SC0_u16_Tx (65534 /* MaxPhysicalValue 0.00131068 */)

/* TransmitSignalProcessing: rba_Nds_TransmitSignalProcessing_092aeb7c_d15d_4cf7_ab2c_2db4021e8098 */
/* SignalName: rba_Nds_Signal_WIV_Verschleissindex */

#define S_Minimum_APP_SP0_WIV_Verschleissindex_u16_Tx (0)
#define S_Maximum_APP_SP0_WIV_Verschleissindex_u16_Tx (65535)

#define S_Minimum_NET_SP0_WIV_Verschleissindex_u16_Tx (0)
#define S_Maximum_NET_SP0_WIV_Verschleissindex_u16_Tx (65534)

#define S_Minimum_APP_WIV_Verschleissindex_SP0_SC0_u16_Tx (0)
#define S_Maximum_APP_WIV_Verschleissindex_SP0_SC0_u16_Tx (65535)

// CALCULATED

#define S_ShiftFactor_WIV_Verschleissindex_SP0_SC0_u16_Tx (0)
#define S_AFactor_WIV_Verschleissindex_SP0_SC0_u16_Tx (0)
#define S_BFactor_WIV_Verschleissindex_SP0_SC0_u16_Tx (1)
#define S_CFactor_WIV_Verschleissindex_SP0_SC0_u16_Tx (0)
#define S_DFactor_WIV_Verschleissindex_SP0_SC0_u16_Tx (0)
#define S_NET_Type_WIV_Verschleissindex_SP0_SC0_u16_Tx uint16
#define S_APP_Type_WIV_Verschleissindex_SP0_SC0_u16_Tx uint16

#define S_Minimum_NET_WIV_Verschleissindex_SP0_SC0_u16_Tx (0 /* MinPhysicalValue 0 */)
#define S_Maximum_NET_WIV_Verschleissindex_SP0_SC0_u16_Tx (65534 /* MaxPhysicalValue 0.00131068 */)

/* FUNCTION_DEFINITIONS_END:                                                 */
/****************************************************************************/
#endif

