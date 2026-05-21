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
 * $Name______:BswM_EcuM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_ECUM_ENABLED
#if ( BSWM_ECUM_ENABLED == TRUE )
#include "Rte_EcuM_Type.h"

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
* Function name: void BswM_EcuM_CurrentState(EcuM_StateType CurrentState)
* Description: Function called by EcuM to indicate the current ECU Operation Mode.
* Parameter CurrentState : The requested ECU Operation Mode
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_EcuM_CurrentState
(
   VAR(EcuM_StateType, AUTOMATIC) CurrentState

)
{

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
#if (BSWM_DEV_ERROR_DETECT == TRUE)
        /* DET if the BSW Mode Manager is not initialized.*/
       (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTST_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
   else
    {
/* ToDo : EcuM_StateType is defined in RTE(Rte_EcuM_type.h) not in EcuM module */
#if (BSWM_DEV_ERROR_DETECT == TRUE)
        if ( ( ECUM_STATE_OFF != CurrentState )
             && ( ECUM_STATE_SLEEP != CurrentState )
             && ( ECUM_STATE_RESET != CurrentState )
           )
        {
            /* DET if the CurrentState is Invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTST_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_ECUMST, (uint16)0, (uint16)CurrentState );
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

                /* Store passed mode indication into global variable */
                BswM_Prv_EcuMMode_u8 = CurrentState;

                if ( FALSE == BswM_Prv_EcuMModeInfo_st.ModeReqVld_bl )
                {
                    BswM_Prv_EcuMModeInfo_st.ModeReqVld_bl = TRUE;
                }

                if ( BSWM_IMMEDIATE != BswM_Prv_EcuMModeInfo_st.ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMST_DEFERRED_BIT_PST, TRUE );
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_EcuMIndication(BSWM_IMMEDIATE); /* all users can be configured in same rule.*/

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
        BswM_Prv_InterruptHandler(BSWM_ECUMCRNTST_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

   return;
}

/***********************************************************
* Function name: void BswM_EcuM_CurrentWakeup(EcuM_WakeupSourceType Source,EcuM_WakeupStatusType State)
* Description: Function called by EcuM to indicate the current state of a wakeup source.
* Parameter source : Wakeup source(s) that changed state.
* Parameter state : The new state of the wakeup source(s)
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_EcuM_CurrentWakeup
(
   VAR(EcuM_WakeupSourceType, AUTOMATIC) Source,
   VAR(EcuM_WakeupStatusType, AUTOMATIC) State
)
{

#if ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 )

    /* Local variables defined for this function. */
    VAR(uint8, AUTOMATIC) idxEcuMWakSrc_u8 = 0;
    VAR(boolean, AUTOMATIC) ecuMWakSrcIdVld_b = FALSE;
    VAR(uint8, AUTOMATIC) idxEcuMAllWakSrc_u8 = 0;
    VAR(boolean, AUTOMATIC) ecuMWakSrcIdSet_b = FALSE;
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
    VAR(boolean, AUTOMATIC) isNorequestInProgress_b = FALSE;
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */

    /* Is BswM initialized ?  */
    if ( FALSE == BswM_Ini_b )
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* DET if the BSW Mode Manager is not initialized.*/
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTWKUP_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Is State valid? */
        if ( ( ECUM_WKSTATUS_NONE != State )
             && ( ECUM_WKSTATUS_PENDING != State )
             && ( ECUM_WKSTATUS_VALIDATED != State )
             && ( ECUM_WKSTATUS_EXPIRED != State )
             && ( ECUM_WKSTATUS_DISABLED != State )
           )
        {
            /* DET if the State is Invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTWKUP_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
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
                /* Loop through all EcuM wakeup source */
                for( idxEcuMAllWakSrc_u8 = 0; idxEcuMAllWakSrc_u8 < 32; idxEcuMAllWakSrc_u8++ )
                {
                    /* Check Wakeup source is set? */
                    ecuMWakSrcIdSet_b = Bfx_GetBit_u32u8_u8( Source, idxEcuMAllWakSrc_u8 );

                    if( FALSE != ecuMWakSrcIdSet_b )
                    {
                        /* Check whether passed EcuM wakeup source is valid and get corresponding table index */
                        ecuMWakSrcIdVld_b = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idEcuMWakSrcTab_cau8[0], BSWM_NO_OF_ECUM_WKP_SOURCES, idxEcuMAllWakSrc_u8, &idxEcuMWakSrc_u8 );

                        /* Passed EcuM wakeup source valid? */
                        if ( FALSE != ecuMWakSrcIdVld_b )
                        {
                            /* Delay the request */
                            /* Store the delayed request in the queue */
                            BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_ECUMWKP, (uint16)idxEcuMWakSrc_u8, (uint16)State );
                        }
                        else
                        {
                            /* DET if the State is Invalid.*/
                            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTWKUP_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
                        }
                    }
                }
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

                /* Loop through all EcuM wakeup source */
                for( idxEcuMAllWakSrc_u8 = 0; idxEcuMAllWakSrc_u8 < 32; idxEcuMAllWakSrc_u8++ )
                {
                    /* Check Wakeup source is set? */
                    ecuMWakSrcIdSet_b = Bfx_GetBit_u32u8_u8( Source, idxEcuMAllWakSrc_u8 );

                    if( FALSE != ecuMWakSrcIdSet_b )
                    {
                        /* Check whether passed EcuM wakeup source is valid and get corresponding table index */
                        ecuMWakSrcIdVld_b = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idEcuMWakSrcTab_cau8[0], BSWM_NO_OF_ECUM_WKP_SOURCES, idxEcuMAllWakSrc_u8, &idxEcuMWakSrc_u8 );

                        /* Passed EcuM wakeup source valid? */
                        if ( FALSE != ecuMWakSrcIdVld_b )
                        {
                            /* Store passed wakeup source state indication into table */
                            BswM_Prv_EcuMWakeup_au8[idxEcuMWakSrc_u8] = State;

                            /* Request is valid? */
                            if ( FALSE == BswM_Prv_EcuMWakeupInfo_ast[idxEcuMWakSrc_u8].ModeReqVld_bl )
                            {
                                /* Set the request state to TRUE */
                                BswM_Prv_EcuMWakeupInfo_ast[idxEcuMWakSrc_u8].ModeReqVld_bl = TRUE;
                            }
                            /* Request is Is Deferred/ Immediate */
                            if ( BSWM_IMMEDIATE != BswM_Prv_EcuMWakeupInfo_ast[idxEcuMWakSrc_u8].ReqProcessing_en )
                            {
                                /* If Deferred request */
                                /* Update deferred request flags. */
                                Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMWKP_DEFERRED_BIT_PST, TRUE );
                                BswM_Prv_Dfrd_EcuMWakeup_ab[idxEcuMWakSrc_u8] = TRUE;
                            }
                            else
                            {
                                /* If Immediate request */
                                BswM_CalcRule_EcuMWakeupSource( idxEcuMAllWakSrc_u8, BSWM_IMMEDIATE ); /* all users can be configured in same rule.*/

#if ( BSWM_PDUGRPSWT_USED == TRUE )
                                BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */

                            }
                        }
                        else
                        {
                            /* DET if the State is Invalid.*/
                            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_ECUMCRNTWKUP_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
                        }
                    }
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
        BswM_Prv_InterruptHandler(BSWM_ECUMCRNTWKUP_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

 /* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) ecuMWakSrcIdVld_b;
#endif   /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no EcuM Wakeup channel is configured */
    (void)Source;
    (void)State;
#endif /* (BSWM_NO_OF_ECUM_WKP_SOURCES > 0) */

    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_ECUM_ENABLED == TRUE ) */
#endif /* BSWM_ECUM_ENABLED */
/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     31.12.2014 CRD5KOR
 *   CSCRM00732917: Todo points
 * 
 * AR40.6.0.0; 2     22.07.2014 GJR1KOR
 *   CSCRM00683086 - Fix for Interrupt Queue Maximum Size > 0
 * 
 * AR40.6.0.0; 1     30.04.2014 GJR1KOR
 *   CSCRM00658955 : Bugfix for EcuM wakeup interrupt handling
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
