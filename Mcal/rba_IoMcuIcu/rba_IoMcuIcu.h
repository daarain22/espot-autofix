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

#ifndef RBA_IOMCUICU_H
#define RBA_IOMCUICU_H

// Module IDs
#define RBA_IOMCUICU_VENDOR_ID   (6)
#define RBA_IOMCUICU_MODULE_ID   (255)
#define RBA_IOMCUICU_INSTANCE_ID (0)

// Autosar versions
#define RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOMCUICU_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOMCUICU_SW_MAJOR_VERSION (4)
#define RBA_IOMCUICU_SW_MINOR_VERSION (22)
#define RBA_IOMCUICU_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigIcu.h"
#if (!defined(RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuIcu_Cfg.h"

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUICU_START_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUICU_MEMMAP_H

// Structure containing all interface functions for Icu MCAL access
extern const rba_IoSigIcu_DeviceInterface_tst rba_IoMcuIcu_DeviceInterface_cst;

#define  RBA_IOMCUICU_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUICU_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUICU_START_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

#if (RBA_IOMCUICU_CFG_VERSION_INFO_API == STD_ON)
    // Returns the version information of this module
extern void rba_IoMcuIcu_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

// Returns the state of the specified ICU Input
extern Std_ReturnType rba_IoMcuIcu_GetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        rba_IoSigIcu_stSignal_tu8 *stSignal_pu8);
extern Std_ReturnType rba_IoMcuIcu_GetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        rba_IoSigIcu_tiValue_tu32 *tiElapsed_u32);
extern Std_ReturnType rba_IoMcuIcu_GetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_DutyCycleType *DutyCycle_uo);
extern Std_ReturnType rba_IoMcuIcu_SetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_ActivationType stActivationType_en);
extern Std_ReturnType rba_IoMcuIcu_EnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoMcuIcu_DisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoMcuIcu_StartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32* Buffer_pu32,
        uint16 BufferSize_u16, uint16 NotifyInterval_u16);
extern Std_ReturnType rba_IoMcuIcu_StopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoMcuIcu_GetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint16* idTimestamp_pu16);
extern Std_ReturnType rba_IoMcuIcu_GetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint8* stLevel_pu8);
extern Std_ReturnType rba_IoMcuIcu_TicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiTicks_u32,
        uint32* tiMicroseconds_pu32);
extern Std_ReturnType rba_IoMcuIcu_UsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiMicroseconds_u32,
        uint32* tiTicks_pu32);
extern Std_ReturnType rba_IoMcuIcu_Rb_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_FullResult_t *xResult_ps);
extern Std_ReturnType rba_IoMcuIcu_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                        Icu_FullResult_t *         xResult_pst);


#define  RBA_IOMCUICU_STOP_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
