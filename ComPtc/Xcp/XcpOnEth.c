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
* $Name______:XcpOnEth$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"

#if(XCP_ON_ETHERNET_ENABLED == STD_ON)
#include "SoAd.h"
#include "XcpOnEth_Cfg.h"
#include "XcpOnEth_Cbk.h"

/* Check versions */
#if (!defined(SOAD_AR_RELEASE_MAJOR_VERSION) || (SOAD_AR_RELEASE_MAJOR_VERSION != XCP_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif


/***************************************************************************************************
* Type definitions
***************************************************************************************************/
/**
XCP on Ethernet socket connection info.
*/
/* MISRA RULE 5.3 VIOLATION: Type declaration is needed only for Xcp on ETH. Declaration in any api will cause compiler errors for projects that use only Xcp on CAN. */
typedef struct
{
  SoAd_SoConIdType SoConId;
  TcpIp_SockAddrType RemoteIpAddr;
} Xcp_SoConInfo_t;


/***************************************************************************************************
* Variables
***************************************************************************************************/
#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
/* Structure with data for Ethernet Transport Layer channels */
static Xcp_TransportLayerEthData_t Xcp_TransportLayerEthData[XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS];
#if (XCP_ETH_ON_TCP_ENABLED == STD_ON)
/* TCP received data for each Transport Layer. */
static Xcp_TcpEthRxData_t Xcp_TcpEthRxData[XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS];
#endif
#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
/* Eth XCP packet counter has to stay in protected RAM */
static uint16      Xcp_EthCtr_u16[XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS];
static Xcp_SoConInfo_t Xcp_SoConData[XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS];
#define XCP_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
/* Wildcards address */
static const TcpIp_SockAddrType Xcp_WildcardAddr = { TCPIP_AF_INET, 0xFFFF, {0} };
#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
static Std_ReturnType Xcp_EthTransmitInMainfunction(const PduInfoType* XcpPacketPtr, uint8 XcpEthTransportLayerId);
/* Function Xcp_EthResetTxBuffer is used for resetting the buffer with XCP message. */
static void Xcp_EthResetTxBuffer(uint8 XcpEthTransportLayerId);
/* Function Xcp_EthCopyPacketToBuffer will copy the XCP packet to the transmit pointer and attach the XCP header.
  The function is used to avoid same code in multiple places. */
static void Xcp_EthCopyPacketToBuffer(const PduInfoType* XcpPacketPtr, uint8 XcpEthTransportLayerId);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"
/* Function Xcp_EthGetPacketLength for calculating XCP packet length from XCP header. */
static PduLengthType Xcp_EthGetPacketLength(const uint8* XcpLengthPtr);
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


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
/* HIS METRIC LEVEL VIOLATION IN Xcp_SoAdIfRxIndication: Function contains several necessary if statements. HIS metric compliance would decrease readability and maintainability. */
void Xcp_SoAdIfRxIndication(PduIdType XcpRxPduId, const PduInfoType* XcpRxPduPtr)
{
  PduInfoType XcpPacketPtr;
  PduLengthType ReadPos;
  PduLengthType TLPduLength;
  uint32 XcpBuffer4Alignment[(XCP_ETH_RX_PDU_LEN_MAX + 3u)/4u];
  uint8 TransportLayerId;
#if (XCP_ETH_ON_TCP_ENABLED == STD_ON)
  uint8 XcpEthTransportLayerId;
  PduLengthType XcpPacketLength;
#endif

  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_RX_INDICATION_SID, XCP_E_NOT_INITIALIZED);
  /* If XcpRxPduPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpRxPduPtr == NULL_PTR), XCP_RX_INDICATION_SID, XCP_E_NULL_POINTER);
  /* If Invalid RxPduId, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpRxPduId >= XCP_ETH_NUMBER_OF_RX_PDU), XCP_RX_INDICATION_SID, XCP_E_INVALID_PDUID);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Calculate Transport Layer Id and Eth Transport Layer Id. */
  TransportLayerId = Xcp_TransportLayerConfigEth.RxPduId2TransportLayerId[XcpRxPduId];
  /* Read position inside the received packet. */
  ReadPos = 0;
  /* To avoid writing over the RxBuffer length the length of the RxPdu will be limited to the Transport Layer Rx PduLength. */
  TLPduLength = XCP_MIN(XcpRxPduPtr->SduLength, XCP_ETH_RX_PDU_LEN_MAX);

