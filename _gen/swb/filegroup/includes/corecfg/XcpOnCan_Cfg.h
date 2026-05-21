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
****************************************************************************************************
* This Configuration File is generated using versions (automatically filled in) as listed below.
*
* $Generator__: Xcp / AR40.18.0.0                 Module Package Version
* $Editor_____: ECU.WorX_2015.1.1             Tool Version
****************************************************************************************************
</VersionHead>*/

#ifndef  _XCPONCAN_CFG_H
#define  _XCPONCAN_CFG_H

/***************************************************************************************************
* Includes
***************************************************************************************************/


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/
/* Number of CAN channels */
#define XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS    2u

/* This is index offset for CAN TransportLayer for re-indexing Ids used by Protocol Layer global table, because in every Transport Layer Type indexes start from 0 */
#define XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET  0u

/* Number of RxPdu for CAN Transport Layers */
#define XCP_CAN_NUMBER_OF_RX_PDUS             2u

/* Number of TxPdu for CAN Transport Layers */
#define XCP_CAN_NUMBER_OF_TX_PDUS             2u

#define XCP_CAN_TX_PDU_LEN_MAX                8u                           /* Maximum length of Tx Pdus from different transport layers (for transmit buffer) */

/* Flag if more than one TxPdu configured in every CAN TL */
#define XCP_CAN_TL_ONLY_ONE_TX_PDU            STD_ON

#define XCP_CAN_FRAME_CONCATENATION           STD_OFF               /* Frame concatenation disabled */


/***************************************************************************************************
* Type definitions
***************************************************************************************************/
/* Structure for buffering CAN messages for transmission in XcpOnCan */
typedef struct
{
  PduIdType   CanIfTxPduId;                                             /* CanIfTxPduId to send data */
  PduInfoType XcpPacket;                                                /* Data packet to be sent */
  boolean     DataInBuffer_b;                                           /* Flag if data inside is ready to be sent */
  boolean     Locked_b;                                                 /* Flag if buffer is used - filled in */
  uint8       DataBuffer_au8[XCP_CAN_TX_PDU_LEN_MAX];                   /* Data buffer where the XcpPacket->DataPtr will be addressed */
}Xcp_CanTxBuffer_t;

/* Configuration structure for TxPdu for TransportLayer*/
typedef struct
{
  PduIdType         CanIfTxPduId;                                       /* CanIfTxPduId */
  uint16            EventChannelNr_u16;                                 /* Event Channel Number (valid only for FrameType=DAQ) */
}Xcp_CanPduCfgConst_t;

/* Configuration structure for CAN channels */
typedef struct
{
  uint8 TxPduCfgOffset_u8;                                              /* Offset where this CAN transport layer starts in TxPduConfigTable table */
  uint8 TxPduCfgCount_u8;                                               /* Number of elements of this CAN transport layer in TxPduConfigTable table */
#if (XCP_DEV_ERROR_DETECT == STD_ON)
  uint8   Max_Cto_u8;                                                   /* MAX_CTO - Maximum length of command packet */
  uint16  Max_Dto_u16;                                                  /* MAX_DTO - Maximum length of data packet */
#endif
}Xcp_CanTlCfgConst_t;

/* Configuration structure for CAN Transport Layer */
typedef struct
{
  Xcp_CanTlCfgConst_t   CanTlCfg[XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS];   /* Configuration table for CAN channels */
  Xcp_CanPduCfgConst_t  CanTxPduCfg[XCP_CAN_NUMBER_OF_TX_PDUS];         /* Configuration table for TxPdus */
  uint8                 RxPduId2TlId_u8[XCP_CAN_NUMBER_OF_RX_PDUS];     /* Routing table where index is RxPduId and value is corresponding TransportLayerId from global table */
  uint8                 TxPduId2TlId_u8[XCP_CAN_NUMBER_OF_TX_PDUS];     /* Routing table where index is TxPduId and value is corresponding TransportLayerId from global table  */
}Xcp_CanCfgConst_t;


/***************************************************************************************************
* Variables
***************************************************************************************************/
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

/* Main CAN Transport Layer configuration structure */
extern const Xcp_CanCfgConst_t Xcp_CanCfgConst;

#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
/* Table for buffering CAN messages for transmission for every CAN transport layer */
extern Xcp_CanTxBuffer_t Xcp_CanTxBuffer[XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS];
#endif /* (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON) */

#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

/***************************************************************************************************
* Function prototypes
***************************************************************************************************/


#endif   /* #ifndef _XCPONCAN_CFG_H */

