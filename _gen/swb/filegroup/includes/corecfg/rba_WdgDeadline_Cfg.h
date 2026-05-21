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

#ifndef RBA_WDGDEADLINE_CFG_H
#define RBA_WDGDEADLINE_CFG_H

/*
 ***********************************************************************************************************************
 * PreCompile configuration
 ***********************************************************************************************************************
 */

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#include "WdgM.h"
#if (!defined(WDGM_AR_RELEASE_MAJOR_VERSION) || (WDGM_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGM_AR_RELEASE_MINOR_VERSION) || (WDGM_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


/* API IDs */
#define RBA_WDGDEADLINE_APPLICATION0_TASK0_PROC_APIID                ((uint8)0x1)
#define RBA_WDGDEADLINE_APPLICATION0_TASK1_PROC_APIID                ((uint8)0x2)
#define RBA_WDGDEADLINE_MAINFUNCTION_APIID                           ((uint8)0x3)
#define RBA_WDGDEADLINE_APPLICATION0_TASK3_PROC_APIID                ((uint8)0x4)

/* Det error IDs */
#define RBA_WDGDEADLINE_E_WDGM_NOT_INIT                              ((uint8)(0x10))
#define RBA_WDGDEADLINE_E_INV_POINTER                                ((uint8)(0x14))

/* Constants from Configuration */
#define RBA_WDGDEADLINE_CFG_DEV_ERROR_DETECT                         (STD_ON)
#define RBA_WDGDEADLINE_CFG_VERSION_INFO_API                         (STD_ON)
#define RBA_WDGDEADLINE_CFG_NUMBER_OF_BSW_TASK                       (4)
#define RBA_WDGDEADLINE_CFG_NUMBER_OF_ASW_TASK                       (0)
#define RBA_WDGDEADLINE_CFG_NUMBER_OF_ASW_PARTITION                  (0)

/* Shutdown Behaviour - Switch to make it ON/OFF */
#define RBA_WDGDEADLINE_CFG_ENABLE_SHUTDOWN_BEHAVIOUR                (STD_OFF)

/* Switch to enable/disable mode switch */
#define RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH                       (STD_ON)
/*
 *******************************************************************************
 * Extern declarations
 *******************************************************************************
 */



#define RBA_WDGDEADLINE_START_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

extern FUNC(void, RBA_WDGDEADLINE_CODE_SLOW) rba_WdgDeadline_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, RBA_WDGDEADLINE_APPL_DATA)VersionInfoPtr);

#define RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

#define RBA_WDGDEADLINE_START_SEC_CODE
#include "rba_WdgDeadline_MemMap.h"

extern FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task0_Proc (void);
extern FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task1_Proc (void);
extern FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_MainFunction (void);
extern FUNC(void, RBA_WDGDEADLINE_CODE) rba_WdgDeadline_Application0_Task3_Proc (void);

#define RBA_WDGDEADLINE_STOP_SEC_CODE
#include "rba_WdgDeadline_MemMap.h"





#endif /* RBA_WDGDEADLINE_CFG_H */

