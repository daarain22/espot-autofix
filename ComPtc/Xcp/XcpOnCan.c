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
* $Name______:XcpOnCan$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"

#if(XCP_ON_CAN_ENABLED == STD_ON)
#include "CanIf.h"
#include "XcpOnCan_Cfg.h"
#include "XcpOnCan_Cbk.h"

/* Check versions */
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != XCP_AR_RELEASE_MAJOR_VERSION))
  #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != XCP_AR_RELEASE_MINOR_VERSION))
  #error "AUTOSAR minor version undefined or mismatched"
#endif


/***************************************************************************************************
* Variables
***************************************************************************************************/

#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON)
/* this section is needed for the CAN Direct Transmit */
/*********************** START PERIPHERAL_CORE_FAST_RAM ***********************/
#define XCP_START_PERIPHERAL_CORE_FAST_RAM
#include "Xcp_MemMap.h"
static rba_CanDirectHWInfo_o Xcp_CanDirectHWInfo_ao[XCP_CAN_NUMBER_OF_TX_PDUS];
#define XCP_STOP_PERIPHERAL_CORE_FAST_RAM
#include "Xcp_MemMap.h"
/*********************** STOP PERIPHERAL_CORE_FAST_RAM ***********************/
#endif

/***************************************************************************************************
* Functions
***************************************************************************************************/

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function is called by the lower layers when an AUTOSAR XCP PDU has been received
\param  in    : XcpRxPduId    - PduId that has been received
\param  in    : XcpRxPduPtr   - Pointer to received Pdu
\return         none
***************************************************************************************************/
void Xcp_CanIfRxIndication(PduIdType XcpRxPduId, const PduInfoType* XcpRxPduPtr)
{
  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_RX_INDICATION_SID, XCP_E_NOT_INITIALIZED);
  /* If XcpRxPduPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpRxPduPtr == NULL_PTR), XCP_RX_INDICATION_SID, XCP_E_NULL_POINTER);
  /* If SduDataPtr within XcpRxPduPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpRxPduPtr->SduDataPtr == NULL_PTR), XCP_RX_INDICATION_SID, XCP_E_NULL_POINTER);
  /* If Invalid RxPduId, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpRxPduId >= XCP_CAN_NUMBER_OF_RX_PDUS), XCP_RX_INDICATION_SID, XCP_E_INVALID_PDUID);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Check if there is at least one byte in received packet */
  if (XcpRxPduPtr->SduLength > 0u)
  {
    /* Resolve RxPduId to global TransportLayerId and call receive function from protocol layer */
    Xcp_Receive(XcpRxPduPtr, Xcp_CanCfgConst.RxPduId2TlId_u8[XcpRxPduId]);
  }
  else
  {
    XCP_DET_REPORT_ERROR_NO_RET(XCP_RX_INDICATION_SID, XCP_E_DATA_PACKET_EMPTY);
  }
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function is called by protocol layer to transmit XcpPackets
\param  in    : XcpPacketPtr        - Pointer to XcpPacket (with Length and data pointer)
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\param  in    : XcpTxPduId          - XcpTxPduId (relevant for CAN only)
\return         status of the transmit request
***************************************************************************************************/
Std_ReturnType Xcp_CanTransmit(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId, Xcp_PduIdType XcpTxPduId)
{
  /* Local variables */
  PduIdType CanIfTxPduId;
  Std_ReturnType Status_u8;
#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
  Xcp_CanTxBuffer_t * TransportLayerCanBuffer;
  uint8_least i;
#endif

  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_TRANSMIT_SID, XCP_E_NOT_INITIALIZED, E_NOT_OK);
  /* If XcpPacketPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr == NULL_PTR), XCP_TRANSMIT_SID, XCP_E_NULL_POINTER, E_NOT_OK);
  /* Check if Packet length is zero, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr->SduLength == 0u), XCP_TRANSMIT_SID, XCP_E_DATA_PACKET_EMPTY, E_NOT_OK);
  /* Check if Packet length is too long, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET((((XcpPacketPtr->SduDataPtr[0] <= XCP_PACKET_ID_DAQ_MAX)&&(XcpPacketPtr->SduLength > Xcp_CanCfgConst.CanTlCfg[XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET].Max_Dto_u16))
                          ||((XcpPacketPtr->SduDataPtr[0] >  XCP_PACKET_ID_DAQ_MAX)&&(XcpPacketPtr->SduLength > Xcp_CanCfgConst.CanTlCfg[XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET].Max_Cto_u8))),
                          XCP_TRANSMIT_SID, XCP_E_DATA_PACKET_TOO_LONG, E_NOT_OK);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* XcpTxPduId is set for DAQ Pdus */
  if (XcpTxPduId != XCP_PDU_ID_UNKNOWN)
  {
#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON)
    /* fast CAN Direct Transmit */
    /* MR12 RULE 11.5 VIOLATION: Pointers are 32-bit-aligned so casting is no problem */
    Status_u8 = CanIf_DirectHw_Write( (uint32*) (void*) XcpPacketPtr->SduDataPtr, (uint32) XcpPacketPtr->SduLength, &Xcp_CanDirectHWInfo_ao[XcpTxPduId]);
#else
    /*--- DET reporting ----------------------------------------------------------------------------*/
    /* Check if valid TxPduId and if not report to DET and exit function */
    XCP_DET_REPORT_ERROR_RET((XcpTxPduId >= XCP_CAN_NUMBER_OF_TX_PDUS), XCP_TRANSMIT_SID, XCP_E_INVALID_PDUID, E_NOT_OK);
    /*--- / DET reporting --------------------------------------------------------------------------*/

    CanIfTxPduId = Xcp_CanCfgConst.CanTxPduCfg[XcpTxPduId].CanIfTxPduId;

    /* Send data packet by CAN interface function */
    Status_u8 = CanIf_Transmit(CanIfTxPduId, XcpPacketPtr);
#endif /* XCP_CAN_DIRECT_TRANSMIT == STD_ON */
  }
  /* XcpTxPduId is not set for RES_ERR_EV_SERV */
  else
  {
    /* Get PduId of first entry in CanTxPduCfg for CAN TransportLayer (the type is always RES_ERR_EV_SERV_DAQ - no other checks are needed) */
    XcpTxPduId = Xcp_CanCfgConst.CanTlCfg[XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET].TxPduCfgOffset_u8;

    /*--- DET reporting ----------------------------------------------------------------------------*/
    /* Check if valid TxPduId and if not report to DET and exit function */
    XCP_DET_REPORT_ERROR_RET((XcpTxPduId >= XCP_CAN_NUMBER_OF_TX_PDUS), XCP_TRANSMIT_SID, XCP_E_INVALID_PDUID, E_NOT_OK);
    /*--- / DET reporting --------------------------------------------------------------------------*/

    CanIfTxPduId = Xcp_CanCfgConst.CanTxPduCfg[XcpTxPduId].CanIfTxPduId;

    /* Send data packet by CAN interface function */
    Status_u8 = CanIf_Transmit(CanIfTxPduId, XcpPacketPtr);
  }

