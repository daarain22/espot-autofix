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
 * $Class_____:H$
 * $Name______:BswM_Prv$
 * $Variant___:AR40.8.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_PRV_H
#define BSWM_PRV_H

/******************************************************************************/
/* INCLUDE FILES */

#include "BswM.h"
#include "SchM_BswM.h"
#include "BswM_Cfg_SchM.h"

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE )
#include "Com.h"
/* Todo version macros not updated in Com
#if (!defined(COM_AR_RELEASE_MAJOR_VERSION) || (COM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COM_AR_RELEASE_MINOR_VERSION) || (COM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif
#endif

#ifdef BSWM_DEV_ERROR_DETECT
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
#include "Det.h"
/* Todo version macros not updated in Det
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif
#endif

/******************************************************************************/

/* DEFINITION OF GLOBAL MACROS */

/* Interface API IDs for DET interface*/
#define BSWM_VENDOR_ID                  ( 6 )
#define BSWM_MODULE_ID                  ( 42 )
#define BSWM_INSTANCE_ID                ( 0 )
#define BSWM_GETVERINFO_API_ID          ( 0x01 )
#define BSWM_INIT_API_ID    			( 0x00 )
#define BSWM_DEINIT_API_ID    			( 0x04 )
#define BSWM_GETREQMODE_API_ID    		( 0x02 )
#define BSWM_COMMCRNTMODE_API_ID   	 	( 0x0e )
#define BSWM_DCMREQCOMMODE_API_ID   	( 0x06 )
#define BSWM_CANSMCRNTST_API_ID    		( 0x05 )
#define BSWM_ETHSMCRNTST_API_ID    		( 0x0d )
#define BSWM_FRSMCRNTST_API_ID    		( 0x0c )
#define BSWM_LINSMCRNTST_API_ID    		( 0x09 )
#define BSWM_ECUMCRNTST_API_ID    		( 0x0F )
#define BSWM_ECUMCRNTWKUP_API_ID    	( 0x10 )
#define BSWM_NVMCRNTBLKMD_API_ID    	( 0x11 )
#define BSWM_LINSMCRNTSCD_API_ID    	( 0x0a )
#define BSWM_LINTPREQMD_API_ID    		( 0x0b )
#define BSWM_WDGMREQPRTNRST_API_ID    	( 0x11 )
#define BSWM_TRGRSTUPPH2_API_ID    		( 0x12 )
#define BSWM_TRGRSLVRTESTP_API_ID    	( 0x13 )
#define BSWM_MAINFUNC_API_ID    		( 0x03 )
#define BSWM_NVMCRNTJBMD_API_ID         ( 0x17 )
#define BSWM_COMMPNCMODE_API_ID         ( 0x15 )
#define BSWM_DCMAPPUPDT_API_ID          ( 0x14 )
#define BSWM_SDCLNTSRVCRNTST_API_ID     ( 0x1f )
#define BSWM_SDCNSEVGRPCRNTST_API_ID    ( 0x21 )
#define BSWM_SDEVHANCRNTST_API_ID       ( 0x20 )
#define BSWM_INTRPTQUEUEIN_API_ID       ( 0xfc )
#define BSWM_INTRPTQUEUEOUT_API_ID      ( 0xfd )
#define BSWM_INTRPTQUEUESIZE_API_ID     ( 0xfe )
#define BSWM_DEFRDREQ_API_ID            ( 0xff )

/*---------------------------Det error ids--------------------------------------------*/
#define BSWM_E_NO_INIT  				( 0x01 )

#define BSWM_E_NULL_POINTER 			( 0x02 )

#define BSWM_E_INVALID_PAR 				( 0x03 )

#define BSWM_E_REQ_USER_OUT_OF_RANGE 	( 0x04 )

#define BSWM_E_REQ_MODE_OUT_OF_RANGE 	( 0x05 )

#define BSWM_E_PARAM_CONFIG 			( 0x06 )

#define BSWM_E_PARAM_POINTER 			( 0x07 )

#define BSWM_PRV_E_INTRPTQUEUE_LIMIT    ( 0xfc )

