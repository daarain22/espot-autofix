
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

#ifndef PDUR_CFG_H
#define PDUR_CFG_H

#include "ComStack_Types.h"





#if !defined(PDUR_CANTP_RXIND_BASE)
#define PDUR_CANTP_RXIND_BASE    (PDUR_BASE_LOTP(0,LoTpRxToUp))
#endif /* PDUR_CANTP_RXIND_BASE */
#if !defined(PDUR_CANTP_TXCONF_BASE)
#define PDUR_CANTP_TXCONF_BASE    (PDUR_BASE_LOTP(0,LoTpTxToUp))
#endif /* PDUR_CANTP_TXCONF_BASE */
#if !defined(PDUR_NR_VALID_CANTPTPRXTOUP_IDS)
#define PDUR_NR_VALID_CANTPTPRXTOUP_IDS    (PDUR_BASE_LOTP(0,LoTpRxToUp_NrEntries))
#endif /* PDUR_NR_VALID_CANTPTPRXTOUP_IDS */
#if !defined(PDUR_NR_VALID_CANTPTPTXTOUP_IDS)
#define PDUR_NR_VALID_CANTPTPTXTOUP_IDS    (PDUR_BASE_LOTP(0,LoTpTxToUp_NrEntries))
#endif /* PDUR_NR_VALID_CANTPTPTXTOUP_IDS */



#if !defined(PDUR_CANIF_RXIND_BASE)
#define PDUR_CANIF_RXIND_BASE    (PDUR_BASE_LOIFD(0,LoIfRxToUp))
#endif /* PDUR_CANIF_RXIND_BASE */
#if !defined(PDUR_CANIF_TXCONF_BASE)
#define PDUR_CANIF_TXCONF_BASE    (PDUR_BASE_LOIFD(0,LoIfTxToUp))
#endif /* PDUR_CANIF_TXCONF_BASE */
#if !defined(PDUR_NR_VALID_CANIFIFRXTOUP_IDS)
#define PDUR_NR_VALID_CANIFIFRXTOUP_IDS    (PDUR_BASE_LOIFD(0,LoIfRxToUp_NrEntries))
#endif /* PDUR_NR_VALID_CANIFIFRXTOUP_IDS */
#if !defined(PDUR_NR_VALID_CANIFIFTXTOUP_IDS)
#define PDUR_NR_VALID_CANIFIFTXTOUP_IDS    (PDUR_BASE_LOIFD(0,LoIfTxToUp_NrEntries))
#endif /* PDUR_NR_VALID_CANIFIFTXTOUP_IDS */



#if !defined(PDUR_DCM_TX_BASE)
#define PDUR_DCM_TX_BASE    (PDUR_BASE_UPTP(0,UpTpToLo))
#endif /* PDUR_DCM_TX_BASE */

#if !defined(PDUR_DCM_MC_TX_BASE)
#define PDUR_DCM_MC_TX_BASE    (PDUR_BASE_UPTP(0,UpTpToLoMc))
#endif /* PDUR_DCM_MC_TX_BASE */

#if !defined(PDUR_NR_VALID_DCM_IDS)
#define PDUR_NR_VALID_DCM_IDS    (PDUR_BASE_UPTP(0,UpTpToLo_NrEntries))
#endif /* PDUR_NR_VALID_DCM_IDS */


#if !defined(PDUR_MODE_DEPENDENT_ROUTING)
    #define PDUR_MODE_DEPENDENT_ROUTING (0)
#endif /* PDUR_MODE_DEPENDENT_ROUTING */


#if !defined(PDUR_COM_CANCELTX_SUPPORT)
#define PDUR_COM_CANCELTX_SUPPORT   0
#endif /* PDUR_COM_CANCELTX_SUPPORT */


#if !defined(PDUR_CANTP_CHANGE_PARAMETER_SUPPORT)
    #define PDUR_CANTP_CHANGE_PARAMETER_SUPPORT (0)
#endif /* PDUR_CANTP_CHANGE_PARAMETER_SUPPORT */

#if !defined(PDUR_FRTP_CHANGE_PARAMETER_SUPPORT)
    #define PDUR_FRTP_CHANGE_PARAMETER_SUPPORT (0)
#endif /* PDUR_FRTP_CHANGE_PARAMETER_SUPPORT */

#if ((PDUR_CANTP_CHANGE_PARAMETER_SUPPORT == 1) || (PDUR_FRTP_CHANGE_PARAMETER_SUPPORT == 1))
    #define PDUR_CHANGE_PARAMETER_SUPPORT   (1)
