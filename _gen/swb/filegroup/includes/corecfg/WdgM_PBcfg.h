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


#ifndef WDGM_PBCFG_H
#define WDGM_PBCFG_H

/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/

#include "WdgM_Cfg.h"

/*
 *************************************************************************************************
 * Defines/Macros
 *************************************************************************************************
*/

/* Symbolic names for WdgMModes in WdgMConfigSet: WdgMConfigSet_4Cyl */
#define WdgMConf_WdgMMode_Initial                                   	((WdgM_ModeType)(0))
#define WdgMConf_WdgMMode_Sleep                                     	((WdgM_ModeType)(1))
#define WdgMConf_WdgMMode_Run                                       	((WdgM_ModeType)(2))

#define WDGM_INVALID_MODE_INDEX                                     	((WdgM_ModeType)(3))

/*
***************************************************************************************************
* External declaration
***************************************************************************************************
*/


#define WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"
/*
 * TRACE[WDGM241] The For each start Checkpoint, the timestamp when each Checkpoint has
 * been reached shall be available for debugging */
extern VAR(TickType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED)   WdgM_RunningCounterValue[WDGM_MAX_DEADLINE_SUPERVISIONS];
#define WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_VAR_FAST_CLEARED_16
#include "WdgM_Cfg_MemMap.h"
extern VAR(uint16, WDGM_VAR_FAST_CLEARED_16) WdgM_DeadlineIndices[8];
#define WDGM_STOP_SEC_VAR_FAST_CLEARED_16
#include "WdgM_Cfg_MemMap.h"




#define WDGM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

/* Variable declarations from WdgMConfigSet: WdgMConfigSet_4Cyl */
/* In ConfigSet "WdgMConfigSet_4Cyl" no WdgMAliveSupervision is configured....!!! */
extern CONST(WdgM_DeadlineSupervisionType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_DeadlineSupervision_0[4];
extern CONST(WdgM_LocalStatusParamsType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_LocalStatusParams_0[1];
extern CONST(WdgM_TriggerType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_Trigger_0[4];
extern CONST(WdgM_PrvModeType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_PrvMode_0[3];
extern CONST(WdgM_ConfigType, WDGM_CONST_FAST_UNSPECIFIED) WdgMConfigSet_4Cyl;

#define WDGM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"



#endif /* WDGM_PBCFG_H */