#if (XCP_ETH_ON_TCP_ENABLED == STD_ON)
  XcpEthTransportLayerId = (uint8)XcpRxPduId;

  if (Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].ProtocolType == XCP_ETH_PROTOCOL_TCP)
  {
    /* Previous message contained only the first byte from XCP packet length. */
    if (Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength == 1u)
    {
      /* Calculate the length of the XCP packet. */
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength = Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength + (PduLengthType)((PduLengthType)XcpRxPduPtr->SduDataPtr[0] << 8u) + XCP_ETH_PACKET_HEADER_LEN;
    }

    /* Previous RxIndication had a segmented data and in the new received segment should be the rest of the XCP packet. */
    XcpPacketLength = Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength - Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength;

    /* Calculated XCP packet length to be copied is bigger than 0 and not bigger than the buffer length. */
    if ((XcpPacketLength > 0u) && (Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength <= (XCP_ETH_TCP_MAX_CTO_DTO + XCP_ETH_PACKET_HEADER_LEN)))
    {
      if (XcpPacketLength <= TLPduLength)
      {
        /* This segment contains the complete rest of the XCP packet. Copy the received data in the Rx buffer from the current position. */
        Xcp_MemCopy(Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_RxBuffer_au32 + Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength, XcpRxPduPtr->SduDataPtr, XcpPacketLength);
        /* Set the length for the receive packet pointer to complete XCP packet length. */
        XcpPacketPtr.SduLength = Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength - XCP_ETH_PACKET_HEADER_LEN;
        /* Data pointer points to XCP packet data. */
        /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
        XcpPacketPtr.SduDataPtr = (uint8*)Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_RxBuffer_au32 + XCP_ETH_PACKET_HEADER_LEN;
        /* Resolve RxPduId to global TransportLayerId and call receive function from protocol layer */
        Xcp_Receive(&XcpPacketPtr, TransportLayerId);
        /* Reset both packet length and available length. */
        Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength = 0;
        Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength = 0;
        /* Calculate new read position in received frame. */
        ReadPos = ReadPos + XcpPacketLength;
      }
      else
      {
        /* The received segment doesn't contain the complete XCP packet. Copy the received data in the Rx buffer from the current position. */
        Xcp_MemCopy(Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_RxBuffer_au32 + Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength, XcpRxPduPtr->SduDataPtr, TLPduLength);
        /* Increment the current number of bytes received from the XCP packet. */
        Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength = Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength + TLPduLength;
        /* Calculate new read position in received frame. */
        ReadPos = ReadPos + TLPduLength;
      }
    }
    else
    {
      /* Reset both packet length and available length. */
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength = 0;
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength = 0;
      XCP_DET_REPORT_ERROR_NO_RET(XCP_RX_INDICATION_SID, XCP_E_DATA_PACKET_NOK);
    }
  }
#endif

