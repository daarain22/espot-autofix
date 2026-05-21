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
 * $Name______:BswM_DCM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_DCM_ENABLED
#if ( BSWM_DCM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/


/* Function called by DCM to inform the BswM about the current state of the communication mode. */
/***********************************************************
* Function name: void BswM_Dcm_CommunicationMode_CurrentState( NetworkHandleType Network, Dcm_CommunicationModeType RequestedMode )
* Description: Function called by DCM to inform the BswM about the current state of the communication mode.
* Parameter Network : The communication channel that the diagnostic mode corresponds to.
* Parameter RequestedMode : The requested diagnostic communication mode.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Dcm_CommunicationMode_CurrentState
(
    VAR(NetworkHandleType, AUTOMATIC) Network,
    VAR(Dcm_CommunicationModeType, AUTOMATIC) RequestedMode
)
{

#if ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 )
    /* Local variables defined for this function. */
    VAR(uint8, AUTOMATIC) idxDcmComMChn_u8 = 0;
    VAR(boolean, AUTOMATIC) dcmChnIdVld_b = FALSE;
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
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_DCMREQCOMMODE_API_ID, BSWM_E_NO_INIT );
#endif /* (BSWM_DEV_ERROR_DETECT == TRUE) */
    }
    else
    {
        /* Check whether passed Network ID is valid and get corresponding table index */
        dcmChnIdVld_b = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idDcmComMChnTab_cau8[0], BSWM_NO_OF_DCMCOMM_CHANNELS, Network, &idxDcmComMChn_u8 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Passed Network ID  is valid? */
        if ( FALSE == dcmChnIdVld_b )
        {
            /* DET if the Network ID is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_DCMREQCOMMODE_API_ID, BSWM_E_REQ_USER_OUT_OF_RANGE );
        }
        else if ( ( DCM_ENABLE_RX_TX_NORM != RequestedMode )
                  && ( DCM_ENABLE_RX_DISABLE_TX_NORM != RequestedMode )
                  && ( DCM_DISABLE_RX_ENABLE_TX_NORM != RequestedMode )
                  && ( DCM_DISABLE_RX_TX_NORMAL != RequestedMode )
                  && ( DCM_ENABLE_RX_TX_NM != RequestedMode )
                  && ( DCM_ENABLE_RX_DISABLE_TX_NM != RequestedMode )
                  && ( DCM_DISABLE_RX_ENABLE_TX_NM != RequestedMode )
                  && ( DCM_DISABLE_RX_TX_NM != RequestedMode )
                  && ( DCM_ENABLE_RX_TX_NORM_NM != RequestedMode )
                  && ( DCM_ENABLE_RX_DISABLE_TX_NORM_NM != RequestedMode )
                  && ( DCM_DISABLE_RX_ENABLE_TX_NORM_NM != RequestedMode )
                  && ( DCM_DISABLE_RX_TX_NORM_NM != RequestedMode )
                 )
        {
            /* DET if the CurrentState is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_DCMREQCOMMODE_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_DCMCOM, (uint16)idxDcmComMChn_u8, (uint16)RequestedMode );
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
                BswM_Prv_DcmComMode_aen[idxDcmComMChn_u8] = RequestedMode;

                if ( FALSE == BswM_Prv_DcmComModeInfo_ast[idxDcmComMChn_u8].ModeReqVld_bl )
                {
                    BswM_Prv_DcmComModeInfo_ast[idxDcmComMChn_u8].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_DcmComModeInfo_ast[idxDcmComMChn_u8].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_DCMCOM_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_DcmReqComMode_ab[idxDcmComMChn_u8] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_DcmComModeRequest( Network, BSWM_IMMEDIATE );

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
        BswM_Prv_InterruptHandler(BSWM_DCMREQCOMMODE_API_ID);
    }
    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) dcmChnIdVld_b;
#endif   /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no DCM channel is configured */
    (void)Network;
    (void)RequestedMode;
#endif /* (BSWM_NO_OF_DCMCOMM_CHANNELS > 0) */

    return;
}

/* This function is called by the DCM in order to report an updated application. */
/***********************************************************
* Function name: void BswM_Dcm_ApplicationUpdated( void )
* Description: Function called by the DCM in order to report an updated application.
* Parameter : None
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Dcm_ApplicationUpdated
(
    void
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
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_DCMAPPUPDT_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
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
            BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_DCMAPP, (uint16)0, (uint16)1 );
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

            /* Set BswM_Prv_DcmAppUpdInd_b flag to true when this API get called */
            BswM_Prv_DcmAppUpdInd_b = TRUE;

            if ( FALSE == BswM_Prv_DcmAppUpdIndModeInfo_st.ModeReqVld_bl )
            {
                BswM_Prv_DcmAppUpdIndModeInfo_st.ModeReqVld_bl = TRUE;
            }
            /* Check for deferred to the processing of the main function of BswM */
            if ( BSWM_IMMEDIATE != BswM_Prv_DcmAppUpdIndModeInfo_st.ReqProcessing_en )
            {
                /* Update deferred request flags. */
                Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_DCMAPP_DEFERRED_BIT_PST, TRUE );
            }
            else
            {
                /* Process Immediate request */
                BswM_CalcRule_DcmApplicationUpdatedIndication( BSWM_IMMEDIATE);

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

#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
         /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM */
        BswM_Prv_InterruptHandler(BSWM_DCMAPPUPDT_API_ID);
    }
    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */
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
 * AR40.5.0.0; 5     09.01.2014 PMR1KOR
 *   CSCRM00564146: ToDo Points
 * 
 * AR40.5.0.0; 4     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 3     24.12.2013 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 2     19.12.2013 PMR1KOR
 *   CSCRM00602556-Fix Case-Sensitive Findings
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