/* ------------------------------------------------------------------- */
/*Change Parameter Support*/
#define PDUR_NONE   0
#define PDUR_CANTP  1
#define PDUR_FRTP   2

/* ------------------------------------------------------------------- */
#else
    #define PDUR_CHANGE_PARAMETER_SUPPORT   (0)
#endif


#if !defined(PDUR_COM_CANCELRX_SUPPORT)
#define PDUR_COM_CANCELRX_SUPPORT   0
#endif /* PDUR_COM_CANCELRX_SUPPORT */


/* For PduRRoutingTable: Symbolic Name reference are generated for Tx Paths and Rx paths
For TxPaths:
PduRConf_PduRSrcPdu_<shortname of PduRSrcPdu> will be used by module which gives PduR_<UpperLayer>Transmit request e.g Com,Dcm,Up-Cdd
PduRConf_PduRDestPdu_<shortname of PduRDestPdu> will be used by module which gives PduR_<LowerLayer>TxConfirmation callback e.g CanIf,CanTp,Low-Cdd

For RxPaths:
PduRConf_PduRSrcPdu_<shortname of PduRSrcPdu> will be used by module which gives PduR_<LowerLayer>RxIndication callback e.g CanIf,CanTp,Low-Cdd */

#define PduRConf_PduRSrcPdu_NMH_Motor_Com2PduR_Src   14
#define PduRConf_PduRDestPdu_NMH_Motor_PduR2CanIf_Dest  0

#define PduRConf_PduRSrcPdu_NMH_Rx_frames_CanIf2PduR_Src   0

#define PduRConf_PduRSrcPdu_OBD_ON_CAN_Dcm2PduR_Tx_Src   0
#define PduRConf_PduRDestPdu_OBD_ON_CAN_PduR2CanTp_Tx_Dest  0

#define PduRConf_PduRSrcPdu_OBD_ON_CAN_CanTp2PduR_Func_Rx_Src   0
#define PduRConf_PduRDestPdu_OBD_ON_CAN_PduR2Dcm_Func_Rx_Dest  0

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF1_Src   1
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Phys_Rx_ExtdAdr_0xF1_Dest  1

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_ExtdAdr_0xF4_Src   2
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Phys_Rx_ExtdAdr_0xF4_Dest  2

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF1_Src   3
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Func_Rx_ExtdAdr_0xF1_Dest  3

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_ExtdAdr_0xF4_Src   4
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Func_Rx_ExtdAdr_0xF4_Dest  4

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1_Src   1
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF1_Dest  1

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4_Src   2
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF4_Dest  2

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Phys_Rx_Src   5
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Phys_Rx_Dest  5

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_Src   3
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2CanTp_Tx_Dest  3

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_CanTp2PduR_Func_Rx_Src   6
#define PduRConf_PduRDestPdu_UDS_ON_CAN_PduR2Dcm_Func_Rx_Dest  6

#define PduRConf_PduRSrcPdu_UDS_ON_CAN_RDPI_Dcm2PduR_Tx_Src   4
#define PduRConf_PduRDestPdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx_Dest  4

#define PduRConf_PduRSrcPdu_ACC_01_CanIf2PduR_Src   1

#define PduRConf_PduRSrcPdu_Airbag_01_CanIf2PduR_Src   2

#define PduRConf_PduRSrcPdu_Airbag_02_CanIf2PduR_Src   3

#define PduRConf_PduRSrcPdu_Anhaenger_01_CanIf2PduR_Src   4

#define PduRConf_PduRSrcPdu_BEM_01_CanIf2PduR_Src   5

#define PduRConf_PduRSrcPdu_Charisma_01_CanIf2PduR_Src   6

#define PduRConf_PduRSrcPdu_Diagnose_01_CanIf2PduR_Src   7

#define PduRConf_PduRSrcPdu_EPB_01_CanIf2PduR_Src   8

#define PduRConf_PduRSrcPdu_ESP_01_CanIf2PduR_Src   9

#define PduRConf_PduRSrcPdu_ESP_02_CanIf2PduR_Src   10

#define PduRConf_PduRSrcPdu_ESP_03_CanIf2PduR_Src   11

#define PduRConf_PduRSrcPdu_ESP_05_CanIf2PduR_Src   12

#define PduRConf_PduRSrcPdu_Einheiten_01_CanIf2PduR_Src   13

#define PduRConf_PduRSrcPdu_Gateway_05_CanIf2PduR_Src   14