#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
  /*--- Buffering --------------------------------------------------------------------------------*/
  /* Check if transmission was NOT successful */
  if (Status_u8 != E_OK)
  {
    /* Get pointer to buffer of this transport layer */
    TransportLayerCanBuffer = &(Xcp_CanTxBuffer[XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET]);
    /* Store data of XcpPacket for later transmission */
    TransportLayerCanBuffer->CanIfTxPduId = CanIfTxPduId;
    TransportLayerCanBuffer->XcpPacket.SduLength = XcpPacketPtr->SduLength;

    /* Copy XcpPacket data */
    for (i = 0 ; i < XcpPacketPtr->SduLength ; i++)
    {
      TransportLayerCanBuffer->XcpPacket.SduDataPtr[i] = XcpPacketPtr->SduDataPtr[i];
    }
    /* Mark that buffer is filled in and ready for transmission */
    /* Must be set here and not before! */
    TransportLayerCanBuffer->DataInBuffer_b = TRUE;
    /* Set status to OK to prevent double-sending the same packet */
    Status_u8 = E_OK;
  }
  /*--- / Buffering ------------------------------------------------------------------------------*/
#endif /* (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON) */
  /* Return status */
  return(Status_u8);
}


/**
****************************************************************************************************
This function is called by the lower layers when an AUTOSAR XCP PDU has been transmitted
\param  in    : XcpTxPduId    - PduId that has been transmitted
\return         none
***************************************************************************************************/
void Xcp_CanIfTxConfirmation(PduIdType XcpTxPduId)
{
  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_TX_CONFIRMATION_SID, XCP_E_NOT_INITIALIZED);
  /* If Invalid TxPduId, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpTxPduId >= XCP_CAN_NUMBER_OF_TX_PDUS), XCP_TX_CONFIRMATION_SID, XCP_E_INVALID_PDUID);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Resolve global Transport Layer Id from TxPduId and confirm protocol layer of successful transmission */
  Xcp_TxConfirmation(Xcp_CanCfgConst.TxPduId2TlId_u8[XcpTxPduId]);
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Xcp main function for buffered transmission
\param  in    : none
\return         none
***************************************************************************************************/
void Xcp_CanMainFunction(void)
{
#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
  /* Local variables */
  uint8_least i;

  /* Check all CAN Transport Layers if there is anything buffered for transmission */
  for (i = 0 ; i < XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS ; i++)
  {
    /* Check if data in buffer to transmit */
    if (Xcp_CanTxBuffer[i].DataInBuffer_b != FALSE)
    {
      /* Disable interrupts */
      SchM_Enter_Xcp_CanBuffering();

      /* Check if buffer is locked because another function/core tries to transmit */
      if (Xcp_CanTxBuffer[i].Locked_b == FALSE)
      {
        /* Inform other cores that buffering process is running */
        Xcp_CanTxBuffer[i].Locked_b = TRUE;

        /* Enable interrupts */
        SchM_Exit_Xcp_CanBuffering();

        /* Check if buffer is still filled with data and ready to send */
        if (Xcp_CanTxBuffer[i].DataInBuffer_b != FALSE)
        {
          /* Clear the flags before transmit, because TxConfirmation might start in parallel on different core */
          Xcp_CanTxBuffer[i].DataInBuffer_b = FALSE;

          /* Transmit and check if the transmission was not successful */
          if (E_OK != CanIf_Transmit(Xcp_CanTxBuffer[i].CanIfTxPduId, &Xcp_CanTxBuffer[i].XcpPacket))
          {
            /* Notify that transmission is still pending */
            Xcp_CanTxBuffer[i].DataInBuffer_b = TRUE;
          }
        }
        Xcp_CanTxBuffer[i].Locked_b = FALSE;
      }
      else
      {
        /* Enable interrupts */
        SchM_Exit_Xcp_CanBuffering();
      }
    }
  }
#else /* (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON) */
  /* Dummy statement to satisfy HIS metrics */
  do {} while (0);
#endif
}


