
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

#ifndef COMSCL_MACROS_H
#define COMSCL_MACROS_H

/* PRIVATE_INTERFACES:      */
/* PRIVATE_INTERFACES_END:  */

/* PUBLIC_INTERFACES:       */
/* PUBLIC_INTERFACES_END:   */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/* PRIVATE_ELEMENTS:       */
/* Test, Set and Reset Bit Macros */
#define ComScl_TestBit(Variable,SetMask)   ((boolean)(((Variable) & (SetMask)) == (SetMask)))
#define ComScl_SetBit(Variable,SetMask)    {(Variable) |= (SetMask);}
#define ComScl_ResBit(Variable,SetMask)    {(Variable) &= (~(SetMask));}

/* Timeout Flag (COM does NOT receive the Pdu) */
#define C_ComSclFlag_TO               ((uint8)0x01) /* Bit 0 */
/* DLC Flag (only for CAN/LIN?) COM does NOT receive the Pdu and CanIf calls the User_DlcErrorNotification) */
#define C_ComSclFlag_DLC              ((uint8)0x02) /* Bit 1 */
/* Checksum Error Flag for Pdu or SignalGroup */
#define C_ComSclFlag_CHK              ((uint8)0x04) /* Bit 2 */
/* AliveCounter Error Flag for Pdu or SignalGroup */
#define C_ComSclFlag_AC               ((uint8)0x08) /* Bit 3 */
#define C_ComSclFlag_RxOnceUnEval     ((uint8)0x10) /* Bit 4 */
#define C_ComSclFlag_RxOnceEval       ((uint8)0x20) /* Bit 5 */
/* Indication that a Pdu or SignalGroup has been received */
#define C_ComSclFlag_Indication       ((uint8)0x40) /* Bit 6 */
/* Flag to detect a timeout error that happens after a DLC error for Pdu or SignalGroup */
#define C_ComSclFlag_DLCErrNoTO       ((uint8)0x80) /* Bit 7 */

/*******************************************/
/* Transfer data byte layout               */
/*******************************************/
/*|Bit    | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |*/
/*+-------+---------------+---+---+---+---+*/
/*|       |    Counter    |AC |CHK|   |   |*/
/*******************************************/
/* Transfer data flags */
#define C_ComSclMask_TransferFlags             ((uint8)0x0F) /* Bit 0-3 */
#define C_ComSclFlag_TransferCHK               C_ComSclFlag_CHK
#define C_ComSclFlag_TransferAC                C_ComSclFlag_AC
#define C_ComSclFlag_TransferDLC               C_ComSclFlag_DLC
/* Transfer data counter */
#define C_ComSclVal_TransferCounterInc    0x10

/* PRIVATE_ELEMENTS_END:   */

/* PUBLIC_ELEMENTS:        */

/*************************/
/* Number of ReceivePdus */
/*************************/

#define C_NumRxPDUs   	((uint8)30)
/******************/
/* RxPduFlags IDs */
/******************/

#define RxPduFlagsId_ACC_01                       ((uint8)0)

#define RxPduFlagsId_Airbag_01                       ((uint8)1)

#define RxPduFlagsId_Airbag_02                       ((uint8)2)

#define RxPduFlagsId_Anhaenger_01                       ((uint8)3)

#define RxPduFlagsId_BEM_01                       ((uint8)4)

#define RxPduFlagsId_Charisma_01                       ((uint8)5)

#define RxPduFlagsId_Diagnose_01                       ((uint8)6)

#define RxPduFlagsId_EPB_01                       ((uint8)7)

#define RxPduFlagsId_ESP_01                       ((uint8)8)

#define RxPduFlagsId_ESP_02                       ((uint8)9)

#define RxPduFlagsId_ESP_03                       ((uint8)10)

#define RxPduFlagsId_ESP_05                       ((uint8)11)

#define RxPduFlagsId_Einheiten_01                       ((uint8)12)

#define RxPduFlagsId_Gateway_05                       ((uint8)13)

#define RxPduFlagsId_Gateway_11                       ((uint8)14)

#define RxPduFlagsId_Getriebe_01                       ((uint8)15)

#define RxPduFlagsId_Getriebe_02                       ((uint8)16)

