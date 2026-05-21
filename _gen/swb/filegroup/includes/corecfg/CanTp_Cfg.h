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


#ifndef _CANTP_CFG_H
#define _CANTP_CFG_H
    
#include "CanTp_Cfg_Timer.h"
    
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
    
#define CANTP_OSTIMER_USE      				TRUE

#define CANTP_TICKS2US_COUNTER 				MCU_RB_TIM0TICKS_TO_US
#define CANTP_COUNTERID        				0

#define CANTP_MAINFUNC_CYCLE   				2000uL
#define CANTP_VERSION_INFO_API 				FALSE

#define CANTP_TC 			   		     STD_OFF

#define CANTP_DEV_ERROR_DETECT 				STD_OFF

#define CANTP_CHANGEPARAMETERREQUEST	   	STD_OFF

#define CANTP_FC_HANDLING	   				CANTP_FC_ADAPTABLE

#define CANTP_TX_BURST_MODE                 CANTP_OFF

#define CANTP_TRANSMIT_FROMRXIND				CANTP_OFF

#define CANTP_CHANNELMODE 					CANTP_FULLDUPLEX

#define CANTP_ADDRFMT_STATIC_ENABLE	   		CANTP_OFF

#define CANTP_PADACT_STATIC_ENABLE	   		CANTP_OFF

#define CANTP_UNEXP_PDU_HANDLING			CANTP_IGNORE

#define CANTP_STRICT_BSCRTIMEOUT_CHECK          TRUE

#define CANTP_STRICTDLCCHECK				FALSE

#define CANTP_FC_ACTIVATION					CANTP_ON


#define CANTP_CONNCHAN_NUM     				4u

#define CANTP_RX_PDU_NUM       				5u

#define CANTP_TX_PDU_NUM       				5u

#define CANTP_RXCONN_NUM       				7u

#define CANTP_TXCONN_NUM       				5u

#define CANTP_CONN_NUM         				12u

#define CANTP_SHARED_FC         			STD_ON

#define CANTP_NUM_SHARED_FC					5

#define CANTP_CFG_CANFD_SUPPORTED           FALSE
#define CANTP_CFG_CANFD_MAX_TX_DL           8
#define CANTP_CFG_CANFD_MAX_RX_DL           8

#ifdef  CanTpConf_CanTpTxNSdu_OBD_ON_CAN_PduR2CanTp_Tx
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNSdu_OBD_ON_CAN_PduR2CanTp_Tx           0
#endif
#ifdef  CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF1
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF1           1
#endif
#ifdef  CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF4
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx_ExtdAdr_0xF4           2
#endif
#ifdef  CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNSdu_UDS_ON_CAN_PduR2CanTp_Tx           3
#endif
#ifdef  CanTpConf_CanTpTxNSdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNSdu_UDS_ON_CAN_RDPI_PduR2CanTp_Tx           4
#endif

#ifdef  CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7DF
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7DF           0
#endif
#ifdef  CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0           1
#endif
#ifdef  CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x441
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x441           2
#endif
#ifdef  CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F1
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F1           3
#endif
#ifdef  CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F4
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F4           4
#endif

#ifdef	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF1
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF1         1
#endif
#ifdef	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF4
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF4         2
#endif
#ifdef	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x7E8
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxFcNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x7E8         3
#endif

#ifdef	CanTpConf_CanTpTxNPdu_OBD_ON_CAN_CanTp2CanIf_Tx_0x7E8
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNPdu_OBD_ON_CAN_CanTp2CanIf_Tx_0x7E8             0
#endif
#ifdef	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF1
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF1             1
#endif
#ifdef	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF4
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x612_ExtdAdr_0xF4             2
#endif
#ifdef	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x7E8
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_CanTp2CanIf_Tx_0x7E8             3
#endif
#ifdef	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_RDPI_CanTp2CanIf_Tx
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpTxNPdu_UDS_ON_CAN_RDPI_CanTp2CanIf_Tx             3
#endif

#ifdef  CanTpConf_CanTpRxFcNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxFcNPdu_OBD_ON_CAN_CanIf2CanTp_Rx_0x7E0           1
#endif
#ifdef  CanTpConf_CanTpRxFcNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F1
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxFcNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F1           3
#endif
#ifdef  CanTpConf_CanTpRxFcNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F4
#error  "The Symbolic Names are not unique. Please run GenerateID and Regenerate the configuration files in BCT"
#else
#define	CanTpConf_CanTpRxFcNPdu_UDS_ON_CAN_CanIf2CanTp_Rx_0x6F4           4
#endif

#endif /* _CANTP_CFG_H */

