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
 * $Name______:BswM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/**
 * \rba_comp BswM
 * \ingroup BSMM
 *  Main file of Basic Software Mode Manager
 * @{
 */

/***************************************************************************** */

/* INCLUDE FILES */



#include "BswM_Prv.h"


/******************************************************************************/

/* DEFINITION OF LOCAL MACROS */

/******************************************************************************/

/* DEFINITION OF LOCAL TYPES */

/******************************************************************************/

/* DECLARATION OF LOCAL FUNCTIONS */


/******************************************************************************/

/* DEFINITION OF LOCAL VARIABLES */

/* BswM_MainFunction_Cnt_u32 variable used for verify scheduling of main function */
#ifdef BSWM_DEV_ERROR_DETECT
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
#define BSWM_START_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"
static  VAR(uint32, BSWM_VAR) BswM_MainFunction_Cnt_u32;
#define BSWM_STOP_SEC_VAR_CLEARED_32
#include "BswM_Cfg_MemMap.h"
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
#endif /*  BSWM_DEV_ERROR_DETECT */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANTS */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANT POINTER TABLES */

/******************************************************************************/

/* DEFINITION OF GLOBAL VARIABLES */

#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"
/* Flag which indicates whether the BswM is initialized and ready for mode arbitration */
VAR(boolean, BSWM_VAR) BswM_Ini_b;
#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#ifdef BSWM_PRV_DMCNTRL_USED
#if (BSWM_PRV_DMCNTRL_USED == TRUE)
#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
/* PDU group vector which holds the information which groups     */
/* are disbabled (bit = 0) and which ones are enabled (bit = 1). */
/* for DeadlineMonitoringControl */
VAR(Com_IpduGroupVector, BSWM_VAR) BswM_DM_IPduGrpVctr_au8;
#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
#endif /* (BSWM_PRV_DMCNTRL_USED == TRUE)*/
#endif /*  BSWM_PRV_DMCNTRL_USED*/

#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE)
#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
/* PDU group vector which holds the information which groups     */
/* are disbabled (bit = 0) and which ones are enabled (bit = 1). */
VAR(Com_IpduGroupVector, BSWM_VAR) BswM_IPduGrpVctr_au8;

#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"


#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"
/* Holds the information that PDU group switch action has been performed. */
VAR(boolean, BSWM_VAR) BswM_PduGrpSwt_b;
#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
#endif  /*  BSWM_PDUGRPSWT_USED */


/******************************************************************************/

/* DEFINITION OF GLOBAL APIs */

/******************************************************************************/

/***********************************************************************************
 Function name	:   void BswM_GetVersionInfo( Std_VersionInfoType* versioninfo)
 Description	:   Returns the version information of this module
 Parameter in	:   None
 Parameter out	:   versioninfo
 return			:	None
 ************************************************************************************/
#ifdef BSWM_VERSIONINFO_API
#if(BSWM_VERSIONINFO_API ==	TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_GetVersionInfo
(
   P2VAR(Std_VersionInfoType, AUTOMATIC, BSWM_APPL_DATA) VersionInfo
)
{
    if ( VersionInfo == NULL_PTR)
    {
#if (BSWM_DEV_ERROR_DETECT == TRUE)
        /*DET if the passed parameter is a NULL pointer */
        (void)Det_ReportError( BSWM_MODULE_ID, BSWM_INSTANCE_ID, BSWM_GETVERINFO_API_ID, BSWM_E_NULL_POINTER );
#endif/* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
    }
    else
    {
        VersionInfo->vendorID       =   BSWM_VENDOR_ID;
        VersionInfo->moduleID       =   BSWM_MODULE_ID;
        VersionInfo->sw_major_version   =   BSWM_SW_MAJOR_VERSION;
        VersionInfo->sw_minor_version   =   BSWM_SW_MINOR_VERSION;
        VersionInfo->sw_patch_version   =   BSWM_SW_PATCH_VERSION;
    }
    return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_VERSIONINFO_API == TRUE ) */
