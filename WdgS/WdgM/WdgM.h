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
 * $Namespace_:\Comp\WdgM$
 * $Class_____:H$
 * $Name______:WdgM$
 * $Variant___:AR40.7.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef WDGM_H
#define WDGM_H


/*TRACE[WDGM014] Follow predefined file inculde structure*/
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "WdgM_Cfg.h"
#if(defined(WDGM_VARIANT_POST_BUILD))
#include "WdgM_PBcfg.h"
#endif

#if((WDGM_RTE_DISABLED) == (STD_OFF))
/* TRACE[WDGMFCK] The module header file WdgM.h shall include Rte_WdgM_Type.h */
#include "Rte_WdgM_Type.h"
#endif /*(WDGM_RTE_DISABLED == STD_OFF)*/

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

#define WDGM_AR_RELEASE_MAJOR_VERSION               (4)
#define WDGM_AR_RELEASE_MINOR_VERSION               (0)
#define WDGM_AR_RELEASE_REVISION_VERSION            (2)

#define WDGM_SW_MAJOR_VERSION                       (7)
#define WDGM_SW_MINOR_VERSION                       (0)
#define WDGM_SW_PATCH_VERSION                       (0)

#define WDGM_MODULE_ID                              (13)
#define WDGM_VENDOR_ID                              (6)

/* Interface API IDs for DET interface */
#define  WDGM_INSTANCE_ID                           ((uint8)(0))
#define  WDGM_INIT_APIID                            ((uint8)0x00)
#define  WDGM_DE_INIT_APIID                         ((uint8)0x01)
#define  WDGM_GET_VERSION_INFO_APIID                ((uint8)0x02)
#define  WDGM_SET_MODE_APIID                        ((uint8)0x03)
#define  WDGM_UPDATE_ALIVE_COUNTER_APIID            ((uint8)0x04)
#define  WDGM_CHECKPOINT_REACHED_APIID              ((uint8)0x0e)
#define  WDGM_MAIN_FUNCTION_APIID                   ((uint8)0x08)
#define  WDGM_GET_MODE_APIID                        ((uint8)0x0b)
#define  WDGM_GET_LOCAL_STATUS_APIID                ((uint8)0x0c)
#define  WDGM_GET_GLOBAL_STATUS_APIID               ((uint8)0x0d)
#define  WDGM_PERFORM_RESET_APIID                   ((uint8)0x0f)
#define  WDGM_GET_FIRST_EXPIRED_SEID_APIID          ((uint8)0x10)

/* Det error Ids */
#define  WDGM_E_NO_INIT                             ((uint8)(0x10))
#define  WDGM_E_PARAM_CONFIG                        ((uint8)(0x11))
#define  WDGM_E_PARAM_MODE                          ((uint8)(0x12))
#define  WDGM_E_PARAM_SEID                          ((uint8)(0x13))
#define  WDGM_E_INV_POINTER                         ((uint8)(0x14))
#define  WDGM_E_DISABLE_NOT_ALLOWED                 ((uint8)(0x15))
#define  WDGM_E_CPID                                ((uint8)(0x16))
#define  WDGM_E_DEPRECATED                          ((uint8)(0x17))
#define  WDGM_E_AMBIGIOUS                           ((uint8)(0x18))
#define  WDGM_E_SEDEACTIVATED                       ((uint8)(0x19))
/*
 * WDGM_E_OS_COUNTER error Id is not specified in Autosar spec. It is vendor (BOSCH) specific.
 * Reason for choosing Det value as 0x80 is, currently AUTOSAR has DET value till 0x19. In future if AUTOSAR introduces
 * new Det value (may be 0x20) then the new value should not clash (match) with vendor (BOSCH) specific Det value.
 * So it decided that vendor (BOSCH) specific Det value will start from 0x80.
 * TRACE[BSW_SWS_AR4_0_R2_WatchDogManager_Ext-2824]
 */
#define  WDGM_E_OS_COUNTER                          ((uint8)(0x80))

/* Global Status */
#define WDGM_GLOBAL_STATUS_OK                       ((WdgM_GlobalStatusType)(0))
#define WDGM_GLOBAL_STATUS_FAILED                   ((WdgM_GlobalStatusType)(1))
#define WDGM_GLOBAL_STATUS_EXPIRED                  ((WdgM_GlobalStatusType)(2))
#define WDGM_GLOBAL_STATUS_STOPPED                  ((WdgM_GlobalStatusType)(3))
#define WDGM_GLOBAL_STATUS_DEACTIVATED              ((WdgM_GlobalStatusType)(4))