#if (XCP_ETH_FRAME_CONCATENATION == STD_ON)
  while (
#else
  if (
#endif
       (Xcp_EthGetPacketLength(&XcpRxPduPtr->SduDataPtr[ReadPos]) > 0u)
       /* MR12 RULE 13.5 VIOLATION: The function after the && returns the calculated packet-length - no side effects*/
    && ((ReadPos + XCP_ETH_PACKET_HEADER_LEN + Xcp_EthGetPacketLength(&XcpRxPduPtr->SduDataPtr[ReadPos])) <= TLPduLength)
  )
  {
    /* Calculate the length of the XCP packet which will be sent to Protocol Layer. */
    XcpPacketPtr.SduLength = Xcp_EthGetPacketLength(&XcpRxPduPtr->SduDataPtr[ReadPos]);
    /* XCP command pointer will point to the command start in the initial UDP frame. */
    XcpPacketPtr.SduDataPtr = XcpRxPduPtr->SduDataPtr + XCP_ETH_PACKET_HEADER_LEN + ReadPos;
    /* Align XCP packet to uint32 for protocol layer */
    /* MISRA RULE 11.3 VIOLATION: Cast from pointer to uint32 is OK as the addresses are 32bit long */
    if (((uint32)XcpPacketPtr.SduDataPtr & 0x3u) != 0u)
    {
      Xcp_MemCopy(XcpBuffer4Alignment, XcpPacketPtr.SduDataPtr, XcpPacketPtr.SduLength);
      /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
      XcpPacketPtr.SduDataPtr = (uint8*)XcpBuffer4Alignment;
    }
    /* Resolve RxPduId to global TransportLayerId and call receive function from protocol layer */
    Xcp_Receive(&XcpPacketPtr, TransportLayerId);
    /* Calculate new read position in received frame. */
    ReadPos = ReadPos + XCP_ETH_PACKET_HEADER_LEN + XcpPacketPtr.SduLength;
  }

#if (XCP_ETH_ON_TCP_ENABLED == STD_ON)
  /* TcpIp segment was received and XCP packet is split between two TCP segments. */
  if (Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].ProtocolType == XCP_ETH_PROTOCOL_TCP)
  {
    if ((ReadPos + 1u) == TLPduLength)
    {
      /* The complete XCP packet length was not received in XCP header. */
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength = 1;
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength = XcpRxPduPtr->SduDataPtr[ReadPos];
      /* Copy the first byte from XCP packet length. */
      Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_RxBuffer_au32[0] = XcpRxPduPtr->SduDataPtr[ReadPos];
    }
    else
    {
      /* Check that in the received segment there are still bytes left after processing and that resulted XCP packet length is not 0. */
      if ((Xcp_EthGetPacketLength(&XcpRxPduPtr->SduDataPtr[ReadPos]) > 0u) && ((ReadPos + 1u) < TLPduLength))
      {
        XcpPacketPtr.SduDataPtr = XcpRxPduPtr->SduDataPtr + ReadPos;
        /* XCP packet length extracted from received segment. */
        Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_PacketLength = Xcp_EthGetPacketLength(&XcpRxPduPtr->SduDataPtr[ReadPos]) + XCP_ETH_PACKET_HEADER_LEN;
        /* Number of bytes that can be copied from current segment for the XCP packet. */
        Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength = TLPduLength - ReadPos;
        /* Copy the available bytes to the RxBuffer. The length must not be bigger than the buffer length. */
        if (Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength <= (XCP_ETH_TCP_MAX_CTO_DTO + XCP_ETH_PACKET_HEADER_LEN))
        {
          Xcp_MemCopy(Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_RxBuffer_au32, XcpPacketPtr.SduDataPtr, Xcp_TcpEthRxData[XcpEthTransportLayerId].Xcp_CurrentLength);
        }
      }
    }
  }
#endif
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
Std_ReturnType Xcp_EthTransmit(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId, Xcp_PduIdType XcpTxPduId)
{
  /* Local variables */
  Std_ReturnType RetVal;
  uint8 XcpEthTransportLayerId;

  /* Shift the Transport Layer Id */
  XcpEthTransportLayerId = XcpTransportLayerId - XCP_ETH_TRANSPORT_LAYER_INDEX_OFFSET;

  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_TRANSMIT_SID, XCP_E_NOT_INITIALIZED, E_NOT_OK);
  /* If XcpPacketPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr == NULL_PTR), XCP_TRANSMIT_SID, XCP_E_NULL_POINTER, E_NOT_OK);
  /* Check if Transport Layer Id is invalid, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET(((XcpEthTransportLayerId) >= XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS), XCP_TRANSMIT_SID, XCP_E_INVALID_TRANSPORT_LAYER_ID, E_NOT_OK);
  /* Check if Packet length is zero, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr->SduLength == 0u), XCP_TRANSMIT_SID, XCP_E_DATA_PACKET_EMPTY, E_NOT_OK);
  /* If this function is called before transmission in EthMainFunctionTx, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength != 0u), XCP_TRANSMIT_SID, XCP_E_UNEXPECTED_FUNCTION_CALL, E_NOT_OK);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Used only in XcpOnCan */
  XCP_PARAM_UNUSED(XcpTxPduId);