#define PduRConf_PduRSrcPdu_Gateway_11_CanIf2PduR_Src   15

#define PduRConf_PduRSrcPdu_Getriebe_01_CanIf2PduR_Src   16

#define PduRConf_PduRSrcPdu_Getriebe_02_CanIf2PduR_Src   17

#define PduRConf_PduRSrcPdu_Getriebe_03_CanIf2PduR_Src   18

#define PduRConf_PduRSrcPdu_Getriebe_04_CanIf2PduR_Src   19

#define PduRConf_PduRSrcPdu_Kessy_02_CanIf2PduR_Src   20

#define PduRConf_PduRSrcPdu_Klemmen_Status_01_CanIf2PduR_Src   21

#define PduRConf_PduRSrcPdu_Klima_01_CanIf2PduR_Src   22

#define PduRConf_PduRSrcPdu_Kombi_01_CanIf2PduR_Src   23

#define PduRConf_PduRSrcPdu_Kombi_02_CanIf2PduR_Src   24

#define PduRConf_PduRSrcPdu_LS_01_CanIf2PduR_Src   25

#define PduRConf_PduRSrcPdu_LWI_01_CanIf2PduR_Src   26

#define PduRConf_PduRSrcPdu_Licht_hinten_01_CanIf2PduR_Src   27

#define PduRConf_PduRSrcPdu_OBD_Tankgeber_01_CanIf2PduR_Src   28

#define PduRConf_PduRSrcPdu_SCU_01_CanIf2PduR_Src   29

#define PduRConf_PduRSrcPdu_STH_01_CanIf2PduR_Src   30

#define PduRConf_PduRSrcPdu_Motor_01_Com2PduR_Src   3
#define PduRConf_PduRDestPdu_Motor_01_PduR2CanIf_Dest  1

#define PduRConf_PduRSrcPdu_Motor_02_Com2PduR_Src   8
#define PduRConf_PduRDestPdu_Motor_02_PduR2CanIf_Dest  2

#define PduRConf_PduRSrcPdu_Motor_03_Com2PduR_Src   5
#define PduRConf_PduRDestPdu_Motor_03_PduR2CanIf_Dest  3

#define PduRConf_PduRSrcPdu_Motor_04_Com2PduR_Src   1
#define PduRConf_PduRDestPdu_Motor_04_PduR2CanIf_Dest  4

#define PduRConf_PduRSrcPdu_Motor_05_Com2PduR_Src   2
#define PduRConf_PduRDestPdu_Motor_05_PduR2CanIf_Dest  5

#define PduRConf_PduRSrcPdu_Motor_06_Multiplexed_IPDU_Com2PduR_Src   16
#define PduRConf_PduRDestPdu_Motor_06_Multiplexed_IPDU_PduR2CanIf_Dest  6

#define PduRConf_PduRSrcPdu_Motor_07_Com2PduR_Src   4
#define PduRConf_PduRDestPdu_Motor_07_PduR2CanIf_Dest  7

#define PduRConf_PduRSrcPdu_Motor_08_Com2PduR_Src   0
#define PduRConf_PduRDestPdu_Motor_08_PduR2CanIf_Dest  8

#define PduRConf_PduRSrcPdu_Motor_09_Multiplexed_IPDU_Com2PduR_Src   15
#define PduRConf_PduRDestPdu_Motor_09_Multiplexed_IPDU_PduR2CanIf_Dest  9

#define PduRConf_PduRSrcPdu_Motor_Code_01_Com2PduR_Src   12
#define PduRConf_PduRDestPdu_Motor_Code_01_PduR2CanIf_Dest  10

#define PduRConf_PduRSrcPdu_OBD_01_Com2PduR_Src   9
#define PduRConf_PduRDestPdu_OBD_01_PduR2CanIf_Dest  11

#define PduRConf_PduRSrcPdu_TSK_01_Com2PduR_Src   11
#define PduRConf_PduRDestPdu_TSK_01_PduR2CanIf_Dest  12

#define PduRConf_PduRSrcPdu_TSK_02_Com2PduR_Src   10
#define PduRConf_PduRDestPdu_TSK_02_PduR2CanIf_Dest  13

#define PduRConf_PduRSrcPdu_TSK_03_Com2PduR_Src   6
#define PduRConf_PduRDestPdu_TSK_03_PduR2CanIf_Dest  14

#define PduRConf_PduRSrcPdu_TSK_04_Com2PduR_Src   7
#define PduRConf_PduRDestPdu_TSK_04_PduR2CanIf_Dest  15

