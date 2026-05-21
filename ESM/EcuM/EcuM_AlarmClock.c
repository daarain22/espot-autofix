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
* $Class_____:C$
* $Name______:EcuM_AlarmClock$
* $Variant___:AR40.4.0.0$
* $Revision__:1$
* $History___:
* 
* AR40.4.0.0; 1     07.01.2014 RMU9COB
*   CSCRM00571430_EcuM Common Developement For Review.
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
* AR40.1.0.0; 1     02.07.2012 KEL1COB
*   Misra check
* 
* AR40.1.0.0; 0     26.06.2012 KEL1COB
*   Uncommented the code
* 
* AR40.0.1.0; 1     29.02.2012 JYD1KOR
*   EcuM Pre-release for AR4.0
* 
* AR40.0.1.0; 0     02.02.2012 RPJ1COB
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#include "EcuM_Prv.h"

#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

FUNC(void , ECUM_CODE) EcuM_SetRelWakeupAlarm(void )
{

}


FUNC(void , ECUM_CODE) EcuM_SetAbsWakeupAlarm(void )
{

}

FUNC(void , ECUM_CODE) EcuM_AbortWakeupAlarm(void )
{

}

FUNC(void , ECUM_CODE) EcuM_GetCurrentTime(void )
{

}

FUNC(void , ECUM_CODE) EcuM_GetWakeupTime(void )
{

}


FUNC(void , ECUM_CODE) EcuM_SetClock(void )
{

}

#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"

