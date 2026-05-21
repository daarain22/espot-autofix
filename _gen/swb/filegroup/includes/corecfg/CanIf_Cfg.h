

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
 * $Generator__: CanIf / AR40.18.0.3                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.0.2.1                ECU Parameter Definition Version
 *

 </VersionHead>*/



#ifndef  CANIF_CFG_H
#define  CANIF_CFG_H
/**************************************************************************/
/*                            Include Section                             */
/**************************************************************************/


/*
 **************************************************************************
 * Defines
 **************************************************************************
 */

/**************************************************************************/
/* Description :  Enables or disables the development error detection &   */
/*                notification mechanism                                  */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_DEV_ERROR_DETECT                     STD_ON
/**************************************************************************/
/* Description :  Enables or disables BaudRateChange in the CanDriver     */
/*                                                                         */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define CANIF_PUBLIC_CHANGE_BAUDRATE_SUPPORT             STD_OFF

/**************************************************************************/

/* Description :  Enables or disables CanIf_SetBaudrate API               */
/*                                                                        */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define CANIF_PUBLIC_SET_BAUDRATE_SUPPORT             STD_OFF

/**************************************************************************/

/* Description :  Enables or disables the API CanIf_CancelTransmit()     */
/*                                                                         */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define CANIF_PUBLIC_CANCEL_TRANSMIT_SUPPORT        STD_OFF

/**************************************************************************/
/* Description :  Enables or disables Rx indication for busoff recovery   */
/*                                                                        */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define CANIF_PUBLIC_BUSOFF_RECOVERY_FROM_RXINDICATION        STD_ON

/*******************************************************************************************************/
/* Description :  Enables or disables the API CanIf_DirectHw_Write() &  CanIf_Get_DirectHw_Info() */
/*                                                                        */
/* Range       :  STD_ON/STD_OFF                                          */
/*******************************************************************************************************/
#define CANIF_DIRECT_HW_WRITE               STD_OFF









/***************************************************************************/
/* Description :  Enables/disables API for reading received L-PDU data    */
/* Range       : STD_OFFD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_READRXPDU_DATA_API                 STD_OFF

/**************************************************************************/
/* Description :  Enables/disables API for reading the notification status*/
/*                of transmit and receive L-PDU                           */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_READRXPDU_NOTIFY_STATUS_API         STD_OFF

/**************************************************************************/
/* Description :  Enables/disables API for reading the notification status*/
/*                of transmit and receive L-PDU                           */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_READTXPDU_NOTIFY_STATUS_API         STD_OFF

/***************************************************************************/
/* Description :  Enables / Disables the APIs CanIf_ReadTxmsgId() and      */
/*                CanIf_ReadRxmsgId() for reading configured CanId for     */
/*                configured hardware object (HOH).                        */
/* Range       :  STD_ON/STD_OFF                                           */
/**************************************************************************/
#define CANIF_READMSGID_API                STD_OFF

/***************************************************************************/
/* Description :  Enables / Disables the call back for reading received    */
/*                CanId for configured hardware object (HOH).              */
/* Range       :  STD_ON/STD_OFF                                           */
/**************************************************************************/
#define CANIF_READBUFFERID                STD_OFF

/**************************************************************************/

/* Description :  Configure Error Passive support                         */
/* Range STD_OFF   :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_ERROR_PASSIVE_SUPPORT             STD_OFF
 



/**************************************************************************/
/* Description :  Configure Wakeup support                                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_WAKEUP_SUPPORT                    STD_OFF

/**************************************************************************/
/* Description :  Configure Controller Wakeup support                                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_CTRL_WAKEUP_SUPPORT                    STD_OFF


/**************************************************************************/
/* Description :  Configure  Transceiver Wakeup support                                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_TRCV_WAKEUP_SUPPORT                    STD_OFF



/**************************************************************************/
/* Description :  Configure Wakeup support                                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_TRCV_DRV_CFG                          STD_ON


/**************************************************************************/
/* Description :  Configure Wakeup Validation                                 */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API     STD_OFF



/**************************************************************************/
/* Description :  Configure Wakeup Validation                                 */
/* Range       :  0....Num of transceivers                                                  */
/**************************************************************************/
#define CANIF_NUM_TRANSCEIVERS                         2



/**************************************************************************/
/* Description :  Enables/disables API for reading the version information*/
/*           .     about the CAN interface                                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_VERSION_INFO_API                     STD_ON

/**************************************************************************/