#define PduRConf_PduRSrcPdu_WBA_01_Multiplexed_IPDU_Com2PduR_Src   17
#define PduRConf_PduRDestPdu_WBA_01_Multiplexed_IPDU_PduR2CanIf_Dest  16

#define PduRConf_PduRSrcPdu_WIV_01_Com2PduR_Src   13
#define PduRConf_PduRDestPdu_WIV_01_PduR2CanIf_Dest  17




#if !defined(PDUR_DEM_INIT_FAILED)
#define PDUR_DEM_INIT_FAILED        (0) /* STD_OFF */
#endif /* PDUR_DEM_INIT_FAILED */



#if !defined(PDUR_DEM_PDU_INSTANCE_LOST)
#define PDUR_DEM_PDU_INSTANCE_LOST  (0) /* STD_OFF */
#endif /* PDUR_DEM_PDU_INSTANCE_LOST */







/*
    These #defines are generated by the code generator tool. Respective module's function names are generated
    only if it is present in the PduR_PbCfg.c file in any one of the entries.
*/

/*
    These #defines correspond to the entries in the PduR_loTransmitTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_CanIf_Transmit)
#define PduR_RF_CanIf_Transmit    (0)
#endif /* PduR_RF_CanIf_Transmit */


#if !defined(PduR_RF_CanTp_Transmit)
#define PduR_RF_CanTp_Transmit    (1)
#endif /* PduR_RF_CanTp_Transmit */

#define MAX_NO_OF_LO_TXTABLE_ENTRIES 1

/*
    These #defines correspond to the entries in the PduR_loCancelRxTable in PduR_Cfg.c.
*/

/*
    These #defines correspond to the entries in the PduR_loCancelTransmitTable in PduR_Cfg.c.
*/

#if !defined(PduR_IH_CancelTransmit)
#define PduR_IH_CancelTransmit    (0)
#endif /* PduR_IH_CancelTransmit */

#define MAX_NO_OF_LO_CANCEL_TXTABLE_ENTRIES 0

/*
    These #defines correspond to the entries in the PduR_upIfRxIndicationTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Com_RxIndication)
#define PduR_RF_Com_RxIndication    (0)
#endif /* PduR_RF_Com_RxIndication */

#define MAX_NO_OF_UPIF_RXINDICATION_TABLE_ENTRIES 0

/*
    These #defines correspond to the entries in the PduR_upIfTxConfirmationTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Com_TxConfirmation)
#define PduR_RF_Com_TxConfirmation    (0)
#endif /* PduR_RF_Com_TxConfirmation */

#define MAX_NO_OF_UPIF_TXCONFIRMATION_TABLE_ENTRIES 0

/*
    These #defines correspond to the entries in the PduR_upIfTriggerTxTable in PduR_Cfg.c.
*/

/*
    These #defines correspond to the entries in the PduR_upTpCopyRxDataTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Dcm_CopyRxData)
#define PduR_RF_Dcm_CopyRxData    (0)
#endif /* PduR_RF_Dcm_CopyRxData */

#define MAX_NO_OF_UPTP_COPYRXDATA_TABLE_ENTRIES 0


/*
    These #defines correspond to the entries in the PduR_upTpStartOfReceptionTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Dcm_StartOfReception)
#define PduR_RF_Dcm_StartOfReception    (0)
#endif /* PduR_RF_Dcm_StartOfReception */

#define MAX_NO_OF_UPTP_STARTOFRECEPTION_TABLE_ENTRIES 0


/*
    These #defines correspond to the entries in the PduR_upTpRxIndicationTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Dcm_TpRxIndication)
#define PduR_RF_Dcm_TpRxIndication    (0)
#endif /* PduR_RF_Dcm_TpRxIndication */

#define MAX_NO_OF_UPTP_RXINDICATION_TABLE_ENTRIES 0

/*
    These #defines correspond to the entries in the PduR_upTpCopyTxDataTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Dcm_CopyTxData)
#define PduR_RF_Dcm_CopyTxData    (0)
#endif /* PduR_RF_Dcm_CopyTxData */

#define MAX_NO_OF_UPTP_COPYTXDATA_TABLE_ENTRIES 0

/*
    These #defines correspond to the entries in the PduR_upTpTxConfirmationTable in PduR_Cfg.c.
*/

#if !defined(PduR_RF_Dcm_TpTxConfirmation)
#define PduR_RF_Dcm_TpTxConfirmation    (0)
#endif /* PduR_RF_Dcm_TpTxConfirmation */

