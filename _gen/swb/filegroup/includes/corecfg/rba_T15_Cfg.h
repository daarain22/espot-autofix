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

#ifndef RBA_T15_CFG_H_
#define RBA_T15_CFG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"
#include "rba_T15_Cfg_Diag.h"
#include "rba_T15_Signal.h"

/*
***********************************************************************************************************************
* Defines
***********************************************************************************************************************
*/

/* APIs */
#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

FUNC(rba_T15_Signal_StatusValid_ten, AUTOMATIC) rba_T15_Signal_GetDbgValidity(void);

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"



/* Terminal 15 cyclical task scheduled every 10ms */
#define RBA_T15_CFG_DT 10000


/* Get Version API disabled */

/* Get Version API disabled */


/* Debug support is switched off: RBA_T15_CFG_DEBUG_ENABLED is not defined.
   rba_T15_DbgActv_en and rba_T15_DbgVal_en will not exist */


#endif /* RBA_T15_CFG_H_ */

