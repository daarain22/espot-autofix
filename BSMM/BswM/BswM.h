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
 * $Name______:BswM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_H
#define BSWM_H


/* Autosar version information */

#define BSWM_AR_RELEASE_MAJOR_VERSION   ( 4 )

#define BSWM_AR_RELEASE_MINOR_VERSION   ( 0 )

#define BSWM_AR_RELEASE_REVISION_VERSION    ( 2 )

/* Software version information */

#define BSWM_SW_MAJOR_VERSION   ( 8 )

#define BSWM_SW_MINOR_VERSION   ( 0 )

#define BSWM_SW_PATCH_VERSION   ( 0 )

/* INCLUDE FILES */
#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "BswM_Cfg.h"
#include "BswM_Types.h"
#include "Rte_BswM_Type.h"

/******************************************************************************/

/* DEFINITION OF GLOBAL MACROS */


/******************************************************************************/

/* DEFINITION OF GLOBAL TYPES */

/******************************************************************************/

/* DECLARATION OF GLOBAL VARIABLES */

/******************************************************************************/
#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Ini_b;

#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"


#ifdef BSWM_PRV_DMCNTRL_USED
#if (BSWM_PRV_DMCNTRL_USED == TRUE)
#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
extern VAR(Com_IpduGroupVector, BSWM_VAR) BswM_DM_IPduGrpVctr_au8;

#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
#endif /* ( BSWM_PRV_DMCNTRL_USED== TRUE ) */
#endif /* BSWM_PRV_DMCNTRL_USED */

#ifdef BSWM_PDUGRPSWT_USED
#if ( BSWM_PDUGRPSWT_USED == TRUE )

#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"
extern VAR(boolean, BSWM_VAR) BswM_PduGrpSwt_b;
#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"
extern VAR(Com_IpduGroupVector, BSWM_VAR) BswM_IPduGrpVctr_au8;
#define BSWM_STOP_SEC_VAR_CLEARED_8
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */
#endif /* BSWM_PDUGRPSWT_USED */

/******************************************************************************/

/* DECLARATION OF GLOBAL FUNCTIONS */

/******************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if ( BSWM_GENERIC_REQUEST_ENABLED == TRUE )

/* MISRA RULE 8.8 VIOLATION: Warning is "Not Critical". The declaration is required here if
                                   RTE is not present in the project */
extern FUNC(void, BSWM_CODE) BswM_RequestMode( VAR(BswM_UserType, AUTOMATIC) Requesting_user, VAR(BswM_ModeType, AUTOMATIC) Requested_mode );

#endif /* ( BSWM_GENERIC_REQUEST_ENABLED == TRUE ) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

/* Initializes the BSW Mode Manager. */
extern FUNC(void, BSWM_CODE) BswM_Init( P2CONST(BswM_ConfigType, AUTOMATIC, BSWM_APPL_CONST) ConfigPtr );

/* Deinitializes the BSW Mode Manager. */
extern FUNC(void, BSWM_CODE) BswM_DeInit( void );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#ifdef BSWM_VERSIONINFO_API
#if(BSWM_VERSIONINFO_API == TRUE)
#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Returns the version information of this module. */
extern FUNC(void, BSWM_CODE) BswM_GetVersionInfo( P2VAR(Std_VersionInfoType, AUTOMATIC, BSWM_APPL_DATA) VersionInfo );
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"
#endif/* ( BSWM_VERSIONINFO_API == TRUE ) */
#endif /* BSWM_VERSIONINFO_API */



#endif /* BSWM_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 2     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.8.0.0; 1     21.04.2015 SIH6KOR
 *   CSCRM00823156 : BswM_UserType and BswM_ModeType for BswMSwcGenericRequest
 * 
 * AR40.8.0.0; 0     05.03.2015 CRD5KOR
 *   CSCRM00733239: Remove VARIANT-LINK-TIME for BswM configuration and MemMap 
 *   changes
 * 
 * AR40.7.0.0; 0     17.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 2     22.07.2014 GJR1KOR
 *   CSCRM00683086 - Fix for Interrupt Queue Maximum Size > 0
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842:ToDo points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   renamed version to AR40.6.0.0
 * 
 * AR40.6.0.0_PRE; 0     25.03.2014 SIH6KOR
 *   CSCRM00555475 - remaining RTE implementation part1
 * 
 * AR40.5.0.0; 4     11.12.2013 SIH6KOR
 *   CSCRM00460443 [BSMM] BswM_TriggerStartUpPhase2 and 
 *   BswM_TriggerSlaveRTEStop. 
 *   To review.
 * 
 * AR40.5.0.0; 3     16.10.2013 JYD1KOR
 *   CSCRM00582572: Bugfix for Erratas 3700, 3703, 3704 and 3707 - review 
 *   changes
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM$
 **********************************************************************************************************************
</BASDKey>
*/
