/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:C$
 * $Name______:BswM_Sd$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_SD_ENABLED
#if ( BSWM_SD_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

/***********************************************************
* Function name: void BswM_Sd_CurrentState( uint16 ServiceInstanceID, Sd_StateType CurrentState )
* Description: Function called by Sd to indicate current state of Sd.
* Parameter ServiceInstanceID : ID to identify the Client Service Instance.
* Parameter CurrentState : Current state of the Server Service Instance.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_ClientServiceCurrentState
(
    VAR(uint16, AUTOMATIC) SdClientServiceHandleId,
    VAR(Sd_ClientServiceCurrentStateType, AUTOMATIC) CurrentClientState
)
{

#if ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS  > 0 )
    /* Local variables defined for this function. */
    VAR(uint16, AUTOMATIC) idxSdClnSrvId_u16 = 0;
    VAR(boolean, AUTOMATIC) sdClnSrvIdVld_b = FALSE;
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
    VAR(boolean, AUTOMATIC) isNorequestInProgress_b = FALSE;
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */

    /* Is BswM initialized ? */
    if ( FALSE == BswM_Ini_b )
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* DET if the BSW Mode Manager is not initialized.*/
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDCLNTSRVCRNTST_API_ID, BSWM_E_NO_INIT);
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        /* Check whether passed SdClientServiceHandleId is valid and get corresponding table index */
        sdClnSrvIdVld_b = BswM_Prv_CheckGenU16IdVldGetIdx_b( &BswM_Prv_idSdClientServiceTab_cau16[0], BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS, SdClientServiceHandleId, &idxSdClnSrvId_u16 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed SdClientServiceHandleId is valid? */
        if (FALSE == sdClnSrvIdVld_b)
        {
            /* Do Nothing */
        }
        /* Passed Sd CurrentClientState is valid? */
        else if ( ( SD_CLIENT_SERVICE_DOWN != CurrentClientState )
                && ( SD_CLIENT_SERVICE_AVAILABLE != CurrentClientState )
                )
        {
            /* DET if the CurrentClientState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDCLNTSRVCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
        }
        else
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
        {

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

            /* Enter critical section */
            SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

            /* Check that no request is in progress */
            isNorequestInProgress_b = BswM_Prv_isNoReqstInProgressAndSetNewReqst_b();

            if( FALSE == isNorequestInProgress_b ) /* request in progress */
            {
                /* Delay the request */
                /* Store the delayed request in the queue */
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_SDCLNSRV, (uint16)idxSdClnSrvId_u16, (uint16)CurrentClientState );
            }

            /* Exit critical section */
            SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

            if( TRUE == isNorequestInProgress_b )  /* No request in progress */
            {
                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

                /* copy to the global variables */
                BswM_Prv_StateSdClientService_aen[idxSdClnSrvId_u16] = CurrentClientState;

                if ( FALSE == BswM_Prv_SdClientServiceInfo_ast[idxSdClnSrvId_u16].ModeReqVld_bl )
                {
                    BswM_Prv_SdClientServiceInfo_ast[idxSdClnSrvId_u16].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_SdClientServiceInfo_ast[idxSdClnSrvId_u16].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDCLNSRV_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_SdClientService_ab[idxSdClnSrvId_u16] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_SdClientServiceCurrentState( SdClientServiceHandleId, BSWM_IMMEDIATE );

#if ( BSWM_PDUGRPSWT_USED == TRUE )
                    BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */

                }

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

                /* Clear the immediate request in progress flag */
                BswM_Prv_FlgNewReqstProgress_b = FALSE;
            }

            /* Check Whether deferred request processing was delayed */
            if( TRUE == BswM_Prv_FlgDelayDeferredReqst_b )
            {
                BswM_Prv_DfrdReqst(); /* Call the deferred request processing function */
            }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

        }
    }

#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
        /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM */
        BswM_Prv_InterruptHandler(BSWM_SDCLNTSRVCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) sdClnSrvIdVld_b;
#endif

#else
    /* To avoid compiler warnings if no SdClientServiceHandleId is configured */
    (void)SdClientServiceHandleId;
    (void)CurrentClientState;
#endif /* ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 ) */

    return;
}