/* Description :  Enables/disables usage of dynamic IDs                   */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_DYNAMIC_ID                         STD_OFF

/**************************************************************************/
/* Description :  Enables/disables API for reconfiguration of the CAN     */
/*                Identifier for each transmit L-PDU                      */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_SETDYNAMICTXID_API                 STD_OFF

/**************************************************************************/
/* Description :  Enables/disables use of transmit buffers                */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/

#define CANIF_TRANSMIT_BUFFER                     STD_ON






/**************************************************************************/

/* Description :  Enables/disables use of receive buffers                 */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_RECEIVE_BUFFER                      STD_OFF


/**************************************************************************/
/* Description :  Enables/disables Cancel Tx Confirmation feature in CanIf        */
/* Range       :  STD_ON/STD_OFF                                                  */
/**************************************************************************/
#define CANIF_TRANSMIT_CANCELLATION                STD_OFF



/**************************************************************************/
/* Description :  Selects whether the DLC check is supported              */
/* Range       :  STD_ON/STD_STD_OFF                                                  */
/**************************************************************************/
#define CANIF_DLC_CHECK                         STD_ON




/**************************************************************************/
/* Description :  Total Number of Dynamic CanTxPduIds to be handled       */
/* Range       :  1..Max Number of defined CanTxPduIds                      */
/**************************************************************************/
#define CANIF_NUM_DYNAMIC_CANTXPDUIDS_0             0

/**************************************************************************/
/* Description :  Total Number of CanTxPduIds to be handled               */
/* Range       :  1..Max Number of defined CanTxPduIds                      */
/**************************************************************************/

#define CANIF_NUM_CANRXPDUIDS_0                     38

/**************************************************************************/
/* Description :  Total Number of CanTxPduIds to be handled               */
/* Range       :  1..Max Number of defined CanTxPduIds                      */
/**************************************************************************/

#define CANIF_NUM_CANTXPDUIDS_0                     25


/**************************************************************************/
/* Description :  Define Number of transmit buffers.                      */
/*                The L-PDU buffers shall store DLC and max of 8bytes     */
/*                of data.                                                */
/* Range       :  0..Max Number of Tx buffers                             */
/**************************************************************************/
#define CANIF_NUM_TXBUFFERS_0                     5

/**************************************************************************/
/* Description :  Gives the Number of BASIC CAN HTHs.                      */
/* Range       :  0..Max Number of BASIC CAN HTHs                            */
/**************************************************************************/
#define CANIF_NUM_BASIC_HTH_0                     3

/******************** Parameters Newly Introduced *************************/



/* Total number of Controllers present in one or more drivers */


#define CANIF_NUM_CONTROLLERS_0                   2




/* Configuration for the Tx and Rx buffer size */





    
    
    
    
    





















#define CANIF_TXBUFFER_SIZE_0                     45


#define CANIF_RXBUFFER_SIZE_0                     0




/* Configuration for retransmission of PDU */
#define CANIF_MAX_RETRY_TIMES                     1






/**************************************************************************/
/* Description :  Number of served CAN hardware units                     */
/* Range       :  1..Max Number of underlying supportted CAN HW units     */
/**************************************************************************/
#define CANIF_NUM_CAN_DRIVERS                   1

/* Configuration for use of extended CAN identifiers */
#define CANIF_EXTENDED_ID                         STD_OFF


/* Configuration for use of extended CAN identifiers */
#define CANIF_FD_SUPPORT                       STD_OFF



/* Instance ID */

#define CANIF_INSTANCE_ID                         1







/* Configure CanIf Lite */
#define CANIF_LITE_CONFIGURATION                STD_OFF




/* Configure transmission of CANTP/USER Pdus when the Tx Pdu mode is OFFLINE */
#define CANIF_USER_TP_TX_OFFLINE_MODE            STD_ON


/* Configuration for enabling/disabling the API CanIf_GetTxConfirmationState() */
#define CANIF_PUBLIC_TXCONFIRM_SUPPORT          STD_ON


/*PN support*/
#define CANIF_PUBLIC_PN_SUPPORT            STD_OFF



/* CanIf variant info */
#define CANIF_VARIANT_INFO                1



/*Number of config sets (CanIfInitcfgs) configured in CanIf*/
#define CANIF_TOTAL_CFG_SETS                1


/*Total number of Tx-Pdus configured in CanIf*/
#define CANIF_TOTAL_TXPDUS                     25