#define RxPduFlagsId_Getriebe_03                       ((uint8)17)

#define RxPduFlagsId_Getriebe_04                       ((uint8)18)

#define RxPduFlagsId_Kessy_02                       ((uint8)19)

#define RxPduFlagsId_Klemmen_Status_01                       ((uint8)20)

#define RxPduFlagsId_Klima_01                       ((uint8)21)

#define RxPduFlagsId_Kombi_01                       ((uint8)22)

#define RxPduFlagsId_Kombi_02                       ((uint8)23)

#define RxPduFlagsId_LS_01                       ((uint8)24)

#define RxPduFlagsId_LWI_01                       ((uint8)25)

#define RxPduFlagsId_Licht_hinten_01                       ((uint8)26)

#define RxPduFlagsId_OBD_Tankgeber_01                       ((uint8)27)

#define RxPduFlagsId_SCU_01                       ((uint8)28)

#define RxPduFlagsId_STH_01                       ((uint8)29)

/* RxPduFlags: ACC_01 */
#define ComScl_IsRxPduInitialized_ACC_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_ACC_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_ACC_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_ACC_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_ACC_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_ACC_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_ACC_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_ACC_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_ACC_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_ACC_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_ACC_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_ACC_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_ACC_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_ACC_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_ACC_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_ACC_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_ACC_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_ACC_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_ACC_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_ACC_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_ACC_01               ((ComScl_IsRxPduIndication_ACC_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Airbag_01 */
#define ComScl_IsRxPduInitialized_Airbag_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Airbag_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Airbag_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Airbag_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Airbag_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Airbag_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Airbag_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Airbag_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Airbag_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Airbag_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Airbag_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Airbag_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Airbag_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Airbag_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Airbag_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Airbag_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Airbag_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Airbag_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Airbag_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Airbag_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Airbag_01               ((ComScl_IsRxPduIndication_Airbag_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Airbag_02 */
#define ComScl_IsRxPduInitialized_Airbag_02          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Airbag_02         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Airbag_02        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Airbag_02        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Airbag_02             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Airbag_02            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Airbag_02            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Airbag_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Airbag_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Airbag_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Airbag_02        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Airbag_02       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Airbag_02       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Airbag_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Airbag_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Airbag_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Airbag_02     ((g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Airbag_02           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Airbag_02          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Airbag_02          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Airbag_02               ((ComScl_IsRxPduIndication_Airbag_02) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Anhaenger_01 */
#define ComScl_IsRxPduInitialized_Anhaenger_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Anhaenger_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Anhaenger_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Anhaenger_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Anhaenger_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Anhaenger_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Anhaenger_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Anhaenger_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Anhaenger_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Anhaenger_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Anhaenger_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Anhaenger_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Anhaenger_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Anhaenger_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Anhaenger_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Anhaenger_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Anhaenger_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Anhaenger_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Anhaenger_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Anhaenger_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Anhaenger_01               ((ComScl_IsRxPduIndication_Anhaenger_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: BEM_01 */
#define ComScl_IsRxPduInitialized_BEM_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_BEM_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_BEM_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_BEM_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_BEM_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_BEM_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_BEM_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_BEM_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_BEM_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_BEM_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_BEM_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_BEM_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_BEM_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_BEM_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_BEM_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_BEM_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_BEM_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_BEM_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_BEM_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_BEM_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_BEM_01               ((ComScl_IsRxPduIndication_BEM_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Charisma_01 */
#define ComScl_IsRxPduInitialized_Charisma_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Charisma_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Charisma_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Charisma_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Charisma_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Charisma_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Charisma_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Charisma_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Charisma_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Charisma_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Charisma_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Charisma_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Charisma_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Charisma_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Charisma_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Charisma_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Charisma_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Charisma_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Charisma_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Charisma_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Charisma_01               ((ComScl_IsRxPduIndication_Charisma_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Diagnose_01 */
#define ComScl_IsRxPduInitialized_Diagnose_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Diagnose_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Diagnose_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Diagnose_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Diagnose_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Diagnose_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Diagnose_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Diagnose_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Diagnose_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Diagnose_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Diagnose_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Diagnose_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Diagnose_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Diagnose_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Diagnose_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Diagnose_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Diagnose_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Diagnose_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Diagnose_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Diagnose_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Diagnose_01               ((ComScl_IsRxPduIndication_Diagnose_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: EPB_01 */
#define ComScl_IsRxPduInitialized_EPB_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_EPB_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_EPB_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_EPB_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_EPB_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_EPB_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_EPB_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_EPB_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_EPB_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_EPB_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_EPB_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_EPB_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_EPB_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_EPB_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_EPB_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_EPB_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_EPB_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_EPB_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_EPB_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_EPB_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_EPB_01               ((ComScl_IsRxPduIndication_EPB_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: ESP_01 */
#define ComScl_IsRxPduInitialized_ESP_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_ESP_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_ESP_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_ESP_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_ESP_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_ESP_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_ESP_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_ESP_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_ESP_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_ESP_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_ESP_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_ESP_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_ESP_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_ESP_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_ESP_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_ESP_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_ESP_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_ESP_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_ESP_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_ESP_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_ESP_01               ((ComScl_IsRxPduIndication_ESP_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: ESP_02 */
#define ComScl_IsRxPduInitialized_ESP_02          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_ESP_02         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_ESP_02        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_ESP_02        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_ESP_02             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_ESP_02            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_ESP_02            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_ESP_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_ESP_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_ESP_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_ESP_02        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_ESP_02       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_ESP_02       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_ESP_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_ESP_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_ESP_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_ESP_02     ((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_ESP_02           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_ESP_02          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_ESP_02          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_ESP_02               ((ComScl_IsRxPduIndication_ESP_02) || (((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: ESP_03 */
#define ComScl_IsRxPduInitialized_ESP_03          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_ESP_03         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_ESP_03        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_ESP_03        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_ESP_03             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_ESP_03            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_ESP_03            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_ESP_03    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_ESP_03   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_ESP_03   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_ESP_03        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_ESP_03       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_ESP_03       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_ESP_03    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_ESP_03   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_ESP_03   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_ESP_03     ((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_ESP_03           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_ESP_03          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_ESP_03          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_ESP_03               ((ComScl_IsRxPduIndication_ESP_03) || (((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: ESP_05 */
#define ComScl_IsRxPduInitialized_ESP_05          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_ESP_05         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_ESP_05        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_ESP_05        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_ESP_05             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_ESP_05            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_ESP_05            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_ESP_05    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_ESP_05   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_ESP_05   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_ESP_05        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_ESP_05       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_ESP_05       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_ESP_05    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_ESP_05   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_ESP_05   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_ESP_05     ((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_ESP_05           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_ESP_05          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_ESP_05          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_ESP_05               ((ComScl_IsRxPduIndication_ESP_05) || (((g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Einheiten_01 */
#define ComScl_IsRxPduInitialized_Einheiten_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Einheiten_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Einheiten_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Einheiten_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Einheiten_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Einheiten_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Einheiten_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Einheiten_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Einheiten_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Einheiten_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Einheiten_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Einheiten_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Einheiten_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Einheiten_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Einheiten_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Einheiten_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Einheiten_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Einheiten_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Einheiten_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Einheiten_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Einheiten_01               ((ComScl_IsRxPduIndication_Einheiten_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Gateway_05 */
#define ComScl_IsRxPduInitialized_Gateway_05          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Gateway_05         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Gateway_05        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Gateway_05        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Gateway_05             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Gateway_05            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Gateway_05            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Gateway_05    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Gateway_05   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Gateway_05   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Gateway_05        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Gateway_05       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Gateway_05       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Gateway_05    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Gateway_05   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Gateway_05   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Gateway_05     ((g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Gateway_05           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Gateway_05          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Gateway_05          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Gateway_05               ((ComScl_IsRxPduIndication_Gateway_05) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Gateway_11 */
#define ComScl_IsRxPduInitialized_Gateway_11          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Gateway_11         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Gateway_11        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Gateway_11        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Gateway_11             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Gateway_11            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Gateway_11            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Gateway_11    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Gateway_11   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Gateway_11   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Gateway_11        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Gateway_11       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Gateway_11       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Gateway_11    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Gateway_11   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Gateway_11   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Gateway_11     ((g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Gateway_11           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Gateway_11          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Gateway_11          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Gateway_11               ((ComScl_IsRxPduIndication_Gateway_11) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Getriebe_01 */
#define ComScl_IsRxPduInitialized_Getriebe_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Getriebe_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Getriebe_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Getriebe_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Getriebe_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Getriebe_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Getriebe_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Getriebe_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Getriebe_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Getriebe_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Getriebe_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Getriebe_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Getriebe_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Getriebe_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Getriebe_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Getriebe_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Getriebe_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Getriebe_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Getriebe_01               ((ComScl_IsRxPduIndication_Getriebe_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Getriebe_02 */
#define ComScl_IsRxPduInitialized_Getriebe_02          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Getriebe_02         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Getriebe_02        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Getriebe_02        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Getriebe_02             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Getriebe_02            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Getriebe_02            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Getriebe_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Getriebe_02        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Getriebe_02       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Getriebe_02       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Getriebe_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Getriebe_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Getriebe_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Getriebe_02     ((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Getriebe_02           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Getriebe_02          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Getriebe_02          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Getriebe_02               ((ComScl_IsRxPduIndication_Getriebe_02) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Getriebe_03 */
#define ComScl_IsRxPduInitialized_Getriebe_03          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Getriebe_03         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Getriebe_03        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Getriebe_03        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Getriebe_03             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Getriebe_03            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Getriebe_03            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_03    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Getriebe_03   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_03   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Getriebe_03        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Getriebe_03       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Getriebe_03       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Getriebe_03    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Getriebe_03   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Getriebe_03   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Getriebe_03     ((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Getriebe_03           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Getriebe_03          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Getriebe_03          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Getriebe_03               ((ComScl_IsRxPduIndication_Getriebe_03) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Getriebe_04 */
#define ComScl_IsRxPduInitialized_Getriebe_04          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Getriebe_04         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Getriebe_04        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Getriebe_04        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Getriebe_04             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Getriebe_04            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Getriebe_04            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_04    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Getriebe_04   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_04   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Getriebe_04        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Getriebe_04       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Getriebe_04       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Getriebe_04    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Getriebe_04   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Getriebe_04   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Getriebe_04     ((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Getriebe_04           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Getriebe_04          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Getriebe_04          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Getriebe_04               ((ComScl_IsRxPduIndication_Getriebe_04) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Kessy_02 */
#define ComScl_IsRxPduInitialized_Kessy_02          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Kessy_02         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Kessy_02        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Kessy_02        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Kessy_02             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Kessy_02            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Kessy_02            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Kessy_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Kessy_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Kessy_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Kessy_02        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Kessy_02       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Kessy_02       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Kessy_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Kessy_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Kessy_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Kessy_02     ((g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Kessy_02           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Kessy_02          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Kessy_02          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Kessy_02               ((ComScl_IsRxPduIndication_Kessy_02) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Klemmen_Status_01 */
#define ComScl_IsRxPduInitialized_Klemmen_Status_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Klemmen_Status_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Klemmen_Status_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Klemmen_Status_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Klemmen_Status_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Klemmen_Status_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Klemmen_Status_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Klemmen_Status_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Klemmen_Status_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Klemmen_Status_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Klemmen_Status_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Klemmen_Status_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Klemmen_Status_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Klemmen_Status_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Klemmen_Status_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Klemmen_Status_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Klemmen_Status_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Klemmen_Status_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Klemmen_Status_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Klemmen_Status_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Klemmen_Status_01               ((ComScl_IsRxPduIndication_Klemmen_Status_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Klima_01 */
#define ComScl_IsRxPduInitialized_Klima_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Klima_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Klima_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Klima_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Klima_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Klima_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Klima_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Klima_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Klima_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Klima_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Klima_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Klima_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Klima_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Klima_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Klima_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Klima_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Klima_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Klima_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Klima_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Klima_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Klima_01               ((ComScl_IsRxPduIndication_Klima_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Kombi_01 */
#define ComScl_IsRxPduInitialized_Kombi_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Kombi_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Kombi_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Kombi_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Kombi_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Kombi_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Kombi_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Kombi_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Kombi_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Kombi_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Kombi_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Kombi_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Kombi_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Kombi_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Kombi_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Kombi_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Kombi_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Kombi_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Kombi_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Kombi_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Kombi_01               ((ComScl_IsRxPduIndication_Kombi_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Kombi_02 */
#define ComScl_IsRxPduInitialized_Kombi_02          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Kombi_02         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Kombi_02        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Kombi_02        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Kombi_02             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Kombi_02            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Kombi_02            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Kombi_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Kombi_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Kombi_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Kombi_02        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Kombi_02       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Kombi_02       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Kombi_02    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Kombi_02   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Kombi_02   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Kombi_02     ((g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Kombi_02           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Kombi_02          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Kombi_02          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Kombi_02               ((ComScl_IsRxPduIndication_Kombi_02) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: LS_01 */
#define ComScl_IsRxPduInitialized_LS_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_LS_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_LS_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_LS_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_LS_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_LS_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_LS_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_LS_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_LS_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_LS_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_LS_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_LS_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_LS_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_LS_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_LS_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_LS_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_LS_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_LS_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_LS_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_LS_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_LS_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_LS_01               ((ComScl_IsRxPduIndication_LS_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_LS_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: LWI_01 */
#define ComScl_IsRxPduInitialized_LWI_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_LWI_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_LWI_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_LWI_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_LWI_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_LWI_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_LWI_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_LWI_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_LWI_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_LWI_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_LWI_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_LWI_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_LWI_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_LWI_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_LWI_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_LWI_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_LWI_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_LWI_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_LWI_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_LWI_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_LWI_01               ((ComScl_IsRxPduIndication_LWI_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: Licht_hinten_01 */
#define ComScl_IsRxPduInitialized_Licht_hinten_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_Licht_hinten_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_Licht_hinten_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_Licht_hinten_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_Licht_hinten_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_Licht_hinten_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_Licht_hinten_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_Licht_hinten_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_Licht_hinten_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_Licht_hinten_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_Licht_hinten_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_Licht_hinten_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_Licht_hinten_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_Licht_hinten_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_Licht_hinten_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_Licht_hinten_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_Licht_hinten_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_Licht_hinten_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_Licht_hinten_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_Licht_hinten_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_Licht_hinten_01               ((ComScl_IsRxPduIndication_Licht_hinten_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: OBD_Tankgeber_01 */
#define ComScl_IsRxPduInitialized_OBD_Tankgeber_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_OBD_Tankgeber_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_OBD_Tankgeber_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_OBD_Tankgeber_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_OBD_Tankgeber_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_OBD_Tankgeber_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_OBD_Tankgeber_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_OBD_Tankgeber_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_OBD_Tankgeber_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_OBD_Tankgeber_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_OBD_Tankgeber_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_OBD_Tankgeber_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_OBD_Tankgeber_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_OBD_Tankgeber_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_OBD_Tankgeber_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_OBD_Tankgeber_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_OBD_Tankgeber_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_OBD_Tankgeber_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_OBD_Tankgeber_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_OBD_Tankgeber_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_OBD_Tankgeber_01               ((ComScl_IsRxPduIndication_OBD_Tankgeber_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: SCU_01 */
#define ComScl_IsRxPduInitialized_SCU_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_SCU_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_SCU_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_SCU_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_SCU_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_SCU_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_SCU_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_SCU_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_SCU_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_SCU_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_SCU_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_SCU_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_SCU_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_SCU_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_SCU_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_SCU_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_SCU_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_SCU_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_SCU_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_SCU_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_SCU_01               ((ComScl_IsRxPduIndication_SCU_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/* RxPduFlags: STH_01 */
#define ComScl_IsRxPduInitialized_STH_01          ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_RxOnceUnEval)
#define ComScl_IsRxPduTimeoutError_STH_01         ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_TO)
#define ComScl_SetRxPduTimeoutError_STH_01        ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_TO)
#define ComScl_ResRxPduTimeoutError_STH_01        ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_TO)
#define ComScl_IsRxPduDlcError_STH_01             ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLC)
#define ComScl_SetRxPduDlcError_STH_01            ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLC)
#define ComScl_ResRxPduDlcError_STH_01            ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLC)
#define ComScl_IsRxPduDlcErrorNoTimeOut_STH_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_SetRxPduDlcErrorNoTimeout_STH_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_ResRxPduDlcErrorNoTimeout_STH_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_DLCErrNoTO)
#define ComScl_IsRxPduChecksumError_STH_01        ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_CHK)
#define ComScl_SetRxPduChecksumError_STH_01       ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_CHK)
#define ComScl_ResRxPduChecksumError_STH_01       ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_CHK)
#define ComScl_IsRxPduAliveCounterError_STH_01    ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_AC)
#define ComScl_SetRxPduAliveCounterError_STH_01   ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_AC)
#define ComScl_ResRxPduAliveCounterError_STH_01   ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_AC)
#define ComScl_IsRxPduDataCorruptError_STH_01     ((g_ComScl_RxPduFlags[RxPduFlagsId_STH_01] & (C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) != 0)
#define ComScl_IsRxPduIndication_STH_01           ComScl_TestBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_Indication)
#define ComScl_SetRxPduIndication_STH_01          ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_Indication)
#define ComScl_ResRxPduIndication_STH_01          ComScl_ResBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01], C_ComSclFlag_Indication)
#define ComScl_EvaluateRxPdu_STH_01               ((ComScl_IsRxPduIndication_STH_01) || (((g_ComScl_RxPduFlags[RxPduFlagsId_STH_01]) & (C_ComSclFlag_RxOnceEval|C_ComSclFlag_TO|C_ComSclFlag_DLC|C_ComSclFlag_CHK|C_ComSclFlag_AC)) == C_ComSclFlag_RxOnceEval))