/* Currently BswM is only Pre-Compile time is supported */
#define  BSWM_VARIANT_PRE_COMPILE          ( 1 )
#define  BSWM_VARIANT_POST_BUILD           ( 2 )
#define  BSWM_VARIANT_TYPE                 ( BSWM_VARIANT_PRE_COMPILE )

/* Macros for accessing Deferred Request flags */
#define BSWM_CANSM_DEFERRED      ( 0x0000001u )
#define BSWM_COMM_DEFERRED       ( 0x0000002u )
#define BSWM_DCMCOM_DEFERRED     ( 0x0000004u )
#define BSWM_ECUMWKP_DEFERRED    ( 0x0000008u )
#define BSWM_ETHSM_DEFERRED      ( 0x0000010u )
#define BSWM_FRSM_DEFERRED       ( 0x0000020u )
#define BSWM_GRCREQ_DEFERRED     ( 0x0000040u )
#define BSWM_LINSM_DEFERRED      ( 0x0000080u )
#define BSWM_LINSCH_DEFERRED     ( 0x0000100u )
#define BSWM_LINTP_DEFERRED      ( 0x0000200u )
#define BSWM_NVMBKMD_DEFERRED    ( 0x0000400u )
#define BSWM_NVMJBMD_DEFERRED    ( 0x0000800u )
#define BSWM_SDCNSEVGRP_DEFERRED ( 0x0001000u )
#define BSWM_SDEVHAN_DEFERRED    ( 0x0002000u )
#define BSWM_ECUMST_DEFERRED     ( 0x0004000u )
#define BSWM_PNC_DEFERRED        ( 0x0008000u )
#define BSWM_DCMAPP_DEFERRED     ( 0x0010000u )
#define BSWM_SDCLNSRV_DEFERRED   ( 0x0020000u )
/* Macros for Bit position count */
#define BSWM_CANSM_DEFERRED_BIT_PST      ( 0x00 )
#define BSWM_COMM_DEFERRED_BIT_PST       ( 0x01 )
#define BSWM_DCMCOM_DEFERRED_BIT_PST     ( 0x02 )
#define BSWM_ECUMWKP_DEFERRED_BIT_PST    ( 0x03 )
#define BSWM_ETHSM_DEFERRED_BIT_PST      ( 0x04 )
#define BSWM_FRSM_DEFERRED_BIT_PST       ( 0x05 )
#define BSWM_GRCREQ_DEFERRED_BIT_PST     ( 0x06 )
#define BSWM_LINSM_DEFERRED_BIT_PST      ( 0x07 )
#define BSWM_LINSCH_DEFERRED_BIT_PST     ( 0x08 )
#define BSWM_LINTP_DEFERRED_BIT_PST      ( 0x09 )
#define BSWM_NVMBKMD_DEFERRED_BIT_PST    ( 0x0A )
#define BSWM_NVMJBMD_DEFERRED_BIT_PST    ( 0x0B )
#define BSWM_SDCNSEVGRP_DEFERRED_BIT_PST ( 0x0C )
#define BSWM_SDEVHAN_DEFERRED_BIT_PST    ( 0x0D )
#define BSWM_ECUMST_DEFERRED_BIT_PST     ( 0x0E )
#define BSWM_PNC_DEFERRED_BIT_PST        ( 0x0F )
#define BSWM_DCMAPP_DEFERRED_BIT_PST     ( 0x10 )
#define BSWM_SDCLNSRV_DEFERRED_BIT_PST   ( 0x11 )

/* Macros for macro for each Mode Request Source */
#define BSWM_PRV_ID_CANSM      ( 0x00u )
#define BSWM_PRV_ID_COMM       ( 0x01u )
#define BSWM_PRV_ID_DCMCOM     ( 0x02u )
#define BSWM_PRV_ID_ECUMWKP    ( 0x03u )
#define BSWM_PRV_ID_ETHSM      ( 0x04u )
#define BSWM_PRV_ID_FRSM       ( 0x05u )
#define BSWM_PRV_ID_GRCREQ     ( 0x06u )
#define BSWM_PRV_ID_LINSM      ( 0x07u )
#define BSWM_PRV_ID_LINSCH     ( 0x08u )
#define BSWM_PRV_ID_LINTP      ( 0x09u )
#define BSWM_PRV_ID_NVMBKMD    ( 0x0Au )
#define BSWM_PRV_ID_NVMJBMD    ( 0x0Bu )
#define BSWM_PRV_ID_SDCNSEVGRP ( 0x0Cu )
#define BSWM_PRV_ID_SDEVHAN    ( 0x0Du )
#define BSWM_PRV_ID_ECUMST     ( 0x0Eu )
#define BSWM_PRV_ID_PNC        ( 0x0Fu )
#define BSWM_PRV_ID_DCMAPP     ( 0x10u )
#define BSWM_PRV_ID_SDCLNSRV   ( 0x11u )


