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


#ifndef WDGIF_CFG_H
#define WDGIF_CFG_H


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */



#include "Wdg_6_IfxUc1Cpu0.h"
#if (!defined(WDG_6_IFXUC1CPU0_AR_RELEASE_MAJOR_VERSION) || (WDG_6_IFXUC1CPU0_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDG_6_IFXUC1CPU0_AR_RELEASE_MINOR_VERSION) || (WDG_6_IFXUC1CPU0_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "Wdg_6_IfxUc1Cpu1.h"
#if (!defined(WDG_6_IFXUC1CPU1_AR_RELEASE_MAJOR_VERSION) || (WDG_6_IFXUC1CPU1_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDG_6_IFXUC1CPU1_AR_RELEASE_MINOR_VERSION) || (WDG_6_IFXUC1CPU1_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "Wdg_6_IfxUc1Cpu2.h"
#if (!defined(WDG_6_IFXUC1CPU2_AR_RELEASE_MAJOR_VERSION) || (WDG_6_IFXUC1CPU2_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDG_6_IFXUC1CPU2_AR_RELEASE_MINOR_VERSION) || (WDG_6_IFXUC1CPU2_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "Wdg_6_IfxUc1Safety.h"
#if (!defined(WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION) || (WDG_6_IFXUC1SAFETY_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION) || (WDG_6_IFXUC1SAFETY_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "WdgIf_Types.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define WDGIF_DEV_ERROR_DETECT                                       (STD_ON)
#define WDGIF_VERSION_INFO_API                                       (STD_ON)
#define WDGIF_NUMBER_OF_DEVICES                                      (4)

/* Symbolic names for Watchdog instances */
#define WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu0                       ((uint8) (0))
#define WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu1                       ((uint8) (1))
#define WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu2                       ((uint8) (2))
#define WdgIfConf_WdgIfDevice_WdgIfDevice_Safety                     ((uint8) (3))

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/* WdgIf_ModeType WdgMode is recommended but to avoid MISRA warning (Mismatch in AUTOSAR spec of WdgIf & Wdg) */
typedef P2FUNC(Std_ReturnType, WDGIF_APPL_CODE, WdgIf_SetModefptr)(WdgIf_ModeType Mode);
/* uint16 Timeout  is recommended but to avoid MISRA warning (Mismatch in AUTOSAR spec of WdgIf & Wdg) */
typedef P2FUNC(void, WDGIF_APPL_CODE, WdgIf_Triggerfptr)(uint16 timeout);

typedef struct
{
	VAR(WdgIf_SetModefptr,AUTOMATIC) SetMode;
	VAR(WdgIf_Triggerfptr,AUTOMATIC) SetTriggerCondition;
}WdgIf_DeviceType;

#define WDGIF_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgIf_MemMap.h"

extern CONST(WdgIf_DeviceType, WDGIF_CONST_FAST_UNSPECIFIED) WdgIf_Device[WDGIF_NUMBER_OF_DEVICES];

#define WDGIF_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgIf_MemMap.h"


/*
***************************************************************************************************
* External declaration
***************************************************************************************************
*/


#define WDGIF_START_SEC_CODE
#include "WdgIf_MemMap.h"

/* Legacy Functions: */
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_RequestQuery(void);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetResponseTime(VAR(uint32,AUTOMATIC) tiResponseTime_u32);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRequest(P2VAR(WdgIf_RequestType_t,AUTOMATIC,WDGIF_APPL_DATA)xRequest_pst);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReq(P2VAR(WdgIf_Rb_RequestType_tst,AUTOMATIC,WDGIF_APPL_DATA)xRequest_pst);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetResponse (VAR(uint32,AUTOMATIC) xResponseValue_u32);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_Transmit(void);
extern FUNC(void, WDGIF_CODE) WdgIf_Rb_WatchDogHandle(void);
extern FUNC(uint32, WDGIF_CODE) WdgIf_Rb_WatchDogAnswer(VAR(uint8,AUTOMATIC) xQuery_u8);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegCanTdi(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegInitWdr(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetRegWda(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetWda(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetRegCanTdi(VAR(boolean,AUTOMATIC) isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetRegInitWdr(VAR(boolean,AUTOMATIC) isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReg_Tst0(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetReg_Tst0(VAR(boolean,AUTOMATIC) isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_GetReg_Tst1(P2VAR(boolean,AUTOMATIC,WDGIF_APPL_DATA)isActive_b);
extern FUNC(Std_ReturnType, WDGIF_CODE) WdgIf_Rb_SetReg_Tst1(VAR(boolean,AUTOMATIC) isActive_b);

#define WDGIF_STOP_SEC_CODE
#include "WdgIf_MemMap.h"


/* WdgIf Autosar Api's */
#define WDGIF_START_SEC_CODE_FAST
#include "WdgIf_MemMap.h"

extern FUNC(Std_ReturnType, WDGIF_CODE_FAST) WdgIf_SetMode(VAR(uint8,AUTOMATIC) DeviceIndex, VAR(WdgIf_ModeType,AUTOMATIC) WdgMode);
extern FUNC(void, WDGIF_CODE_FAST) WdgIf_SetTriggerCondition(VAR(uint8,AUTOMATIC) DeviceIndex,VAR(uint16,AUTOMATIC) Timeout);

#define WDGIF_STOP_SEC_CODE_FAST
#include "WdgIf_MemMap.h"


/* WdgIf Autosar Version info Api */
#define WDGIF_START_SEC_CODE_SLOW
#include "WdgIf_MemMap.h"

extern FUNC(void, WDGIF_CODE_SLOW) WdgIf_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, WDGIF_APPL_DATA) VersionInfoPtr);

#define WDGIF_STOP_SEC_CODE_SLOW
#include "WdgIf_MemMap.h"



#endif /*WDGIF_CFG_H*/