/**
****************************************************************************************************
Initialization of the transport layer internal variables
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\param  in    : XcpInitStatus       - was Xcp already initialized before or not
\return         none
***************************************************************************************************/
void Xcp_CanInit(uint8 XcpTransportLayerId, uint8 XcpInitStatus)
{
#if (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON)
  /* Local variables */
  uint8 XcpCanTlId;

  /* Shift the transport layer Id */
  XcpCanTlId = XcpTransportLayerId - XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET;

  /* Initialize specific CAN Transport Layers */
  /* Reset flag, that anything is in the buffer */
  Xcp_CanTxBuffer[XcpCanTlId].DataInBuffer_b = FALSE;
  /* Reset flag, that buffer is in use */
  Xcp_CanTxBuffer[XcpCanTlId].Locked_b = FALSE;
  /* Reset length of buffered data */
  Xcp_CanTxBuffer[XcpCanTlId].XcpPacket.SduLength = 0;
  /* Init XcpPacket data pointer with address of existing data buffer */
  Xcp_CanTxBuffer[XcpCanTlId].XcpPacket.SduDataPtr = Xcp_CanTxBuffer[XcpCanTlId].DataBuffer_au8;

#else
  XCP_PARAM_UNUSED(XcpTransportLayerId);
#endif /* (XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON) */

#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON)
  {
    uint8_least i;

    /* fetch CAN Direct Transmit Information for all Tx PDUs*/
    for (i = 0; i < XCP_CAN_NUMBER_OF_TX_PDUS; i++)
    {
      if ( CanIf_Get_DirectHw_Info(Xcp_CanCfgConst.CanTxPduCfg[i].CanIfTxPduId, &(Xcp_CanDirectHWInfo_ao[i])) == E_OK )
      {
        /* mark information as stored */
        Xcp_CanDirectHWInfo_ao[i].xcp_prv_info_o = TRUE;
      }
      else
      {
        /* received E_NOT_OK from CanIf */
        Xcp_CanDirectHWInfo_ao[i].xcp_prv_info_o = FALSE;

        /* This leads to NULL_PTR-error lateron. But DET is sufficient here, as the error is a configuration error */
        XCP_DET_REPORT_ERROR_NO_RET(XCP_INITIALIZE_SID, XCP_E_INIT_FAILED);
      }
    }
  }
#endif /* (XCP_CAN_DIRECT_TRANSMIT == STD_ON) */
  XCP_PARAM_UNUSED(XcpInitStatus);

}


