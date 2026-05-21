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
 * $Namespace_:\Comp\PduR$
 * $Class_____:C$
 * $Name______:PduR_Gateway_TpRx$
 * $Variant___:AR40.18.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/
/* StartOfReception, CopyRxData and RxIndication to support gatewaying between TP layers, when using a FIFO */

#include "IPduR.h"
#include "Dem.h"             /* For Dem_ReportErrorStatus */
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


#if defined(PDUR_TPGATEWAY_SUPPORT) && (PDUR_TPGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"

#ifdef PDUR_BUFFERPOOL_SUPPORT
#include "PduR_BufferPool.h"
#endif /* PDUR_BUFFERPOOL_SUPPORT */

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_Tp_StartOfReception_Func - Handle StartOfReception for TP gatewaying, for those cases where a
 *                                    FIFO buffer is in use
 *
 * Note that the v2 PDUR specification:
 * - does not appear to allow a FIFO to be configured for store-and-forward TP
 * gatewaying (i.e. for concurrent operation of a TP gateway).
 * - does not specify that a FIFO must be provided for
 * store-and-forward TP gatewaying. Therefore, although our implementation allows a FIFO to be used
 * for store-and- forward TP gatewaying, this cannot actually be configured and will never occur
 * Store-and-forward gatewaying will always use a single buffer.
 * A FIFO will only be used for routing-on-the-fly, when the multiple chunks of a PDU must be stored
 * separately (i.e. each in its own FIFO entry).
 *
 * \param           PduIdType gwId  :ID of N-PDU that has been received
 *                  PduLengthType  len:This length identifies the overall number of bytes to be received.
 *                  PduR_TpRxPduInfoPtrPtr pduInfoPtr:  Pointer to pointer to PduInfoStructure containing SDU data
 *                  pointer and SDU length of a receive buffer.
 *
 * \retval          BufReq_ReturnType r
 *                  BUFREQ_OK - Buffer request accomplished successful.
 *                  BUFREQ_E_BUSY - Currently no buffer available.
 *                  BUFREQ_E_OVFL - Receiver is not able to receive number of TpSduLength bytes; no buffer provided.
 *                  BUFREQ_E_NOT_OK - Buffer request not successful, no buffer provided.
 * \seealso
 * \usedresources   PDUR172
 **************************************************************************************************
 */

