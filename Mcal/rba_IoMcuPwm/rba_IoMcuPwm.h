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

#ifndef RBA_IOMCUPWM_H
#define RBA_IOMCUPWM_H

// Module IDs
#define RBA_IOMCUPWM_VENDOR_ID   (6)
#define RBA_IOMCUPWM_MODULE_ID   (255)
#define RBA_IOMCUPWM_INSTANCE_ID (0)

// Autosar versions
#define RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOMCUPWM_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOMCUPWM_SW_MAJOR_VERSION (4)
#define RBA_IOMCUPWM_SW_MINOR_VERSION (22)
#define RBA_IOMCUPWM_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
(STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigPwm.h"
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) || \
(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) || \
(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuPwm_Cfg.h"

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUPWM_START_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUPWM_MEMMAP_H

// Structure containing all interface functions for Pwm MCAL access
extern const rba_IoSigPwm_DeviceInterface_tst rba_IoMcuPwm_DeviceInterface_cst;

#define  RBA_IOMCUPWM_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUPWM_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUPWM_START_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

#if (RBA_IOMCUPWM_CFG_VERSION_INFO_API == STD_ON)
    // Returns the version information of this module
extern void rba_IoMcuPwm_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

extern Std_ReturnType rba_IoMcuPwm_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                  rba_IoSigPwm_stSignal_tu8* stSignal_pu8);

extern Std_ReturnType rba_IoMcuPwm_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                    rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                    rba_IoSigPwm_ratDuty_tu16  ratDuty_u16);

extern Std_ReturnType rba_IoMcuPwm_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                             rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                             rba_IoSigPwm_ratDuty_tu16  ratDuty_u16);

extern Std_ReturnType rba_IoMcuPwm_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                rba_IoSigPwm_ratDuty_tu16  ratDuty_u16);

extern Std_ReturnType rba_IoMcuPwm_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                         rba_IoSigPwm_ratDuty_tu16  ratDuty_u16);

extern Std_ReturnType rba_IoMcuPwm_SwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

extern Std_ReturnType rba_IoMcuPwm_EnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                      Pwm_EdgeNotificationType   Notification_en);

extern Std_ReturnType rba_IoMcuPwm_DisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

extern Std_ReturnType rba_IoMcuPwm_GetPeriodAndDuty( rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                     Pwm_DutyCycleType*           tiDutyCycleValues_ps );

extern Std_ReturnType rba_IoMcuPwm_GetSnapshot( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                Pwm_SnapshotType*          tiSignalValues_ps );

extern Std_ReturnType rba_IoMcuPwm_StartShiftedSignal( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                       rba_IoSigPwm_ratDuty_tu16  ratDuty_u16);

extern Std_ReturnType rba_IoMcuPwm_StopShiftedSignal( rba_IoSigPwm_idSignal_tu16 idSignal_u16 );

extern Std_ReturnType rba_IoMcuPwm_SetShiftedDutyCycle( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_ratDuty_tu16  ratDutyMaster_u16,
                                                        rba_IoSigPwm_ratDuty_tu16  ratDutyShift_u16 );

extern Std_ReturnType rba_IoMcuPwm_SetShiftedPeriodAndDuty( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                            rba_IoSigPwm_ratDuty_tu16  ratDutyMaster_u16,
                                                            rba_IoSigPwm_ratDuty_tu16  ratDutyShift_u16 );

extern Std_ReturnType rba_IoMcuPwm_SetShiftedDutyCycleImmediate( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigPwm_ratDuty_tu16  ratDutyMaster_u16,
                                                                 rba_IoSigPwm_ratDuty_tu16  ratDutyShift_u16 );

extern Std_ReturnType rba_IoMcuPwm_SetShiftedPeriodAndDutyImmediate( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                     rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                     rba_IoSigPwm_ratDuty_tu16  ratDutyMaster_u16,
                                                                     rba_IoSigPwm_ratDuty_tu16  ratDutyShift_u16 );


extern Std_ReturnType rba_IoMcuPwm_SetGroupDutyCycle( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                       const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 );

extern Std_ReturnType rba_IoMcuPwm_SetGroupPeriodAndDuty( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                                 rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                           const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 );

extern Std_ReturnType rba_IoMcuPwm_SetGroupDutyCycleImmediate( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                                const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 );

extern Std_ReturnType rba_IoMcuPwm_SetGroupPeriodAndDutyImmediate( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                                          rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                    const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 );



#define  RBA_IOMCUPWM_STOP_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
