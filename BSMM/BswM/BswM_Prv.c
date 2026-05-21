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
 * $Name______:BswM_Prv$
 * $Variant___:AR40.8.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
</BASDKey>*/


/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM_Prv.h"
#include "NvM.h"
/* Todo version macros not updated in NvM
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) || (NVM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) || (NVM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
*/
/******************************************************************************/

/* DEFINITION OF LOCAL MACROS */

/******************************************************************************/

/* DEFINITION OF LOCAL TYPES */

/******************************************************************************/

/* DECLARATION OF LOCAL FUNCTIONS */

/******************************************************************************/

/* DEFINITION OF LOCAL VARIABLES */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANTS */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANT POINTER TABLES */

/******************************************************************************/

/* DEFINITION OF GLOBAL VARIABLES */

#define BSWM_START_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"

/* To update deferred request flags. */
/* A single bit is assigned for each mode request source */
/* Eg: Bit0 is assigned for BswM_CanSM_CurrentState & it will be set when CanSM deferred request is recived. */
/*     To access this bit BSWM_CANSM_DEFERRED Macro will be used */
VAR(uint32, BSWM_VAR) BswM_Prv_DfrdReqst_u32;

#define BSWM_STOP_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"

/* BswM makes use of three separate flags for New Mode request, Deferred request processing and
 * Delayed request processing. The flags are set and cleared respectively during each of these operations*/
#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

VAR(boolean, BSWM_VAR) BswM_Prv_flgDelayedReqstProgress_b;
VAR(boolean, BSWM_VAR) BswM_Prv_flgDeferredReqstProgress_b;
VAR(boolean, BSWM_VAR) BswM_Prv_FlgNewReqstProgress_b;
VAR(boolean, BSWM_VAR) BswM_Prv_FlgDelayDeferredReqst_b;

#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

/*ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )
#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"

VAR( uint8, BSWM_VAR ) BswM_Prv_ctrInterrupt_u8;

#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

VAR( uint8, BSWM_VAR ) BswM_Rb_ctrInterrupt_au8[2];

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"
#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /* BSWM_DEBUG */

/******************************************************************************/

/* DEFINITION OF GLOBAL APIs */

/******************************************************************************/

/***********************************************************
* Function name: void BswM_Prv_InterruptHandler(uint8 api)
* Description: Internal function to write into NvM Blcok when deferred request is interrupted.
* Parameter: api
* Return value: None
* Remarks:
***********************************************************/
#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Prv_InterruptHandler(uint8 api)
{
    BswM_Rb_ctrInterrupt_au8[0]++;
    BswM_Rb_ctrInterrupt_au8[1] = api;
    (void)NvM_SetRamBlockStatus( NvMConf_NvMBlockDescriptor_BSWM_CFG_NVM_BLOCK, TRUE );
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /*  BSWM_DEBUG */

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
* Function name: void BswM_Prv_DfrdReqst(void)
* Description: Internal function to check from which mode request deferred request is recieved.
* Parameter: None
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Prv_DfrdReqst(void)
{
    VAR(boolean, AUTOMATIC) result_DfrdStatus_b;
#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
    VAR(boolean, AUTOMATIC) isNorequestInProgress_b = FALSE;
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )
    /*BswM_Prv_ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
    BswM_Prv_ctrInterrupt_u8 ++;
#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /* BSWM_DEBUG */

#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    /* Check that no request is in progress */
    isNorequestInProgress_b = BswM_Prv_isNoReqstInProgressAndSetDeferredReqst_b();

    if( FALSE == isNorequestInProgress_b ) /* request in progress */
    {
        /* Delay deferred request processing */
        /* Set a flag to indicate that deferred request processing has been delayed */
        BswM_Prv_FlgDelayDeferredReqst_b = TRUE;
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
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */


#ifdef BSWM_NO_OF_RULES
#if (BSWM_NO_OF_RULES > 0)
        /* Any Deferred request is received? */
        if ( 0 != BswM_Prv_DfrdReqst_u32 )
        {

            /* before starting with Rule evaluation, clear the flag meaning no Rule is executed yet */
            BswM_Cfg_ClearFlgDrfdRuleExecuted();

#ifdef BSWM_DCM_ENABLED
#if ( BSWM_DCM_ENABLED == TRUE )

#if ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 )

            /* DCM Communication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_DCMCOM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_DCMCOM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for DCM Com mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_DCMCOMM_CHANNELS, &BswM_Prv_Dfrd_DcmReqComMode_ab[0], BSWM_DCMCOM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 ) */

            /* DCM Application Updated request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_DCMAPP_DEFERRED_BIT_PST );

            /* Flag is set? */
            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_DCMAPP_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for DCM Application Update request */
                BswM_CalcRule_DcmApplicationUpdatedIndication(BSWM_DEFERRED);
            }

#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */

#ifdef BSWM_CANSM_ENABLED
#if ( BSWM_CANSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_CANSM_CHANNELS > 0 )

            /* CanSM request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_CANSM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_CANSM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for CanSM */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_CANSM_CHANNELS, &BswM_Prv_Dfrd_CanSMState_ab[0], BSWM_CANSM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_CANSM_CHANNELS > 0 ) */

#endif /* ( BSWM_CANSM_ENABLED == TRUE ) */
#endif /* BSWM_CANSM_ENABLED */

#ifdef BSWM_COMM_ENABLED
#if ( BSWM_COMM_ENABLED == TRUE )

#if ( BSWM_NO_OF_COMM_CHANNELS > 0 )

            /* ComM request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_COMM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_COMM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for ComM */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_COMM_CHANNELS, &BswM_Prv_Dfrd_ComMMode_ab[0], BSWM_COMM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_COMM_CHANNELS > 0 ) */

