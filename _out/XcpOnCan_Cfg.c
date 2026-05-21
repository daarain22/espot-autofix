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

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "XcpOnCan_Cfg.h"


/***************************************************************************************************
* Variables
***************************************************************************************************/
#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
/* Table for buffering CAN messages for transmission for every CAN transport layer */
Xcp_CanTxBuffer_t Xcp_CanTxBuffer[XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS];
#endif /* (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON) */

#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

const Xcp_CanCfgConst_t Xcp_CanCfgConst =
{
  /* ------------------------ TransportLayerCanConfig - Configuration table for CAN channels ----------------------------------------------------------------------------------------- */
  {
    {
       0u  /* Offset where this CAN transport layer starts in TxPduConfigTable table */
      ,1u  /* Number of elements of this CAN transport layer in TxPduConfigTable table */
#if (XCP_DEV_ERROR_DETECT == STD_ON)
      ,8u  /* MAX_CTO - Maximum length of command packet */
      ,8u  /* MAX_DTO - Maximum length of data packet */
#endif
    },
    {
       1u  /* Offset where this CAN transport layer starts in TxPduConfigTable table */
      ,1u  /* Number of elements of this CAN transport layer in TxPduConfigTable table */
#if (XCP_DEV_ERROR_DETECT == STD_ON)
      ,8u  /* MAX_CTO - Maximum length of command packet */
      ,8u  /* MAX_DTO - Maximum length of data packet */
#endif
    }
  },

  /* ------------------------ TxPduConfigTable - Configuration table for TxPdus ------------------------------------------------------------------------------------------------------ */
  {
    {
      6u,  /* Tx PduId */
      XCP_EVENT_CHANNEL_NOT_USED  /* Event Channel Number */
    },
    {
      7u,  /* Tx PduId */
      XCP_EVENT_CHANNEL_NOT_USED  /* Event Channel Number */
    }
  },

  /* ------------------------ RxPduId2TransportLayerId - Routing table where index is RxPduId and value is corresponding TransportLayerId used by RxIndication ----------------------- */
  {
    0u,  /* TranportLayerId */
    1u   /* TranportLayerId */
  },

  /* ------------------------ TxPduId2TransportLayerId - Routing table where index is TxPduId and value is corresponding TransportLayerId used by TxConfirmation --------------------- */
  {
    0u,  /* TranportLayerId */
    1u   /* TranportLayerId */
  }
};

#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

/***************************************************************************************************
* Functions
***************************************************************************************************/


