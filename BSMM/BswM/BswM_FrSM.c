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
 * $Name______:BswM_FrSM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_FRSM_ENABLED
#if ( BSWM_FRSM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

/* Function called by FrSM to indicate its current state. */
/***********************************************************
* Function name: void BswM_FrSM_CurrentState( NetworkHandleType Network, FrSM_BswM_StateType CurrentState)
* Description: Function called by FrSM to indicate its current state.
* Parameter Network : The FlexRay cluster that the indicated state corresponds to.
* Parameter CurrentState : The corrent state of the FlexRay cluster.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_FrSM_CurrentState
(
    VAR(NetworkHandleType, AUTOMATIC) Network,
    VAR(FrSM_BswM_StateType, AUTOMATIC) CurrentState
)
{

#if ( BSWM_NO_OF_FRSM_CHANNELS > 0 )
    /* Local variables defined for this function. */
    VAR(uint8, AUTOMATIC) idxFrSMChn_u8 = 0;
    VAR(boolean, AUTOMATIC) frSMChnIdVld_b = FALSE;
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
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_FRSMCRNTST_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        /* Check whether passed FrSM channel ID is valid and get corresponding table index */
        frSMChnIdVld_b = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idFrSMChnTab_cau8[0], BSWM_NO_OF_FRSM_CHANNELS, Network, &idxFrSMChn_u8 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed FrSM channel ID is valid? */
        if ( FALSE == frSMChnIdVld_b )
        {
            /* DET if the channel ID is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_FRSMCRNTST_API_ID, BSWM_E_REQ_USER_OUT_OF_RANGE );
        }
        /* Passed FrSM Current State is valid? */
        else if ( ( FRSM_BSWM_READY != CurrentState )
                  && ( FRSM_BSWM_READY_ECU_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_STARTUP != CurrentState )
                  && ( FRSM_BSWM_STARTUP_ECU_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_WAKEUP != CurrentState )
                  && ( FRSM_BSWM_HALT_REQ != CurrentState )
                  && ( FRSM_BSWM_HALT_REQ_ECU_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_KEYSLOT_ONLY != CurrentState )
                  && ( FRSM_BSWM_KEYSLOT_ONLY_ECU_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_ONLINE != CurrentState )
                  && ( FRSM_BSWM_ONLINE_ECU_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_ONLINE_PASSIVE != CurrentState )
                  && ( FRSM_BSWM_ONLINE_PASSIVE_ECU_PASSIVE != CurrentState )
               )
        {
            /* DET if the CurrentState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_FRSMCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_FRSM, (uint16)idxFrSMChn_u8, (uint16)CurrentState );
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
                BswM_Prv_FrSMChnState_aen[idxFrSMChn_u8] = CurrentState;

                if ( FALSE == BswM_Prv_FrSMStateInfo_ast[idxFrSMChn_u8].ModeReqVld_bl )
                {
                    BswM_Prv_FrSMStateInfo_ast[idxFrSMChn_u8].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_FrSMStateInfo_ast[idxFrSMChn_u8].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_FRSM_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_FrSMState_ab[idxFrSMChn_u8] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_FrSMIndication( Network, BSWM_IMMEDIATE );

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
        BswM_Prv_InterruptHandler(BSWM_FRSMCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) frSMChnIdVld_b;
#endif   /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no FrSM channel is configured */
    (void)Network;
    (void)CurrentState;
#endif /* ( BSWM_NO_OF_FRSM_CHANNELS > 0 ) */

    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_FRSM_ENABLED == TRUE ) */
#endif /* BSWM_FRSM_ENABLED */
/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842: To Do points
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
 * AR40.4.0.0; 4     05.07.2013 GJR1KOR
 *   Updated findings for Interrupt handling
 * 
 * AR40.4.0.0; 3     01.07.2013 GJR1KOR
 *   Updated SD findings and fixes for interrupt handling.
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