#if (XCP_ETH_TRANSMIT_IN_MAINFUNCTION == STD_ON)
  /* Store pointer to Xcp Packet and TransportLayer Id */
  Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduDataPtr = XcpPacketPtr->SduDataPtr;
  Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength  = XcpPacketPtr->SduLength;   /* Must be after SduDataPtr */
  RetVal = E_OK;
#else
  /* Lock interrupts */
  SchM_Enter_Xcp_EthMainFunc();
  /* Call internal Transmit function */
  RetVal = Xcp_EthTransmitInMainfunction(XcpPacketPtr, XcpEthTransportLayerId);
  /* Internal transmission successful? */
  if (RetVal == E_OK)
  {
    /* Store pointer to Xcp Packet and TransportLayer Id */
    Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduDataPtr = XcpPacketPtr->SduDataPtr;
    Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength  = XcpPacketPtr->SduLength;   /* Must be after SduDataPtr */
  }
  /* Unlock interrupts */
  SchM_Exit_Xcp_EthMainFunc();
#endif

  return RetVal;
}


/**
****************************************************************************************************
Local function for handling the frame transmission, called from Xcp_FrMainFunctionTx or Xcp_FrTransmit
\param  in    : XcpPacketPtr           - Pointer to XcpPacket (with Length and data pointer)
\param  in    : XcpFrEthansportLayerId - Local Ethernet Transport Layer Id
\return         status of the transmit request
***************************************************************************************************/
static Std_ReturnType Xcp_EthTransmitInMainfunction(const PduInfoType* XcpPacketPtr, uint8 XcpEthTransportLayerId)
{
  /* Local variables */
  Std_ReturnType RetVal;
#if (XCP_ETH_FRAME_CONCATENATION == STD_ON)
  PduLengthType XcpFrameLen;
#endif

  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_TRANSMIT_SID, XCP_E_NOT_INITIALIZED, E_NOT_OK);
  /* If XcpPacketPtr is NULL_PTR, report to DET and exit the function */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr == NULL_PTR), XCP_TRANSMIT_SID, XCP_E_NULL_POINTER, E_NOT_OK);
  /* Check if Transport Layer Id is invalid, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET((XcpEthTransportLayerId >= XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS), XCP_TRANSMIT_SID, XCP_E_INVALID_TRANSPORT_LAYER_ID, E_NOT_OK);
  /* Check if Packet length is zero, report to DET and exit the function  */
  XCP_DET_REPORT_ERROR_RET((XcpPacketPtr->SduLength == 0u), XCP_TRANSMIT_SID, XCP_E_DATA_PACKET_EMPTY, E_NOT_OK);
  /* Check if Packet length is the expected one, report to DET and exit the function  */
#if (XCP_ETH_TRANSMIT_IN_MAINFUNCTION == STD_ON)
  XCP_DET_REPORT_ERROR_RET((Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength == 0u), XCP_TRANSMIT_SID, XCP_E_UNEXPECTED_FUNCTION_CALL, E_NOT_OK);
#else
  XCP_DET_REPORT_ERROR_RET((Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength != 0u), XCP_TRANSMIT_SID, XCP_E_UNEXPECTED_FUNCTION_CALL, E_NOT_OK);
#endif
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Initial value */
  RetVal = E_OK;

#if (XCP_ETH_FRAME_CONCATENATION == STD_OFF)
  /* Check if enough space in Pdu */
  if ((XCP_ETH_PACKET_HEADER_LEN + XcpPacketPtr->SduLength) <= Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].Xcp_PduLength)
  {
    /* Copy the packet to the buffer. */
    Xcp_EthCopyPacketToBuffer(XcpPacketPtr, XcpEthTransportLayerId);
    /* Transmit the packet */
    RetVal = SoAd_IfTransmit(Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].SoAdTxPduId, &Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket);
    /* Reset TxBuffer */
    Xcp_EthResetTxBuffer(XcpEthTransportLayerId);
  }
  else
  {
    RetVal = E_NOT_OK;
  }