/* Local Status */
#define WDGM_LOCAL_STATUS_OK                        ((WdgM_LocalStatusType)(0))
#define WDGM_LOCAL_STATUS_FAILED                    ((WdgM_LocalStatusType)(1))
#define WDGM_LOCAL_STATUS_EXPIRED                   ((WdgM_LocalStatusType)(2))
#define WDGM_LOCAL_STATUS_DEACTIVATED               ((WdgM_LocalStatusType)(4))

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#define WDGM_START_SEC_VAR_FAST_INIT_8
#include "WdgM_Cfg_MemMap.h"

/* TRACE[WDGM239] Global supervsion status should be available for debugging */
extern VAR(WdgM_GlobalStatusType, WDGM_VAR_FAST_INIT_8)  WdgM_GlobalStatus;
extern VAR(WdgM_GlobalStatusType, WDGM_VAR_FAST_INIT_8) WdgM_Prv_SetMode_GlobalStatus;

#define WDGM_STOP_SEC_VAR_FAST_INIT_8
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_CODE
#include "WdgM_Cfg_MemMap.h"

/* API-Functions Prototype Declaration */
extern FUNC(void, WDGM_CODE) WdgM_MainFunction(void);

#define WDGM_STOP_SEC_CODE
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_CODE_FAST
#include "WdgM_Cfg_MemMap.h"

extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_SetMode(VAR(WdgM_ModeType,AUTOMATIC) Mode, VAR(uint16,AUTOMATIC) CallerID);
extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_GetMode (P2VAR(WdgM_ModeType,AUTOMATIC,WDGM_APPL_DATA)Mode);
extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_CheckpointReached(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID, VAR(WdgM_CheckpointIdType,AUTOMATIC) CheckpointID);
extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_UpdateAliveCounter(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID);
extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_GetLocalStatus(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID, P2VAR(WdgM_LocalStatusType,AUTOMATIC,WDGM_APPL_DATA)Status);
extern FUNC(Std_ReturnType, WDGM_CODE_FAST) WdgM_GetGlobalStatus(P2VAR(WdgM_GlobalStatusType,AUTOMATIC,WDGM_APPL_DATA)Status);
extern FUNC(void, WDGM_CODE_FAST) WdgM_PerformReset(void);

#define WDGM_STOP_SEC_CODE_FAST
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_CODE_SLOW
#include "WdgM_Cfg_MemMap.h"

extern FUNC(void, WDGM_CODE_SLOW) WdgM_Init(P2CONST(WdgM_ConfigType, AUTOMATIC, WDGM_APPL_CONST)ConfigPtr);
extern FUNC(void, WDGM_CODE_SLOW) WdgM_DeInit(void);
#if ( (WDGM_VERSION_INFO_API) == (STD_ON) )
extern FUNC(void, WDGM_CODE_SLOW) WdgM_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC,WDGM_APPL_DATA)VersionInfo);
#endif /*(WDGM_VERSION_INFO_API) == (STD_ON)*/
extern FUNC(Std_ReturnType, WDGM_CODE_SLOW) WdgM_GetFirstExpiredSEID(P2VAR(WdgM_SupervisedEntityIdType,AUTOMATIC,WDGM_APPL_DATA)SEID);

#define WDGM_STOP_SEC_CODE_SLOW
#include "WdgM_Cfg_MemMap.h"

#endif /*WDGM_H*/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.7.0.0; 1     16.07.2015 MAL6KOR
 *   CSCRM00881375 : Software version update & MISRA 2012 analysis
 * 
 * AR40.7.0.0; 0     16.07.2015 ABI5KOR
 *   Errata 4721 fix
 * 
 * AR40.6.0.0; 0     16.01.2015 JGU4KOR
 *   CSCRM00725008: Modified for E01/2015 release
 * 
 * AR40.5.1.0; 0     30.10.2014 JGU4KOR
 *   CSCRM00738394: Update the software release version in all components for 
 *   E10/2014 (pre release)
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 2     27.12.2013 JGU4KOR
 *   Updation for Jan 2014 Release
 * 
 * AR40.4.0.0; 1     03.12.2013 JGU4KOR
 *     CSCRM00572711: Review changes for Compiler Abstraction
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   CSCRM00523731 : Provide MemMap header for each COMP
 * 
 * AR40.3.0.0; 0     17.07.2013 SKH8KOR
 *   QAC and Review findings for E7/2013
 * 
 * AR40.2.0.0; 5     28.06.2013 SKH8KOR
 *   Update for CSCRM00527734 (reduce locking), CSCRM00528347 (script validation
 *    checks)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:WdgM$
 **********************************************************************************************************************
</BASDKey>*/