/**********************************/
/* Number of Receive SignalGroups */
/**********************************/
#define C_NumRxSigGrps      ((uint8)0)
/**************************/
/* RxSignalGroupFlags IDs */
/**************************/

/**************************/
/* Number of TransmitPdus */
/**************************/
#define C_NumTxPDUs   	((uint8)17)
/******************/
/* TxPduFlags IDs */
/******************/

#define TxPduFlagsId_Motor_01                       ((uint8)0)

#define TxPduFlagsId_Motor_02                       ((uint8)1)

#define TxPduFlagsId_Motor_03                       ((uint8)2)

#define TxPduFlagsId_Motor_04                       ((uint8)3)

#define TxPduFlagsId_Motor_05                       ((uint8)4)

#define TxPduFlagsId_Motor_06_Multiplexed_IPDU                       ((uint8)5)

#define TxPduFlagsId_Motor_07                       ((uint8)6)

#define TxPduFlagsId_Motor_08                       ((uint8)7)

#define TxPduFlagsId_Motor_09_Multiplexed_IPDU                       ((uint8)8)

#define TxPduFlagsId_Motor_Code_01                       ((uint8)9)

#define TxPduFlagsId_OBD_01                       ((uint8)10)

#define TxPduFlagsId_TSK_01                       ((uint8)11)

