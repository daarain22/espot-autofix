/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Xcp$
* $Class_____:C$
* $Name______:Xcp_Transmit$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Functions
***************************************************************************************************/
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/* Function Prototypes */
static Std_ReturnType Xcp_Transmit(const PduInfoType* XcpPacketPtr, uint8 protLayerId, Xcp_PduIdType XcpTxPduId);
static void Xcp_SendResTxConf(uint8 protLayerId);
static void Xcp_SendEvTxConf(uint8 protLayerId);
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
static void Xcp_SendDaqTxConf(Xcp_DaqList_t* DaqListPtr, uint8 protLayerId);
static Std_ReturnType Xcp_DaqQueFindNextOdtToSend(Xcp_DaqList_t** DaqListPtr, uint8 protLayerId);
#endif

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


/* Functions */
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function calls the transmit function of the connected transport layer
\param in     : XcpPacketPtr - pointer to packet data and length, which is meant to transmit
\param in     : protLayerId  - protocol layer id
\param in     : XcpEventChannelNumber  - eventchannel number (needed by CAN to determine PDU ID)
\return         E_OK: transmit successful
***************************************************************************************************/
static Std_ReturnType Xcp_Transmit(const PduInfoType* XcpPacketPtr, uint8 protLayerId, Xcp_PduIdType XcpTxPduId)
{
  /* Local variables */
  Std_ReturnType Status; /* status of the process */
  uint8 tl_id; /* transport layer ID */

  /* get the connected transport layer */
  tl_id = XCP_ACTIVE_TL_ID(protLayerId);

  XCP_DET_REPORT_ERROR_RET((tl_id >= XCP_TL_IDS), XCP_TRANSMIT_SID, XCP_E_INVALID_TRANSPORT_LAYER_ID, E_NOT_OK);

  /* call Transmit Function according to active transport layer id */
  Status = Xcp_PlCfgConst.TlCfg[tl_id].TLTransmit_pfct(XcpPacketPtr, tl_id, XcpTxPduId);
  if (Status == E_OK)
  {
    /* Transmit OK, nothing else to do */
    XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_TransmitOkCtr);
  }
  else
  {
    /* Transmit not successful, do not expect a tx_confirmation.
       txPending is set to TRUE by caller of this function (optional).
       Wait4TxConfCtr is set to 0 by caller of this function (required). */
    XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_TransmitNotOkCtr);
  }
  return(Status);
}


/**
****************************************************************************************************
This function sends a response out of a tx confirmation.\n
It runs in TxConfirmation --> interrupt context. It cannot be interrupted by another TxConfirmation
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
static void Xcp_SendResTxConf(uint8 protLayerId)
{
  /* Local variables */
  PduInfoType XcpPacket;

  /* Prepare XcpPacket for transmission */
  SchM_Enter_Xcp_SendingShort();
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendResTxConfCtr);

  XcpPacket.SduDataPtr = XCP_RES_BUFFER_PTR(protLayerId);
  XcpPacket.SduLength  = (PduLengthType) XCP_RES_BUFFER_LENGTH(protLayerId);
  SchM_Exit_Xcp_SendingShort();

  /* Call transmission request */
  if (Xcp_Transmit(&XcpPacket, protLayerId, XCP_PDU_ID_UNKNOWN) == E_OK)
  {
    /* transmit successful */
    XCP_RES_BUFFER_LENGTH(protLayerId) = 0;
  }
  else
  {
    /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
    Xcp_Cleared[protLayerId].TxPending_b = TRUE;
    SchM_Enter_Xcp_SendingShort();
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
    SchM_Exit_Xcp_SendingShort();
  }
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function sends a response which is called by the protocol layer
\param in     : XcpPacketCtoPtr  - command transfer object packet pointer
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_SendRes(uint8 protLayerId)
{
  /* Local variables */
  PduInfoType XcpPacket;

  /* Long spin lock including complete transmit */
  SchM_Enter_Xcp_SendingLong();

  SchM_Enter_Xcp_SendingShort();
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendResCtr);

  /* Can XcpPacket be transmitted now? */
  if (Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 == 0)
  {
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = XCP_WAIT4TXCONFCTR;
    SchM_Exit_Xcp_SendingShort();

    /* Prepare XcpPacket for transmission */
    XcpPacket.SduDataPtr = XCP_RES_BUFFER_PTR(protLayerId);
    XcpPacket.SduLength  = (PduLengthType) XCP_RES_BUFFER_LENGTH(protLayerId);

    /* empty the buffer, so it will not be transmitted again */
    XCP_RES_BUFFER_LENGTH(protLayerId) = 0;

    /* Call transmission request */
    if (Xcp_Transmit(&XcpPacket, protLayerId, XCP_PDU_ID_UNKNOWN) == E_OK)
    {
      /* transmit successful */
    }
    else
    {
      /* transmit not successful */
      XCP_RES_BUFFER_LENGTH(protLayerId) = XcpPacket.SduLength;

      /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
      Xcp_Cleared[protLayerId].TxPending_b = TRUE;
      SchM_Enter_Xcp_SendingShort();
      Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
      SchM_Exit_Xcp_SendingShort();
    }
  }
  else
  {
    SchM_Exit_Xcp_SendingShort();
    /* Wait4TxConfCtr != 0, XcpPacket is transmitted in one of next Xcp_TxConfirmation */
  }
  /* Long spin lock including complete transmit */
  SchM_Exit_Xcp_SendingLong();
}