/**
****************************************************************************************************
Connect command related handling for the transport layer
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         none
***************************************************************************************************/
void Xcp_CanConnect(uint8 XcpTransportLayerId)
{
  XCP_PARAM_UNUSED(XcpTransportLayerId);
  /* Nothing to do in XcpOnCan */
}


/**
****************************************************************************************************
Disconnects the transport layer
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         result of disconnect request
***************************************************************************************************/
Std_ReturnType Xcp_CanDisconnect(uint8 XcpTransportLayerId)
{
  XCP_PARAM_UNUSED(XcpTransportLayerId);
  /* Nothing to do in XcpOnCan */
  return E_OK;
}


/**
****************************************************************************************************
This function handles specific Transport Layer Commands
\param  in    : XcpCmdPacketPtr     - Pointer to XcpPacket with received command
\param  out   : XcpResPacketPtr     - Pointer to XcpPacket where the response shall be stored
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         none
***************************************************************************************************/
/* MR12 RULE 8.13 VIOLATION: content of XcpResPacketPtr will be changed, when function is used     */
void Xcp_CanTransportLayerCmd(const PduInfoType* XcpCmdPacketPtr, PduInfoType* XcpResPacketPtr, uint8 XcpTransportLayerId)
{
  /* Remove when params used */
  XCP_PARAM_UNUSED(XcpCmdPacketPtr);
  XCP_PARAM_UNUSED(XcpResPacketPtr);
  XCP_PARAM_UNUSED(XcpTransportLayerId);
  /* Nothing to do in XcpOnCan */
}