#define MAX_NO_OF_UPTP_TXCONFIRMATION_TABLE_ENTRIES 0



#if !defined(PDUR_DEV_ERROR_DETECT)
#define PDUR_DEV_ERROR_DETECT    (1)
#endif /* PDUR_DEV_ERROR_DETECT */

#if !defined(PDUR_VERSION_INFO_API)
#define PDUR_VERSION_INFO_API    (0)
#endif /* PDUR_VERSION_INFO_API */

#if !defined(PDUR_ZERO_COST_OPERATION)
#define PDUR_ZERO_COST_OPERATION    (0)
#endif /* PDUR_ZERO_COST_OPERATION */

#if !defined(PDUR_IFGATEWAY_SUPPORT)
#define PDUR_IFGATEWAY_SUPPORT    (0)
#endif /* PDUR_IFGATEWAY_SUPPORT */

#if !defined(PDUR_TPGATEWAY_SUPPORT)
#define PDUR_TPGATEWAY_SUPPORT    (1)
#endif /* PDUR_TPGATEWAY_SUPPORT */



/*These Macros are used to indicate a unique no. assigned to each upper layer & is used in PduR_MC_SetTxConfirmationFlag() function if
    there are muticast routing paths existing from UpIf to Multiple LoIf*/

#define COM_PDURBSWMODNAME (1)

#define PDUR_NULL_BSWMODNAME 255
#define PDUR_NULL_PDUID 0

#if !defined(PDUR_CANIF_SUPPORT)
#define PDUR_CANIF_SUPPORT    (1)
#endif /* PDUR_CANIF_SUPPORT */

#if !defined(PDUR_CANNM_SUPPORT)
#define PDUR_CANNM_SUPPORT    (0)
#endif /* PDUR_CANNM_SUPPORT */

#if !defined(PDUR_UDPNM_SUPPORT)
#define PDUR_UDPNM_SUPPORT    (0)
#endif /* PDUR_UDPNM_SUPPORT */

#if !defined(PDUR_CANTP_SUPPORT)
#define PDUR_CANTP_SUPPORT    (1)
#endif /* PDUR_CANTP_SUPPORT */

#if !defined(PDUR_FRIF_SUPPORT)
#define PDUR_FRIF_SUPPORT    (0)
#endif /* PDUR_FRIF_SUPPORT */

#if !defined(PDUR_FRNM_SUPPORT)
#define PDUR_FRNM_SUPPORT    (0)
#endif /* PDUR_FRNM_SUPPORT */

#if !defined(PDUR_FRTP_SUPPORT)
#define PDUR_FRTP_SUPPORT    (0)
#endif /* PDUR_FRTP_SUPPORT */

#if !defined(PDUR_LINIF_SUPPORT)
#define PDUR_LINIF_SUPPORT    (0)
#endif /* PDUR_LINIF_SUPPORT */

#if !defined(PDUR_LINTP_SUPPORT)
#define PDUR_LINTP_SUPPORT    (0)
#endif /* PDUR_LINTP_SUPPORT */

#if !defined(PDUR_SOADIF_SUPPORT)
#define PDUR_SOADIF_SUPPORT    (0)
#endif /* PDUR_SOADIF_SUPPORT */

#if !defined(PDUR_J1939TP_SUPPORT)
#define PDUR_J1939TP_SUPPORT    (0)
#endif /* PDUR_J1939TP_SUPPORT */

#if !defined(PDUR_SOADTP_SUPPORT)
#define PDUR_SOADTP_SUPPORT    (0)
#endif /* PDUR_SOADTP_SUPPORT */

#if !defined(PDUR_DOIP_SUPPORT)
#define PDUR_DOIP_SUPPORT    (0)
#endif /* PDUR_DOIP_SUPPORT */

#if !defined(PDUR_COM_SUPPORT)
#define PDUR_COM_SUPPORT    (1)
#endif /* PDUR_COM_SUPPORT */

#if !defined(PDUR_IPDUM_SUPPORT)
#define PDUR_IPDUM_SUPPORT    (0)
#endif /* PDUR_IPDUM_SUPPORT */

#if !defined(PDUR_DCM_SUPPORT)
#define PDUR_DCM_SUPPORT    (1)
#endif /* PDUR_DCM_SUPPORT */

#if !defined(PDUR_DLT_SUPPORT)
#define PDUR_DLT_SUPPORT    (0)
#endif /* PDUR_DLT_SUPPORT */


