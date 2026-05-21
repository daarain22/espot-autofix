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
* $Name______:EcuM_Prv$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
* $History___:
* 
* AR40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 1     29.04.2015 RMU9COB
*   CSCRM00636819_ImplementationOfEcuMGoHalt
* 
* AR40.6.1.0; 0     02.04.2015 JNA5COB
*   CSCRM00773746: EcuM Default shutdown cause
* 
* AR40.6.0.0; 1     18.12.2014 JNA5COB
*   CSCRM00726610:Improve EcuM Error Handling
* 
* AR40.6.0.0; 0     15.12.2014 RMU9COB
*   CSCRM00663718-MultipleCallingOfEcuM_StartupTwo
* 
* AR40.5.1.0; 0     15.10.2014 RRJ2COB
*   CSCRM00636797:EcuM Auto Id Generation
* 
* AR40.5.0.0; 0     20.07.2014 RRJ2COB
*   CSCRM00669330: EcuM Support for Monitoring Apis
* 
* AR40.4.1.0; 0     05.05.2014 JNA5COB
*   CSCRM00620964:Split bsw implementation
* 
* AR40.4.0.0; 7     02.01.2014 RRJ2COB
*   CSCRM00536533:SLEEP PHASE_TEST FINDINGS FIXED
* 
* AR40.4.0.0; 6     30.12.2013 RRJ2COB
*    CSCRM00536533:Sleep phase_Review Findings From Kelna_Corrected
* 
* $
**********************************************************************************************************************
    extern variables
***************************************************************************************************
 </BASDKey>*/
/* PRQA S 850 EOF */
/*MISRA RULE 19.8 VIOLATION: ECUM_CODE, ECUM_APPL_CODE, ECUM_CALLOUT_CODE, etc. is not defined. This is to be defined in Compiler_Cfg.h by integrator */

#ifndef ECUM_PRV_H
#define ECUM_PRV_H

/*
 ***************************************************************************************************
 * Preprocessor includes
 ***************************************************************************************************
*/
#include "EcuM.h" /* nowhere specified. required for Std_Types.h */
#include "EcuM_Callout.h" /*Required for EcuM callout api's*/
/*
 ***************************************************************************************************
 * Preprocessor Defines
 ***************************************************************************************************
*/

/* Interface API IDs for DET interface*/
#define ECUM_MODULE_ID                  (10U)
#define ECUM_INSTANCE_ID                (0U)
#define ECUM_GETVERINFO_APIID           (0x00U)
#define ECUM_GODOWN_APIID               (0x1fU)
#define ECUM_GOHALT_APIID               (0x20U)
#define ECUM_GOPOLL_APIID               (0x21U)
#define ECUM_INIT_APIID                 (0x01U)
#define ECUM_START_TWO_APIID            (0x1aU)
#define ECUM_SHUTDOWN_APIID             (0x02U)
#define ECUM_SELECT_SHUT_TAR_APIID      (0x06U)
#define ECUM_GET_SHUT_TAR_APIID         (0x09U)
#define ECUM_LAST_SHUT_TAR_APIID        (0x08U)
#define ECUM_SELECT_SHUT_CAUSE_APIID    (0x1bU)
#define ECUM_GET_SHUT_CAUSE_APIID       (0x1cU)
#define ECUM_GET_MOST_REC_SHUT_APIID    (0x1dU)
#define ECUM_GET_NEXT_REC_SHUT_APIID    (0x1eU)
#define ECUM_GET_PEND_APIID             (0x0dU)
#define ECUM_CLEAR_WKEVENT_APIID        (0x16U)
#define ECUM_GET_VALIDATE_APIID         (0x15U)
#define ECUM_GET_EXPIRED_APIID          (0x19U)
#define ECUM_SEL_BOOT_APIID             (0x12U)
#define ECUM_GET_BOOT_APIID             (0x13U)
#define ECUM_MAIN_FUNC_APIID            (0x18U)
#define ECUM_SET_WKEVENT_APIID          (0x0cU)
#define ECUM_VAL_WKEVENT_APIID          (0x14U)
#define ECUM_RB_MO_GETACTIVEPBINDEX_APIID   (0x22U)
#define ECUM_RB_MO_INITCHECK_APIID      (0x23U)
#define ECUM_RB_MO_INITCHECKINV_APIID   (0x24U)


