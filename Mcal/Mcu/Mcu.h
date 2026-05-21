/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef MCU_H
#define MCU_H
/*!
 * \rba_comp Mcu
 *  @{
 */

/* Vendor and module identification */
#define MCU_VENDOR_ID   (6)
#define MCU_MODULE_ID   (101)
#define MCU_INSTANCE_ID (0)

/* Autosar version information */
#define MCU_AR_RELEASE_MAJOR_VERSION    (4)
#define MCU_AR_RELEASE_MINOR_VERSION    (0)
#define MCU_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define MCU_SW_MAJOR_VERSION (4)
#define MCU_SW_MINOR_VERSION (21)
#define MCU_SW_PATCH_VERSION (0)

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != MCU_AR_RELEASE_MAJOR_VERSION))
#   error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != MCU_AR_RELEASE_MINOR_VERSION))
#   error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Reset.h"
#include "Mcu_Cfg_Machine.h"
// Need to be after Mcu_Cfg_Machine.h to be able to have Machine Type specific types
#include "Mcu_Types.h"
#include "Mcu_Cfg.h"
#include "Mcu_Rb.h"
#include "Mcu_Rb_SystemTimer.h"

#if (MCU_DEV_ERROR_DETECT == STD_ON)
    /* Service IDs */
    /* ToDo Seems to be a bug in Autosar since 4 is double defined */
#   define MCU_SERVICE_ID_GET_RAM_STATE        0x04

#   define MCU_SERVICE_ID_INIT                 0x00
#   define MCU_SERVICE_ID_INIT_RAM_SECTION     0x01
#   define MCU_SERVICE_ID_INIT_CLOCK           0x02
#   define MCU_SERVICE_ID_DISTRIBUTE_PLL_CLOCK 0x03
#   define MCU_SERVICE_ID_GET_PLL_STATUS       0x04
#   define MCU_SERVICE_ID_GET_RESET_REASON     0x05
#   define MCU_SERVICE_ID_GET_RESET_RAW_VALUE  0x06
#   define MCU_SERVICE_ID_PERFORM_RESET        0x07
#   define MCU_SERVICE_ID_SET_MODE             0x08
#   define MCU_SERVICE_ID_GET_VERSION_INFO     0x09

    // Error codes
#   define MCU_E_PARAM_CONFIG                  0x0A /* Initpointer points to NULL                */
#   define MCU_E_PARAM_CLOCK                   0x0B /* Error in ClockSetting parameter           */
#   define MCU_E_PARAM_MODE                    0x0C /* Error in McuMode parameter                */
#   define MCU_E_PARAM_RAMSECTION              0x0D /* Error in RamSection parameter             */
#   define MCU_E_PLL_NOT_LOCKED                0x0E /* PLL status is unlocked                    */
#   define MCU_E_UNINIT                        0x0F /* Mcu API is called before Mcu_Init         */
#   define MCU_E_PARAM_POINTER                 0x10 /* Passed versioninfo pointer points to NULL */

    /* Start of RB user specific error Codes */
#   define MCU_SERVICE_ID_ERROR_INT            0x80
#   define MCU_SERVICE_ID_GET_LOCKSTEP_STATUS  0x81

#   define MCU_E_ERROR_INT_DETECED_IN_DBG_MODE 0xA0 /* An error interrupt occured while debugger is connected see global var Mcu_Rb_ErrStat_st  */
#   define MCU_E_INVALID_CORE_NUMBER           0xA1
#endif

#include "Mcu_Inl.h"

#if (MCU_VERSION_INFO_API == STD_ON)
#   define MCU_START_SEC_NORMAL_CODE
#   include "Mcu_Cfg_MemMap.h"
    extern void Mcu_GetVersionInfo(Std_VersionInfoType* VersionInfo);
#   define MCU_STOP_SEC_NORMAL_CODE
#   include "Mcu_Cfg_MemMap.h"
#endif

#if (MCU_PERFORM_RESET_API == STD_ON)
#   define MCU_START_SEC_NORMAL_CODE
#   include "Mcu_Cfg_MemMap.h"
    extern void Mcu_PerformReset(void);
#   define MCU_STOP_SEC_NORMAL_CODE
#   include "Mcu_Cfg_MemMap.h"
#endif

#define MCU_START_SEC_SLOW_CODE
#include "Mcu_Cfg_MemMap.h"
extern void                  Mcu_Init(const Mcu_ConfigType* ConfigPtr);
#define MCU_STOP_SEC_SLOW_CODE
#include "Mcu_Cfg_MemMap.h"


#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"
extern Mcu_ResetType         Mcu_GetResetReason(void);
#ifdef MCU_RB_ENABLE_GETLOCKSTEPSTATUS
extern Mcu_Rb_LockStepSt_ten Mcu_Rb_GetLockStepStatus(uint8 CoreId_u8);
#endif
extern void                  Mcu_Rb_GetChipId(Mcu_Rb_ChipId_tst* ChipId_st);
#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"


// MCU_H
#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