#else

  /* Get PduLength */
  XcpFrameLen = Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket.SduLength;
  /* First check if is enough space in the ETH frame for the packet to be transmitted.
     In case there is space copy the received packet into the buffer.
     If not enough space in the buffer then first make a transmit and in case transmit is successful, reset the buffer and copy the received
     packet into the now empty buffer. */
  if ((XcpFrameLen + XCP_ETH_PACKET_HEADER_LEN + XcpPacketPtr->SduLength) <= Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].Xcp_PduLength)
  {
    /* Copy the packet to the buffer. */
    Xcp_EthCopyPacketToBuffer(XcpPacketPtr, XcpEthTransportLayerId);
  }
  else
  {
      /* No more space available in the frame: Transmit the packet, reset the buffer then copy the new received packet. */
    if (SoAd_IfTransmit(Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].SoAdTxPduId, &Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket) == E_OK)
    {
      Xcp_EthResetTxBuffer(XcpEthTransportLayerId);
      /* Check if enough space in Pdu */
      if ((XCP_ETH_PACKET_HEADER_LEN + XcpPacketPtr->SduLength) <= Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].Xcp_PduLength)
      {
        Xcp_EthCopyPacketToBuffer(XcpPacketPtr, XcpEthTransportLayerId);
      }
      else
      {
        RetVal = E_NOT_OK;
      }
    }
    else
    {
      /* Transmission failed, return E_NOT_OK. */
      RetVal = E_NOT_OK;
    }
  }
#endif
  return RetVal;
}