/*Total number of Rx-Pdus configured in CanIf*/
#define CANIF_TOTAL_RXPDUS                     38


/*Number of entries in CanIf_TxPduId_CustId_LUT[][]*/
#define CANIF_NUM_CUSTID_ENTRIES            25


/* Configure support of filtering of CanNm transmit CanIds during reception */
#define CANIF_CANNM_TXID_FILTER                 STD_OFF



/* Enable/Disable CanNm Support */
#define CANIF_CANNM_ENABLED                     STD_OFF



/* Enable/Disable CanTp Support */
#define CANIF_CANTP_ENABLED                     STD_ON




/* Enable/Disable PduR Support */
#define CANIF_PDUR_ENABLED                     STD_ON




/* Enable/Disable CDD Support */
#define CANIF_CDD_RX_ENABLED                    STD_OFF



/* Enable/Disable USER Support */
#define CANIF_USER_RX_ENABLED                    STD_OFF




/* Enable/Disable USER or CDD Support */
#define CANIF_USER_CDD_TX_ENABLED                STD_OFF



/* Enable/Disable XCP Support */
#define CANIF_XCP_ENABLED                       STD_ON


/* Enable/Disable XCP Support */
#define CANIF_J1939TP_ENABLED                       STD_OFF




/*Wakeup Validation by NM-Pdu*/
#define CANIF_PUBLIC_WAKEUP_CHECK_VALID_BY_NM         STD_OFF



/* Configure support of BASIC CAN Reception */
#define CANIF_BASIC_CAN_SUPPORT                   STD_OFF

/* Configure support of CanId List for reception */
#define CANIF_BASIC_CAN_SUPPORT_LIST            STD_OFF

/* Macro generated via scripts when multiple Ranges of CanIds are configured under a HRH */
#define CANIF_RXPDU_CANID_RANGE                    STD_OFF



/* Calibration Enabled/Disabled */

#define CANIF_CALIBRATION                STD_ON





/* Configure the number of HRH handles */
#define CANIF_NUM_HRH_HANDLES_0                   38


/* Configure total number of CanIds to be received in the list */
#define CANIF_NUM_LIST_CANID_0                 0





/* Definition of Rx Receive Handles (HRH) for CanIfInitCfg_0*/


#define CanIfConf_CanIfHrhCfg_NMH_Rx_frames       0
#define CanIfConf_CanIfHrhCfg_OBD_ON_CAN_Rx_0x7DF       31
#define CanIfConf_CanIfHrhCfg_OBD_ON_CAN_Rx_0x7E0       32
#define CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x6F1       33
#define CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x6F4       34
#define CanIfConf_CanIfHrhCfg_UDS_ON_CAN_Rx_0x441       35
#define CanIfConf_CanIfHrhCfg_XcpRx_Cmd_APPL       36
#define CanIfConf_CanIfHrhCfg_XcpRx_Cmd_PT       37
#define CanIfConf_CanIfHrhCfg_CanHwObject_ESP_05_RX_0       1
#define CanIfConf_CanIfHrhCfg_CanHwObject_LWI_01_RX_1       2
#define CanIfConf_CanIfHrhCfg_CanHwObject_EPB_01_RX_2       3
#define CanIfConf_CanIfHrhCfg_CanHwObject_SCU_01_RX_3       4
#define CanIfConf_CanIfHrhCfg_CanHwObject_STH_01_RX_4       5
#define CanIfConf_CanIfHrhCfg_CanHwObject_Airbag_02_RX_5       6
#define CanIfConf_CanIfHrhCfg_CanHwObject_Klemmen_Status_01_RX_6       7
#define CanIfConf_CanIfHrhCfg_CanHwObject_Gateway_05_RX_7       8
#define CanIfConf_CanIfHrhCfg_CanHwObject_Einheiten_01_RX_8       9
#define CanIfConf_CanIfHrhCfg_CanHwObject_Gateway_11_RX_9       10
#define CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_04_RX_10       11
#define CanIfConf_CanIfHrhCfg_CanHwObject_Airbag_01_RX_11       12
#define CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_02_RX_12       13
#define CanIfConf_CanIfHrhCfg_CanHwObject_LS_01_RX_13       14
#define CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_01_RX_14       15
#define CanIfConf_CanIfHrhCfg_CanHwObject_ACC_01_RX_15       16
#define CanIfConf_CanIfHrhCfg_CanHwObject_Klima_01_RX_16       17
#define CanIfConf_CanIfHrhCfg_CanHwObject_Licht_hinten_01_RX_17       18
#define CanIfConf_CanIfHrhCfg_CanHwObject_Kessy_02_RX_18       19
#define CanIfConf_CanIfHrhCfg_CanHwObject_BEM_01_RX_19       20
#define CanIfConf_CanIfHrhCfg_CanHwObject_Kombi_01_RX_20       21
#define CanIfConf_CanIfHrhCfg_CanHwObject_Kombi_02_RX_21       22
#define CanIfConf_CanIfHrhCfg_CanHwObject_Diagnose_01_RX_22       23
#define CanIfConf_CanIfHrhCfg_CanHwObject_Getriebe_03_RX_23       24
#define CanIfConf_CanIfHrhCfg_CanHwObject_ESP_02_RX_24       25
#define CanIfConf_CanIfHrhCfg_CanHwObject_Anhaenger_01_RX_25       26
#define CanIfConf_CanIfHrhCfg_CanHwObject_ESP_03_RX_26       27
#define CanIfConf_CanIfHrhCfg_CanHwObject_OBD_Tankgeber_01_RX_27       28
#define CanIfConf_CanIfHrhCfg_CanHwObject_ESP_01_RX_28       29
#define CanIfConf_CanIfHrhCfg_CanHwObject_Charisma_01_RX_29       30