/**
****************************************************************************************************
Function sends error response which is called by the protocol layer
\param in     : ErrorCode    - error response to send
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_SendErrRes(Xcp_ErrorCode ErrorCode, uint8 protLayerId)
{
  /* length of error response */
  XCP_RES_BUFFER_LENGTH(protLayerId) = 2;
  /* Error Pid */
  XCP_RES_BUFFER_PTR(protLayerId)[0] = XCP_PACKET_ID_ERR;
  /* Error Code */
  XCP_RES_BUFFER_PTR(protLayerId)[1] = (uint8)ErrorCode;
  /* Store data in Queue and transmit if possible */
  Xcp_SendRes(protLayerId);
}


/**
****************************************************************************************************
Function sends positive response which is called by the protocol layer
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_SendPosRes(uint8 protLayerId)
{
  /* length of error response */
  XCP_RES_BUFFER_LENGTH(protLayerId) = 1;
  /* Response Pid */
  XCP_RES_BUFFER_PTR(protLayerId)[0] = XCP_PACKET_ID_RES;
  /* Store data in Queue and transmit if possible */
  Xcp_SendRes(protLayerId);
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function sends an event out of a tx confirmation. \n
It runs in TxConfirmation --> interrupt context. It cannot be interrupted by another TxConfirmation
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
static void Xcp_SendEvTxConf(uint8 protLayerId)
{
  /* Local variables */
  PduInfoType XcpPacket;

  /* Prepare XcpPacket for transmission */
  SchM_Enter_Xcp_SendingShort();
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendEvTxConfCtr);

  XcpPacket.SduDataPtr = XCP_EV_BUFFER_PTR(protLayerId);
  XcpPacket.SduLength  = (PduLengthType) XCP_EV_BUFFER_LENGTH(protLayerId);
  SchM_Exit_Xcp_SendingShort();

  /* Call transmission request */
  if (Xcp_Transmit(&XcpPacket, protLayerId, XCP_PDU_ID_UNKNOWN) == E_OK)
  {
    /* transmit successful */
    XCP_EV_BUFFER_LENGTH(protLayerId) = 0;
  }
  else
  {
    /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
    Xcp_Cleared[protLayerId].TxPending_b = TRUE;
    SchM_Enter_Xcp_SendingShort();
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
    SchM_Exit_Xcp_SendingShort();
  }
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function sends out an event
\param in     : XcpPacketCtoPtr - pointer to event data and length
\param in     : protLayerId     - protocol layer id
\return         none
***************************************************************************************************/
/* MR12 RULE 8.13 VIOLATION: XcpPacketCtoPtr cannot be const as the data is modified in Xcp_MemCopy8 */
void Xcp_SendEv(Xcp_Cto8_t* XcpPacketCtoPtr, uint8 protLayerId)
{
  /* Local variables */
  PduInfoType XcpPacket;

  /* Long spin lock including complete transmit */
  SchM_Enter_Xcp_SendingLong();

  SchM_Enter_Xcp_SendingShort();
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendEvCtr);

  /* copy event data to global buffer */
  XCP_EV_BUFFER_LENGTH(protLayerId) = XcpPacketCtoPtr->Length_u32;
  Xcp_MemCopy8(XCP_EV_BUFFER_PTR(protLayerId), XcpPacketCtoPtr->Buffer_au8, XcpPacketCtoPtr->Length_u32);

  /* Can XcpPacket be transmitted now? */
  if (Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 == 0)
  {
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = XCP_WAIT4TXCONFCTR;
    XCP_EV_BUFFER_LENGTH(protLayerId) = 0;
    SchM_Exit_Xcp_SendingShort();

    /* Prepare XcpPacket for transmission */
    XcpPacket.SduDataPtr = XCP_EV_BUFFER_PTR(protLayerId);
    XcpPacket.SduLength  = (PduLengthType) XcpPacketCtoPtr->Length_u32;

    /* Call transmission request */
    if (Xcp_Transmit(&XcpPacket, protLayerId, XCP_PDU_ID_UNKNOWN) == E_OK)
    {
      /* transmit successful */
    }
    else
    {
      /* transmit not successful */
      SchM_Enter_Xcp_SendingShort();
      /* check if buffer is still free */
      if (XCP_EV_BUFFER_LENGTH(protLayerId) == 0u)
      {
        XCP_EV_BUFFER_LENGTH(protLayerId) = XcpPacketCtoPtr->Length_u32;
      }
      /* else: other event packet is in buffer, do nothing */

      /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
      Xcp_Cleared[protLayerId].TxPending_b = TRUE;
      Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
      SchM_Exit_Xcp_SendingShort();
    }
  }
  else
  {
    SchM_Exit_Xcp_SendingShort();
    /* Wait4TxConfCtr != 0, XcpPacket is transmitted in one of next Xcp_TxConfirmation */
  }
  /* Long spin lock including complete transmit */
  SchM_Exit_Xcp_SendingLong();
}

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"