/**
****************************************************************************************************
This function is called by the lower layers when an AUTOSAR XCP PDU has been transmitted
\param  in    : XcpTxPduId    - PduId that has been transmitted
\return         none
***************************************************************************************************/
void Xcp_SoAdIfTxConfirmation(PduIdType XcpTxPduId)
{
  /*--- DET reporting ----------------------------------------------------------------------------*/
  /* If Xcp is uninitialized, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((Xcp_GlobalNoInit.InitStatus_u8 != XCP_INIT), XCP_TX_CONFIRMATION_SID, XCP_E_NOT_INITIALIZED);
  /* If Invalid TxPduId, report to DET and exit the function */
  XCP_DET_REPORT_ERROR((XcpTxPduId >= XCP_ETH_NUMBER_OF_TX_PDU), XCP_TX_CONFIRMATION_SID, XCP_E_INVALID_PDUID);
  /*--- / DET reporting --------------------------------------------------------------------------*/

  /* Used only in XcpOnCan */
  XCP_PARAM_UNUSED(XcpTxPduId);

  /* Call of Xcp_TxConfirmation takes place in Xcp_EthMainFunctionTx.
  Inside Xcp_SoAdTxConfirmation only DET reports are issued. */
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Xcp main function for transmission on Transport Layer
\param  in    : none
\return         none
***************************************************************************************************/
void Xcp_EthMainFunctionTx( void )
{
  uint8 i;

  /* Check all Ethernet transport layers */
  for (i = 0; i < XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS; i++)
  {
    /* Anything to transmit? */
    while ( (Xcp_TransportLayerEthData[i].TxPacketPtr.SduLength != 0u)
#if (XCP_ETH_TRANSMIT_IN_MAINFUNCTION == STD_ON)
          /* was transmit successful? */
          /* MR12 RULE 13.5 VIOLATION: Conditions are evaluated from left to right. The function call is only done if the first condition is TRUE - this is intended behavior*/
          && (Xcp_EthTransmitInMainfunction(&Xcp_TransportLayerEthData[i].TxPacketPtr, i) == E_OK)
#endif
          )
    {
      Xcp_TransportLayerEthData[i].TxPacketPtr.SduLength = 0;
      Xcp_TxConfirmation(i + XCP_ETH_TRANSPORT_LAYER_INDEX_OFFSET);
    }

#if (XCP_ETH_FRAME_CONCATENATION == STD_ON)
  #if (XCP_ETH_TRANSMIT_IN_MAINFUNCTION == STD_OFF)
    /* Lock interrupts */
    SchM_Enter_Xcp_EthMainFunc();
  #endif
    /* Check if at the end of Xcp_EthMainFunctionTx the buffer is filled */
    if (Xcp_TransportLayerEthData[i].Xcp_EthDataPacket.SduLength > 0u)
    {
      if(SoAd_IfTransmit(Xcp_TransportLayerConfigEth.TransportLayerEthConfig[i].SoAdTxPduId, &Xcp_TransportLayerEthData[i].Xcp_EthDataPacket) == E_OK)
      {
        /* Clear transmission buffer and reset transmission flag */
        Xcp_EthResetTxBuffer(i);
      }
    }
  #if (XCP_ETH_TRANSMIT_IN_MAINFUNCTION == STD_OFF)
    /* Unlock interrupts */
    SchM_Exit_Xcp_EthMainFunc();
  #endif
#endif
  }
}


/**
****************************************************************************************************
Initialization of the transport layer internal variables
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\param  in    : XcpInitStatus       - was Xcp already initialized before or not
\return         none
***************************************************************************************************/
void Xcp_EthInit(uint8 XcpTransportLayerId, uint8 XcpInitStatus)
{
  PduIdType TxPduId;
  Std_ReturnType soConRetVal;
  uint8 XcpEthTransportLayerId;

  soConRetVal = E_NOT_OK;

  XcpEthTransportLayerId = XcpTransportLayerId - XCP_ETH_TRANSPORT_LAYER_INDEX_OFFSET;

  Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket.SduDataPtr = Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_DataBuffer_pu8;
  /* Extract TxPduId for socket connection Id calculation. */
  TxPduId = Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].SoAdTxPduId;
  /* Find out the SoConId based on TxPduId. */
  soConRetVal = SoAd_GetSoConId(TxPduId, &Xcp_SoConData[XcpEthTransportLayerId].SoConId);

  if (XcpInitStatus == XCP_UNINIT)
  {
    /* Init is called for the first time the wildcard address will be configured. */
    Xcp_SoConData[XcpEthTransportLayerId].RemoteIpAddr.domain = Xcp_WildcardAddr.domain;
    Xcp_SoConData[XcpEthTransportLayerId].RemoteIpAddr.port = Xcp_WildcardAddr.port;
    Xcp_SoConData[XcpEthTransportLayerId].RemoteIpAddr.data[0] = Xcp_WildcardAddr.data[0];
  }

  soConRetVal = SoAd_SetRemoteAddr(Xcp_SoConData[XcpEthTransportLayerId].SoConId, &Xcp_SoConData[XcpEthTransportLayerId].RemoteIpAddr);
  /* Open Socket connection with corresponding SoConId. */
  if (soConRetVal == E_OK)
  {
    (void)SoAd_OpenSoCon(Xcp_SoConData[XcpEthTransportLayerId].SoConId);
  }
}


/**
****************************************************************************************************
Connect command related handling for the transport layer
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         none
***************************************************************************************************/
void Xcp_EthConnect(uint8 XcpTransportLayerId)
{
  uint8 XcpEthTransportLayerId;

  XcpEthTransportLayerId = XcpTransportLayerId - XCP_ETH_TRANSPORT_LAYER_INDEX_OFFSET;
  /* Return in IpAddr the Remote Address of XCP for further usage in case of socket OFFLINE. */
  (void)SoAd_GetRemoteAddr(Xcp_SoConData[XcpEthTransportLayerId].SoConId, &Xcp_SoConData[XcpEthTransportLayerId].RemoteIpAddr);
}