#define BSWM_NO_DFRD_REQ       (0x00u)

/******************************************************************************/

/* DECLARATION OF GLOBAL VARIABLES */

#define BSWM_START_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"
/* To update deferred request flags. */
/* A single bit is assigned for each mode request source */
/* Eg: Bit0 is assigned for BswM_CanSM_CurrentState & it will be set when CanSM deferred request is recived. */
/*     To access this bit BSWM_CANSM_DEFERRED Macro will be used */
extern VAR(uint32, BSWM_VAR) BswM_Prv_DfrdReqst_u32;
#define BSWM_STOP_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"

/* BswM makes use of three separate flags for New Mode request, Deferred request processing and
 * Delayed request processing. The flags are set and cleared respectively during each of these operations*/
#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_flgDelayedReqstProgress_b;
extern VAR(boolean, BSWM_VAR) BswM_Prv_flgDeferredReqstProgress_b;
extern VAR(boolean, BSWM_VAR) BswM_Prv_FlgNewReqstProgress_b;
extern VAR(boolean, BSWM_VAR) BswM_Prv_FlgDelayDeferredReqst_b;

#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /*  BSWM_RB_INTRPTQUEUE_MAXSIZE */

/*ctrInterrupt_u8 used for counting how many times BswM is getting interrupted*/
#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )
#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"

extern VAR( uint8, BSWM_VAR ) BswM_Prv_ctrInterrupt_u8;

#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
#endif /* ( BSWM_DEBUG == TRUE ) */

#if ( BSWM_DEBUG == TRUE )
#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"
extern VAR( uint8, BSWM_VAR ) BswM_Rb_ctrInterrupt_au8[2];
#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"
#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /* BSWM_DEBUG */


/******************************************************************************/

/* DECLARATION OF GLOBAL FUNCTIONS */


/******************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function for deferred mode arbitration */
extern FUNC(void, BSWM_CODE) BswM_Prv_DfrdReqst
(
        void
);

/* Functions for searching index */
extern FUNC(boolean, BSWM_CODE) BswM_Prv_CheckIdVldGetIdx_b
(
       P2CONST(uint8, AUTOMATIC, BSWM_APPL_CONST)  idTab_pcu8,
       VAR(uint8, AUTOMATIC)         numId_u8,
       VAR(uint8, AUTOMATIC)         id_u8,
       P2VAR(uint8, AUTOMATIC, BSWM_APPL_DATA)     idx_pu8
);


/* Function for searching index */
extern FUNC(boolean, BSWM_CODE) BswM_Prv_CheckGenU16IdVldGetIdx_b
(
        P2CONST(uint16, AUTOMATIC, BSWM_APPL_CONST) idTab_pcu16,
        VAR(uint16, AUTOMATIC)         numId_u16,
        VAR(uint16, AUTOMATIC)         id_u16,
        P2VAR(uint16, AUTOMATIC, BSWM_APPL_DATA)    idx_pu16
);

/* Function to call configured deferred arbitration. */
extern FUNC(void, BSWM_CODE) BswM_Prv_Call_DefrdArb
(
        CONST(uint32, AUTOMATIC)   numId_cu32,
        P2VAR(boolean, AUTOMATIC, BSWM_APPL_DATA) idTab_pb,
        CONST(uint32, AUTOMATIC)   id_cu32

);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function to check any requests are currently in progress and set new request flag */
LOCAL_INLINE FUNC(boolean, BSWM_CODE) BswM_Prv_isNoReqstInProgressAndSetNewReqst_b( void );

/* Function to check any requests are currently in progress and set deferred request flag */
LOCAL_INLINE FUNC(boolean, BSWM_CODE) BswM_Prv_isNoReqstInProgressAndSetDeferredReqst_b( void );