#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function is called by the protocol layer to trigger sending. \n
It runs in TxConfirmation --> interrupt context. It cannot be interrupted by another TxConfirmation
\param in     : DaqListPtr   - pointer to the daq list
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
static void Xcp_SendDaqTxConf(Xcp_DaqList_t* DaqListPtr, uint8 protLayerId)
{
  /* Local variables */
  uint16      ReadPos;
  PduInfoType XcpPacket;
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendDaqTxConfCtr);

  /* fetch read position from daq */
  ReadPos = DaqListPtr->DaqListQuePos.ReadPos_u16;
  /* each read pos represents a specific ODT, thus DTOLen can be fetched there */
  XcpPacket.SduLength = (PduLengthType) XCP_ODT_LENGTH(DaqListPtr->DaqListQuePos.ReadNextOdt_u16, protLayerId);
  /* set data pointer to the queue */
  XcpPacket.SduDataPtr = &(DaqListPtr->DaqListQue_p[ReadPos * XCP_MAXDTO_4ALIGNED(protLayerId)]);
#if (XCP_DAQ_OVERLOAD_INDICATION_PID_ENABLED == STD_ON)
  if ( (Xcp_NoInit[protLayerId].DaqConfig.OverloadOccurred_b == TRUE)
    && (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].OverloadType_en == XCP_DAQ_OVERLOAD_INDICATION_PID) )
  {
    /* indicate overload by setting MSB of PID */
    XcpPacket.SduDataPtr[0] = (uint8) (XcpPacket.SduDataPtr[0] | XCP_OVERLOAD_INDICATION_PID_BIT);
    /* reset overload */
    Xcp_NoInit[protLayerId].DaqConfig.OverloadOccurred_b = FALSE;
  }
