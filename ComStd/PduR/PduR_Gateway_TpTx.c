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
* $Name______:PduR_Gateway_TpTx$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/** Handle ProvideTxBuffer invocation for Tp layer gatewaying,
  * for the situation when using a FIFO
  */

#include "IPduR.h"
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
 * PduR_GF_Tp_CopyTxData_Func - This function is called by the transport protocol module to query
 *								the transmit data of an I-PDU segment. Each call to this function copies
 *								the next part of the transmit data until TpDataState indicates TP_DATARETRY.
 *							    In this case the API restarts to copy the data beginning at the
 *							    location indicated by TpTxDataCnt.
 *
 * \param(in)       PduIdType    gwId       	  - Identification of the transmitted I-PDU.
 *                  pduInfoPtr   Info       	  - Provides destination buffer and the number of bytes to copy.
 *													In case of gateway the PDU Router module will copy otherwise the source upper
 *													layer module will copy the data. If no enough transmit data is available,
 *													no data is copied. The transport protocol module will retry.
 *													A size of copy size of 0 can be used to indicate state changes in the retry parameter.
 *					RetryInfoType* retry          - This parameter is used to retransmit data because problems occurred in transmitting it the last time.
 *													If the I-PDU is transmitted from a local module (e.g. DCM) the PDU router module will
 *													just forward the parameter value without check. If the I-PDU is gatewayed from another bus the PDU Router
 *													module will make the following interpretation: If the transmitted TP I-PDU does not support
 *													the retry feature a NULL_PTR can be provided. Alternatively TpDataState can indicate TP_NORETRY.
 *													Both indicate that the copied transmit data can be removed from the buffer after it has been copied.
 *													If the retry feature is used by the Tx I-PDU, RetryInfoPtr must point to a valid RetryInfoType element.
 *													If TpDataState indicates TP_CONFPENDING the previously copied data must remain in the TP buffer
 *													to be available for error recovery. TP_DATACONF indicates that all data, that have been copied so far,
 *													are confirmed and can be removed from the TP buffer. Data copied by this API call are excluded and will
 *													be confirmed later. TP_DATARETRY indicates that this API call shall copy already copied data in order
 *													to recover from an error. In this case TxTpDataCnt specifies the offset of the first byte to be copied by the API call.
 *
 * \param(out)      PduLengthType* availableDataPtr  - Indicates the remaining number of bytes that are available in the PduR Tx buffer.
 *													AvailableTxDataCntPtr can be used by TP modules that support dynamic payload lengths
 *													(e.g. Iso FrTp) to determine the size of the following CFs.
 *
 * \retval        	BUFREQ_OK		: Data has been copied to the transmit buffer completely as requested.
 *					BUFREQ_E_BUSY	: Request could not be fulfilled as the required amount of Tx data is not available.
 *								      TP layer might retry later on. No data has been copied.
 *					BUFREQ_E_NOT_OK	: Data has not been copied. Request failed.
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object.
   But AUTOSAR SWS specification signature is as below, Hence suppressed */
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_GF_Tp_CopyTxData_Func( VAR(PduIdType, AUTOMATIC) gwId,
   															P2VAR(PduInfoType,TYPEDEF,PDUR_APPL_DATA) info,
   															P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
   															P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr)
{
    /* Start: Variable declaration */
    PduR_GT_TpPtr      gt;
    /* Fetch the fixed Buffer details */
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    /* Fetch the RAM structure details  */
    PduR_TpConnDynPtr ConnectionPtr;
    PduR_TpSessDynPtr  SessionPtr;
    VAR(BufReq_ReturnType, AUTOMATIC) rtn;
/* End: Variable declaration */

    /* Start: Variable Initialization */
    gt = PDUR_GW_TP_BASE+gwId;
    fifo = (gt->buffer);
    ConnectionPtr = fifo->connectionTable;
    /* Tx is always on primary session */
    SessionPtr = ConnectionPtr->primarySession;
    rtn = BUFREQ_OK;
    /* End: Variable Initialization */


	/*Check for RX and TX status of Session Ptr as both are expected to be in IN_PROGRESS state */
    if ((SessionPtr->Rx_Status == PDUR_SESSION_IDLE) || (SessionPtr->Tx_Status == PDUR_TX_IDLE))
	{
		/*RxIndication was received with negative result*/
		return  BUFREQ_E_NOT_OK;
	}

    if(info->SduLength == 0)
    {
        /* Dest LoTp has requested with sdulength = 0, update the out parameter,availableDataPtr,
         * with available data in PduRTpbuffer i.e Received data - Transmitted data.
         * If availableDataPtr is 0 then return BUFREQ_E_BUSY.
         */
        *(availableDataPtr) = (SessionPtr->numRxLength - SessionPtr->numTxLength);
        if(*(availableDataPtr) != 0)
        {
            return BUFREQ_OK;
        }
        else
        {
            return BUFREQ_E_BUSY;
        }

    }


    /*Check if requested length is greater than complete message length requested in PduR_<LoTp>StartOfReception call */
    if (info->SduLength > (SessionPtr->SduLength - SessionPtr->numTxLength))
    {
        return  BUFREQ_E_NOT_OK;
    }

    /* In case of Multicast gateway */
    if(gt->numOfLowerLayers > 1)
    {
        /* check if the received data is more than requested data */
        /* And status flag is in PDUR_TX_INPROGRESS */
        if(info->SduLength == SessionPtr->SduLength)
        {
            if((retry == NULL_PTR) || (retry->TpDataState == TP_NORETRY) || (retry->TpDataState == TP_DATACONF))
            {

                /* Copy the data into the transmit buffer and update the read pointer */
                rba_BswSrv_MemCopy8(info->SduDataPtr,SessionPtr->readPtr,info->SduLength);


                /* Indicates the remaining number of bytes that are available in the PduR Tp buffer*/
                *(availableDataPtr) = 0;

            }   /* end of - if(retry->TpDataState == TP_NORETRY || retry->TpDataState == TP_DATACONF) */
            else
            {
                /* Because Dest LoTp has requested retransmission with state other than TP_NORETRY & TP_DATACONF */
                /* PDU Router shall immediately stop further processing of this I-PDU */

                rtn = BUFREQ_E_NOT_OK;

            }
        }   /* end of - if(info->SduLength == SessionPtr->SduLength) */
        else
        {
            /* Because requested sdulength is more than the message length */
            rtn = BUFREQ_E_NOT_OK;

        }
        return rtn;

    }

    /* unicast gateway case */
    /* check if the received data is more than requested data */
    /* And status flag is in PDUR_TX_INPROGRESS */
    if(SessionPtr->numRxLength >= (info->SduLength + SessionPtr->numTxLength))
    {
        if((retry == NULL_PTR) || (retry->TpDataState == TP_NORETRY) || (retry->TpDataState == TP_DATACONF))
        {

            /* Copy the data into the transmit buffer and update the read pointer */
            rba_BswSrv_MemCopy8(info->SduDataPtr,SessionPtr->readPtr,info->SduLength);


            SessionPtr->readPtr += info->SduLength;
            /* Length of data received */
            SessionPtr->numTxLength = SessionPtr->numTxLength + info->SduLength;

            /* Indicates the remaining number of bytes that are available in the PduR Tp buffer */
            *(availableDataPtr) = SessionPtr->numRxLength - SessionPtr->numTxLength;

        }   /* end of - if(retry->TpDataState == TP_NORETRY || retry->TpDataState == TP_DATACONF) */
        else
        {
            /* Because Dest LoTp has requested retransmission with state other than TP_NORETRY & TP_DATACONF */
            /* PDU Router shall immediately stop further processing of this I-PDU */

            rtn = BUFREQ_E_NOT_OK;
        }
    }   /* end of - if(SessionPtr->numRxLength >= (info->SduLength + SessionPtr->numTxLength)) */
    else
    {
        /* Reception in progress */
        rtn = BUFREQ_E_BUSY;

    }

    /* MISRA RULE 82 VIOLATION:run time is important here */
    return rtn;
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
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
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
* AR40.16.1.0; 0     02.02.2015 BSH4KOR
*   CSCRM00779453	[AEEE-Pro] : *Cfg_BSWMD.arxml not getting registered to 
*   MetaDataFramework in AEEE-Pro
*   CSCRM00766318	[PduR] Support for Queueing in PduR
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00759929	[CUBAS_Nm]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00756289	[PduR] Modify current design in PduR to support buffer pool 
*   and queueing
*   CSCRM00765399	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00754926	[PduR] Support for Buffer Pools in PduR
*   CSCRM00768952	[PduR 4.0] Fix for the defect CSCRM00756928 (Err4473)
*   CSCRM00759918	[CUBAS_PduR]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
* 
* AR40.15.2.0; 0     08.12.2014 BSH4KOR
*   CSCRM00755480	[PduR] Limitation of gateway multicast tp to upper layers(e.g 
*   Dcm)
*   CSCRM00708816	[PduR] Remove the Gateway multicast TP limitation
* 
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   CSCRM00720005	[ComStd][PduR] Adapt PduR to support UdpNm AR 4 0 2 version 
*   info
*   CSCRM00714601	[PduR] Retry pointer in Tp gateway must support NULL_PTR
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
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
*   CSCRM00679947	[ComStd][PduR] Code generation should not generate unnecessary
*    defines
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
