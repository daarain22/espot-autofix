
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
#ifndef COMSCL_COMSCL_APPL_DLCCBK_H_H
#define COMSCL_COMSCL_APPL_DLCCBK_H_H
/* PRIVATE_INTERFACES:      */
/* PRIVATE_INTERFACES_END:  */

/* PUBLIC_INTERFACES:       */
#include "rba_Nds_CommonSettings.h"

void DlcError_ACC_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Airbag_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Airbag_02(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Anhaenger_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_BEM_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Charisma_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Diagnose_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_EPB_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_ESP_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_ESP_02(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_ESP_03(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_ESP_05(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Einheiten_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Gateway_05(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Gateway_11(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Getriebe_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Getriebe_02(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Getriebe_03(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Getriebe_04(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Kessy_02(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Klemmen_Status_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Klima_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Kombi_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Kombi_02(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_LS_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_LWI_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_Licht_hinten_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_OBD_Tankgeber_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_SCU_01(PduIdType CanRxPduId, uint8 CanDlc);
void DlcError_STH_01(PduIdType CanRxPduId, uint8 CanDlc);

#define DLC_CBK_ \
        DLC_CBK_CALL(ACC_01)\
        DLC_CBK_CALL(Airbag_01)\
        DLC_CBK_CALL(Airbag_02)\
        DLC_CBK_CALL(Anhaenger_01)\
        DLC_CBK_CALL(BEM_01)\
        DLC_CBK_CALL(Charisma_01)\
        DLC_CBK_CALL(Diagnose_01)\
        DLC_CBK_CALL(EPB_01)\
        DLC_CBK_CALL(ESP_01)\
        DLC_CBK_CALL(ESP_02)\
        DLC_CBK_CALL(ESP_03)\
        DLC_CBK_CALL(ESP_05)\
        DLC_CBK_CALL(Einheiten_01)\
        DLC_CBK_CALL(Gateway_05)\
        DLC_CBK_CALL(Gateway_11)\
        DLC_CBK_CALL(Getriebe_01)\
        DLC_CBK_CALL(Getriebe_02)\
        DLC_CBK_CALL(Getriebe_03)\
        DLC_CBK_CALL(Getriebe_04)\
        DLC_CBK_CALL(Kessy_02)\
        DLC_CBK_CALL(Klemmen_Status_01)\
        DLC_CBK_CALL(Klima_01)\
        DLC_CBK_CALL(Kombi_01)\
        DLC_CBK_CALL(Kombi_02)\
        DLC_CBK_CALL(LS_01)\
        DLC_CBK_CALL(LWI_01)\
        DLC_CBK_CALL(Licht_hinten_01)\
        DLC_CBK_CALL(OBD_Tankgeber_01)\
        DLC_CBK_CALL(SCU_01)\
        DLC_CBK_CALL(STH_01)\
    

#endif

