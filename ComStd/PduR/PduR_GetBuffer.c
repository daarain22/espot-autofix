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
* $Name______:PduR_GetBuffer$
* $Variant___:AR40.17.2.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "IPduR.h"
#if defined(PDUR_TPGATEWAY_SUPPORT) && (PDUR_TPGATEWAY_SUPPORT != 0)
#include "PduR_Gw.h"
#include "PduR_BufferPool.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */


#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_GetTpBuffer(  P2CONST( PduR_GT_Tp, TYPEDEF, PDUR_CONST ) gt,
	  	  	  	  	  	  								VAR(PduLengthType, AUTOMATIC) TpSduLength)
{
    /* Start: Variable declaration */

    /* Fetch the fixed Buffer details */
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    /* Initialise with primary session first */
    PduR_TpSessDynPtr  SessionPtr;
    VAR(BufReq_ReturnType, AUTOMATIC)  rtn;
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    fifo = (gt->buffer);
    SessionPtr = fifo->connectionTable->primarySession;
    rtn = BUFREQ_OK;
    /* End: Variable Initialization */
#ifdef PDUR_BUFFERPOOL_SUPPORT
    /* Check if dedicated buffer is configured for this routing path */
    if((fifo->begin != NULL_PTR) && (fifo->buffPoolId == 0xFFFF))
    {
        if (TpSduLength > fifo->eltSize)
        {
            rtn =  BUFREQ_E_OVFL;
        }
        else
        {
            fifo->connectionTable->primarySession->bufferPtr = fifo->begin;
            fifo->connectionTable->primarySession->bufferLength = fifo->eltSize;
        }
    }
    /* Buffer pool is configured for the routing path */
    else
    {
        /* Lock required for consistent operation of buffer pool manager */
        SchM_Enter_PduR_LockTpGatewayBuffer();
        /* Call the buffer pool, to get the appropriate buffer from the buffer pool */
        rtn = PduR_BufferPoolRequest(fifo->buffPoolId, TpSduLength, &SessionPtr->bufferLength, &SessionPtr->bufferPtr);
        /* FC_VariationPoint_START */
#ifdef PDUR_QUEUEING_SUPPORT
        /* If first buffer is obtained suscessfully and queue is configiured , get the second buffer */
        if ((rtn == BUFREQ_OK) && (gt->TpGwQueueSize == 2))
        {
            /* Move to secondary session */
            SessionPtr = fifo->connectionTable->secondarySession;
            rtn = PduR_BufferPoolRequest(fifo->buffPoolId, TpSduLength, &SessionPtr->bufferLength, &SessionPtr->bufferPtr);
            /* For queuing to work properly , I need both the buffers*/
            if (rtn != BUFREQ_OK)
            {
                /* Second buffer request is failed, so release the first buffer as well. */
                PduR_ReleaseTpBuffer(gt);
            }
        }
#endif /* PDUR_QUEUEING_SUPPORT */
        /* FC_VariationPoint_END */
        SchM_Exit_PduR_LockTpGatewayBuffer();
    }
#else
    /* Buffer pool is not configured, So Just update the dedicated buffer */
    if (TpSduLength > fifo->eltSize)
    {
        rtn =  BUFREQ_E_OVFL;
    }
    else
    {
        fifo->connectionTable->primarySession->bufferPtr = fifo->begin;
        fifo->connectionTable->primarySession->bufferLength = fifo->eltSize;
    }
#endif /* PDUR_BUFFERPOOL_SUPPORT */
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

FUNC( void, PDUR_CODE ) PduR_ReleaseTpBuffer(  P2CONST( PduR_GT_Tp, TYPEDEF, PDUR_CONST ) gt)
{
#ifdef PDUR_BUFFERPOOL_SUPPORT
    /* Initialise with primary session first */
    P2CONST( PduR_FIFO_Tp_fixed, TYPEDEF, PDUR_CONST ) fifo;
    PduR_TpSessDynPtr  SessionPtr;

    fifo = (gt->buffer);
    /* Buffer pool is used for the connection */
    if (fifo->buffPoolId != 0xFFFF)
    {
        /* Lock required for consistent operation of buffer pool manager */
        SchM_Enter_PduR_LockTpGatewayBuffer();
        /* Release the primary session buffer first */
        SessionPtr = fifo->connectionTable->primarySession;
        PduR_BufferPoolRelease(fifo->buffPoolId, SessionPtr->bufferPtr);
        SessionPtr->bufferPtr = NULL_PTR;
        /* FC_VariationPoint_START */
#ifdef PDUR_QUEUEING_SUPPORT
        /* In case of queue, release the second buffer as well */
        if (gt->TpGwQueueSize == 2)
        {
            SessionPtr = fifo->connectionTable->secondarySession;
            PduR_BufferPoolRelease(fifo->buffPoolId, SessionPtr->bufferPtr);
            SessionPtr->bufferPtr = NULL_PTR;
        }
#endif /* PDUR_QUEUEING_SUPPORT */
        /* FC_VariationPoint_END */
        SchM_Exit_PduR_LockTpGatewayBuffer();
    }
#endif /* PDUR_BUFFERPOOL_SUPPORT */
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
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00830296;CSCRM00850495;CSCRM00878616
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.16.0.0; 1     16.01.2015 BSH4KOR
*   CSCRM00759918   [CUBAS_PduR]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00756289	[PduR] Modify current design in PduR to support buffer pool 
*   and queueing
*   CSCRM00765399	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00754926	[PduR] Support for Buffer Pools in PduR
*   CSCRM00768952	[PduR 4.0] Fix for the defect CSCRM00756928 (Err4473)
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
