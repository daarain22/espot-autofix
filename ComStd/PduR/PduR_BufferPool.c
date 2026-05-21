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
* $Name______:PduR_BufferPool$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "PduR.h"
#include "PduR_BufferPool.h"

// pbt2kor : Consistent naming convention not followed for buffer pool code !! Everything should begin with PduR_BufferPool_ OR PduRBufferPool_
// dpt6kor : changes made accordingly!
#if defined(PDUR_BUFFERPOOL_SUPPORT)

P2CONST(PduR_BufferPool_ConfigType, PDUR_VAR, PDUR_APPL_CONST) PduR_Global_BufferPoolPtr;

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

FUNC( void, PDUR_CODE ) PduR_BufferPoolInit(P2CONST( PduR_BufferPool_ConfigType, AUTOMATIC, PDUR_APPL_CONST ) BuffPoolConfigPtr)
{
    /* Start: Variable declaration */
    PduR_BufferPool_FixedPtr BufferPoolConstPtr;
    uint8 BufferPool_Idx;
    PduRBufferPoolLengthType PoolBuffer_Idx;    /* Local variable which holds each buffer's index inside the buffer pool */
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    PduR_Global_BufferPoolPtr = BuffPoolConfigPtr;
    BufferPoolConstPtr = PDUR_GW_TP_BASE_BUFFERPOOL_FIXED;
    /* End: Variable Initialization */

    /* Loop through all the buffer pools */
    for(BufferPool_Idx = 0; BufferPool_Idx < PDUR_NUM_BUFFERPOOL; BufferPool_Idx++)
    {
        /* Start: Variable declaration */
        PduR_BufferPool_DynamicPtr BufferPoolDynPtr;
        PduR_PoolBuffer_DynamicPtr PoolBufferDynPtr;
        PduR_PoolBuffer_FixedPtr PoolBufferFixedPtr;
        /* End: Variable declaration */

        /* Start: Variable Initialization */
        BufferPoolDynPtr = BufferPoolConstPtr[BufferPool_Idx].bufferPoolDyn;
		PoolBufferDynPtr = BufferPoolConstPtr[BufferPool_Idx].poolBufferDyn;
		PoolBufferFixedPtr = BufferPoolConstPtr[BufferPool_Idx].poolBufferConst;
        /* End: Variable Initialization */

        /* Loop through all the buffers inside individual buffer pool */
        for(PoolBuffer_Idx = 0; PoolBuffer_Idx < BufferPoolConstPtr[BufferPool_Idx].totalBuffersInPool; PoolBuffer_Idx++)
            {
            /* Assign the index value to the first byte of the buffer,
             * which will be used in PduR_BufferPoolRelease API to release
             */
                PoolBufferFixedPtr[PoolBuffer_Idx].poolBufferPtr[0] = (uint8)PoolBuffer_Idx;
                PoolBufferDynPtr[PoolBuffer_Idx].poolBufferStatus = TRUE;
            }
        /* Update the no.of free buffers with the total no.of buffers inside the buffer pool */
        BufferPoolDynPtr->freeBuffersInPool = BufferPoolConstPtr[BufferPool_Idx].totalBuffersInPool;
    }

}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_BufferPoolRequest(VAR(PduIdType, AUTOMATIC) BuffPoolId, VAR(PduLengthType, AUTOMATIC) TpSduLength, P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr, P2VAR( uint8, TYPEDEF, PDUR_VAR ) *bufferPtr)
{
    /* Start: Variable declaration */
    PduR_BufferPool_FixedPtr BufferPoolConstPtr;
    PduR_BufferPool_DynamicPtr BufferPoolDynPtr;
    PduRBufferPoolLengthType    FreeBuffersInPool;
    VAR(BufReq_ReturnType, AUTOMATIC)  rtn;
    PduRBufferPoolLengthType PoolBuffer_Idx;    /* Local variable which holds each buffer's index inside the buffer pool */
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    BufferPoolConstPtr = PDUR_GW_TP_BASE_BUFFERPOOL_FIXED + BuffPoolId;
    BufferPoolDynPtr = BufferPoolConstPtr->bufferPoolDyn;
    FreeBuffersInPool = BufferPoolDynPtr->freeBuffersInPool;
    rtn = BUFREQ_OK;
    /* End: Variable Initialization */

	/* check if the requested length is less than maximum buffer length in the pool */
    if(TpSduLength <= BufferPoolConstPtr->maxBufferSize)
    {
        /* Request the buffer pool for the buffer if there is atleast one free buffer available */
        if(FreeBuffersInPool > 0)
        {
            /*Loop through all the free buffers inside the buffer pool*/
            for(PoolBuffer_Idx = 0; PoolBuffer_Idx < BufferPoolConstPtr->totalBuffersInPool; PoolBuffer_Idx++)
            {
                /*Linear search for the buffer inside the buffer pool*/
                /* First step: To check with requested length with buffer length and buffer status has to be checked*/
                if((TpSduLength <= BufferPoolConstPtr->poolBufferConst[PoolBuffer_Idx].poolBufferLength) && (BufferPoolConstPtr->poolBufferDyn[PoolBuffer_Idx].poolBufferStatus == TRUE))
                {
                        /* Copy the allocated buffer's length into bufferSizePtr out parameter */
                        *bufferSizePtr = BufferPoolConstPtr->poolBufferConst[PoolBuffer_Idx].poolBufferLength;
                        /* Copy the allocated buffer's pointer into bufferPtr out parameter, this is the actual buffer to be used for gatewaying */
                        *bufferPtr = &(BufferPoolConstPtr->poolBufferConst[PoolBuffer_Idx].poolBufferPtr[1]);
                        /* Reset the buffer's status flag */
                        BufferPoolConstPtr->poolBufferDyn[PoolBuffer_Idx].poolBufferStatus = FALSE;
                        /* Decrement the count of free buffer's after allocating */
                        FreeBuffersInPool--;
                        BufferPoolDynPtr->freeBuffersInPool = FreeBuffersInPool;
                        /* Requested length is allocated, hence return BUFREQ_OK*/
                        rtn = BUFREQ_OK;
                        /* Once we get the buffer, exit from the loop */
                        break;
                }/*end: (TpSduLength <= FixedPtr->poolBufferConst[index].poolBufferLength && FixedPtr->poolBufferDyn[index].poolBufferStatus == TRUE) */
                else
                {
                    /* All the buffer's inside the buffer pool are occupied */
                    rtn = BUFREQ_E_BUSY;
                }
            }/*end: for(index = 0; index < FreeBuffersInPool; index++)*/
        }/* end: if(FreeBuffersInPool > 0) */
        else
        {
            rtn = BUFREQ_E_BUSY;
        }
    }/*end: if(TpSduLength <= FixedPtr->maxBufferSize) */
    else
    {
        rtn = BUFREQ_E_OVFL;
    }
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

FUNC( void, PDUR_CODE ) PduR_BufferPoolRelease(VAR(PduIdType, AUTOMATIC) BuffPoolId, P2CONST( uint8, TYPEDEF, PDUR_VAR ) bufferPtr)
{
    /* Start: Variable declaration */
    PduR_BufferPool_FixedPtr BufferPoolConstPtr;
    PduR_BufferPool_DynamicPtr BufferPoolDynPtr;
    PduRBufferPoolLengthType    FreeBuffersInPool;
    PduRBufferPoolLengthType PoolBuffer_Idx;    /* Local variable which holds each buffer's index inside the buffer pool */
    /* End: Variable declaration */

    /* Start: Variable Initialization */
    BufferPoolConstPtr = PDUR_GW_TP_BASE_BUFFERPOOL_FIXED + BuffPoolId;
    BufferPoolDynPtr = BufferPoolConstPtr->bufferPoolDyn;
    FreeBuffersInPool = BufferPoolDynPtr->freeBuffersInPool;
    /* End: Variable Initialization */

    /* This check is done, in case if an unexpected TxConfirmation is called,
     * Then buffer release has to happen only if it is acquired */
    if(bufferPtr != NULL_PTR)
        {
            /* Copy the first byte of the buffer to find the index of the buffer inside the buffer pool */
            bufferPtr--;
            PoolBuffer_Idx = bufferPtr[0];

            /* Reset the buffer's status flag */
            BufferPoolConstPtr->poolBufferDyn[PoolBuffer_Idx].poolBufferStatus = TRUE;
            /*Increment the free buffer counter*/
            FreeBuffersInPool++;
            BufferPoolDynPtr->freeBuffersInPool = FreeBuffersInPool;
        }

}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* End: #if defined(PDUR_BUFFERPOOL_SUPPORT) */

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
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
