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
 * $Name______:BswM_NvM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#ifdef BSWM_NVM_ENABLED
#if ( BSWM_NVM_ENABLED  == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

/***********************************************************
* Function name: void BswM_NvM_CurrentBlockMode( NvM_BlockIdType Block, NvM_RequestResultType CurrentBlockMode )
* Description: Function called by NvM to indicate the current block mode of an NvM block.
*			   To use this function integration code will be needed.
* Parameter Block : The Block that the new NvM Mode corresponds to.
* Parameter CurrentBlockMode : The current block mode of the NvM block.
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_NvM_CurrentBlockMode
(
    VAR(NvM_BlockIdType, AUTOMATIC) Block,
    VAR(NvM_RequestResultType, AUTOMATIC) CurrentBlockMode
)
{

#if ( BSWM_NVM_LIST_DELIMITER > 0 )

    /* Local variables defined for this function. */
    VAR(uint16, AUTOMATIC) idxBlk_u16 = 0;
    VAR(boolean, AUTOMATIC) blkIdVld_b = FALSE;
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
	    (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTBLKMD_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
	else
	{
        /* Check whether passed Block is valid and get corresponding table index */
	    blkIdVld_b = BswM_Prv_CheckGenU16IdVldGetIdx_b( &BswM_Prv_idNvMCrntBlkModeTab_cau16[0], BSWM_NVM_LIST_DELIMITER, Block, &idxBlk_u16 );

#if (BSWM_DEV_ERROR_DETECT == TRUE)
	    /* Is NvM Block is valid? */
	    if ( FALSE == blkIdVld_b )
	    {
	        /* DET if the NvM Block is invalid.*/
	        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTBLKMD_API_ID, BSWM_E_REQ_USER_OUT_OF_RANGE);
	    }
	    else if ( NVM_REQ_RESTORED_FROM_ROM < CurrentBlockMode )
	    {
            /* DET if the Current Block Mode  is invalid.*/
	        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTBLKMD_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
	    }
	    else
#endif /* (BSWM_DEV_ERROR_DETECT == TRUE) */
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_NVMBKMD, (uint16)idxBlk_u16, (uint16)CurrentBlockMode );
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

                BswM_Prv_NvMCrntBlkMode_aen[idxBlk_u16] = CurrentBlockMode;

                if ( FALSE == BswM_Prv_NvMCrntBlkModeInfo_ast[idxBlk_u16].ModeReqVld_bl )
                {
                    BswM_Prv_NvMCrntBlkModeInfo_ast[idxBlk_u16].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_NvMCrntBlkModeInfo_ast[idxBlk_u16].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_NVMBKMD_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_NvMReqCrntBlkMode_ab[idxBlk_u16] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_NvMRequest( Block, BSWM_IMMEDIATE );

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
        BswM_Prv_InterruptHandler(BSWM_NVMCRNTBLKMD_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
( void ) blkIdVld_b;
#endif  /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
	/* To avoid compiler warnings if no block is configured */
    (void)Block;
    (void)CurrentBlockMode;
#endif /* ( BSWM_NVM_LIST_DELIMITER > 0 ) */

    return;
}

/***********************************************************
* Function name: void BswM_NvM_CurrentJobMode( uint8 ServiceId, NvM_RequestResultType CurrentJobMode )
* Description: Function called by NvM to inform the BswM about the current state of a multi block job.
* Parameter ServiceId : Indicates whether the callback refers to multi block services NvM_ReadAll or NvM_WriteAll.
* Parameter CurrentJobMode : Current state of the multi block job indicated by parameter ServiceId..
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_NvM_CurrentJobMode
(
    VAR(uint8, AUTOMATIC) ServiceId,
    VAR(NvM_RequestResultType, AUTOMATIC) CurrentJobMode
)
{

#if ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 )
    /* Local variables defined for this function. */
    VAR(uint8, AUTOMATIC) idxNvMSrv_u8 = 0;
    VAR(boolean, AUTOMATIC) nvmSrvIdVld_bl = FALSE;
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
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTJBMD_API_ID, BSWM_E_NO_INIT );
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        /* Check whether passed Service Id is valid and get corresponding table index */
        nvmSrvIdVld_bl = BswM_Prv_CheckIdVldGetIdx_b( &BswM_Prv_idNvMServTab_cau8[0], BSWM_NO_OF_NVM_SERVICE_IDS, ServiceId, &idxNvMSrv_u8 );

#if ( BSWM_DEV_ERROR_DETECT == TRUE )
        /* Is ServiceId is valid? */
        if ( FALSE == nvmSrvIdVld_bl )
        {
            /* DET if the ServiceId is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTJBMD_API_ID, BSWM_E_REQ_USER_OUT_OF_RANGE );
        }
        else if ( NVM_REQ_RESTORED_FROM_ROM < CurrentJobMode )
        {
            /* DET if the Current Block Mode  is invalid.*/
            (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_NVMCRNTJBMD_API_ID, BSWM_E_REQ_MODE_OUT_OF_RANGE );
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
                BswM_Prv_IntrptQueueIn( BSWM_PRV_ID_NVMJBMD, (uint16)idxNvMSrv_u8, (uint16)CurrentJobMode );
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
                BswM_Prv_NvMCrntJbMode_aen[idxNvMSrv_u8] = CurrentJobMode;

                if ( FALSE == BswM_Prv_NvMCrntJbModeInfo_ast[idxNvMSrv_u8].ModeReqVld_bl )
                {
                    BswM_Prv_NvMCrntJbModeInfo_ast[idxNvMSrv_u8].ModeReqVld_bl = TRUE;
                }
                /* Check for deferred to the processing of the main function of BswM */
                if ( BSWM_IMMEDIATE != BswM_Prv_NvMCrntJbModeInfo_ast[idxNvMSrv_u8].ReqProcessing_en )
                {
                    /* Update deferred request flags. */
                    Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_NVMJBMD_DEFERRED_BIT_PST, TRUE );
                    BswM_Prv_Dfrd_NvMReqCrntJbMode_ab[idxNvMSrv_u8] = TRUE;
                }
                else
                {
                    /* Process Immediate request */
                    BswM_CalcRule_NvMJobModeIndication( ServiceId, BSWM_IMMEDIATE );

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
        BswM_Prv_InterruptHandler(BSWM_NVMCRNTJBMD_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;
#endif /* ( BSWM_DEBUG == TRUE ) */

/* To avoid compiler warnings if BSWM_DEV_ERROR_DETECT is disabled */
#if ( BSWM_DEV_ERROR_DETECT == FALSE )
    ( void ) nvmSrvIdVld_bl;
#endif  /* (BSWM_DEV_ERROR_DETECT == FALSE) */

#else
    /* To avoid compiler warnings if no ServiceId is configured */
    (void)ServiceId;
    (void)CurrentJobMode;
#endif /* ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 ) */

    return;

}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NVM_ENABLED  == TRUE ) */
#endif /*  BSWM_NVM_ENABLED  */
/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     30.10.2014 PMR1KOR
 *   CSCRM00709566- Generic Request user-id table
 * 
 * AR40.6.0.0; 1     16.07.2014 SIH6KOR
 *   CSCRM00687313 : [CUBAS] Change class of Perl processors from CONFPROC to 
 *   ECUCPROC
 *   CSCRM00652285 : [CUBAS] CDG-SMT identification in BAMF
 *   CSCRM00637449 : [CUBAS] BSWMD/SWCD improvements regarding VendorId and 
 *   CodeDescriptor
 *   CSCRM00637609 : [CUBAS] ARXML files must using the correct encoding.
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/
