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
* $Namespace_:\Comp\EcuM$
* $Class_____:H$
* $Name______:EcuM$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.4.0.0; 6     20.07.2014 RRJ2COB
*   CSCRM00669330: EcuM Support for Monitoring Apis
* 
* AR40.4.0.0; 5     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 4     20.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_Revie Points Updated
* 
* AR40.4.0.0; 3     02.12.2013 RRJ2COB
*   CSCRM00536533:Sleep phase_For Review
* 
* AR40.4.0.0; 2     15.11.2013 RRJ2COB
*   CSCRM00562300_ Forwarding of ECUM_CFG_NVM_BLOCK_Review Points Updated
* 
* AR40.4.0.0; 1     20.08.2013 JNA5COB
*   CSCRM00523739:review points updated
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.3.0.0; 6     23.05.2013 GNE1COB
*    CSCRM00528272:Modified after Review
* 
* AR40.3.0.0; 5     16.05.2013 GNE1COB
*   CSCRM00528272:Robert Bosch specific addons made "Code Stripper" tool 
*   compatible to support COMASSO
* 
* $
**********************************************************************************************************************
    CONTAINS FIX TYPE DECLARATIONS, FORWARD DECLARATIONS TO GENERATED TYPES AND FUNCTION PROTOTYPES
    CONTAIN API INTERFACE DECLARATIONS FOR ALL ECUM MODULE SERVICES
 ***************************************************************************************************
 </BASDKey>*/
 /* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */


#ifndef ECUM_H
#define ECUM_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

#include "EcuM_Cfg.h"
#include "EcuM_Cbk.h"
#include "EcuM_Cfg_RbExt.h" /*Required for including user configured file */
#include "EcuM_Generated_Types.h" /* specified in SWS. */
#include "EcuM_Types.h" /* Required for EcuM exported data types */
#include "EcuM_Version.h" /*Version details for the implementation*/
#include "EcuM_Cfg_RbMo.h" /*For Monitoring relevent api's*/
/***************************************************************************************************
 * Fix Type declarations
 ***************************************************************************************************/

/* wakeup status modes */
#define ECUM_WKSTATUS_NONE      0
#define ECUM_WKSTATUS_PENDING   1
#define ECUM_WKSTATUS_VALIDATED 2
#define ECUM_WKSTATUS_EXPIRED   3
#define ECUM_WKSTATUS_DISABLED  4

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************/

#if (ECUM_CFG_NVM_BLOCK_CONFIGURED == TRUE)
#define ECUM_START_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
extern VAR( EcuM_Rb_dataShutdownInfo_t, ECUM_VAR ) EcuM_Rb_dataShutdownInfo_ast[ECUM_CFG_SHUTDOWN_STACK_SIZE];
#define ECUM_STOP_SEC_VAR_SAVED_ZONE0_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
#endif

/***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************/
#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

extern FUNC(void, ECUM_CODE) EcuM_Init(void);

extern FUNC(void, ECUM_CODE) EcuM_StartupTwo(void);

extern FUNC(void, ECUM_CODE) EcuM_MainFunction(void);

extern FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoDown(uint16 caller);

extern FUNC(void , ECUM_CODE) EcuM_Shutdown(void );

extern FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoPoll(void);

extern FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoHalt(void);

extern FUNC(EcuM_WakeupSourceType,ECUM_CODE) EcuM_GetValidatedWakeupEvents(void);

extern FUNC( EcuM_WakeupSourceType, ECUM_CODE ) EcuM_GetExpiredWakeupEvents( void );

extern FUNC( EcuM_WakeupSourceType, ECUM_CODE ) EcuM_GetPendingWakeupEvents( void );

extern FUNC(void , ECUM_CODE) EcuM_ClearWakeupEvent (EcuM_WakeupSourceType sources );

extern FUNC(void , ECUM_CODE) EcuM_SetRelWakeupAlarm(void );

extern FUNC(void , ECUM_CODE) EcuM_SetAbsWakeupAlarm(void );

extern FUNC(void , ECUM_CODE) EcuM_AbortWakeupAlarm(void );

extern FUNC(void , ECUM_CODE) EcuM_GetCurrentTime(void );

extern FUNC(void , ECUM_CODE) EcuM_GetWakeupTime(void );

extern FUNC(void , ECUM_CODE) EcuM_SetClock(void );

extern  FUNC(void, ECUM_CODE) EcuM_GetVersionInfo (Std_VersionInfoType * versioninfo);

extern FUNC(void , ECUM_CODE) EcuM_Rb_EcuMReadblockFinished (void );

extern FUNC(void , ECUM_CODE) EcuM_Rb_UpdateNvMMirror (void );

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"


/* the following APIs are used via RTE. so we are using the memory mapping and compiler abstraction as defined by RTE */

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

extern  FUNC(Std_ReturnType, EcuM_CODE) EcuM_SelectBootTarget(EcuM_BootTargetType target);

extern  FUNC(Std_ReturnType, EcuM_CODE) EcuM_GetBootTarget(EcuM_BootTargetType * target);

extern FUNC( Std_ReturnType, EcuM_CODE ) EcuM_GetShutdownTarget( EcuM_StateType * shutdownTarget, uint8 * Mode );

extern FUNC( Std_ReturnType,  EcuM_CODE ) EcuM_GetLastShutdownTarget( EcuM_StateType * shutdownTarget, uint8 * Mode );

extern FUNC( Std_ReturnType, EcuM_CODE) EcuM_SelectShutdownTarget( EcuM_StateType target, uint8 mode );

extern FUNC( Std_ReturnType, EcuM_CODE ) EcuM_SelectShutdownCause( EcuM_ShutdownCauseType cause );

extern FUNC( Std_ReturnType, EcuM_CODE ) EcuM_GetShutdownCause( EcuM_ShutdownCauseType * shutdownCause );

extern FUNC( Std_ReturnType, EcuM_CODE) EcuM_GetMostRecentShutdown(
        EcuM_StateType * target,
        uint8 * mode,
        EcuM_ShutdownCauseType * cause,
        uint32 * s_time_u32
    );

extern FUNC( Std_ReturnType,  EcuM_CODE ) EcuM_GetNextRecentShutdown(
        EcuM_StateType * target,
        uint8 * mode,
        EcuM_ShutdownCauseType * cause,
        uint32 * s_time_u32
    );

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"


#endif /*ECUM_H*/