#define TxPduFlagsId_TSK_02                       ((uint8)12)

#define TxPduFlagsId_TSK_03                       ((uint8)13)

#define TxPduFlagsId_TSK_04                       ((uint8)14)

#define TxPduFlagsId_WBA_01_Multiplexed_IPDU                       ((uint8)15)

#define TxPduFlagsId_WIV_01                       ((uint8)16)

/* Tx Pdu Flags for TxTimeoutCbk */

/* TxPduFlags: Motor_01 */
#define ComScl_SetTxPduTimeoutError_Motor_01        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_01], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_01        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_01], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_01        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_01], C_ComSclFlag_TO)

/* TxPduFlags: Motor_02 */
#define ComScl_SetTxPduTimeoutError_Motor_02        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_02], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_02        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_02], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_02        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_02], C_ComSclFlag_TO)

/* TxPduFlags: Motor_03 */
#define ComScl_SetTxPduTimeoutError_Motor_03        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_03], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_03        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_03], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_03        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_03], C_ComSclFlag_TO)

/* TxPduFlags: Motor_04 */
#define ComScl_SetTxPduTimeoutError_Motor_04        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_04], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_04        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_04], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_04        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_04], C_ComSclFlag_TO)

/* TxPduFlags: Motor_05 */
#define ComScl_SetTxPduTimeoutError_Motor_05        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_05], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_05        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_05], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_05        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_05], C_ComSclFlag_TO)