/**
****************************************************************************************************
Disconnects the transport layer
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         result of disconnect request
***************************************************************************************************/
Std_ReturnType Xcp_EthDisconnect(uint8 XcpTransportLayerId)
{
  uint8 XcpEthTransportLayerId;
  Std_ReturnType soConRetVal;

  soConRetVal = E_NOT_OK;

  XcpEthTransportLayerId = XcpTransportLayerId - XCP_ETH_TRANSPORT_LAYER_INDEX_OFFSET;

  if (Xcp_TransportLayerEthData[XcpEthTransportLayerId].TxPacketPtr.SduLength == 0u)
  {
    if (Xcp_TransportLayerConfigEth.TransportLayerEthConfig[XcpEthTransportLayerId].ProtocolType == XCP_ETH_PROTOCOL_TCP)
    {
      /* For TCP at the moment no close socket request from XCP is needed because the TCP will perform
      the disconnect once the FIN is received from the Remote. */
      soConRetVal = E_OK;
    }
    else
    {
      /* UDP is configured. Close socket connection. */
      soConRetVal = SoAd_CloseSoCon(Xcp_SoConData[XcpEthTransportLayerId].SoConId, TRUE);
    }
  }

  return soConRetVal;
}


/**
****************************************************************************************************
This function handles specific Transport Layer Commands
\param  in    : XcpCmdPacketPtr     - Pointer to XcpPacket with received command
\param  out   : XcpResPacketPtr     - Pointer to XcpPacket where the response shall be stored
\param  in    : XcpTransportLayerId - Global Transport Layer Id
\return         none
***************************************************************************************************/
/* MR12 RULE 8.13 VIOLATION: The pointer is for reference only and cannot be constant. Same function definition must be used for all transport layers. */
void Xcp_EthTransportLayerCmd(const PduInfoType* XcpCmdPacketPtr, PduInfoType* XcpResPacketPtr, uint8 XcpTransportLayerId)
{
  XCP_PARAM_UNUSED(XcpCmdPacketPtr);
  XCP_PARAM_UNUSED(XcpResPacketPtr);
  XCP_PARAM_UNUSED(XcpTransportLayerId);
  /* Nothing to do in XcpOnEth */
}


/**
****************************************************************************************************
This function is called by protocol layer to find a XcpTxPduId for a given EventChannel
\param  in    : XcpPacketId - Type of the packet (1st byte of packets to transmit)
\param  in    : XcpEventChannelNumber - Event channel number (relevant for CAN only)
\param  in    : XcpTransportLayerId - Id if Transport Layer given by Protocol layer
\return         Xcp_PduIdType       - XcpTxPduId
***************************************************************************************************/
Xcp_PduIdType Xcp_EthGetTxPduId(uint8 XcpPacketId, uint16 XcpEventChannelNumber, uint8 XcpTransportLayerId)
{
  XCP_PARAM_UNUSED(XcpEventChannelNumber);
  XCP_PARAM_UNUSED(XcpTransportLayerId);
  XCP_PARAM_UNUSED(XcpPacketId);

  return XCP_PDU_ID_UNKNOWN;
}