/*Macro used for getting the size of Cdd config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_CddCfg     0

/*Macro used for getting the size of LoTp Rx config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoTpRxCfg  1

/*Macro used for getting the size of LoTp Tx config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoTpTxCfg  1

/*Macro used for getting the size of LoIf Rx with Direct data provision config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoIfRxDCfg  1

/*Macro used for getting the size of LoIf Tx with Direct data provision config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoIfTxDCfg  1

/*Macro used for getting the size of LoIf Rx with Trigger Transmit data provision config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoIfRxTTCfg  0

/*Macro used for getting the size of LoIf Tx with Trigger Transmit data provision config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_LoIfTxTTCfg  0

/*Macro used for getting the size of LoIf Tx with Trigger Transmit data provision config, this will be use in the reference configuration unit testing only*/
#define TableSize_PduR_UpTpCfg      1


#if !defined(PDUR_MIN_ROUTING_PREBUILD_CANIF)
#define PDUR_MIN_ROUTING_PREBUILD_CANIF    (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANIF */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_CANTP)
#define PDUR_MIN_ROUTING_PREBUILD_CANTP    (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_FRIF)
#define PDUR_MIN_ROUTING_PREBUILD_FRIF     (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_FRIF */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_FRTP)
#define PDUR_MIN_ROUTING_PREBUILD_FRTP     (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_FRTP */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_LINIF)
#define PDUR_MIN_ROUTING_PREBUILD_LINIF    (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_LINIF */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_LINTP)
#define PDUR_MIN_ROUTING_PREBUILD_LINTP    (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_LINTP */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_COM)
#define PDUR_MIN_ROUTING_PREBUILD_COM      (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_COM */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_DCM)
#define PDUR_MIN_ROUTING_PREBUILD_DCM      (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_DCM */

#if !defined(PDUR_MIN_ROUTING_PREBUILD_DLT)
#define PDUR_MIN_ROUTING_PREBUILD_DLT      (0)
#endif /* PDUR_MIN_ROUTING_PREBUILD_DLT */

/* These Modules are not supported for Minimum Routing & hence defined as Zero */




#if !defined(PDUR_MIN_ROUTING_LINKTIME_CANIF)
#define PDUR_MIN_ROUTING_LINKTIME_CANIF     (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_CANIF */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_CANTP)
#define PDUR_MIN_ROUTING_LINKTIME_CANTP     (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_CANTP */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_FRIF)
#define PDUR_MIN_ROUTING_LINKTIME_FRIF      (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_FRIF */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_FRTP)
#define PDUR_MIN_ROUTING_LINKTIME_FRTP      (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_FRTP */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_LINIF)
#define PDUR_MIN_ROUTING_LINKTIME_LINIF     (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_LINIF */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_LINTP)
#define PDUR_MIN_ROUTING_LINKTIME_LINTP     (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_LINTP */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_COM)
#define PDUR_MIN_ROUTING_LINKTIME_COM       (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_COM */

#if !defined(PDUR_MIN_ROUTING_LINKTIME_DCM)
#define PDUR_MIN_ROUTING_LINKTIME_DCM       (0)
#endif /* PDUR_MIN_ROUTING_LINKTIME_DCM */





#if !defined(PDUR_DISABLE_MULTICAST_SUPPORT)
#define PDUR_DISABLE_MULTICAST_SUPPORT    (1) /* used internally to disable */
#endif /* PDUR_DISABLE_MULTICAST_SUPPORT */


#if !defined(PDUR_MULTICAST_TO_IF_SUPPORT)
#define PDUR_MULTICAST_TO_IF_SUPPORT    (0) /* Disabled as there are no Multicast routes to IF Modules */
#endif /* PDUR_MULTICAST_TO_IF_SUPPORT */


#if !defined(PDUR_MULTICAST_TO_TP_SUPPORT)
#define PDUR_MULTICAST_TO_TP_SUPPORT    (0) /* Disabled as there are no Multicast routes to TP Modules */
#endif /* PDUR_MULTICAST_TO_TP_SUPPORT */


#if !defined(PDUR_MULTICAST_FROM_TP_SUPPORT)
#define PDUR_MULTICAST_FROM_TP_SUPPORT    (0) /* Disabled as there are no Multicast routes from TP Modules */
#endif /* PDUR_MULTICAST_FROM_TP_SUPPORT */

#if !defined(PDUR_PBCONFIG_TYPE)
#define PDUR_PBCONFIG_TYPE (1)
#endif


#endif /* PDUR_CFG_H */


