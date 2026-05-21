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
* $Name______:EcuM_Cbk$
* $Variant___:AR40.4.0.0$
* $Revision__:3$
* $History___:
* 
* AR40.4.0.0; 3     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
* 
* AR40.4.0.0; 2     03.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_Review  Findings Fixed
* 
* AR40.4.0.0; 1     02.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_TEST FINDINGS FIXED
* 
* AR40.4.0.0; 0     07.08.2013 JNA5COB
*   CSCRM00523739: [ESM] Provide a MemMap header for each COMP (AR4.0.x)
* 
* AR40.3.0.0; 1     16.05.2013 GNE1COB
*   CSCRM00528272:Robert Bosch specific addons made "Code Stripper" tool 
*   compatible to support COMASSO
* 
* AR40.3.0.0; 0     20.03.2013 GNE1COB
*   CSCRM00509696:Enhancement points updated
* 
* AR40.1.1.0; 1     11.10.2012 RRJ2COB
*   Wakeup Requirements
* 
* AR40.1.1.0; 0     27.09.2012 KEL1COB
*   New header added with version info
* 
* AR40.1.0.0; 4     02.07.2012 KEL1COB
*   Misra check
* 
* AR40.1.0.0; 3     08.06.2012 KEL1COB
*   Header inclusion re arranged
* 
* $
**********************************************************************************************************************
    CONTAINS CALLBACK/CALLOUT FUNCTION PROTOTYPES
    ALL DECLARATIONS NECESSARY TO INTERACT WITH CALLBACKS AND CALLOUTS OF ECUM MODULE
        - dont put any datatype declaration here if not used by this file. Put in EcuM.h</BASDKey>
***********************************************************************************************************************/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#ifndef ECUM_CBK_H
#define ECUM_CBK_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "EcuM_Generated_Types.h"
#include "EcuM_Types.h" /* Required for EcuM exported types */
#include "EcuM_Version.h" /*Version details for the implementation*/

/**************************************************************************************************/
/* ALL DECLARATIONS NECESSARY TO INTERACT WITH CALLBACKS AND CALLOUTS OF ECUM MODULE                                                                          */
/**************************************************************************************************/

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

/*************************************************************************************************
 CALLBACK FUNCTION PROTOTYPES
*************************************************************************************************/

extern FUNC( void, ECUM_CODE ) EcuM_SetWakeupEvent( EcuM_WakeupSourceType sources );

extern FUNC( void, ECUM_CODE ) EcuM_ValidateWakeupEvent( EcuM_WakeupSourceType sources );

extern FUNC( void, ECUM_CALLOUT_CODE ) EcuM_CheckWakeup( EcuM_WakeupSourceType wakeupSource );

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

#endif /*ECUM_CBK_H*/