/**
****************************************************************************************************
This function is called by the lower layers when SoConMode changes
\param  in    : SoConId       - Id of the socket connection
\param  in    : Mode          - new socket connection mode
\return         none
***************************************************************************************************/
void Xcp_SoConModeChg(SoAd_SoConIdType SoConId, SoAd_SoConModeType Mode)
{
  uint8 Index_u8;

  Index_u8 = 0u;

  while(Index_u8 < XCP_ETH_NUMBER_OF_TRANSPORT_LAYERS)
  {
    if (  (SoConId == Xcp_SoConData[Index_u8].SoConId)
       && (Xcp_TransportLayerConfigEth.TransportLayerEthConfig[Index_u8].ProtocolType == XCP_ETH_PROTOCOL_UDP) )
    {
      Std_ReturnType Xcp_SoConRetVal;

      Xcp_SoConRetVal = E_NOT_OK;
      switch (Mode)
      {
        case SOAD_SOCON_RECONNECT:
          (void)SoAd_OpenSoCon(SoConId);
        break;
        case SOAD_SOCON_ONLINE:
          /* do nothing */
        break;
        case SOAD_SOCON_OFFLINE:
        {
          /* Clear the transmit buffers from Xcp on Eth if the disconnect takes place to avoid sending data from the previous connect session with a new connect. */
          Xcp_TransportLayerEthData[Index_u8].Xcp_EthDataPacket.SduLength = 0u;

          Xcp_SoConData[Index_u8].RemoteIpAddr.domain = Xcp_WildcardAddr.domain;
          Xcp_SoConData[Index_u8].RemoteIpAddr.port = Xcp_WildcardAddr.port;
          Xcp_SoConData[Index_u8].RemoteIpAddr.data[0] = Xcp_WildcardAddr.data[0];

          Xcp_SoConRetVal = SoAd_SetRemoteAddr(Xcp_SoConData[Index_u8].SoConId, &Xcp_SoConData[Index_u8].RemoteIpAddr);
          if (Xcp_SoConRetVal == E_OK)
          {
            /* Reopen the socket connection. In case of UDP */
            (void)SoAd_OpenSoCon(Xcp_SoConData[Index_u8].SoConId);
          }
        }
        break;
        default:
        break;
      }
      break; /* break to exit the while loop */
    }
    Index_u8++;
  }
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Local functions
***************************************************************************************************/

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function will reset the transmission buffer.
\param in     : XcpPacketPtr           - Pointer to XcpPacket (with Length and data pointer)
\param in     : XcpEthTransportLayerId - transport layer id
\return         none
***************************************************************************************************/
static void Xcp_EthCopyPacketToBuffer(const PduInfoType* XcpPacketPtr, uint8 XcpEthTransportLayerId)
{
  /* Local variables */
  PduInfoType*  TxPduPtr;
  PduLengthType WritePos;

  /* Get pointer to TxPdu */
  TxPduPtr = &Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket;
  /* Get PduLength */
  WritePos = TxPduPtr->SduLength;

  /* Ethernet header is always little endian. Same implementation for IFX and JDP. */
  TxPduPtr->SduDataPtr[WritePos]      = (uint8)(XcpPacketPtr->SduLength);
  TxPduPtr->SduDataPtr[WritePos + 1u] = (uint8)(XcpPacketPtr->SduLength >> 8u);
  TxPduPtr->SduDataPtr[WritePos + 2u] = (uint8)(Xcp_EthCtr_u16[XcpEthTransportLayerId]);
  TxPduPtr->SduDataPtr[WritePos + 3u] = (uint8)(Xcp_EthCtr_u16[XcpEthTransportLayerId] >> 8u);

  /* Copy the packet data into the XCP packet after the header data. */
  Xcp_MemCopy(&TxPduPtr->SduDataPtr[WritePos + XCP_ETH_PACKET_HEADER_LEN], XcpPacketPtr->SduDataPtr, XcpPacketPtr->SduLength);
  /* Store new packet length*/
  TxPduPtr->SduLength = WritePos + XCP_ETH_PACKET_HEADER_LEN + XcpPacketPtr->SduLength;

  /* Increment for next transmission */
  Xcp_EthCtr_u16[XcpEthTransportLayerId]++;
}


/**
****************************************************************************************************
This function will reset the transmission buffer.
\param in     : XcpEthTransportLayerId - transport layer id
\return         none
***************************************************************************************************/
static void Xcp_EthResetTxBuffer(uint8 XcpEthTransportLayerId)
{
  Xcp_TransportLayerEthData[XcpEthTransportLayerId].Xcp_EthDataPacket.SduLength = 0;
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function will return the XCP packet length from XCP header.
\param in     : XcpPacketPtr  - Pointer to XcpPacket (with Length and data pointer)
\param out    : PduLengthType - length of XCP packet
\return         length of the XCP packet
***************************************************************************************************/
static PduLengthType Xcp_EthGetPacketLength(const uint8* XcpLengthPtr)
{
  PduLengthType XcpPacketLength;

  XcpPacketLength = XcpLengthPtr[0] + (PduLengthType)((PduLengthType)XcpLengthPtr[1]<<8u);

  return XcpPacketLength;
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#endif

/* HIS METRIC COMF VIOLATION: If Xcp on Ethernet is disabled, this file is empty. */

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
* AR40.16.0.0; 1     23.01.2015 BSH4KOR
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