/* TxPduFlags: Motor_06_Multiplexed_IPDU */
#define ComScl_SetTxPduTimeoutError_Motor_06_Multiplexed_IPDU        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_06_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_06_Multiplexed_IPDU        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_06_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_06_Multiplexed_IPDU        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_06_Multiplexed_IPDU], C_ComSclFlag_TO)

/* TxPduFlags: Motor_07 */
#define ComScl_SetTxPduTimeoutError_Motor_07        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_07], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_07        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_07], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_07        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_07], C_ComSclFlag_TO)

/* TxPduFlags: Motor_08 */
#define ComScl_SetTxPduTimeoutError_Motor_08        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_08], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_08        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_08], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_08        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_08], C_ComSclFlag_TO)

/* TxPduFlags: Motor_09_Multiplexed_IPDU */
#define ComScl_SetTxPduTimeoutError_Motor_09_Multiplexed_IPDU        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_09_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_09_Multiplexed_IPDU        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_09_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_09_Multiplexed_IPDU        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_09_Multiplexed_IPDU], C_ComSclFlag_TO)

/* TxPduFlags: Motor_Code_01 */
#define ComScl_SetTxPduTimeoutError_Motor_Code_01        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_Code_01], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_Motor_Code_01        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_Code_01], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_Motor_Code_01        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_Motor_Code_01], C_ComSclFlag_TO)