/*---------------------------Det error ids--------------------------------------------*/
#define ECUM_E_UNINIT                                                   (0x10U)
#define ECUM_E_SERVICE_DISABLED                                         (0x11U)
#define ECUM_E_NULL_POINTER                                             (0x12U)
#define ECUM_E_INVALID_PAR                                              (0x13U)
#define ECUM_E_STATE_PAR_OUT_OF_RANGE                                   (0x16U)
#define ECUM_E_UNKNOWN_WAKEUP_SOURCE                                    (0x17U)
#define ECUM_E_COREREADY_TIMEOUT_EXPIRED                                (0x04U)
/*Error for GetResource api*/
#define ECUM_E_OS_GET_RESOURCE_FAILED                                   (0x05U)
/*Error for ReleaseResource api*/
#define ECUM_E_OS_RELEASE_RESOURCE_FAILED                               (0x06U)
/*Error if Shutdown service API's called after NvM Mirror Update*/
#define ECUM_E_SHUTDOWN_STACK_UPDATED                                   (0x07U)
/*Error code for Post build selected pointer, if it is inconsistent*/
#define ECUM_E_CONFIGURATION_DATA_INCONSISTENT                          (0x18U)
/*Error code for RAM hash check fail, during wakeup from sleep mode*/
#define ECUM_E_RAM_CHECK_FAILED                                         (0x19U)
/*Error code for post build selected pointer, if it is NULL*/
#define ECUM_E_NULL_PTR_RETURNED                                        (0x30U)
/*Error code for post build selected pointer, if it is invalid. ie.) the pointer which is not generated from EcuM configset*/
#define ECUM_E_INVALID_PTR_RETURNED                                     (0x31U)
/*Error code for any core failed to start during EcuM Startup*/
#define ECUM_E_START_CORE_FAILED                                        (0x32U)

/* Phases of EcuM4.0 flex*/
#define ECUM_PRV_PHASE_START_PREOS                                       (0x01)
#define ECUM_PRV_PHASE_START_POSTOS                                      (0x02U)
#define ECUM_PRV_PHASE_UP                                                (0x03U)
#define ECUM_PRV_PHASE_OFF_PREOS                                         (0x04U)
#define ECUM_PRV_PHASE_OFF_POSTOS                                        (0x05U)
#define ECUM_PRV_PHASE_GO_SLEEP                                          (0x06U)
#define ECUM_PRV_PHASE_HALT                                              (0x07U)
#define ECUM_PRV_PHASE_POLL                                              (0x08U)
#define ECUM_PRV_PHASE_WAKEUP_RESTART                                    (0x09U)

/*
**************************************************************************************************
* Type Declarations
**************************************************************************************************
*/

typedef enum
{
    ECUM_PRV_NO_SLEEP_E = 0,
    ECUM_PRV_GOPOLL_E =1,
    ECUM_PRV_GOHALT_E=2
} EcuM_Prv_SleepType_Enum_ten;

typedef enum
{
    ECUM_PRV_NORMAL_E = 0,
    ECUM_PRV_RESOURCE_NOT_ACQUIRED_E =1,
    ECUM_PRV_WAKEUP_REQUEST_E=2
} EcuM_Prv_WakeupRestartReason_Enum_ten;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************/
#define ECUM_START_SEC_VAR_POWER_ON_CLEARED_8
#include "EcuM_Cfg_MemMap.h"
/* Variable to store the Selected Boot target*/
extern VAR(EcuM_BootTargetType,ECUM_VAR)  EcuM_Prv_dataSelectedBootTarget_u8;
/* Variable which stores the informaition if EcuM_Prv_dataSelectedBootTarget_u8 has been set with EcuM_SelectBootTarget
 * This is needed because ECUM_START_SEC_VAR_POWER_ON_INIT_8 does not exist */
extern VAR(uint8,ECUM_VAR)  EcuM_Prv_dataSelectedBootTargetInit_u8;

#define ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

