/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/


#ifndef RBA_IOSIGPWM_H
#define RBA_IOSIGPWM_H

// Module IDs
#define RBA_IOSIGPWM_VENDOR_ID   (6)
#define RBA_IOSIGPWM_MODULE_ID   (254)
#define RBA_IOSIGPWM_INSTANCE_ID (5)

// Autosar versions
#define RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGPWM_AR_RELEASE_REVISION_VERSION (2)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoSigPwm_Cfg.h"
#include "Rte_rba_IoSigPwm_Type.h"
#include "rba_IoSigPwm_Types.h"

#if (RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoSigPwm_PBcfg.h"


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#if (RBA_IOSIGPWM_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigPwm_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigPwm_Init(const rba_IoSigPwm_ConfigType *PbConfig_pcst);

extern Std_ReturnType rba_IoSigPwm_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_stSignal_tu8 *stSignal_pu8);
extern Std_ReturnType rba_IoSigPwm_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                          rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                          rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
extern Std_ReturnType rba_IoSigPwm_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                   rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                                   rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
extern Std_ReturnType rba_IoSigPwm_SwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigPwm_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
extern Std_ReturnType rba_IoSigPwm_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                                rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
extern  Std_ReturnType rba_IoSigPwm_EnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                              rba_IoSigPwm_NotificationType_tu8 notificationType_u8);
extern Std_ReturnType rba_IoSigPwm_DisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

#define  RBA_IOSIGPWM_STOP_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H


#endif

#endif

