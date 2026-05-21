/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:C$
 * $Name______:BswM_Prv_IntrptQueue$
 * $Variant___:AR40.8.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"
#include "Dem.h"
/* Todo version macros not updated in DeM
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
* Function name: void BswM_Prv_IntrptQueueIn ( uint8 requestType_u8, uint16 sourceIndex_u16, uint16 mode_u16  )
* Description: This function inserts the information of the mode in to the interrupt queue.
* Parameter(in) requestType_u8 : The type of the mode request to be stored in the queue.
* Parameter(in) sourceIndex_u16 : The source of the mode request to be stored in the queue.
* Parameter(in) mode_u16 : The mode element to be stored in the queue.
* Return value: None
* Remarks:
***********************************************************/

#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
FUNC(void, BSWM_CODE) BswM_Prv_IntrptQueueIn
(
    VAR(uint8, AUTOMATIC) requestType_u8,
    VAR(uint16, AUTOMATIC) sourceIndex_u16,
    VAR(uint16, AUTOMATIC) mode_u16
)
{
    /* Check if the queue is not full */
    if( BSWM_RB_INTRPTQUEUE_MAXSIZE != BswM_Prv_IntrptQueueSize( ) )
    {
        /* evaluate the index to point to the next element in the queue */
        /* Increment the tail index */
        BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 = BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 + 1;
        /* Once the tail index reaches the end of queue, it automatically resets to 0 */
        if( BSWM_RB_INTRPTQUEUE_MAXSIZE == BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 )
        {
            /* tail index to access the circular queue */
            BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 = 0;
        }

        /* Store the type of the mode request in to the interrupt data buffer */
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.TailIndex_s8].RequestType_u8 = requestType_u8;
        /* Store the source index of the mode request in to the interrupt data buffer */
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.TailIndex_s8].SourceIndex_u16 = sourceIndex_u16;
        /* Store the mode in to the interrupt data buffer */
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.TailIndex_s8].Mode_u16 = mode_u16;
    }
    else /* report to Dem/Det if the queue is full in any scenario */
    {

#ifdef DemConf_DemEventParameter_BSWM_E_INTRPTQUEUE_FULL
         /* Update "DEM_EVENT_STATUS_FAILED" to Dem if the Interrupt data buffer is full */
        Dem_ReportErrorStatus( DemConf_DemEventParameter_BSWM_E_INTRPTQUEUE_FULL, DEM_EVENT_STATUS_FAILED );
#else /*( if DemConf_DemEventParameter_BSWM_E_INTRPTQUEUE_FULL not defined )*/
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* DET if the interrupt queue is full. */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_INTRPTQUEUEIN_API_ID, BSWM_PRV_E_INTRPTQUEUE_LIMIT);
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
#endif /* DemConf_DemEventParameter_BSWM_E_INTRPTQUEUE_FULL */

    }

}

/***********************************************************
* Function name: void BswM_Prv_IntrptQueueOut  ( uint8 *requestType_pu8, uint16 *sourceIndex_pu16, uint16 *mode_pu16 )
* Description: This function pops outs the information of the mode from the interrupt queue.
* Parameter(out) requestType_pu8 : The type of the mode request popped out from the queue.
* Parameter(out) sourceIndex_pu16 : The source index of the mode request popped out from the queue.
* Parameter(out) mode_pu16 : The mode element popped out from the queue
* Return value  E_OK/E_NOT_OK : Successful queue out operation/Queue is empty
* Remarks:
***********************************************************/
FUNC(Std_ReturnType, BSWM_CODE) BswM_Prv_IntrptQueueOut
(
    P2VAR(uint8, AUTOMATIC, BSWM_APPL_DATA) requestType_pu8,
    P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA) sourceIndex_pu16,
    P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA)  mode_pu16
)
{
    VAR(Std_ReturnType, AUTOMATIC) returnVal_u8 = E_OK;

    /* Check if the queue is not empty */
    if( 0 != BswM_Prv_IntrptQueueSize( ) )
    {
        /* pop out the type of the mode request from interrupt data buffer */
        *requestType_pu8 = BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].RequestType_u8;
        /* pop out the source index of the mode request from interrupt data buffer */
        *sourceIndex_pu16 = BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].SourceIndex_u16;
        /* pop out the mode from interrupt data buffer */
        *mode_pu16 = BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].Mode_u16;

        /* Write 0xFF in the interrupt queue after each queue out operation,it helps to identify whether a valid data is available in the queue.*/
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].RequestType_u8 = 0xff;
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].SourceIndex_u16 = 0xff;
        BswM_Prv_BufIntrptQueue_ast[BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8].Mode_u16 = 0xff;

        /* evaluate the index to point to the next element in the queue */
        /* Check if it was the last element in the queue */
        if( BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 == BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 )
        {
            /* reset the head and tail index */
            BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 =  0;
            BswM_Prv_InfoIntrptQueue_st.TailIndex_s8 = -1;

        }
        else
        {
            /* Increment the head index */
            BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 = BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 + 1;
            /* Once the head index reaches the end of queue, it automatically resets to 0 */
            if( BSWM_RB_INTRPTQUEUE_MAXSIZE == BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 )
            {
                /* head index to access the circular queue */
                BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8 = 0;
            }
        }

    }
    else
    {
        returnVal_u8 = E_NOT_OK;
    }

    return returnVal_u8;
}
/***********************************************************
* Function name: uint8 BswM_Prv_IntrptQueueSize ( void )
* Description: This function returns the current size of the interrupt queue.
* Return value  size_u8 : The current size of the queue.
* Remarks:
***********************************************************/
FUNC(uint8, BSWM_CODE) BswM_Prv_IntrptQueueSize
(
    void
)
{
    VAR(sint8, AUTOMATIC) headIndex_s8;
    VAR(sint8, AUTOMATIC) tailIndex_s8;
    VAR(uint8, AUTOMATIC) size_u8 = 0;

    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    headIndex_s8 = BswM_Prv_InfoIntrptQueue_st.HeadIndex_s8;
    tailIndex_s8 = BswM_Prv_InfoIntrptQueue_st.TailIndex_s8;

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    /* behaviour in case of a circular queue scenario and when the queue is not empty */
    if( ( headIndex_s8 > tailIndex_s8 ) && ( tailIndex_s8 != -1 ) )
    {
        size_u8 = (uint8) (( BSWM_RB_INTRPTQUEUE_MAXSIZE - headIndex_s8 ) + ( tailIndex_s8 + 1 ));
    }
    else /* behaviour in case of a linear queue scenario */
    {
        size_u8 = (uint8)  (( tailIndex_s8 - headIndex_s8 ) + 1);
    }

    return size_u8;
}
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 1     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.8.0.0; 0     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.7.0.0; 0     17.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 2     16.07.2014 SIH6KOR
 *   CSCRM00687313 : [CUBAS] Change class of Perl processors from CONFPROC to 
 *   ECUCPROC
 *   CSCRM00652285 : [CUBAS] CDG-SMT identification in BAMF
 *   CSCRM00637449 : [CUBAS] BSWMD/SWCD improvements regarding VendorId and 
 *   CodeDescriptor
 *   CSCRM00637609 : [CUBAS] ARXML files must using the correct encoding.
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842: To Do points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