#endif /* ( BSWM_COMM_ENABLED == TRUE ) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_ECUM_ENABLED
#if ( BSWM_ECUM_ENABLED == TRUE )

            /* EcuM Mode request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_ECUMST_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMST_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for EcuM Indication */
                BswM_CalcRule_EcuMIndication(BSWM_DEFERRED);
            }

#if ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 )

            /* EcuM Wakeup request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_ECUMWKP_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMWKP_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for EcuM wakeup Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_ECUM_WKP_SOURCES, &BswM_Prv_Dfrd_EcuMWakeup_ab[0], BSWM_ECUMWKP_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 ) */

#endif /* ( BSWM_ECUM_ENABLED == TRUE ) */
#endif /* BSWM_ECUM_ENABLED */

#ifdef BSWM_LINTP_ENABLED
#if ( BSWM_LINTP_ENABLED == TRUE )

#if ( BSWM_NO_OF_LINTP_CHANNELS > 0 )

            /* LinTp Mode request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_LINTP_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_LINTP_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for LinTP Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_LINTP_CHANNELS, &BswM_Prv_Dfrd_LinTpMode_ab[0], BSWM_LINTP_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_LINTP_CHANNELS > 0 ) */

#endif /* ( BSWM_LINTP_ENABLED == TRUE ) */
#endif /* BSWM_LINTP_ENABLED */

#ifdef BSWM_LINSM_ENABLED
#if ( BSWM_LINSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_LINSM_CHANNELS > 0 )

            /* LinSM Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_LINSM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_LINSM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for LinSM Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_LINSM_CHANNELS, &BswM_Prv_Dfrd_LinSmMode_ab[0], BSWM_LINSM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_LINSM_CHANNELS > 0 ) */

#if ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 )

            /* LinSM Schedule Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_LINSCH_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_LINSCH_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for LinSch Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_LINSMSCH_CHANNELS, &BswM_Prv_Dfrd_LinSmSch_ab[0], BSWM_LINSCH_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 ) */

#endif /* ( BSWM_LINSM_ENABLED == TRUE ) */
#endif /* BSWM_LINSM_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if ( BSWM_NVM_ENABLED == TRUE )

#if ( BSWM_NVM_LIST_DELIMITER > 0 )

            /* NvM Block Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_NVMBKMD_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_NVMBKMD_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for NvM Block Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NVM_LIST_DELIMITER, &BswM_Prv_Dfrd_NvMReqCrntBlkMode_ab[0], BSWM_NVMBKMD_DEFERRED );
            }

#endif /* ( BSWM_NVM_LIST_DELIMITER > 0 ) */

#if ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 )

            /* NvM Job Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_NVMJBMD_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_NVMJBMD_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for NvM Job Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_NVM_SERVICE_IDS, &BswM_Prv_Dfrd_NvMReqCrntJbMode_ab[0], BSWM_NVMJBMD_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 ) */

#endif /* ( BSWM_NVM_ENABLED == TRUE ) */
#endif /* BSWM_NVM_ENABLED */

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if ( BSWM_GENERIC_REQUEST_ENABLED == TRUE )

#if ( BSWM_NO_OF_USERS > 0 )

            /* Generic Mode request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_GRCREQ_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_GRCREQ_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for generic Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_USERS, &BswM_Prv_Dfrd_ModeReq_ab[0], BSWM_GRCREQ_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_USERS > 0 ) */