/* this function checks whether there are any requests currently in progress
 * BswM makes use of three flags for Mode request API, Deferred request processing and
 * Delayed request processing. This function is called from mode request API and it sets
 * the BswM_Prv_FlgNewReqstProgress_b if there are no requests in progress
 * returns TRUE: If there are no requests in progress, FALSE: If a request is in progress */
LOCAL_INLINE FUNC(boolean, BSWM_CODE) BswM_Prv_isNoReqstInProgressAndSetNewReqst_b( void )
{
    VAR(boolean, AUTOMATIC) returnVal_b = FALSE;

    if( ( TRUE != BswM_Prv_flgDelayedReqstProgress_b   ) &&
        ( TRUE != BswM_Prv_flgDeferredReqstProgress_b  ) &&
        ( TRUE != BswM_Prv_FlgNewReqstProgress_b )
      )
    {
        /* Set the immediate request in progress flag */
        BswM_Prv_FlgNewReqstProgress_b = TRUE;
        returnVal_b = TRUE;
    }

    return returnVal_b;
}

/* this function checks whether there are any requests currently in progress
 * BswM makes use of three flags for Mode request API, Deferred request processing and
 * Delayed request processing. This function is called from mode request API and it sets
 * the BswM_Prv_flgDeferredReqstProgress_b if there are no requests in progress
 * returns TRUE: If there are no requests in progress, FALSE: If a request is in progress */
LOCAL_INLINE FUNC(boolean, BSWM_CODE) BswM_Prv_isNoReqstInProgressAndSetDeferredReqst_b( void )
{
    VAR(boolean, AUTOMATIC) returnVal_b = FALSE;

    if( ( TRUE != BswM_Prv_flgDelayedReqstProgress_b   ) &&
        ( TRUE != BswM_Prv_flgDeferredReqstProgress_b  ) &&
        ( TRUE != BswM_Prv_FlgNewReqstProgress_b )
      )
    {
        /* Set the deferred request in progress flag */
        BswM_Prv_flgDeferredReqstProgress_b = TRUE;
        returnVal_b = TRUE;
    }

    return returnVal_b;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /*  BSWM_RB_INTRPTQUEUE_MAXSIZE */

/* Functions for Swiching IPDU */
#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_Prv_CalcPduGrpSwt
(
        void
);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
#endif /*  BSWM_PDUGRPSWT_USED */

#ifdef BSWM_DEBUG
#if ( BSWM_DEBUG == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_Prv_InterruptHandler
(
        uint8 api
);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_DEBUG == TRUE ) */
#endif /*  BSWM_DEBUG  */


#ifdef BSWM_CFG_MULTICORE_ENABLED
#if(BSWM_CFG_MULTICORE_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function called by BswM to start phase two on a slave core. */
extern FUNC(Std_ReturnType, BSWM_CODE) BswM_TriggerStartUpPhase2( VAR(CoreIdType, AUTOMATIC) CoreID );

/* Function called by BswM to stop the RTE of a slave core. */
extern FUNC(Std_ReturnType, BSWM_CODE) BswM_TriggerSlaveRTEStop( VAR(CoreIdType, AUTOMATIC) CoreID );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* BSWM_CFG_MULTICORE_ENABLED */
#endif /* (BSWM_CFG_MULTICORE_ENABLED == TRUE) */

#endif /* BSWM_PRV_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 1     20.07.2015 PMR1KOR
 *     CSCRM00893001:Combined Request CSCRM00835549 + fix MISRA 2012 warnings
 * 
 * AR40.8.0.0; 0     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.7.0.0; 0     22.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 3     22.07.2014 GJR1KOR
 *   CSCRM00683086 - Fix for Interrupt Queue Maximum Size > 0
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
 * AR40.5.0.0; 8     08.01.2014 GJR1KOR
 *   After review for CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 7     24.12.2013 GJR1KOR
 *   CSCRM00551607 - Interrupt handling in BswM
 * 
 * AR40.5.0.0; 6     19.12.2013 PMR1KOR
 *   CSCRM00602556-Fix Case-Sensitive Findings
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Prv$
 **********************************************************************************************************************
</BASDKey>
*/