/***********************************************************
* Function name: void BswM_Sd_ConsumedEventGroupCurrentState( uint16 SdConsumedEventGroupHandleId, Sd_ConsumedEventGroupCurrentStateType ConsumedEventGroupState )
* Description: Function called by Service Discovery to indicate current status of the Consumed Eventgroup (available/down).
* Parameter SdConsumedEventGroupHandleId : HandleId to identify the Consumed Eventgroup.
* Parameter ConsumedEventGroupState : Status of the Consumed Eventgroup.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_ConsumedEventGroupCurrentState
(
    VAR(uint16, AUTOMATIC) SdConsumedEventGroupHandleId,
    VAR(Sd_ConsumedEventGroupCurrentStateType, AUTOMATIC) ConsumedEventGroupState
)
{

#if ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS  > 0 )
    /* Local variables defined for this function. */
    VAR(uint16, AUTOMATIC) idxSdCnsEvGrpId_u16 = 0;
    VAR(boolean, AUTOMATIC) sdCnsEvGrpIdVld_b = FALSE;
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
    VAR(boolean, AUTOMATIC) isNorequestInProgress_b = FALSE;
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */

    /* Is BswM initialized ? */
    if ( FALSE == BswM_Ini_b )
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* DET if the BSW Mode Manager is not initialized.*/
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDCNSEVGRPCRNTST_API_ID, BSWM_E_NO_INIT);
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        /* Check whether passed SdConsumedEventGroupHandleId is valid and get corresponding table index */
        sdCnsEvGrpIdVld_b = BswM_Prv_CheckGenU16IdVldGetIdx_b( &BswM_Prv_idSdConsumedEventGroupTab_cau16[0], BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS, SdConsumedEventGroupHandleId, &idxSdCnsEvGrpId_u16 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed SdConsumedEventGroupHandleId is valid? */
        if (FALSE == sdCnsEvGrpIdVld_b)
        {
            /* Do Nothing */
        }
        /* Passed Sd ConsumedEventGroupState is valid? */
        else if ( ( SD_CONSUMED_EVENTGROUP_DOWN != ConsumedEventGroupState )
                && ( SD_CONSUMED_EVENTGROUP_AVAILABLE != ConsumedEventGroupState )
                )
        {
            /* DET if the ConsumedEventGroupState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDCNSEVGRPCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
        }
        else
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
        {

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

            /* Enter critical section */
            SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

            /* Check that no request is in progress */
            isNorequestInProgress_b = BswM_Prv_isNoReqstInProgressAndSetNewReqst_b();

            if( FALSE == isNorequestInProgress_b ) /* request in progress */
            {
                /* Delay the request */
                /* Store the delayed request in the queue */
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_SDCNSEVGRP, (uint16)idxSdCnsEvGrpId_u16, (uint16)ConsumedEventGroupState );
            }

            /* Exit critical section */
            SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

            if( TRUE == isNorequestInProgress_b )  /* No request in progress */
            {
                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

                /* copy to the global variables */
                BswM_Prv_StateSdConsumedEventGroup_aen[idxSdCnsEvGrpId_u16] = ConsumedEventGroupState;

                if ( FALSE == BswM_Prv_SdConsumedEventGroupInfo_ast[idxSdCnsEvGrpId_u16].ModeReqVld_bl )
                {
                    BswM_Prv_SdConsumedEventGroupInfo_ast[idxSdCnsEvGrpId_u16].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_SdConsumedEventGroupInfo_ast[idxSdCnsEvGrpId_u16].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDCNSEVGRP_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_SdConsumedEventGroup_ab[idxSdCnsEvGrpId_u16] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_SdConsumedEventGroupCurrentState( SdConsumedEventGroupHandleId, BSWM_IMMEDIATE );

#if ( BSWM_PDUGRPSWT_USED == TRUE )
                    BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */

                }

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

                /* Clear the immediate request in progress flag */
                BswM_Prv_FlgNewReqstProgress_b = FALSE;
            }

            /* Check Whether deferred request processing was delayed */
            if( TRUE == BswM_Prv_FlgDelayDeferredReqst_b )
            {
                BswM_Prv_DfrdReqst(); /* Call the deferred request processing function */
            }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

        }
    }

#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
        /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM */
        BswM_Prv_InterruptHandler(BSWM_SDCNSEVGRPCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) sdCnsEvGrpIdVld_b;
#endif  /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no SdConsumedEventGroupHandleId is configured */
    (void)SdConsumedEventGroupHandleId;
    (void)ConsumedEventGroupState;
#endif /* ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 ) */

    return;
}