/* Definition of TxPduIds for CanIfInitCfg_0*/

#define CanIfConf_CanIfTxPduCfg_NMH_Motor        0
#define CanIfConf_CanIfTxPduCfg_OBD_ON_CAN_Tx_0x7E8        1
#define CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x7E8        2
#define CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF4        3
#define CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_Tx_0x612_ExtdAdr_0xF1        4
#define CanIfConf_CanIfTxPduCfg_UDS_ON_CAN_RDPI_Tx_0x7E8        5
#define CanIfConf_CanIfTxPduCfg_XcpTx_Var_APPL        6
#define CanIfConf_CanIfTxPduCfg_XcpTx_Var_PT        7
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_Code_01_TX        8
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_08_TX        9
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_04_TX        10
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_05_TX        11
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WIV_01_TX        12
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_01_TX        13
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_07_TX        14
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_03_TX        15
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_03_TX        16
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_04_TX        17
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_09_TX        18
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_06_TX        19
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_Motor_02_TX        20
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_WBA_01_TX        21
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_OBD_01_TX        22
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_02_TX        23
#define CanIfConf_CanIfTxPduCfg_CanIfTxPduCfg_TSK_01_TX        24







/* Definition of RxPduIds for CanIfInitCfg_0*/

#define CanIfConf_CanIfRxPduCfg_NMH_Rx_frames        0
#define CanIfConf_CanIfRxPduCfg_OBD_ON_CAN_Rx_0x7DF        1
#define CanIfConf_CanIfRxPduCfg_OBD_ON_CAN_Rx_0x7E0        2
#define CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x6F1        3
#define CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x6F4        4
#define CanIfConf_CanIfRxPduCfg_UDS_ON_CAN_Rx_0x441        5
#define CanIfConf_CanIfRxPduCfg_XcpRx_Cmd_APPL        6
#define CanIfConf_CanIfRxPduCfg_XcpRx_Cmd_PT        7
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_05_RX        8
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LWI_01_RX        9
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_EPB_01_RX        10
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_SCU_01_RX        11
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_STH_01_RX        12
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_02_RX        13
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klemmen_Status_01_RX        14
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_05_RX        15
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Einheiten_01_RX        16
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_11_RX        17
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_04_RX        18
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_01_RX        19
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_02_RX        20
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LS_01_RX        21
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_01_RX        22
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ACC_01_RX        23
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klima_01_RX        24
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Licht_hinten_01_RX        25
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kessy_02_RX        26
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_BEM_01_RX        27
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_01_RX        28
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_02_RX        29
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Diagnose_01_RX        30
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_03_RX        31
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_02_RX        32
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Anhaenger_01_RX        33
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_03_RX        34
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_OBD_Tankgeber_01_RX        35
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_01_RX        36
#define CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Charisma_01_RX        37







 

/* Include the Controller name */
typedef enum
{
    CANIF_CanIfCtrlCfg_PT_CAN = 0,
    CANIF_CanIfCtrlCfg_APPL_CAN = 1

}CanIf_ControllerName;






#define CANIF_TRCV_LUT \
/*Transceiver Id*/ \
0,\
1






#endif /* CANIF_CFG_H */