#endif /*  BSWM_VERSIONINFO_API  */
/*!
 ***************************************************************************************************
 * Initializes the BSW Mode Manager.
 *
 * \param[in] ConfigPtr     Pointer to configuration set in Variant PB
 *                          NULL in case of Variant PC
 *
 * \note   The function initializes the BSW Mode Manager. After execution of this routine the BSW
 *         Mode Manager is ready to arbitrate incoming mode requests.
 *         The fucntion shall initialize all module global variables of the BSW Mode Manager.
 *         The function BswM_Init shall only require the OS.
 *         The function is Non Reentrant.
 *
 * \return void
 *
 ***************************************************************************************************
 */

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Init
(
   P2CONST(BswM_ConfigType, AUTOMATIC, BSWM_APPL_CONST) ConfigPtr
)
{
	/* To avoid Compilation warning */
	(void)ConfigPtr;

        /* Set BswM to "initialized" */
        BswM_Ini_b = TRUE;

#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE )

        /* Initialize all module global variables of the BSW Mode Manager */
        BswM_PduGrpSwt_b = FALSE;

#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
#endif /*  BSWM_PDUGRPSWT_USED */

    return;
}



/***********************************************************
* Function name: void BswM_DeInit( void )
* Description: Deinitializes the BSW Mode Manager.
* Parameter  : None
* Return value: None
* Remarks: After execution of this routine no mode processing shall
*          be performed by BswM even if any mode requests
*          are made or the BswM main function is called.
***********************************************************/
FUNC(void, BSWM_CODE) BswM_DeInit
(
   void
)
{
   /* Set BswM to "not initialized" */
    BswM_Ini_b = FALSE;

   return;
}


/***********************************************************
* Function name: void BswM_MainFunction( void )
* Description: Main function of the BswM.
* Parameter  : None
* Return value: None
* Remarks:
***********************************************************/
FUNC(void, BSWM_CODE) BswM_MainFunction
(
   void
)
{
#ifdef BSWM_DEV_ERROR_DETECT
#if ( BSWM_DEV_ERROR_DETECT == TRUE )
    BswM_MainFunction_Cnt_u32++;
#endif /* ( BSWM_DEV_ERROR_DETECT == TRUE ) */
#endif /*  BSWM_DEV_ERROR_DETECT */

#ifdef BSWM_ANY_REQ_DFRD
#if ( BSWM_ANY_REQ_DFRD == TRUE )

    /* Is BswM initialized ? */
    if ( FALSE == BswM_Ini_b )
    {
		/* Do Nothing */
    }
	else
    {
	    /* Any Deferred request is received? */
	    if (BSWM_NO_DFRD_REQ != BswM_Prv_DfrdReqst_u32 )
	    {
	        /* Calculate all rules which shall be evaluated cyclically */
	        BswM_Prv_DfrdReqst();
	    }
	    else
	    {
	        /* Do Nothing */
	    }
    }
#endif /* ( BSWM_ANY_REQ_DFRD == TRUE ) */
#endif  /*  BSWM_ANY_REQ_DFRD  */

   return;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"


/** @} */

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
 * 40.6.0; 0     11.06.2014 PMR1KOR
 *   CSCRM00631842: To Do points
 * 
 * AR40.5.0.0; 1     11.12.2013 SIH6KOR
 *   CSCRM00460443 [BSMM] BswM_TriggerStartUpPhase2 and 
 *   BswM_TriggerSlaveRTEStop.
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to support new MemMap concept.
 * 
 * GITTRANS; 8     09.04.2013 GJR1KOR
 *   Updated for :
 *   CSCRM00497346 - [BSMM] Implement use of Compiler Abstraction
 * 
 * GITTRANS; 7     26.10.2012 CMS2SI
 *   BASD_TRANSFER_2012_10
 * 
 * GITTRANS; 6     01.10.2012 AJR1KOR
 *   Review comments updated.
 * 
 * GITTRANS; 5     17.08.2012 AJR1KOR
 *   CSCRM00439241  Rework review findings from previous delivery
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