/* TxPduFlags: OBD_01 */
#define ComScl_SetTxPduTimeoutError_OBD_01        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_OBD_01], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_OBD_01        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_OBD_01], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_OBD_01        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_OBD_01], C_ComSclFlag_TO)

/* TxPduFlags: TSK_01 */
#define ComScl_SetTxPduTimeoutError_TSK_01        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_01], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_TSK_01        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_01], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_TSK_01        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_01], C_ComSclFlag_TO)

/* TxPduFlags: TSK_02 */
#define ComScl_SetTxPduTimeoutError_TSK_02        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_02], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_TSK_02        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_02], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_TSK_02        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_02], C_ComSclFlag_TO)

/* TxPduFlags: TSK_03 */
#define ComScl_SetTxPduTimeoutError_TSK_03        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_03], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_TSK_03        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_03], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_TSK_03        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_03], C_ComSclFlag_TO)

/* TxPduFlags: TSK_04 */
#define ComScl_SetTxPduTimeoutError_TSK_04        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_04], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_TSK_04        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_04], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_TSK_04        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_TSK_04], C_ComSclFlag_TO)

/* TxPduFlags: WBA_01_Multiplexed_IPDU */
#define ComScl_SetTxPduTimeoutError_WBA_01_Multiplexed_IPDU        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_WBA_01_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_WBA_01_Multiplexed_IPDU        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_WBA_01_Multiplexed_IPDU], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_WBA_01_Multiplexed_IPDU        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_WBA_01_Multiplexed_IPDU], C_ComSclFlag_TO)

/* TxPduFlags: WIV_01 */
#define ComScl_SetTxPduTimeoutError_WIV_01        ComScl_SetBit(g_ComScl_TxPduFlags[TxPduFlagsId_WIV_01], C_ComSclFlag_TO)
#define ComScl_ResTxPduTimeoutError_WIV_01        ComScl_ResBit(g_ComScl_TxPduFlags[TxPduFlagsId_WIV_01], C_ComSclFlag_TO)
#define ComScl_IsTxPduTimeoutError_WIV_01        ComScl_TestBit(g_ComScl_TxPduFlags[TxPduFlagsId_WIV_01], C_ComSclFlag_TO)

/* Accessing TX alive counter signals */

void ComScl_SetTxAliveCounters(uint32 value); /* Prototype to set all TX alive counters to a specific value */

/* PUBLIC_ELEMENTS_END:    */

/* FORWARDED_ELEMENTS:     */
/* FORWARDED_ELEMENTS_END: */

#endif /* End of multiple include protection */