/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object.
 But AUTOSAR SWS specification signature is as below, Hence suppressed */
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_GF_Tp_StartOfReception_Func( VAR(PduIdType, AUTOMATIC) gwId,
        P2VAR(PduInfoType,TYPEDEF,PDUR_APPL_DATA) info,
        VAR(PduLengthType, AUTOMATIC) TpSduLength,
        P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr)
{

    /* Start: Variable declaration */
    PduR_GT_TpPtr gt;
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    VAR(BufReq_ReturnType, AUTOMATIC) rtn;
    PduR_TpSessDynPtr SessionPtr;
    PduR_TpConnDynPtr ConnectionPtr;
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    gt = PDUR_GW_TP_BASE+gwId;
    fifo = (gt->buffer);
    rtn = BUFREQ_OK;
    ConnectionPtr = fifo->connectionTable;
    /* Working on primary session by default*/
    SessionPtr = ConnectionPtr->primarySession;
    /* End: Variable Initialization */


    		    /* FC_VariationPoint_START */
#ifdef PDUR_QUEUEING_SUPPORT
    if (ConnectionPtr->activeSessionCount == 0)
    {
        /* The below function handles requesting two buffers in case of queuing is enabled */
        rtn = PduR_GetTpBuffer(gt,TpSduLength);
        if (rtn != BUFREQ_OK)
        {
            return rtn;
        }

    }
    /* One session is already in progress */
    else if((ConnectionPtr->activeSessionCount == 1) && (gt->TpGwQueueSize == 2))

    {
        /* Second reception has to be accepted, only if the first reception is completed
         * There is no need to request the buffer here, as it is already requested
         * Actually the check for Reception finished on primary session not required here, as TP itself wouldnt accept
         * the second request on the same handle
         * If there is no queue configured for the connection , then there is no point in considering the backup
         * session
         * If total PDU length of second SOR is more than allocated buffer, return with buffer overflow. */
        if((SessionPtr->Rx_Status != PDUR_RX_FINISHED) || (TpSduLength > fifo->connectionTable->secondarySession->bufferLength))
        {
            return BUFREQ_E_BUSY;
        }

        /* Working on secondary session now */
        SessionPtr = ConnectionPtr->secondarySession;

    }

    else
    {
        /* More than 2 reception requests will not be handled, hence BUSY is returned to the TP
         * Or if the first session's reception was not completed yet */
        return BUFREQ_E_BUSY;
    }
    /* Increment active session count as a new session is acquired */
    ConnectionPtr->activeSessionCount++;

#else
/* FC_VariationPoint_END */
    /* Queuing not supported */
    /* It should be FREE for reception */
    if (SessionPtr->Rx_Status != PDUR_SESSION_IDLE)
    {
        return BUFREQ_E_BUSY;
    }
    rtn = PduR_GetTpBuffer(gt,TpSduLength);
    /* Check if requested buffer is successfully allocated */
    if (rtn != BUFREQ_OK)
    {
        return rtn;
    }
	/* FC_VariationPoint_START */
#endif /* #ifdef PDUR_QUEUEING_SUPPORT */
	/* FC_VariationPoint_END */
    /* Buffer is allocated, initilize the session pointer variables */

    /* Update read ptr and write ptr to the buffer pointer */
    SessionPtr->readPtr = SessionPtr->bufferPtr;
    SessionPtr->writePtr = SessionPtr->bufferPtr;
    /* Update the alloted buffer size to buffer size pointer  */
    *bufferSizePtr = SessionPtr->bufferLength;
    /* Store the Complete Message Length Received */
    SessionPtr->SduLength = TpSduLength;

    /* This PduInfoType info is not used, because the same pointer maybe provided in the first CopyRxData call
     * Hence ignored  */
    (void) info ;
    /* Set a flag indicating that the reception is started */
    SessionPtr->Rx_Status = PDUR_RX_INPROGRESS;

    return rtn;
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_Tp_CopyRxData_Func - Handle CopyRxData for TP gatewaying, for those cases where a
 *                                    FIFO buffer is in use
 *
 * Note that the v2 PDUR specification:
 * - does not appear to allow a FIFO to be configured for store-and-forward TP
 * gatewaying (i.e. for concurrent operation of a TP gateway).
 * - does not specify that a FIFO must be provided for
 * store-and-forward TP gatewaying. Therefore, although our implementation allows a FIFO to be used
 * for store-and- forward TP gatewaying, this cannot actually be configured and will never occur
 * Store-and-forward gatewaying will always use a single buffer.
 * A FIFO will only be used for routing-on-the-fly, when the multiple chunks of a PDU must be stored
 * separately (i.e. each in its own FIFO entry).
 *
 * \param           PduIdType gwId  :ID of N-PDU that has been received
 *                  PduLengthType  len:This length identifies the overall number of bytes to be received.
 *                  PduR_TpRxPduInfoPtrPtr pduInfoPtr:  Pointer to pointer to PduInfoStructure containing SDU data
 *                  pointer and SDU length of a receive buffer.
 *
 * \retval          BufReq_ReturnType r
 *                  BUFREQ_OK - Buffer request accomplished successful.
 *                  BUFREQ_E_BUSY - Currently no buffer available.
 *                  BUFREQ_E_OVFL - Receiver is not able to receive number of TpSduLength bytes; no buffer provided.
 *                  BUFREQ_E_NOT_OK - Buffer request not successful, no buffer provided.
 * \seealso
 * \usedresources   PDUR172
 **************************************************************************************************
 */

/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object.
 But AUTOSAR SWS specification signature is as below, Hence suppressed */
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_GF_Tp_CopyRxData_Func( VAR(PduIdType, AUTOMATIC) gwId,
        PduR_TpTxPduInfoPtr info,
        P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr)
{
    /* Start: Variable declaration */
    PduR_GT_TpPtr gt;
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    /*By default tx status flag is set to false */
    boolean PduRTransmitFlag = FALSE;
    PduR_TpSessDynPtr SessionPtr;
    PduR_TpConnDynPtr ConnectionPtr;
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    gt = PDUR_GW_TP_BASE+gwId;
    fifo = (gt->buffer);
    ConnectionPtr = fifo->connectionTable;
    /* End: Variable Initialization */

    PduR_LoadActiveSession(&SessionPtr,ConnectionPtr);

    /* This check ensures that StartOfReception API is called before CopyRxData call*/
    if ((SessionPtr == NULL_PTR) || (SessionPtr->Rx_Status != PDUR_RX_INPROGRESS) || (info->SduLength > (SessionPtr->SduLength - SessionPtr->numRxLength)))
    {
        return BUFREQ_E_NOT_OK;
    }

    if ( info->SduLength == 0 )
    {
        /* Update outpointer with remaining free buffer length */
        *bufferSizePtr = SessionPtr->bufferLength - SessionPtr->numRxLength;
        return BUFREQ_OK;
    }


    /* Copy the data into the receive buffer and update the write pointer */
    rba_BswSrv_MemCopy8(SessionPtr->writePtr,info->SduDataPtr,info->SduLength);


    /* Increment the write pointer to the length of sdulength */
    SessionPtr->writePtr += info->SduLength;
    /* Length of data received */
    SessionPtr->numRxLength = SessionPtr->numRxLength + info->SduLength;

    /* Update remaining buffer size info to underlying TP layer */
    *(bufferSizePtr) = SessionPtr->bufferLength - SessionPtr->numRxLength;
		/* FC_VariationPoint_START */
#ifdef PDUR_QUEUEING_SUPPORT
    /* The transmission for primary session is ongoing, So do not trigger the transmission for the secondary session
     * Just copy the secondary session's data into the buffer and return */
    if(SessionPtr == ConnectionPtr->secondarySession)
    {
        return BUFREQ_OK;
    }
#endif /* PDUR_QUEUEING_SUPPORT */
	/* FC_VariationPoint_END */
    /* In case of Multicast gateway */
    if(gt->numOfLowerLayers > 1)
    {
        /* If it is a multicast gateway, then this function should be called only once
         * All the data should be copied in one single function call , as we take only single frame requests here
         * */
        if((info->SduLength != SessionPtr->SduLength) || (SessionPtr->Tx_Status != PDUR_TX_IDLE))
        {
            /* Because requested sdulength is more than the message length */
            return BUFREQ_E_NOT_OK;

        } /* end of - ((info->SduLength == SessionPtr->SduLength) && (SessionPtr->Tx_Status == PDUR_TX_IDLE)) */
        else
        {
            /*Set the TX flag to call transmit function*/
            PduRTransmitFlag = TRUE;
        }
    }
    /* Unicast gateway */
    else
    {
        /* Check if TpTransmit API is called or not */
        /* Call LoTp transmit if received length in PduRTp buffer is more than TpThreshold OR
         * requested message length is less than TpThreshold */
        if(!((SessionPtr->Tx_Status == PDUR_TX_IDLE) && ((SessionPtr->numRxLength >= gt->TpThreshold) || \
                                ((SessionPtr->SduLength <= gt->TpThreshold) && (SessionPtr->numRxLength == SessionPtr->SduLength)))))
        {
            /* Either the LoTp Transmit is already called or
             * the PduR doesn't have enough data to trigger for the transmission */
            return BUFREQ_OK;

        }
        else
        {
            /*Set the TX flag to call transmit function*/
            PduRTransmitFlag = TRUE;
        }
    }

    /* Check if the Tx flag is set? If set then all the conditions to transmit are met*/
    if(PduRTransmitFlag)
    {
        VAR(PduInfoType,AUTOMATIC) readerPduInfo;
        VAR(Std_ReturnType, AUTOMATIC) Ret_val = E_OK;

        /* Ensure that the reader's PduInfo object is initialized */
        readerPduInfo.SduDataPtr = SessionPtr->readPtr;
        /*At the first time the complete length should be transmitted to lower layer when TpTransmit is called */
        readerPduInfo.SduLength = SessionPtr->SduLength;

        /* Call DestLoTp transmit once the TpThreshold is reached*/
        Ret_val = PduR_loTransmitTable[(gt->loTransmitID)].PduR_loTransmitFunc(gt->loId, &readerPduInfo);

        /* check the return value of the LoTp Transmit API */
        if(Ret_val == E_OK)
        {
            SessionPtr->Tx_Status = PDUR_TX_INPROGRESS;
            /* After the first time the numRxLength reaches Tp threshold, call <LoTp>_Transmit */
        }
        else
        {
            /* If Dest LoTP Transmit function returns E_NOT_OK, immediately cancel the ongoing reception*/
            return BUFREQ_E_NOT_OK;
        }
    }

    return BUFREQ_OK;
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_GF_Tp_RxIndication_Func - Called by the transport protocol module after an I-PDU has been received successfully or
 * 								  when an error occurred. It is also used to confirm cancellation of an I-PDU.
 *
 * \param           PduIdType gwId 			 :		ID of  N-PDU that has been received
 *                  NotifResultType  result	 : Result of the reception.
 *                  NTFRSLT_OK in case TP reception completed successfully
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_GF_Tp_RxIndication_Func( VAR(PduIdType, AUTOMATIC) gwId,
        VAR(NotifResultType, AUTOMATIC) result)
{
    /* Start: Variable declaration */
    PduR_GT_TpPtr gt;
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    PduR_TpSessDynPtr SessionPtr;
    PduR_TpConnDynPtr ConnectionPtr;
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    gt = PDUR_GW_TP_BASE+gwId;
    fifo = (gt->buffer);
    ConnectionPtr = (PduR_TpConnDynPtr)(fifo->connectionTable);
    /* End: Variable Initialization */

    PduR_LoadActiveSession(&SessionPtr,ConnectionPtr);
    if (SessionPtr == NULL_PTR)
    {
        /* Session is not found */
        return;
    }
    /*At this stage Session ptr Rx status should be in PDUR_RX_INPROGRESS */
    if (SessionPtr->Rx_Status != PDUR_RX_INPROGRESS)
    {
        return;
    }

    /*If Rx Indication result is OK, then set Session ptr TRX status to FINISHED*/
    if (result == NTFRSLT_OK)
    {
        SessionPtr->Rx_Status = PDUR_RX_FINISHED;
    }
    else
    {
        /* FC_VariationPoint_START */
        /*If Rx Indication result is NOT OK, then release and reset respective buffer */
#ifdef PDUR_QUEUEING_SUPPORT
        /* Close the current session as it has reported error during reception */
        if(ConnectionPtr->activeSessionCount != 0)
        {
            ConnectionPtr->activeSessionCount--;
            /* If there are no active sessions , then release the buffers */
            if(ConnectionPtr->activeSessionCount == 0)
            {
                PduR_ReleaseTpBuffer(gt);
            }
        }
#else
        /* FC_VariationPoint_END */
        /* Release the acquired buffers . The below function will release buffer only if buffer pool is used */
        PduR_ReleaseTpBuffer(gt);
        /* FC_VariationPoint_START */
#endif
        /* FC_VariationPoint_END */
        /* Clear the session states */
        PduR_ResetPduR_FIFO_Tp_dynamic_Structure(SessionPtr);

    }

}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_TPGATEWAY_SUPPORT */

/*<BASDKey>
 *********************************************************************************************************
 * $History___:
 * 
 * AR40.18.0.0; 0     14.07.2015 BSH4KOR
 *   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM
 *   00893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM00951
 *   303;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;C
 *   SCRM00934389
 * 
 * AR40.17.2.0; 0     16.06.2015 BSH4KOR
 *   CSCRM00874884;CSCRM00880573;CSCRM00830296;CSCRM00850495;CSCRM00878616
 * 
 * AR40.17.1.0; 0     15.05.2015 BSH4KOR
 *   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
 * 
 * AR40.17.0.0; 0     08.04.2015 BSH4KOR
 *   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
 * 
 * AR40.16.2.0; 0     13.03.2015 BSH4KOR
 *   CSCRM00796464	[PduR][IpduM] Test case fixing for continuous integration 
 *   stand
 * 
 * AR40.16.1.0; 0     02.02.2015 BSH4KOR
 *   CSCRM00779453	[AEEE-Pro] : *Cfg_BSWMD.arxml not getting registered to 
 *   MetaDataFramework in AEEE-Pro
 *   CSCRM00766318	[PduR] Support for Queueing in PduR
 * 
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00759929	[CUBAS_Nm]All comstack components have to create the 
 *   EA-Artefacts for the provided Interfaces to be used in Architectural 
 *   Design.
 *   CSCRM00756289	[PduR] Modify current design in PduR to support buffer pool 
 *   and queueing
 *   CSCRM00765399	[ComStd][ComSrv] Update doors specifications for Aspice 
 *   compliant - Part1
 *   CSCRM00754926	[PduR] Support for Buffer Pools in PduR
 *   CSCRM00768952	[PduR 4.0] Fix for the defect CSCRM00756928 (Err4473)
 *   CSCRM00759918	[CUBAS_PduR]All comstack components have to create the 
 *   EA-Artefacts for the provided Interfaces to be used in Architectural 
 *   Design.
 * 
 * AR40.15.2.0; 0     08.12.2014 BSH4KOR
 *   CSCRM00755480	[PduR] Limitation of gateway multicast tp to upper layers(e.g
 *    Dcm)
 *   CSCRM00708816	[PduR] Remove the Gateway multicast TP limitation
 * 
 * AR40.14.0.0; 0     02.07.2014 KHS4KOR
 *   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use
 *    the correct structure according the Coding Guidelines
 *   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations
 *    in ESB1 project
 *   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
 *   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
 *   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
 *   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
 *   Hex neutral changes to upcoming CUBAS release_2014.7
 *   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
 *   CSCRM00671005	[PduR Ar40]Optimize OAW Scripts to accelerate generation of 
 *   C-Code
 *   CSCRM00677277	[ComStd PDUR40] PduR component shall be updated due to the 
 *   change of the SoAd API name according to AUTOSAR 4.1.1
 *   CSCRM00679947	[ComStd][PduR] Code generation should not generate 
 *   unnecessary defines
 * 
 * AR40.10.0.0; 1     25.11.2013 KHS4KOR
 *   CSCRM00599668	[PduR AR40]  Correct file names in include statements.
 *   CSCRM00591882	[PduR] Correct Id's in PduR has to be generated for SoAd
 *   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
 *   files
 *   CSCRM00598180	[PduR 4.0] Multi-Core Support
 * 
 * $
 *********************************************************************************************************
 </BASDKey>*/