#endif /* ( BSWM_GENERIC_REQUEST_ENABLED == TRUE ) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

#ifdef BSWM_FRSM_ENABLED
#if ( BSWM_FRSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_FRSM_CHANNELS > 0 )

            /* FrSM Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_FRSM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_FRSM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for FrSM Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_FRSM_CHANNELS, &BswM_Prv_Dfrd_FrSMState_ab[0], BSWM_FRSM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_FRSM_CHANNELS > 0 ) */

#endif /* ( BSWM_FRSM_ENABLED == TRUE ) */
#endif /* BSWM_FRSM_ENABLED */

#ifdef BSWM_ETHSM_ENABLED
#if ( BSWM_ETHSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_ETHSM_CHANNELS > 0 )

            /* EthSM Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_ETHSM_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_ETHSM_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for EthSM Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_ETHSM_CHANNELS, &BswM_Prv_Dfrd_EthSMState_ab[0], BSWM_ETHSM_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_ETHSM_CHANNELS > 0 ) */

#endif /* ( BSWM_ETHSM_ENABLED == TRUE ) */
#endif /* BSWM_ETHSM_ENABLED */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if ( BSWM_RB_COMMPNC_ENABLED == TRUE )

#if ( BSWM_NO_OF_COMMPNC > 0 )

            /* PNC Mode Indication request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_PNC_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_PNC_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for PNC Mode request */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_COMMPNC, &BswM_Prv_Dfrd_ComMPncMode_ab[0], BSWM_PNC_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_COMMPNC > 0 ) */

#endif /* ( BSWM_RB_COMMPNC_ENABLED == TRUE ) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

#ifdef BSWM_SD_ENABLED
#if ( BSWM_SD_ENABLED == TRUE )

#if ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 )

            /* SdClientService request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_SDCLNSRV_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_SDCLNSRV_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for SdClientService Current State */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS, &BswM_Prv_Dfrd_SdClientService_ab[0], BSWM_SDCLNSRV_DEFERRED );
            }

 #endif /* ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 ) */

 #if ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 )

            /* SdConsumedEventGroup request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_SDCNSEVGRP_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_SDCNSEVGRP_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for SdConsumedEventGroup Current State */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS, &BswM_Prv_Dfrd_SdConsumedEventGroup_ab[0], BSWM_SDCNSEVGRP_DEFERRED );
            }

 #endif /* ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 ) */

 #if ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 )

            /* SdEventHandler request is deferred? */
            result_DfrdStatus_b = Bfx_GetBit_u32u8_u8 ( BswM_Prv_DfrdReqst_u32, BSWM_SDEVHAN_DEFERRED_BIT_PST );

            if( FALSE != result_DfrdStatus_b )
            {
                /* Mark this as processed by clearing the bit */
                Bfx_ClrBit_u32u8 ( &BswM_Prv_DfrdReqst_u32, BSWM_SDEVHAN_DEFERRED_BIT_PST );

                /* Call deferred mode arbitration for SdEventHandler Current State */
                BswM_Prv_Call_DefrdArb( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS, &BswM_Prv_Dfrd_SdEventHandler_ab[0], BSWM_SDEVHAN_DEFERRED );
            }

#endif /* ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 ) */

#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* ( BSWM_SD_ENABLED ) */

        }

#endif /* BSWM_NO_OF_RULES > 0*/
#endif /* BSWM_NO_OF_RULES */

#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

        /* Check if any requests are delayed */
        if ( 0 != BswM_Prv_IntrptQueueSize() )
        {
            BswM_Prv_ProcessDelayedReqst();
        }

        /* Clear the deferred request in progress flag */
        BswM_Prv_flgDeferredReqstProgress_b = FALSE;
        /* Clear the delayed deferred request flag */
        BswM_Prv_FlgDelayDeferredReqst_b = FALSE;

    }

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /*  BSWM_RB_INTRPTQUEUE_MAXSIZE */

    /* Pdu group switch calculation */
#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE )

    BswM_Prv_CalcPduGrpSwt();

#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
#endif /* BSWM_PDUGRPSWT_USED */

#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )
    /* Enter critical section */
    SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

    if(BswM_Prv_ctrInterrupt_u8 > 1)
    {
        /* If the BswM_Prv_ctrInterrupt_u8 counter value is more than 1 then call function BswM_Prv_InterruptHandler to write into NvM */
        BswM_Prv_InterruptHandler(BSWM_DEFRDREQ_API_ID);
    }

    /* Exit critical section */
    SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

    BswM_Prv_ctrInterrupt_u8--;