/*Tells the present Phase of the EcuM*/
extern VAR(uint8,ECUM_VAR)  EcuM_Prv_dataPresentPhase_u8;
extern VAR( uint8, ECUM_VAR )   EcuM_Prv_idxShutdownInfoIndex_u8;
extern VAR(EcuM_ShutdownTargetType, ECUM_VAR)   EcuM_Prv_dataSelectedShutdownTarget_u8;/* Variable to store the selected Shutdown target*/
extern VAR( uint8, ECUM_VAR )  EcuM_Prv_SlaveCoreTimeoutCtr_u8;/*Timeout counter slave core during shutdown synchronization*/
#if ECUM_SLEEP_SUPPORT_ENABLE
extern VAR( uint8, ECUM_VAR ) EcuM_Prv_SleepMode_u8;
#endif//ECUM_SLEEP_SUPPORT_ENABLE

#define ECUM_STOP_SEC_VAR_CLEARED_8
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"
/* Variable to store the Pending Wakeup Events*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR )  EcuM_Prv_dataPendingWakeupEvents_u32;
/*Variable to store the Old Pending Wakeup Events*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR )  EcuM_Prv_dataOldPendingWakeupEvents_u32;
/* Variable to store the Validated Wakeup Events*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR )  EcuM_Prv_dataValidatedWakeupEvents_u32;
/* Variable to store the Expired Wakeup Events*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR )  EcuM_Prv_dataExpiredWakeupEvents_u32;
/* Variable to store the Cleared Wakeup Events*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataClrWkpEventsInd_u32;
/* Variable to store the Pending Wakeup Events for BswM indincation*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataPndWkpEventsInd_u32;
/* Variable to store the Validated Wakeup Events for BswM indincation*/
extern VAR( EcuM_WakeupSourceType, ECUM_VAR ) EcuM_Prv_dataValWkpEventsInd_u32;
/* Variable to store the Clear Wakeup Events */
extern VAR( EcuM_WakeupSourceType, ECUM_VAR )EcuM_Prv_dataExpWkpEventsInd_u32;

#define ECUM_STOP_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_CLEARED_16
#include "EcuM_Cfg_MemMap.h"
/* Variable to store the wake up validation Timeout Timer */
extern VAR( uint16, ECUM_VAR )  EcuM_Prv_WkpSrcValidationTimeoutCtr_u16;
#define ECUM_STOP_SEC_VAR_CLEARED_16
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_SAVED_ZONE0_BOOLEAN
#include "EcuM_Cfg_MemMap.h"
/* EcuM_Prv_isNvMReadAllFinished_b-->to enable or disable EcuM_Get.. api's which needs NvM support.
 * If TRUE EcuM_Get.. api's will return the shutdown info .
 * If FALSE EcuM_Get.. api's will return E_NOT_OK.  */
extern VAR(boolean, ECUM_VAR) EcuM_Prv_isNvMReadAllFinished_b;

#define ECUM_STOP_SEC_VAR_SAVED_ZONE0_BOOLEAN
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"

/*array used to hold the initalization status of startupTwo*/
extern VAR( boolean, ECUM_VAR ) EcuM_Prv_flgIsStartupTwoCalled_ab[ECUM_CFG_NUM_OS_CORES];
extern VAR(boolean,ECUM_VAR)  EcuM_Prv_flgIsModuleInitialised_b ; /*EcuM_Init is called or not*/

extern VAR( boolean, ECUM_VAR ) EcuM_Prv_flgCoreReady_ab[ECUM_CFG_NUM_OS_CORES];

/* EcuM_Prv_flgShutdownInfoDoNotUpdate_b --> to enable or disable shutdown info change.
 * if TRUE EcuM _SelectShutdownTarget & EcuM_SelectShutdownCause API's cannot be used
if FALSE EcuM _SelectShutdownTarget & EcuM_SelectShutdownCause API's can be used*/
extern VAR(boolean, ECUM_VAR) EcuM_Prv_flgShutdownInfoDoNotUpdate_b;