/**
****************************************************************************************************
This function is called by protocol layer to find a XcpTxPduId for a given EventChannel
\param  in    : XcpPacketId - Type of the packet (1st byte of packets to transmit)
\param  in    : XcpEventChannelNumber - Event channel number (relevant for CAN only)
\param  in    : XcpTransportLayerId - Id if Transport Layer given by Protocol layer
\return         Xcp_PduIdType       - XcpTxPduId
***************************************************************************************************/
Xcp_PduIdType Xcp_CanGetTxPduId(uint8 XcpPacketId, uint16 XcpEventChannelNumber, uint8 XcpTransportLayerId)
{
  /* Local variables */
  const Xcp_CanTlCfgConst_t * TransportLayerCfgPtr = &(Xcp_CanCfgConst.CanTlCfg[XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET]);
  Xcp_PduIdType XcpTxPduId;

  /* Check if Transport Layer Id is invalid, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET(((XcpTransportLayerId-XCP_CAN_TRANSPORT_LAYER_INDEX_OFFSET) >= XCP_CAN_NUMBER_OF_TRANSPORT_LAYERS), XCP_TRANSMIT_SID, XCP_E_INVALID_TRANSPORT_LAYER_ID, XCP_PDU_ID_UNKNOWN);

#if (XCP_CAN_TL_ONLY_ONE_TX_PDU == STD_OFF)
  /*
  Algorithm explanation:
  if only one TxPdu
    use always this Pdu (because it must be RES_ERR_EV_SERV_DAQ)
  else
    if DAQ -> search for corresponding EventChannelNr in all Pdus starting from end
      if not found use default one (first is RES_ERR_EV_SERV_DAQ)
    else -> RES_ERR_EV_SERV get PduId of 1st entry in the proper TxPduConfig
  */

  /* Check if more then one TxPdu for this CAN Transport Layer */
  if (TransportLayerCfgPtr->TxPduCfgCount_u8 > 1u)
  {
    sint16_least i;
    /* Start with default PduId for Event Channel */
    XcpTxPduId = XCP_PDU_ID_UNKNOWN;

    /* Check if PacketType is DAQ */
    if (XcpPacketId <= XCP_PACKET_ID_DAQ_MAX)
    {
      /* Find PduId where XcpEventChannelNumber is matching */
      for (i = TransportLayerCfgPtr->TxPduCfgOffset_u8 + (TransportLayerCfgPtr->TxPduCfgCount_u8 - 1u) ; i >= (sint16_least)(TransportLayerCfgPtr->TxPduCfgOffset_u8) ; i--)
      {
        /* Check if EventChannel Nr is matching */
        if ( (Xcp_CanCfgConst.CanTxPduCfg[i].EventChannelNr_u16 == XcpEventChannelNumber) ||
        /* Or check if it is the default XcpEventChannelNumber - it will be the first (RES_ERR_EV_SERV) or second (DAQ without EventChannelRef) */
             (Xcp_CanCfgConst.CanTxPduCfg[i].EventChannelNr_u16 == XCP_EVENT_CHANNEL_NOT_USED)
           )
        {
          /* Get the PduId */
          XcpTxPduId = (Xcp_PduIdType)i;
          /* And leave the loop */
          break;
        }
      }
    }

    /* PacketType is RES_ERR_EV_SERV or RES_ERR_EV_SERV_DAQ */
    else
    {
      /* Get PduId of first entry in TxPduConfig table for CAN TransportLayer */
       XcpTxPduId = TransportLayerCfgPtr->TxPduCfgOffset_u8;
    }
  }
  else
#else
  XCP_PARAM_UNUSED(XcpEventChannelNumber);
  XCP_PARAM_UNUSED(XcpPacketId);
#endif /* (XCP_CAN_TL_ONLY_ONE_TX_PDU == STD_OFF) */
  {
    /* Get PduId of first entry in CanTxPduCfg for (the type is always RES_ERR_EV_SERV_DAQ - no other checks are needed) */
    XcpTxPduId = TransportLayerCfgPtr->TxPduCfgOffset_u8;
  }

  return XcpTxPduId;
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#endif
/* HIS METRIC COMF VIOLATION: If Xcp on CAN is disabled, this file is empty. */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 2     29.07.2015 BSH4KOR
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
* AR40.18.0.0; 1     15.07.2015 SHO2ABT
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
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
* AR40.17.1.0; 1     03.06.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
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
* $
*********************************************************************************************************
</BASDKey>*/
