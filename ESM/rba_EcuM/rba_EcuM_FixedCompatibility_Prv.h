/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:H$
* $Name______:rba_EcuM_FixedCompatibility_Prv$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: RBA_ECUM_CODE, RBA_ECUM_APPL_CODE, RBA_ECUM_CALLOUT_CODE, etc. is not defined.
 * This is to be defined in Compiler_Cfg.h by integrator */


#ifndef RBA_ECUM_FIXEDCOMPATIBILITY_PRV_H
#define RBA_ECUM_FIXEDCOMPATIBILITY_PRV_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/


#include "rba_EcuM_FixedCompatibility.h"

#if RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE == TRUE
/*
 ***************************************************************************************************
 * Preprocessor Defines
 ***************************************************************************************************
*/

/* Interface API IDs for DET interface*/
#define RBA_ECUM_MODULE_ID                (10)
#define RBA_ECUM_INSTANCE_ID               (0)
#define ECUM_REQUESTRUN_APIID           (0x03)
#define ECUM_RELEASERUN_APIID           (0x04)
#define ECUM_REQUESTPOST_RUN_APIID      (0x0a)
#define ECUM_RELEASEPOST_RUN_APIID      (0x0b)
#define ECUM_KILLALLRUNREQUESTS_APIID   (0x05)
#define RBA_ECUM_GETVERINFO_APIID       (0x00)

/*---------------------------Det error ids--------------------------------------------*/
#define ECUM_E_UNINIT                   (0x10)
#define ECUM_E_SERVICE_DISABLED         (0x11)
#define ECUM_E_NULL_POINTER             (0x12)
#define ECUM_E_INVALID_PAR              (0x13)
#define ECUM_E_MULTIPLE_RUN_REQUESTS    (0x14)
#define ECUM_E_MISMATCHED_RUN_RELEASE   (0x15)
#define ECUM_E_STATE_PAR_OUT_OF_RANGE   (0x16)


/***************************************************************************************************
 * Fix Type declarations
 ***************************************************************************************************/



/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************/
#define RBA_ECUM_START_SEC_VAR_INIT_16
#include "rba_EcuM_Cfg_MemMap.h"

/*Counter variable to track the run duration*/
extern VAR( uint16, RBA_ECUM_VAR )  rba_EcuM_Prv_runMinDuration_u16;

#define  RBA_ECUM_STOP_SEC_VAR_INIT_16
#include "rba_EcuM_Cfg_MemMap.h"

#define RBA_ECUM_START_SEC_VAR_CLEARED_8
#include "rba_EcuM_Cfg_MemMap.h"

extern VAR( rba_EcuM_CompatibilityMode_t, RBA_ECUM_VAR ) rba_EcuM_Prv_CompatibilityMode_en;

#define RBA_ECUM_STOP_SEC_VAR_CLEARED_8
#include "rba_EcuM_Cfg_MemMap.h"

#define RBA_ECUM_START_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EcuM_Cfg_MemMap.h"

/*Array to maintain the request status of users*/
/* Flag bit to indicate the killAllRUNRequests*/
extern VAR( boolean, RBA_ECUM_VAR )rba_EcuM_Prv_KillAllRUNRequest_b;
extern VAR( boolean, RBA_ECUM_VAR ) rba_EcuM_Prv_userRUNReqStatus_b[RBA_ECUM_CFG_TOTAL_USERS];
extern VAR( boolean, RBA_ECUM_VAR ) rba_EcuM_Prv_userPost_RUNReqStatus_b[RBA_ECUM_CFG_TOTAL_USERS];

/*Flag to take care the initial mode switch request from rba_EcuM*/
extern VAR( boolean, RBA_ECUM_VAR ) rba_EcuM_Prv_InitialModeRequest_b;

#define RBA_ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EcuM_Cfg_MemMap.h"


/***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************/


#else
/*This file is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */
#endif  /*RBA_ECUM_FIXEDCOMPATIBILITY_ENABLE*/

#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_PRV_H*/



/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_EcuM_FixedCompatibility_Prv$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.0.0; 0     14.01.2015 KEL1COB
*   CSCRM00771173 : BswM compatibilty issue resolved
* 
* AR40.4.0.0; 1     23.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.1.0.0; 2     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 1     18.06.2013 JNA5COB
*   CSCRM00528276:review points updated
* 
* AR40.1.0.0; 0     05.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/

