

/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/



/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "rba_EcuM_FixedCompatibility_Callout.h"
#include "rba_EcuM_FixedCompatibility_PBCfg.h"
#include "EcuM_Callout.h"
#include "EcuM_PBcfg.h"





/*************************************************************************************************
							CALLOUTS
*************************************************************************************************/
#define RBA_ECUM_START_SEC_CALLOUT_CODE
#include "rba_EcuM_Cfg_MemMap.h"
/***************************************************************************************************
 Function name    : EcuM_AL_DriverInitTwo
 Syntax           : void EcuM_AL_DriverInitTwo( void )
 Description      : This callout shall provide driver initialization of drivers which need OS
                     and do not need to wait for the NvM_ReadAll job to finish.
 Parameter        : void
 Return value     :
 ***************************************************************************************************/

FUNC(void , RBA_ECUM_CALLOUT_CODE) EcuM_AL_DriverInitTwo(void)
{


/*This file is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */

}
/***************************************************************************************************
 Function name    : EcuM_AL_DriverInitThree
 Syntax           : void EcuM_AL_DriverInitThree( const EcuM_ConfigType* ConfigPtr )
 Description      : This callout shall provide driver initialization of drivers which need OS and
                     need to wait for the NvM_ReadAll job to finish.
 Parameter        : Void
 Return value     :
 ***************************************************************************************************/
FUNC(void , RBA_ECUM_CALLOUT_CODE) EcuM_AL_DriverInitThree(void)
{


/*This file is empty because rba_EcuM Fixed Addon is not configured or feature is disabled */

}
#define RBA_ECUM_STOP_SEC_CALLOUT_CODE
#include "rba_EcuM_Cfg_MemMap.h"
