
/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: PduR  / AR40.18.0.1                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 *
 
 </VersionHead>*/


#include "PduR_Com.h"
#include "PduR_IpduM.h"

#include "PduR_LoIf.h"
#include "PduR_LoTp.h"

#include "PduR_UpTp.h"

#include "PduR_Mc.h"
#include "PduR_Gw.h"


/* Generating PbCfg_c::PduR_Gw_TpBuf_PBcfg_c::PduR_bufferLocks */

/* Generating PbCfg_c::PduR_Gw_IfBuf_PBcfg_c::PduR_gw_buf_If */
/* Generating PbCfg_c::PduR_Gw_TpBuf_PBcfg_c::PduR_gw_Buf_TP_structure */
/* Generating PbCfg_c::PduR_UpIfToLo_PBcfg_c::upIf_To_Lo */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
#if defined(PDUR_CONFIG_SINGLE_IFTX_LO)
#define PduR_comToLo   NULL_PTR
#else
static CONST(PduR_RT_UpToLo,PDUR_CONST ) PduR_comToLo[] = {
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_08_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_08_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_04_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_04_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_05_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_05_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_01_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_07_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_07_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_03_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_03_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_03_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*TSK_03_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_04_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*TSK_04_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_02_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_02_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_OBD_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*OBD_01_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_02_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*TSK_02_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*TSK_01_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_Code_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_Code_01_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WIV_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*WIV_01_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_NMH_Motor , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*NMH_Motor_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_09_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_09_Multiplexed_IPDU_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_06_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*Motor_06_Multiplexed_IPDU_Com2PduR*/
	{ CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WBA_01_TX , (PduR_loTransmitFP)PduR_RF_CanIf_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit }	/*WBA_01_Multiplexed_IPDU_Com2PduR*/

};
#endif /* PDUR_CONFIG_SINGLE_IFTX_LO */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

/* Generating PbCfg_c::PduR_UpTpToLo_PBcfg_c::upTp_To_Lo */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