#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /* BSWM_DEBUG */

    return;
}

/***********************************************************
* Function name: void BswM_Prv_CheckIdVldGetIdx_b(const uint8 * idTab_pcu8, uint8 numId_u8, uint8 id_u8, uint8 *idx_pu8)
* Description: Internal function to check whether passed ID is valid.
* Parameter idTab_pcu8: Pointer to configured ID's
* Parameter numId_u8: Total Number of configured ID's
* Parameter id_u8: Passed ID
* Parameter idx_pu8: Pointer to Index of ID
* Return value: TRUE/FALSE
* Remarks:
***********************************************************/
FUNC(boolean, BSWM_CODE) BswM_Prv_CheckIdVldGetIdx_b
(
   P2CONST(uint8, AUTOMATIC, BSWM_APPL_CONST)  idTab_pcu8,
   VAR(uint8, AUTOMATIC)         numId_u8,
   VAR(uint8, AUTOMATIC)         id_u8,
   P2VAR(uint8, AUTOMATIC, BSWM_APPL_DATA)     idx_pu8
)
{
   /* Local variables defined for this function. */
   VAR(boolean, AUTOMATIC) idVld_bl = FALSE;
   VAR(uint8, AUTOMATIC) i_u8= 0;

   /* Search index of passed ID */
   for ( i_u8 = 0; i_u8 < numId_u8; i_u8++ )
   {
      if ( id_u8 == idTab_pcu8[i_u8] )
      {
         idVld_bl = TRUE;
         *idx_pu8 = i_u8;
         break;
      }
   }

   /* Return information whether passed ID is valid */
   return(idVld_bl);
}

/***********************************************************
* Function name: void BswM_Prv_CheckGenU16IdVldGetIdx_b(const uint16 * idTab_pcu16, uint16 numId_u16, uint16 id_u16, uint16 *idx_pu16)
* Description: Internal function to check whether passed ID is valid.
* Parameter idTab_pcu16: Pointer to configured ID's
* Parameter numId_u16: Total Number of configured ID's
* Parameter id_u16: Passed ID
* Parameter idx_pu16: Pointer to Index of ID
* Return value: TRUE/FALSE
* Remarks:
***********************************************************/
FUNC(boolean, BSWM_CODE) BswM_Prv_CheckGenU16IdVldGetIdx_b
(
   P2CONST(uint16, AUTOMATIC, BSWM_APPL_CONST) idTab_pcu16,
   VAR(uint16, AUTOMATIC)         numId_u16,
   VAR(uint16, AUTOMATIC)         id_u16,
   P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA)    idx_pu16
)
{
   /* Local variables defined for this function. */
   VAR(boolean, AUTOMATIC) idVld_bl = FALSE;
   VAR(uint16, AUTOMATIC) i_u16 = 0;

   /* Search index of passed ID */
   for ( i_u16 = 0; i_u16 < numId_u16; i_u16++ )
   {
      if ( id_u16 == idTab_pcu16[i_u16] )
      {
         idVld_bl = TRUE;
         *idx_pu16 = i_u16;
         break;
      }
   }

   /* Return information whether passed ID is valid */
   return(idVld_bl);
}