/* EcuM_Prv_isEcuMGoDownFailed_b -->to enable or disable shutdown info update.
 * If TRUE updating the shutdown info stack is not possible
If FALSE we are allowed to update the shutdown info stack  --> EcuM_Rb_dataShutdownInfo_ast[]*/
extern VAR(boolean, ECUM_VAR) EcuM_Prv_isEcuMGoDownFailed_b;
/*Flag to indicate the updatability of shutdown target*/
extern VAR(boolean, ECUM_VAR) EcuM_Prv_flgShutdownTargetDoNotUpdate_b;

/*To indicate whether shutdown process can be started*/
extern VAR(boolean, ECUM_VAR) EcuM_Prv_flgGoDown_b;
#if ECUM_SLEEP_SUPPORT_ENABLE
extern VAR(EcuM_Prv_SleepType_Enum_ten, ECUM_VAR) EcuM_Prv_SleepReqType;
extern VAR(EcuM_Prv_WakeupRestartReason_Enum_ten, ECUM_VAR) EcuM_Prv_WakeupRestartReason;
extern VAR(boolean, ECUM_VAR) EcuM_Prv_flgwakeupRestart_b;

extern VAR(boolean, ECUM_VAR) EcuM_Prv_flgClearWakeupRestart_b;

#if(ECUM_CFG_MULTICORE_ENABLED  ==  STD_ON)
extern VAR(boolean, ECUM_VAR) EcuM_Prv_AllCoreSleepReady_b;
extern volatile VAR( boolean, ECUM_VAR ) EcuM_Prv_flgSleepReady_ab[ECUM_CFG_NUM_OS_CORES];
extern volatile VAR(boolean, ECUM_VAR) EcuM_Prv_RAMCheckPassed_b;
#endif //ECUM_CFG_MULTICORE_ENABLED
#endif//ECUM_SLEEP_SUPPORT_ENABLE
#define ECUM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
/*The ptr to the EcuM whole config pb structure*/
extern P2CONST(EcuM_ConfigType, ECUM_VAR, ECUM_APPL_CONST) EcuM_Rb_adrConfigPtr_st;
#define ECUM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_VAR_INIT_8
#include "EcuM_Cfg_MemMap.h"

extern VAR( EcuM_ShutdownCauseType, ECUM_VAR )  EcuM_Prv_dataSelectedShutdownCause_u8;/* Variable to store the selected Shutdown cause*/

#define ECUM_STOP_SEC_VAR_INIT_8
#include "EcuM_Cfg_MemMap.h"


#define ECUM_START_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
extern FUNC( void, ECUM_CODE ) EcuM_Prv_ShutdownInfoPush( EcuM_Rb_dataShutdownInfo_t dataInfo_u32 );
extern FUNC( boolean, ECUM_CODE ) EcuM_Prv_hasCheckWakeupSourceGetHandle_b( EcuM_WakeupSourceType datasource_u32);
extern FUNC( void, ECUM_CODE ) EcuM_Prv_ProceedShutdown( void );
extern FUNC(void, ECUM_CODE ) EcuM_Prv_WakeupValidation(void);
#if ECUM_SLEEP_SUPPORT_ENABLE
extern FUNC( void, ECUM_CODE ) EcuM_Prv_GoSleepSequence(uint8 dataSleepModeHandle_u8);
extern FUNC( void, ECUM_CODE ) EcuM_Prv_WakeupRestartSequence ( void);
extern FUNC(void, ECUM_CODE) EcuM_Prv_PollingSequence(uint8 dataSleepModeHandle_u8);
extern FUNC(void, ECUM_CODE) EcuM_Prv_HaltingSequence(uint8 dataSleepModeHandle_u8);
extern FUNC( void, ECUM_CODE ) EcuM_Prv_ProceedSleep(void);
extern FUNC(StatusType, ECUM_CODE)EcuM_Prv_GetResource(CoreIdType core_ID);
extern FUNC(StatusType, ECUM_CODE)EcuM_Prv_ReleaseResource(CoreIdType core_ID);
#endif// ECUM_SLEEP_SUPPORT_ENABLE
#define ECUM_STOP_SEC_CODE
#include "EcuM_Cfg_MemMap.h"
#endif /*ECUM_PRV_H*/

