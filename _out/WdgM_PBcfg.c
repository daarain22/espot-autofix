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




#include "WdgM.h"
#include "WdgM_Prv.h"
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
/*TRACE[WDGM127] This file contains all post build configurations*/

#include "Os.h" /* specified in SWS. required for GetElapsedCounterValue Api */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
/*
 *********************************************************************************************************
 * Defines/Macros
 *********************************************************************************************************
*/

#define WDGM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"


/* WdgMConfigSet: WdgMConfigSet_4Cyl */
/* No WdgMAliveSupervision configured so corresponding code is not generated. */


CONST(WdgM_DeadlineSupervisionType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_DeadlineSupervision_0[4] =
{
    /* StartCheckpointId                StopCheckpointId                 SupervisedEntityId(WDGM313)     DeadlineMin(in Counter ticks)   DeadlineMax(in Counter ticks)   Comment */                                    
    
    {   0                              ,  0                              ,  0                             ,  0                            ,  30000000                     /* WdgMMode: 2  DeadlineSuperVision: WdgMDeadlineSupervision_Bg */              },
    {   1                              ,  1                              ,  0                             ,  0                            ,  190000                       /* WdgMMode: 2  DeadlineSuperVision: WdgMDeadlineSupervision_1ms */             },
    {   2                              ,  2                              ,  0                             ,  0                            ,  1900000                      /* WdgMMode: 2  DeadlineSuperVision: WdgMDeadlineSupervision_10ms */            },
    {   3                              ,  3                              ,  0                             ,  0                            ,  30000000                     /* WdgMMode: 2  DeadlineSuperVision: WdgMDeadlineSupervision_2Bg */             }
};


CONST(WdgM_LocalStatusParamsType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_LocalStatusParams_0[1] =
{
    /* FailedAliveSupervisionRefCycleTol               SupervisedEntityId                              Comment */                                    
    
    {   0                                            ,  0                                              /* WdgMMode: 2  WdgMLocalStatusParams: WdgMLocalStatusParams_Bsw */             }
};


CONST(WdgM_TriggerType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_Trigger_0[4] =
{
    /* TriggerConditionValue(in mili seconds)          DeviceIdx                                       TriggerModeType             Comment */                                    
    
    {   19                                           ,  WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu0       ,  WDGIF_FAST_MODE            /* WdgMMode: 2  WdgMTrigger: WdgMTrigger_Cpu0 */                                },
    {   19                                           ,  WdgIfConf_WdgIfDevice_WdgIfDevice_Safety     ,  WDGIF_FAST_MODE            /* WdgMMode: 2  WdgMTrigger: WdgMTrigger_Safety */                              },
    {   19                                           ,  WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu2       ,  WDGIF_FAST_MODE            /* WdgMMode: 2  WdgMTrigger: WdgMTrigger_Cpu2 */                                },
    {   19                                           ,  WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu1       ,  WDGIF_FAST_MODE            /* WdgMMode: 2  WdgMTrigger: WdgMTrigger_Cpu1 */                                }
};


CONST(WdgM_PrvModeType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_PrvMode_0[3] =
{	    /* ExpiredSupervisionCycleTol                  SchMWdgMSupervisionCycle                                 SupervisionCycle(in mili seconds)               NoOfAliveSupervision                            NoOfDeadlineSupervision                         NoOfLocalStatusParams                           NoOfTrigger                                     PtrToAliveSupervision                           PtrToDeadlineSupervision                        PtrToLocalStatusParams                          PtrToTrigger                                    Comment */                                    
    
    {   0                                            ,  RTE_MODE_WdgMSupervisionCycle_SUPERVISION_CYCLE_0      ,  WDGM_SUPERVISION_CYCLE_0                     ,  0                                            ,  0                                            ,  0                                            ,  0                                            ,  NULL_PTR                                     ,  NULL_PTR                                     ,  NULL_PTR                                     ,  NULL_PTR                                       /* WdgMMode: Initial */                      },
    {   0                                            ,  RTE_MODE_WdgMSupervisionCycle_SUPERVISION_CYCLE_0      ,  WDGM_SUPERVISION_CYCLE_0                     ,  0                                            ,  0                                            ,  0                                            ,  0                                            ,  NULL_PTR                                     ,  NULL_PTR                                     ,  NULL_PTR                                     ,  NULL_PTR                                       /* WdgMMode: Sleep */                        },
    {   0                                            ,  RTE_MODE_WdgMSupervisionCycle_SUPERVISION_CYCLE_0      ,  WDGM_SUPERVISION_CYCLE_0                     ,  0                                            ,  4                                            ,  1                                            ,  4                                            ,  NULL_PTR                                     ,  &WdgM_DeadlineSupervision_0[0]               ,  &WdgM_LocalStatusParams_0[0]                 ,  &WdgM_Trigger_0[0]                             /* WdgMMode: Run */                          }
};

CONST(WdgM_ConfigType, WDGM_CONST_FAST_UNSPECIFIED)  WdgMConfigSet_4Cyl =
{
    0                                                           , /* InitialMode */
    1                                                           , /* SleepMode */
    3                                                           , /* NoOfMode */
    WDGM_INVALID_DEM_EVENT_ID                                   , /* ErrorImproperCaller */
    WDGM_INVALID_DEM_EVENT_ID                                   , /* ErrorMonitoring */
    WDGM_INVALID_DEM_EVENT_ID                                   , /* ErrorSetMode */
    &WdgM_RunningCounterValue[0]                                , /* PtrToRunningCounterValue */
    &WdgM_DeadlineIndices[0]                                    , /* PtrToDeadlineIndices */
    &WdgM_PrvMode_0[0]                                            /* PtrToMode */
};

#define WDGM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


#define WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"
VAR(TickType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED)  WdgM_RunningCounterValue[WDGM_MAX_DEADLINE_SUPERVISIONS];
#define WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_VAR_FAST_CLEARED_16
#include "WdgM_Cfg_MemMap.h"
VAR(uint16, WDGM_VAR_FAST_CLEARED_16) WdgM_DeadlineIndices[8];
#define WDGM_STOP_SEC_VAR_FAST_CLEARED_16
#include "WdgM_Cfg_MemMap.h"