/***********************************************************
* Function name: void BswM_Sd_EventHandlerCurrentState( uint16 SdEventHandlerHandleId, Sd_EventHandlerCurrentStateType EventHandlerStatus )
* Description: Function called by Service Discovery to indicate current status of the EventHandler (requested/released).
* Parameter SdEventHandlerHandleId : HandleId to identify the EventHandler.
* Parameter EventHandlerStatus : Status of the EventHandler.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_EventHandlerCurrentState
(
    VAR(uint16, AUTOMATIC) SdEventHandlerHandleId,
    VAR(Sd_EventHandlerCurrentStateType, AUTOMATIC) EventHandlerStatus
)
{

#if ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS  > 0 )
    /* Local variables defined for this function. */
    VAR(uint16, AUTOMATIC) idxSdEvHanId_u16 = 0;
    VAR(boolean, AUTOMATIC) sdEvHanIdVld_b = FALSE;
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
    VAR(boolean, AUTOMATIC) isNorequestInProgress_b = FALSE;
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */

    /* Is BswM initialized ? */
    if ( FALSE == BswM_Ini_b )
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* DET if the BSW Mode Manager is not initialized.*/
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDEVHANCRNTST_API_ID, BSWM_E_NO_INIT);
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        /* Check whether passed SdEventHandlerHandleId is valid and get corresponding table index */
        sdEvHanIdVld_b = BswM_Prv_CheckGenU16IdVldGetIdx_b( &BswM_Prv_idSdEventHandleTab_cau16[0], BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS, SdEventHandlerHandleId, &idxSdEvHanId_u16 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed SdEventHandlerHandleId is valid? */
        if (FALSE == sdEvHanIdVld_b)
        {
            /* Do Nothing */
        }
        /* Passed Sd EventHandlerStatus is valid? */
        else if ( ( SD_EVENT_HANDLER_RELEASED != EventHandlerStatus )
                && ( SD_EVENT_HANDLER_REQUESTED != EventHandlerStatus )
                )
        {
            /* DET if the EventHandlerStatus is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_SDEVHANCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
        }
        else
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
        {

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

            /* Enter critical section */
            SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

            /* Check that no request is in progress */
            isNorequestInProgress_b = BswM_Prv_isNoReqstInProgressAndSetNewReqst_b();

            if( FALSE == isNorequestInProgress_b ) /* request in progress */
            {
                /* Delay the request */
                /* Store the delayed request in the queue */
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_SDEVHAN, (uint16)idxSdEvHanId_u16, (uint16)EventHandlerStatus );
            }

            /* Exit critical section */
            SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

            if( TRUE == isNorequestInProgress_b )  /* No request in progress */
            {
                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

                /* copy to the global variables */
                BswM_Prv_StateSdEventHandler_aen[idxSdEvHanId_u16] = EventHandlerStatus;

                if ( FALSE == BswM_Prv_SdEventHandlerInfo_ast[idxSdEvHanId_u16].ModeReqVld_bl )
                {
                    BswM_Prv_SdEventHandlerInfo_ast[idxSdEvHanId_u16].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_SdEventHandlerInfo_ast[idxSdEvHanId_u16].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDEVHAN_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_SdEventHandler_ab[idxSdEvHanId_u16] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_SdEventHandlerCurrentState( SdEventHandlerHandleId, BSWM_IMMEDIATE );

#if ( BSWM_PDUGRPSWT_USED == TRUE )
                    BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */

                }

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

                /* Check if any requests are delayed */
                if ( 0 != BswM_Prv_IntrptQueueSize() )
                {
                    BswM_Prv_ProcessDelayedReqst();
                }

                /* Clear the immediate request in progress flag */
                BswM_Prv_FlgNewReqstProgress_b = FALSE;
            }

            /* Check Whether deferred request processing was delayed */
            if( TRUE == BswM_Prv_FlgDelayDeferredReqst_b )
            {
                BswM_Prv_DfrdReqst(); /* Call the deferred request processing function */
            }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

        }
    }

#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
        /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM */
        BswM_Prv_InterruptHandler(BSWM_SDEVHANCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) sdEvHanIdVld_b;
#endif  /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no SdEventHandlerHandleId is configured */
    (void)SdEventHandlerHandleId;
    (void)EventHandlerStatus;
#endif /* ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 ) */

    return;
}


#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"


#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* BSWM_SD_ENABLED */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     17.07.2015 GJR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * AR40.5.0.0; 4     09.01.2014 PMR1KOR
 *   CSCRM00564146: ToDo Points
 * 
 * AR40.5.0.0; 3     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 2     24.12.2013 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 1     15.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to support new MemMap concept.
 * 
 * AR40.4.0.0; 5     05.07.2013 GJR1KOR
 *   Updated findings for Interrupt handling
 * 
 * AR40.4.0.0; 4     01.07.2013 GJR1KOR
 *   Updated SD findings and fixes for interrupt handling.
 * 
 * AR40.4.0.0; 3     28.06.2013 GJR1KOR
 *   CSCRM00526020 - Updates for ServiceDiscovery Interface
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