#endif
  /* Call transmission request */
  if (Xcp_Transmit(&XcpPacket, protLayerId, DaqListPtr->XcpTxPduId) == E_OK)
  {
    Xcp_QueReadNext(DaqListPtr);
  }
  else
  {
    /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
    Xcp_Cleared[protLayerId].TxPending_b = TRUE;
    SchM_Enter_Xcp_SendingShort();
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
    SchM_Exit_Xcp_SendingShort();
  }
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function sends daq packets for the protocol layer
\param in     : daqListNo_u16- absolute daq list number
\param in     : protLayerId  - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_SendDaq(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* Local variables */
  PduInfoType    XcpPacket;
  Xcp_DaqList_t* DaqListPtr;
  uint16         ReadPos;
  Std_ReturnType retval;

  DaqListPtr = &(XCP_DAQ(daqListNo_u16, protLayerId));
  /* Long spin lock including complete transmit */
  SchM_Enter_Xcp_SendingLong();

  SchM_Enter_Xcp_SendingShort();
  XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_SendDaqCtr);

  /* fetch read/write position from daq */
  ReadPos  = DaqListPtr->DaqListQuePos.ReadPos_u16;

  /* Queue could be already transmitted by TxConfirmation --> check if queue is still contains data and daq is still running */
  if (   (ReadPos != DaqListPtr->DaqListQuePos.WritePos_u16)
      && ( (DaqListPtr->Mode_u8 & XCP_DAQLISTMODE_RUNNING) == XCP_DAQLISTMODE_RUNNING )
     )
  {
    /* Can XcpPacket be transmitted now? */
    if (Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 == 0)
    {
      /* Queue contains data, transmission can be triggered */
      Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = XCP_WAIT4TXCONFCTR;
      Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 = daqListNo_u16;
#if (XCP_CAN_DIRECT_TRANSMIT == STD_OFF)
      SchM_Exit_Xcp_SendingShort();
#endif

      /* each read pos represents a specific ODT, thus DTOLen can be fetched there */
      XcpPacket.SduLength = (PduLengthType) ( XCP_ODT_LENGTH(DaqListPtr->DaqListQuePos.ReadNextOdt_u16, protLayerId) );
      /* set data pointer to the queue */
      XcpPacket.SduDataPtr = &(DaqListPtr->DaqListQue_p[ReadPos * XCP_MAXDTO_4ALIGNED(protLayerId)]);
#if (XCP_DAQ_OVERLOAD_INDICATION_PID_ENABLED == STD_ON)
      if ( (Xcp_NoInit[protLayerId].DaqConfig.OverloadOccurred_b == TRUE)
        && (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].OverloadType_en == XCP_DAQ_OVERLOAD_INDICATION_PID) )
      {
        /* indicate overload by setting MSB of PID */
        XcpPacket.SduDataPtr[0] = (uint8) (XcpPacket.SduDataPtr[0] | XCP_OVERLOAD_INDICATION_PID_BIT);
        Xcp_NoInit[protLayerId].DaqConfig.OverloadOccurred_b = FALSE;
      }
#endif
      /* update indexes for next data in que */
      /* !!! Be careful here: The sequence is intended.
       * The obvious order would be to first call Xcp_Transmit and then set the que one step further.
       * But in this case we cannot have a spin lock around the two actions (Xcp_Transmit is simply to long).
       * Hence we face the situation, that a higher prior action can interrupt the execution between sending the message and
       * incrementing the position in the Que. By this the Receive Interrupt gets triggered
       * before we increment the position in the Que and the same object gets send twice.
       * */
      Xcp_QueReadNext(DaqListPtr);
      /* transmit request */
      /* use stored  transport layer Information for faster transmission */
      retval = Xcp_Transmit(&XcpPacket, protLayerId, DaqListPtr->XcpTxPduId);
#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON)
      SchM_Exit_Xcp_SendingShort();
#endif

      if (retval != E_OK)
      {
        /* Transmit not successful */
        /* reset indexes to last data in que */
        Xcp_QueSetBack(DaqListPtr);
        /* transmit not successful, will be retriggered by Xcp_RetriggerTransmit */
        Xcp_Cleared[protLayerId].TxPending_b = TRUE;
        SchM_Enter_Xcp_SendingShort();
        Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
        SchM_Exit_Xcp_SendingShort();
      }
    }
    else
    /* Wait4TxConfCtr != 0, XcpPacket is transmitted in one of next Xcp_TxConfirmation */
    {
      uint16 DaqListSending_u16;
      DaqListSending_u16 = Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16;

      if (DaqListSending_u16 != XCP_DAQLIST_UNDEF)
      {
        /* check priority of sending DAQ */
        if (Xcp_NoInit[protLayerId].DaqConfig.DaqList_p[DaqListSending_u16].Priority_u8 < DaqListPtr->Priority_u8)
        {
          /* overwrite sending DAQ with this DAQ, so it will send out next */
          Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 = daqListNo_u16;
        }
      }
      else
      {
        /* set sending DAQ, so it will send out next */
        Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 = daqListNo_u16;
      }
      SchM_Exit_Xcp_SendingShort();
    }
  }
  else
  {
    /* Queue data already sent by TxConfirmation, transmit not necessary */
    SchM_Exit_Xcp_SendingShort();
  }
  /* Long spin lock including complete transmit */
  SchM_Exit_Xcp_SendingLong();
}

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function looks for daq lists in given protocol layer considering the priority. \n
If a daq list wants to send something, the pointer to daqlist pointer is changed to the found daq.
\param in,out : DaqListPtr  - pointer to daq list pointer
\param in     : protLayerId - protocol layer id
\return         E_OK: daq found, DaqListPtr is valid
***************************************************************************************************/
static Std_ReturnType Xcp_DaqQueFindNextOdtToSend(Xcp_DaqList_t** DaqListPtr, uint8 protLayerId)
{
  /* Local variables */
  Std_ReturnType Status;
  uint16_least i;
  Xcp_DaqList_t* daqListPtr_local;
  Xcp_DaqList_t* SendingDaqListPtr;
  uint16 daqlist_u16;

  /* Initial values */
  Status = E_NOT_OK;

  if ((XCP_SESSION_STATUS(protLayerId) & XCP_DAQ_RUNNING) == XCP_DAQ_RUNNING)
  {
    if (Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 != XCP_DAQLIST_UNDEF)
    {
      /* store pointer for fast access */
      SendingDaqListPtr = &(XCP_DAQ(Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16, protLayerId));

      /* check whether last queue has something to send */
      if (SendingDaqListPtr->DaqListQuePos.WritePos_u16 != SendingDaqListPtr->DaqListQuePos.ReadPos_u16)
      {
        /* continue sending previous daq */
        *DaqListPtr = SendingDaqListPtr;
        Status = E_OK;
      }
    }

    if (Status == E_NOT_OK)
    {
      /* reset active daq sending pointer */
      Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 = XCP_DAQLIST_UNDEF;
      /* Loop through all DAQs */
      for (i = 0; i < Xcp_NoInit[protLayerId].DaqConfig.DaqListSendingCnt_u16; i++)
      {
        daqlist_u16 = Xcp_NoInit[protLayerId].DaqConfig.PriorityList_p[i];
        daqListPtr_local = &(XCP_DAQ(daqlist_u16, protLayerId));

        if (daqListPtr_local->DaqListQuePos.WritePos_u16 != daqListPtr_local->DaqListQuePos.ReadPos_u16)
        {
          /* DaqPacket found to send */
          *DaqListPtr = daqListPtr_local;
          Xcp_NoInit[protLayerId].DaqConfig.DaqListSending_u16 = daqlist_u16;
          Status = E_OK;
          /* Break from for-loop of all DAQs */
          break;
        }
        else
        {
          /* No DaqPacket found */
        }
      }
    }
  }

  return Status;
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"

#endif


#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function retriggers a transmit by calling a pseudo tx confirmation, which looks for a packet to send.
\param in     : protLayerId - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_RetriggerTransmit(uint8 protLayerId)
{
  /* Check if transmit is pending without spin lock
     Reason: Save runtime for this not normal case */
  if (Xcp_Cleared[protLayerId].TxPending_b == TRUE)
  {
    /* Long spin lock in case short is not used */
    SchM_Enter_Xcp_SendingLong();
    SchM_Enter_Xcp_SendingShort();
    /* Check if transmit is transmission is possible and transmission pending */
    if ( (Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 == 0) && (Xcp_Cleared[protLayerId].TxPending_b == TRUE) )
    {
      Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = XCP_WAIT4TXCONFCTR;
      Xcp_Cleared[protLayerId].TxPending_b = FALSE;
      SchM_Exit_Xcp_SendingShort();
      /* Long spin lock in case short is not used */
      SchM_Exit_Xcp_SendingLong();

      /* generate a pseudo TxConfirmation to send out pending packets */
      /* TODO: TxConfirmation is here triggered from task level!!
       * -> Currently no problem as Xcp_RetriggerTransmit is not used */
      Xcp_TxConfirmation(XCP_ACTIVE_TL_ID(protLayerId));
    }
    else
    {
      SchM_Exit_Xcp_SendingShort();
      /* Long spin lock in case short is not used */
      SchM_Exit_Xcp_SendingLong();
    }
  }
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function is called by the different transport layers, when they receive the information, that
a packet is sent. This function looks for a new packet to send.
\param in     : XcpTransportLayerId - transport layer id
\return         none
***************************************************************************************************/
/* HIS METRIC LEVEL VIOLATION IN Xcp_TxConfirmation: Function contains very simple "else if" statements. HIS metric compliance would decrease readability and maintainability. */
/* HIS METRIC CALLS VIOLATION IN Xcp_TxConfirmation: Long and short SchM locks are still needed. It is planned combine the calls -> metric no longer violated */
void Xcp_TxConfirmation(uint8 XcpTransportLayerId)
{
  /* Local variables */
  uint8 protLayerId;
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  Xcp_DaqList_t* DaqListPtr;
#endif

  protLayerId = Xcp_GlobalNoInit.Tl2PlRef_au8[XcpTransportLayerId];

  /* abort, if a tx confirmation comes after disconnect is finished */
  if (protLayerId != XCP_INVALID_PROTLAYER_ID)
  {
    /* Long spin lock including complete transmit */
    SchM_Enter_Xcp_SendingLong();

    /* Check for XcpPackets under spin lock because new XcpPackets might be inserted during processing */
    SchM_Enter_Xcp_SendingShort();
    XCP_DEBUG_CTR_INC(Xcp_Cleared[protLayerId].Debug.Xcp_Debug_TxConfCtr);

    /* TxConfirmation is here, reset Wait4TxConfCtr to start value */
    Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = XCP_WAIT4TXCONFCTR;

    /* RES and ERR */
    if (XCP_RES_BUFFER_LENGTH(protLayerId) > 0u)
    {
      SchM_Exit_Xcp_SendingShort();
      Xcp_SendResTxConf(protLayerId);
    }

    /* EV and SERV */
    else if (XCP_EV_BUFFER_LENGTH(protLayerId) > 0u)
    {
      SchM_Exit_Xcp_SendingShort();
      Xcp_SendEvTxConf(protLayerId);
    }

#if(XCP_BLOCK_TRANSFER_UPLOAD == STD_ON)
    /* Block upload */
    else if (Xcp_Cleared[protLayerId].Mem.UploadRunning_b == TRUE)
    {
      SchM_Exit_Xcp_SendingShort();
      Xcp_BlockUpload(protLayerId);
      /* Wait4TxConfCtr != 0. Xcp_CmdUpload cannot trigger a new transmission,
         only ResBuffer is updated. Transmission must be triggered here */
      Xcp_SendResTxConf(protLayerId);
    }
#endif

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
    /* DAQ, function Xcp_DaqQueContainsOdt must run under spin lock */
    else if (Xcp_DaqQueFindNextOdtToSend(&DaqListPtr, protLayerId) == E_OK)
    {
  #if (XCP_CAN_DIRECT_TRANSMIT == STD_ON)
      Xcp_SendDaqTxConf(DaqListPtr, protLayerId);
      SchM_Exit_Xcp_SendingShort();
  #else
      SchM_Exit_Xcp_SendingShort();
      Xcp_SendDaqTxConf(DaqListPtr, protLayerId);
  #endif
    }
#endif

    else
    {
      /* nothing more to send, reset transmit counter
         Important: Must be set to 0 before disable spin lock.
         So other Xcp_SendXxx functions wait to check if they can transmit */
      Xcp_Cleared[protLayerId].Wait4TxConfCtr_u8 = 0;
      SchM_Exit_Xcp_SendingShort();
    }
    /* Long spin lock including complete transmit */
    SchM_Exit_Xcp_SendingLong();
  }
  else /* protLayerId != XCP_INVALID_PROTLAYER_ID */
  {
    /* Xcp_TxConfirmation after DISCONNECT - this is ok */
  }
}


#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     29.07.2015 BSH4KOR
*   CSCRM00785144	[XCP] XCPonFlexRay improvements
*   CSCRM00845976	[ComStd][FleXcp] Coding Guideline cleanup
*   CSCRM00882544	[XCP] Interface to HSM - Pending state not considered properly
*   CSCRM00883951	[XCP] Command: USER_CMD
*   CSCRM00894500	[XCP] compiler warnings shall be fixed
*   CSCRM00909142	[XCP] MISRA warnings shall be fixed
*   CSCRM00909836	[ComPtc-Xcp] Support of TCP for XCPonEth
*   CSCRM00909837	[ComPtc-Xcp] Support of TCP for XCPonEth - review task
*   CSCRM00935701	[ComStd][Xcp]BASDKey updates in ComStd Modules
*   CSCRM00944566	[ComPtc-Xcp] CalWup doesn't work with CAN direct HW driver - 
*   AR40.18.0.0
*   CSCRM00785145	[XCP] XCPonFlexRay improvements - review + test
*   CSCRM00882622	[XCP] Release notes must contain visible changes for 
*   integrator
*   CSCRM00883961	[XCP] Review, Test, Process: Remove "open" markers in code
*   CSCRM00902504	[XCP] Release artifacts - EA
*   CSCRM00902506	[XCP] Release Artifacts - RTMG ITMG and DOORS Updates
*   CSCRM00902509	[XCP] Release Artifacts - RTRT
*   CSCRM00934305	[CUBAS] [ComStd, AR4.0] [Xcp] activities to make a full 
*   incremental build behaviour possible with BCT processing
*   CSCRM00949599	[XCP] Remove "open" markers in code
*   CSCRM00957121	[XCP] MISRA-2012
*   CSCRM00958968	[XCP] Process: MISRA-2012, HIS, Compiler-Warnings removal
*   CSCRM00960605	[XCP] Code: Improve error message for oAW throwError
*   CSCRM00960606	[XCP] Process: Improve error message for oAW throwError
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.2.0; 0     12.06.2015 BSH4KOR
*   CSCRM00868961;CSCRM00868964;CSCRM00877970;CSCRM00813985;CSCRM00880810;CSCRM0
*   0813998;CSCRM00877803;CSCRM00877437;CSCRM00877155
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00642435;CSCRM00656399;CSCRM00774556;CSCRM00787368;CSCRM00790704;CSCRM0
*   0791627;CSCRM00791628;CSCRM00792217;CSCRM00792218;CSCRM00792220;CSCRM0079222
*   1;CSCRM00792315;CSCRM00792316;CSCRM00792325;CSCRM00;92326;CSCRM00792327;CSCR
*   M00792381;CSCRM00792541;CSCRM00792542;CSCRM00792586;CSCRM00796541;CSCRM00796
*   542;CSCRM00798129;CSCRM00811572;CSCRM00826907;CSCRM00828094;CSCRM00774569;CS
*   CRM00797886;CSCRM00813329;CSCRM00835835
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00795427	[XCP] Re-checkin of Xcp_BswDoc.arxml without history
*   CSCRM00789004	[ComStd][Xcp] Porting of all the changes from AR40.16.0.1 to 
*   AR40.16.2.0
*   CSCRM00784171	[XCP] XCP 1.3 preparation
*   CSCRM00786167	[ComPtc-Xcp][DGS][XCP1.3] BUILD_CHECKSUM
*   CSCRM00785141	[XCP] Non functional changes to fulfill HIS metrics
*   CSCRM00782769	[XCP] New API Xcp_GetConnectedTransportLayerId()
*   CSCRM00781565	[XCP] Offset based DAQ configuration
*   CSCRM00785142	[XCP] Non functional changes to fulfill HIS metrics - review +
*    test
*   CSCRM00775078	[XCP] Xcp shall validate and generate with empty XcpA2LFile 
*   configuration
* 
* AR40.16.1.0; 0     30.01.2015 BSH4KOR
*   CSCRM00666518	[XCP] Review findings shall be fixed
*   CSCRM00771787	[XCP] Change global variable suffixes
*   CSCRM00776838	[XCP] Change global variable suffixes - Testing
*   CSCRM00778319	[XCP][DGS] DAQ config change from pointer based to offset 
*   based
* 
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00730288	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part 1
*   CSCRM00759210	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part2
*   CSCRM00768133	[XCP] Release artifacts - SIM Test case updation and RTMG
*   CSCRM00768140	[XCP] Release artifacts - Hardware Testing
*   CSCRM00759215	[XCP] XCPonFlexRay - Release artifacts for Detailed design
*   CSCRM00768139	[XCP] Release artifacts - RTRT
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00770030	[XCP] Use information from BusSM
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00763296	[XCP] Command: GET_DAQ_LIST_MODE task
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00740692	[ComPtc-Xcp][DGS] Test, Review Dynamical Memory Management 
*   ED/PD
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00755778	[XCP] Tests for WRITE_DAQ_MULTIPLE
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730648	[XCP] Release notes must contain visible changes for 
*   integrator
* 
* AR40.16.0.0; 0     08.01.2015 KHS4KOR
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00758175	[XCP] Length check before use of Xcp_MemCopy - review and test
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765020	[XCP] Change Ethernet Transmit approach like in FlexRay - 
*   review and test task
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00691169	[XCP] Activation of INPUT_VALIDATION1 in the AR4.0 COMP 
*   specific BAMF
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00765019	[XCP] Change Ethernet Transmit approach like in FlexRay
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00765488	[XCP] Check SetMTA is sent before MTA is used
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00660595	[XCP] Command: WRITE_DAQ and WRITE_DAQ_MULTIPLE
*   CSCRM00741591	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
*    - test task
*   CSCRM00719480	[XCP] test, testplan, review Command: WRITE_DAQ and 
*   WRITE_DAQ_MULTIPLE
*   CSCRM00739650	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands
*   CSCRM00748177	[XCP] Doxygen shall be done for Xcp
*   CSCRM00747404	[XCP] XCPonFlexRay: necessary bugfixes
*   CSCRM00742177	[XCP] Bugfix Bits in Connect Command
*   CSCRM00751990	[XCP] test & review APIs Xcp_Sendxxx shall be called with 
*   pointer to global variable
*   CSCRM00737687	[XCP] XCPonFlexRay: Add validation checks
*   CSCRM00742178	[XCP] review and test: Bugfix Bits in Connect Command
*   CSCRM00740432	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP
*   CSCRM00745959	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP - Review, 
*   Test
*   CSCRM00751968	[XCP] APIs Xcp_Sendxxx shall be called with pointer to global 
*   variable
*   CSCRM00739653	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands - test
*    task
*   CSCRM00743983	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h
*   CSCRM00743871	[XCP] DAQ commands: commands sequence updated
*   CSCRM00745558	[XCP] Command types shall not use enum
*   CSCRM00740304	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*    - test  task
*   CSCRM00743872	[XCP] DAQ commands: commands sequence updated - test task
*   CSCRM00740302	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*   CSCRM00743986	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h - Review 
*   + Test
*   CSCRM00741587	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
* 
* $
*********************************************************************************************************
</BASDKey>*/
