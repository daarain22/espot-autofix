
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
***************************************************************************************************
* 									Includes
***************************************************************************************************
*/
#include "EcuM.h" /* This is specified by Coding Guidelines as <module>_Cfg.c */
#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != 4))
	#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != 0))
	#error “AUTOSAR minor version undefined or mismatched“
#endif
#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != 4))
	#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != 0))
	#error “AUTOSAR minor version undefined or mismatched“
#endif
/****************************************************************************************************
 *                                   CONFIGURATION PARAMETERS
 ***************************************************************************************************/
/*The structure remains same as EcuM3.x implementation. ResetReason has to be acquired from Mcu configuration*/
/*************************************************************************************************
Container Name	  :	EcuMWakeupSource
Description		  : Contains all the Pre Compile Parameters related to WakeupSource container.
****************************************************************************************************/
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
CONST( EcuM_Cfg_dataWkupSrcStruct_tst,  ECUM_CONST)  EcuM_Cfg_idxWakeupSourcesPC_au32[ECUM_NUM_OF_WKP_SOURCES] =
{/*IsComChannelPresent,       ComChannelReferance,                     ResetReason,             ValidationTimeout,   IsWakeupSourcePolling,                WakeupSourceId                         */
{	   FALSE          ,       255                                   ,  MCU_RESET_UNDEFINED   ,         0         ,        FALSE  ,              EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER},
{	   FALSE          ,       255                                   ,  MCU_RESET_UNDEFINED   ,         0         ,        FALSE  ,              EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET},
{	   FALSE          ,       255                                   ,  MCU_RESET_UNDEFINED   ,         0         ,        FALSE  ,              EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET},
{	   FALSE          ,       255                                   ,  MCU_RESET_UNDEFINED   ,         0         ,        FALSE  ,              EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG},
{	   FALSE          ,       255                                   ,  MCU_RESET_UNDEFINED   ,         0         ,        FALSE  ,              EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG}
};
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"


/*************************************************************************************************
Container Name	  : EcuMGoDownAllowedUsers
Description       : Contains Module ID's configured for calling EcuM_GoDown
****************************************************************************************************/
#define ECUM_START_SEC_CONST_16
#include "EcuM_Cfg_MemMap.h"
#if(ECUM_DEF_BEHAVIOUR_ENABLED == STD_ON)
CONST( uint16,  ECUM_CONST)  EcuM_Cfg_idxGoDownValidCallerArr_au16[ECUM_CFG_GODOWN_CALLER_ARR_LEN]  =
{

    32770,
    3,
    2,
    1
};
#endif
#define ECUM_STOP_SEC_CONST_16
#include "EcuM_Cfg_MemMap.h"
#if ECUM_SLEEP_SUPPORT_ENABLE
/*********************************************************************************************************************
Container Name	  :	EcuMSleepMode
Description		  : Contains all the Pre Compile Parameters related to SleepModes container
*********************************************************************************************************************/

#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
CONST( EcuM_Cfg_dataSleepModeStruct_tst,  ECUM_CONST)  EcuM_Cfg_idxSleepModes_au32[ECUM_CFG_NUM_SLEEP_MODES]=
{/*    IsCPUSuspend   ,   EquivalentMcuMode  ,     WakeupSourceMask */

};

#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
#endif