/***********************************************************
* Function name: void BswM_Prv_Call_DefrdArb( const uint32 numId_cu32, boolean* idTab_pb,const uint32 id_cu32 )
* Description: Internal function to call configured deferred arbitration.
* Parameter numId_cu32: Total Number of configured ID's
* Parameter idTab_pb: Pointer to Index of defreed flags
* Parameter id_cu32: Request ID
* Return value:
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_Prv_Call_DefrdArb
(
        CONST(uint32, AUTOMATIC)   numId_cu32,
        P2VAR(boolean, AUTOMATIC, BSWM_APPL_DATA) idTab_pb,
        CONST(uint32, AUTOMATIC)   id_cu32

)
{
    VAR(uint32, AUTOMATIC) index_u32 = 0;

    /* check for pending CanSM requests */
    for ( index_u32 = 0; index_u32 < numId_cu32; index_u32++ )
    {
        /* Check on which channel defrred request is received */
        if ( FALSE != idTab_pb[index_u32] )
        {
            switch ( id_cu32 )
            {
#ifdef BSWM_CANSM_ENABLED
#if ( BSWM_CANSM_ENABLED == TRUE )
#if ( BSWM_NO_OF_CANSM_CHANNELS > 0 )
                case BSWM_CANSM_DEFERRED:
                {
                    /* Call Arbitration for CanSM */
                    BswM_CalcRule_CanSMIndication( BswM_Prv_idCanSMChnTab_cau8[index_u32],BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_CANSM_CHANNELS > 0 ) */
#endif /* ( BSWM_CANSM_ENABLED == TRUE ) */
#endif /* BSWM_CANSM_ENABLED */

#ifdef BSWM_COMM_ENABLED
#if ( BSWM_COMM_ENABLED == TRUE )
#if ( BSWM_NO_OF_COMM_CHANNELS > 0 )
                case BSWM_COMM_DEFERRED:
                {
                    /* Call Arbitration for ComM */
                    BswM_CalcRule_ComMIndication( BswM_Prv_idComMChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_COMM_CHANNELS > 0 ) */
#endif /* ( BSWM_COMM_ENABLED == TRUE ) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_DCM_ENABLED
#if ( BSWM_DCM_ENABLED == TRUE )
#if ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 )
                case BSWM_DCMCOM_DEFERRED:
                {
                    /* Call Arbitration for DCM Com mode request */
                    BswM_CalcRule_DcmComModeRequest( BswM_Prv_idDcmComMChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 ) */
#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */

#ifdef BSWM_ECUM_ENABLED
#if ( BSWM_ECUM_ENABLED == TRUE )
#if ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 )
                case BSWM_ECUMWKP_DEFERRED:
                {
                    /* Call Arbitration for EcuM Wakeup Mode request */
                    BswM_CalcRule_EcuMWakeupSource( BswM_Prv_idEcuMWakSrcTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 ) */
#endif /* ( BSWM_ECUM_ENABLED == TRUE ) */
#endif /* BSWM_ECUM_ENABLED */

#ifdef BSWM_ETHSM_ENABLED
#if ( BSWM_ETHSM_ENABLED == TRUE )
#if ( BSWM_NO_OF_ETHSM_CHANNELS > 0 )
                case BSWM_ETHSM_DEFERRED:
                {
                    /* Call Arbitration for EthSM Mode request */
                    BswM_CalcRule_EthSMIndication( BswM_Prv_idEthSMChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* (BSWM_NO_OF_ETHSM_CHANNELS > 0) */
#endif /* (BSWM_ETHSM_ENABLED == TRUE) */
#endif /* BSWM_ETHSM_ENABLED */

#ifdef BSWM_FRSM_ENABLED
#if ( BSWM_FRSM_ENABLED == TRUE )
#if ( BSWM_NO_OF_FRSM_CHANNELS > 0 )
                case BSWM_FRSM_DEFERRED:
                {
                    /* Call Arbitration for FrSM Mode request */
                    BswM_CalcRule_FrSMIndication( BswM_Prv_idFrSMChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_FRSM_CHANNELS > 0 ) */
#endif /* ( BSWM_FRSM_ENABLED == TRUE ) */
#endif /* BSWM_FRSM_ENABLED */

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if ( BSWM_GENERIC_REQUEST_ENABLED == TRUE )
#if ( BSWM_NO_OF_USERS > 0 )
                case BSWM_GRCREQ_DEFERRED:
                {
                    /* Call Arbitration for Generic Mode request */
                    BswM_CalcRule_GenericRequest( BswM_Prv_idUsrTab_cauo[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_USERS > 0 ) */
#endif /* ( BSWM_GENERIC_REQUEST_ENABLED == TRUE ) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

#ifdef BSWM_LINSM_ENABLED
#if ( BSWM_LINSM_ENABLED == TRUE )
#if ( BSWM_NO_OF_LINSM_CHANNELS > 0 )
                case BSWM_LINSM_DEFERRED:
                {
                    /* Call Arbitration for LinSM Mode request */
                    BswM_CalcRule_LinSMIndication( BswM_Prv_idLinSMChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_LINSM_CHANNELS > 0 ) */
#if ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 )
                case BSWM_LINSCH_DEFERRED:
                {
                    /* Call Arbitration for LinSch Mode request */
                    BswM_CalcRule_LinScheduleIndication( BswM_Prv_idLinSMSchChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 ) */
#endif /* ( BSWM_LINSM_ENABLED == TRUE ) */
#endif /* BSWM_LINSM_ENABLED */

#ifdef BSWM_LINTP_ENABLED
#if ( BSWM_LINTP_ENABLED == TRUE )
#if ( BSWM_NO_OF_LINTP_CHANNELS > 0 )
                case BSWM_LINTP_DEFERRED:
                {
                    /* Call Arbitration for LinTP Mode request */
                    BswM_CalcRule_LinTpModeRequest( BswM_Prv_idLinTPChnTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_LINTP_CHANNELS > 0 ) */
#endif /* ( BSWM_LINTP_ENABLED == TRUE )*/
#endif /* BSWM_LINTP_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if ( BSWM_NVM_ENABLED  == TRUE )
#if ( BSWM_NVM_LIST_DELIMITER > 0 )
                case BSWM_NVMBKMD_DEFERRED:
                {
                    /* Call Arbitration for NvM Block Mode request */
                    BswM_CalcRule_NvMRequest( BswM_Prv_idNvMCrntBlkModeTab_cau16[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NVM_LIST_DELIMITER > 0 ) */
#if ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 )
                case BSWM_NVMJBMD_DEFERRED:
                {
                    /* Call Arbitration for NvM Job Mode request */
                    BswM_CalcRule_NvMJobModeIndication( BswM_Prv_idNvMServTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 ) */
#endif /* ( BSWM_NVM_ENABLED  == TRUE ) */
#endif /*  BSWM_NVM_ENABLED  */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if ( BSWM_RB_COMMPNC_ENABLED == TRUE )
#if ( BSWM_NO_OF_COMMPNC > 0 )
                case BSWM_PNC_DEFERRED:
                {
                    /* Call Arbitration for PNC */
                    BswM_CalcRule_ComMPncRequest( BswM_Prv_idComMPncTab_cau8[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_COMMPNC > 0 ) */
#endif /* ( BSWM_RB_COMMPNC_ENABLED == TRUE ) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

#ifdef BSWM_SD_ENABLED
#if ( BSWM_SD_ENABLED == TRUE )
#if ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 )
                case BSWM_SDCLNSRV_DEFERRED:
                {
                    /* Call Arbitration for SdClientService Current State */
                    BswM_CalcRule_SdClientServiceCurrentState( BswM_Prv_idSdClientServiceTab_cau16[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 ) */
#if ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 )
                case BSWM_SDCNSEVGRP_DEFERRED:
                {
                    /* Call Arbitration for SdConsumedEventGroup Current State */
                    BswM_CalcRule_SdConsumedEventGroupCurrentState( BswM_Prv_idSdConsumedEventGroupTab_cau16[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 ) */
#if ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 )
                case BSWM_SDEVHAN_DEFERRED:
                {
                    /* Call Arbitration for SdEventHandler Current State */
                    BswM_CalcRule_SdEventHandlerCurrentState( BswM_Prv_idSdEventHandleTab_cau16[index_u32], BSWM_DEFERRED );
                    /* Clear the Deferred request */
                    idTab_pb[index_u32] = FALSE;
                }
                break;
#endif /* ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 ) */
#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* BSWM_SD_ENABLED */
                default:
                    /* Do nothing */
                break;
            }
        }
    }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
* Function name: void BswM_Prv_CalcPduGrpSwt(void)
* Description: Performs the PDU group switch.
* Parameter :
* Return value :
* Remarks:
***********************************************************/
#ifdef BSWM_PDUGRPSWT_USED
#if (BSWM_PDUGRPSWT_USED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Prv_CalcPduGrpSwt
(
   void
)
{
   /* PDU group switch action has been performed? */
   if ( FALSE != BswM_PduGrpSwt_b )
   {

      /* Call Com interface for PDU group switch. ReInit = TRUE. */
      Com_IpduGroupControl( BswM_IPduGrpVctr_au8, TRUE );

      /* Reset flag for PDU group switch action. */
      BswM_PduGrpSwt_b = FALSE;
   }

   return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_PDUGRPSWT_USED == TRUE) */
#endif /*  BSWM_PDUGRPSWT_USED */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 2     29.06.2015 PMR1KOR
 *   CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.8.0.0; 1     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.8.0.0; 0     05.03.2015 CRD5KOR
 *   CSCRM00733239: Remove VARIANT-LINK-TIME for BswM configuration and MemMap 
 *   changes
 * 
 * AR40.7.0.0; 1     30.10.2014 PMR1KOR
 *   CSCRM00709566- Generic Request user-id table
 * 
 * AR40.7.0.0; 0     17.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * AR40.5.0.0; 4     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 3     24.12.2013 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 2     16.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707 - review 
 *   changes
 * 
 * AR40.5.0.0; 1     15.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
