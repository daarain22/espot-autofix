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
 * $Name______:BswM_EthSM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_ETHSM_ENABLED
#if ( BSWM_ETHSM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

/* Function called by EthSM to indicate its current state. */
/***********************************************************
* Function name: void BswM_EthSM_CurrentState( NetworkHandleType Network, EthSM_NetworkModeStateType CurrentState)
* Description: Function called by EthSM to indicate its current state.
* Parameter Network : The Ethernet channel that the indicated state corresponds to.
* Parameter CurrentState : The current state of the Ethernet channel.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_EthSM_CurrentState
(
    VAR(NetworkHandleType, AUTOMATIC) Network,
    VAR(EthSM_NetworkModeStateType, AUTOMATIC) CurrentState
)
{

#if ( BSWM_NO_OF_ETHSM_CHANNELS > 0 )
    /* Local variables defined for this function. */
    VAR(uint8, AUTOMATIC) idxEthSMChn_u8 = 0;
    VAR(boolean, AUTOMATIC) ethSMChnIdVld_b = FALSE;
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
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ETHSMCRNTST_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else

    {
        /* Check whether passed EthSM channel ID is valid and get corresponding table index */
        ethSMChnIdVld_b = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idEthSMChnTab_cau8[0], BSWM_NO_OF_ETHSM_CHANNELS, Network,
                                                                                &idxEthSMChn_u8 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed EthSM channel ID valid? */
        if ( FALSE == ethSMChnIdVld_b )
        {
            /* DET if the channel ID is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ETHSMCRNTST_API_ID, BSWM_E_REQ_USER_OUT_OF_RANGE );
        }
/* EthSM version used in the project is AR4.1.1, default configuration value is AR4_1_1 */
 #if (BSWM_RB_ETHSM_AR4_1_1_USED == TRUE)
        else if ( ( ETHSM_STATE_OFFLINE != CurrentState )
                    && ( ETHSM_STATE_WAIT_TRCVLINK != CurrentState )
                    && ( ETHSM_STATE_WAIT_ONLINE != CurrentState )
                    && ( ETHSM_STATE_ONLINE != CurrentState )
                    && ( ETHSM_STATE_ONHOLD != CurrentState )
                    && ( ETHSM_STATE_WAIT_OFFLINE != CurrentState )
                )
        {
            /* DET if the CurrentState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ETHSMCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
        }
#else  /*EthSM version used in the project is AR4.0.3 */
        else if ( ( ETHSM_UNINITED != CurrentState )
                  && ( ETHSM_NO_COMMUNICATION != CurrentState )
                  && ( ETHSM_FULL_COMMUNICATION != CurrentState )
                )
        {
            /* DET if the CurrentState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ETHSMCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
        }
#endif /*(BSWM_RB_ETHSM_AR4_1_1_USED == TRUE) */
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_ETHSM, (uint16)idxEthSMChn_u8, (uint16)CurrentState );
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
                BswM_Prv_EthSMChnState_aen[idxEthSMChn_u8] = CurrentState;

                if ( FALSE == BswM_Prv_EthSMStateInfo_ast[idxEthSMChn_u8].ModeReqVld_bl )
                {
                    BswM_Prv_EthSMStateInfo_ast[idxEthSMChn_u8].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_EthSMStateInfo_ast[idxEthSMChn_u8].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ETHSM_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_EthSMState_ab[idxEthSMChn_u8] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_EthSMIndication( Network, BSWM_IMMEDIATE );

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
        BswM_Prv_InterruptHandler(BSWM_ETHSMCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) ethSMChnIdVld_b;
#endif   /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no EthSM channel is configured */
    (void)Network;
    (void)CurrentState;
#endif /* ( BSWM_NO_OF_ETHSM_CHANNELS > 0 ) */

    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_ETHSM_ENABLED == TRUE ) */
#endif /* BSWM_ETHSM_ENABLED */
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
 * AR40.5.0.0; 6     09.01.2014 PMR1KOR
 *   CSCRM00564146: ToDo Points
 * 
 * AR40.5.0.0; 5     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 4     24.12.2013 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 3     02.12.2013 PMR1KOR
 *   CSCRM00578579: Review points are updated
 * 
 * AR40.5.0.0; 2     26.11.2013 PMR1KOR
 *   CSCRM00578579:BSMM with extended states for EthSM according to AR4.1.1
 * 
 * AR40.5.0.0; 1     15.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to support new MemMap concept.
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