#if defined(PDUR_CONFIG_SINGLE_TPTX_LO)
#define PduR_DcmToLo NULL_PTR
#else
static CONST(PduR_RT_UpToLo,PDUR_CONST ) PduR_DcmToLo[] = {
	{ CanTpConf_CanTpTxNSdu_OBD_ON_CAN_PduR2CanTp_Tx, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*OBD_ON_CAN_Dcm2PduR_Tx*/
	{ CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF1, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1*/
	{ CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF4, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4*/
	{ CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit },	/*UDS_ON_CAN_Dcm2PduR_Tx*/
	{ CanTpConf_CanTpTxNSdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_IH_CancelTransmit }	/*UDS_ON_CAN_RDPI_Dcm2PduR_Tx*/

};
#endif /* PDUR_CONFIG_SINGLE_IFTX_LO */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

/* Generating PbCfg_c::PduR_LoIfRxToUp_PBcfg_c::loIfRx_To_Up */
    
        

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

#if defined(PDUR_CONFIG_SINGLE_IFRX)
#define PduR_CanIfRxToUp   NULL_PTR
#else
static CONST( PduR_RT_LoIfRxToUp, PDUR_CONST ) PduR_CanIfRxToUp[] = {        
    { ComConf_ComIPdu_NMH_Rx_frames, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*NMH_Rx_frames_CanIf2PduR*/        
    { ComConf_ComIPdu_ACC_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*ACC_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Airbag_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Airbag_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Airbag_02_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Airbag_02_CanIf2PduR*/        
    { ComConf_ComIPdu_Anhaenger_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Anhaenger_01_CanIf2PduR*/        
    { ComConf_ComIPdu_BEM_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*BEM_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Charisma_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Charisma_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Diagnose_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Diagnose_01_CanIf2PduR*/        
    { ComConf_ComIPdu_EPB_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*EPB_01_CanIf2PduR*/        
    { ComConf_ComIPdu_ESP_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*ESP_01_CanIf2PduR*/        
    { ComConf_ComIPdu_ESP_02_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*ESP_02_CanIf2PduR*/        
    { ComConf_ComIPdu_ESP_03_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*ESP_03_CanIf2PduR*/        
    { ComConf_ComIPdu_ESP_05_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*ESP_05_CanIf2PduR*/        
    { ComConf_ComIPdu_Einheiten_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Einheiten_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Gateway_05_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Gateway_05_CanIf2PduR*/        
    { ComConf_ComIPdu_Gateway_11_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Gateway_11_CanIf2PduR*/        
    { ComConf_ComIPdu_Getriebe_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Getriebe_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Getriebe_02_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Getriebe_02_CanIf2PduR*/        
    { ComConf_ComIPdu_Getriebe_03_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Getriebe_03_CanIf2PduR*/        
    { ComConf_ComIPdu_Getriebe_04_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Getriebe_04_CanIf2PduR*/        
    { ComConf_ComIPdu_Kessy_02_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Kessy_02_CanIf2PduR*/        
    { ComConf_ComIPdu_Klemmen_Status_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Klemmen_Status_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Klima_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Klima_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Kombi_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Kombi_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Kombi_02_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Kombi_02_CanIf2PduR*/        
    { ComConf_ComIPdu_LS_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*LS_01_CanIf2PduR*/        
    { ComConf_ComIPdu_LWI_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*LWI_01_CanIf2PduR*/        
    { ComConf_ComIPdu_Licht_hinten_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*Licht_hinten_01_CanIf2PduR*/        
    { ComConf_ComIPdu_OBD_Tankgeber_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*OBD_Tankgeber_01_CanIf2PduR*/        
    { ComConf_ComIPdu_SCU_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication },   /*SCU_01_CanIf2PduR*/        
    { ComConf_ComIPdu_STH_01_RX, (PduR_upIfRxIndicationFP) PduR_RF_Com_RxIndication }    /*STH_01_CanIf2PduR*/
 };
#endif  /* PDUR_CONFIG_SINGLE_IFRX */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"



        
    
/* Generating PbCfg_c::PduR_LoIfDTxToUp_PBcfg_c::loIf_DTxToUp */
    
        

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

#if defined(PDUR_CONFIG_SINGLE_IFTX_UP )
#define PduR_CanIfTxToUp NULL_PTR
#else

static CONST(PduR_RT_LoIfTxToUp, PDUR_CONST ) PduR_CanIfTxToUp [] = { 
{ ComConf_ComIPdu_NMH_Motor , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 0  SrcPdu: NMH_Motor_Com2PduR  DestPdu: NMH_Motor_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_01_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 1  SrcPdu: Motor_01_Com2PduR  DestPdu: Motor_01_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_02_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 2  SrcPdu: Motor_02_Com2PduR  DestPdu: Motor_02_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_03_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 3  SrcPdu: Motor_03_Com2PduR  DestPdu: Motor_03_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_04_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 4  SrcPdu: Motor_04_Com2PduR  DestPdu: Motor_04_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_05_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 5  SrcPdu: Motor_05_Com2PduR  DestPdu: Motor_05_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_06_Multiplexed_IPDU_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 6  SrcPdu: Motor_06_Multiplexed_IPDU_Com2PduR  DestPdu: Motor_06_Multiplexed_IPDU_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_07_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 7  SrcPdu: Motor_07_Com2PduR  DestPdu: Motor_07_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_08_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 8  SrcPdu: Motor_08_Com2PduR  DestPdu: Motor_08_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_09_Multiplexed_IPDU_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 9  SrcPdu: Motor_09_Multiplexed_IPDU_Com2PduR  DestPdu: Motor_09_Multiplexed_IPDU_PduR2CanIf*/
{ ComConf_ComIPdu_Motor_Code_01_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 10  SrcPdu: Motor_Code_01_Com2PduR  DestPdu: Motor_Code_01_PduR2CanIf*/
{ ComConf_ComIPdu_OBD_01_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 11  SrcPdu: OBD_01_Com2PduR  DestPdu: OBD_01_PduR2CanIf*/
{ ComConf_ComIPdu_TSK_01_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 12  SrcPdu: TSK_01_Com2PduR  DestPdu: TSK_01_PduR2CanIf*/
{ ComConf_ComIPdu_TSK_02_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 13  SrcPdu: TSK_02_Com2PduR  DestPdu: TSK_02_PduR2CanIf*/
{ ComConf_ComIPdu_TSK_03_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 14  SrcPdu: TSK_03_Com2PduR  DestPdu: TSK_03_PduR2CanIf*/
{ ComConf_ComIPdu_TSK_04_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 15  SrcPdu: TSK_04_Com2PduR  DestPdu: TSK_04_PduR2CanIf*/
{ ComConf_ComIPdu_WBA_01_Multiplexed_IPDU_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation} ,   /* Index: 16  SrcPdu: WBA_01_Multiplexed_IPDU_Com2PduR  DestPdu: WBA_01_Multiplexed_IPDU_PduR2CanIf*/
{ ComConf_ComIPdu_WIV_01_TX , (PduR_upIfTxConfirmationFP) PduR_RF_Com_TxConfirmation}     /* Index: 17  SrcPdu: WIV_01_Com2PduR  DestPdu: WIV_01_PduR2CanIf*/
};
#endif  /* PDUR_CONFIG_SINGLE_IFTX_UP */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
 
        
    
/* Generating PbCfg_c::PduR_LoIfTTxToUp_PBcfg_c::loIf_TTxToUp */
    
/* Generating PbCfg_c::PduR_LoTpRxToUp_PBcfg_c::loTpRx_To_Up */

        

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

#if defined ( PDUR_CONFIG_SINGLE_TPRX )
#define PduR_CanTpRxToUp   NULL_PTR
#else
static CONST( PduR_RT_LoTpRxToUp, PDUR_CONST ) PduR_CanTpRxToUp[] = {
    {DcmConf_DcmDslProtocolRx_OBD_ON_CAN_PduR2Dcm_Func_Rx, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*OBD_ON_CAN_CanTp2PduR_Func_Rx*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Phys_Rx_ExtdAdr_0xF1, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF1*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Phys_Rx_ExtdAdr_0xF4, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF4*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Func_Rx_ExtdAdr_0xF1, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF1*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Func_Rx_ExtdAdr_0xF4, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF4*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Phys_Rx, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_ON_CAN_CanTp2PduR_Phys_Rx*/
    {DcmConf_DcmDslProtocolRx_UDS_ON_CAN_PduR2Dcm_Func_Rx, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication }    /*UDS_ON_CAN_CanTp2PduR_Func_Rx*/
};
#endif  /* PDUR_CONFIG_SINGLE_TPRX */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"



        
    
/* Generating PbCfg_c::PduR_LoTpTxToUp_PBcfg_c::loTpTx_To_Up */
    
        

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

#if defined(PDUR_CONFIG_SINGLE_TPTX_UP )
#define PduR_CanTpTxToUp NULL_PTR
#else
static CONST(PduR_RT_LoTpTxToUp, PDUR_CONST ) PduR_CanTpTxToUp [] = {  
        { DcmConf_DcmDslProtocolTx_OBD_ON_CAN_Dcm2PduR_Tx, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 0 OBD_ON_CAN_Dcm2PduR_Tx*/
        { DcmConf_DcmDslProtocolTx_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 1 UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1*/
        { DcmConf_DcmDslProtocolTx_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 2 UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4*/
        { DcmConf_DcmDslProtocolTx_UDS_ON_CAN_Dcm2PduR_Tx, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 3 UDS_ON_CAN_Dcm2PduR_Tx*/
        { DcmConf_DcmDslPeriodicConnection_DcmDslPeriodicConnection_0, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation }    /*Index: 4 UDS_ON_CAN_RDPI_Dcm2PduR_Tx*/
};
#endif  /* PDUR_CONFIG_SINGLE_TPTX_UP */

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"


        
    
/* Generating PbCfg_c::PduR_Mc_ComToLo_PBcfg_c::mcComToLow */
/* Generating PbCfg_c::PduR_Mc_DcmToLo_PBcfg_c::mcDcmToLow */
/* Generating PbCfg_c::PduR_Mc_IpduMToLo_PBcfg_c::MC_IpduMUp_Lo */
/* Generating PbCfg_c::PduR_Mc_TpTxToUp_PBcfg_c::xpandMcTpTxToUp */
/* Generating PbCfg_c::PduR_Mc_TpTxToUp_PBcfg_c::xpandMsTpTxToUp */
/* Generating PbCfg_c::PduR_Cdd_PBcfg_c::Xpand_Cdd_body */
/* Generating PbCfg_c::PduR_Mc_GwToLo_PBcfg_c::DisplayPduR_mcGwToLo */
/* Generating PbCfg_c::PduR_GwIfTx_PBcfg_c::display_GwIfTx */
/* Generating PbCfg_c::PduR_GwIf_PBcfg_c::display_GwIf */
/* Generating PbCfg_c::PduR_GwTp_PBcfg_c::display_GwTp */
/* Generating PbCfg_c::PduR_Rpg_PBcfg_c::display_PduR_RPG*/


    /* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswLoCfg */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST( PduR_LoTpConfig, PDUR_CONST ) PduR_LoTpCfg[] = {
  {
    PduR_CanTpRxToUp,       /* CanTp */
    PduR_CanTpTxToUp,       /* CanTp */
    7,        /* CanTp RxToUp Number Of Entries*/
    5     /* CanTp TxToUp Number Of Entries*/
    }
  };

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST( PduR_LoIfDConfig, PDUR_CONST ) PduR_LoIfDCfg[] = {
  {
    PduR_CanIfRxToUp,       /* CanIf */
    PduR_CanIfTxToUp,       /* CanIf */
    31,        /* CanIf RxToUp NrEntries*/
    18      /* CanIf TxToUp NrEntries*/
    }
  };

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswUpCfg */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
static CONST( PduR_UpTpConfig, PDUR_CONST ) PduR_UpTpCfg[] = {
  {
    PduR_DcmToLo,     /* Dcm */
    NULL_PTR,       /* mcDcmToLo */
    5      /* Dcm */
    }
  };

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
/* Generating PbCfg_c::PduR_Cdd_PBcfg_c::PduR_CddCfg */
/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswUpToLoRxCfg */

/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::pdur_PBConfigType */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"
CONST( PduR_PBConfigType, PDUR_CONST ) PduR_Config = {
#if (PDUR_DISABLE_CONFIGTYPE_MAGIC == 0)
     0x025fe8a7,         /*  magic */
#endif
     1,                  /* PDUR_CONFIGURATION_ID */
  (P2CONST( PduR_CddConfig, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* PduR_CddCfg */
     (P2CONST( PduR_LoTpConfig, AUTOMATIC, PDUR_CONST )) PduR_LoTpCfg,           /* Pointer to lowerlayer Tp config structure */
     (P2CONST( PduR_LoIfDConfig, AUTOMATIC, PDUR_CONST )) PduR_LoIfDCfg,         /* Pointer to Direct lowerlayer If config structure */
     (P2CONST( PduR_LoIfTTConfig, AUTOMATIC, PDUR_CONST )) NULL_PTR,             /* PduR_LoIfTTCfg */
     (P2CONST( PduR_RT_UpToLo, AUTOMATIC, PDUR_CONST )) PduR_comToLo,            /* Com */
     (P2CONST( PduR_UpTpConfig, AUTOMATIC, PDUR_CONST )) PduR_UpTpCfg,           /* Pointer to Upperlayer Tp config structure */
     (P2CONST( PduR_RT_UpToLo, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* IpduMUp */
     (P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* mcComToLo */
     (P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* mcDcmToLo */
     (P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* mcGwToLo */
     (P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST )) NULL_PTR,                /* mcIpduMToLo */
     (P2CONST( PduR_MT_LoIfTxToUp, AUTOMATIC, PDUR_CONST )) NULL_PTR,            /* McIfRx */
     (P2CONST( PduR_MT_LoTpTxToUp, AUTOMATIC, PDUR_CONST )) NULL_PTR,            /* McTpTx */
     (P2VAR(   PduR_MS_LoTpTxToUp, AUTOMATIC, PDUR_VAR )) NULL_PTR,              /* PduR_msTpTxToUp*/
     (P2CONST( PduR_GT_IfTx, AUTOMATIC, PDUR_CONST )) NULL_PTR,                  /* gwIfTx */
     (P2CONST( PduR_GT_If, AUTOMATIC, PDUR_CONST )) NULL_PTR,                    /* gwIf        */
     (P2CONST( PduR_GT_Tp, AUTOMATIC, PDUR_CONST )) NULL_PTR,                    /* GwTp */

     (P2CONST (PduR_UpTpToLoTpRxConfig, TYPEDEF, PDUR_CONST)) NULL_PTR,          /* Pointer to PduR_UpTpToLoTpRxConfig structure for supporting Cancel Receive API */
     (PduIdType) 18,     /* Com */
     (PduIdType) 0,      /* IpdumUp */
     (PduIdType) 0       /* McTpTx */
};

/* ------------------------------------------------------------------------ */
/* End section for constants */

#define PDUR_STOP_SEC_CONST_UNSPECIFIED
#include "PduR_MemMap.h"


