/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2023 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/

#ifndef _RBF_SFTYHW_WDGM_WdgM_INI_
#define _RBF_SFTYHW_WDGM_WdgM_INI_

#include "common.h"
#include "Std_Types.h"
#include "WdgM.h"


#define RBF_SFTYHW_WDGM_START_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"


extern void rbf_SftyHw_WdgM_IniEnd(void);

#define RBF_SFTYHW_WDGM_STOP_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"


#endif /* _RBF_SFTYHW_WDGM_HOOK_ */

