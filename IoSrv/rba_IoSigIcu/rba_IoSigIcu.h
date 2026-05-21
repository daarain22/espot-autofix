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


#ifndef RBA_IOSIGICU_H
#define RBA_IOSIGICU_H

// Module IDs
#define RBA_IOSIGICU_VENDOR_ID   (6)
#define RBA_IOSIGICU_MODULE_ID   (254)
#define RBA_IOSIGICU_INSTANCE_ID (4)

// Autosar versions
#define RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGICU_AR_RELEASE_REVISION_VERSION (2)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Rte_rba_IoSigIcu_Type.h"
#include "rba_IoSigIcu_Types.h"
#include "rba_IoSigIcu_Cfg.h"

#if (RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoSigIcu_PBcfg.h"


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

#if (RBA_IOSIGICU_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigIcu_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigIcu_Init(const rba_IoSigIcu_ConfigType *PbConfig_pcst);
extern Std_ReturnType rba_IoSigIcu_MoInitCheck(const rba_IoSigIcu_ConfigType *PbConfig_pcst);

extern Std_ReturnType rba_IoSigIcu_GetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigIcu_stSignal_tu8 *stSignal_pu8);
extern Std_ReturnType rba_IoSigIcu_GetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigIcu_tiValue_tu32 *tiElapsed_pu32);
extern Std_ReturnType rba_IoSigIcu_GetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigIcu_DutyCycleType_tst *DutyCycle_pst);
extern Std_ReturnType rba_IoSigIcu_SetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                rba_IoSigIcu_ActivationType_tu8 stActivationType_u8);
extern Std_ReturnType rba_IoSigIcu_EnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigIcu_DisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigIcu_StartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                        uint32* Buffer_pu32,
                                                                        uint16 BufferSize_u16,
                                                                        uint16 NotifyInterval_u16);
extern Std_ReturnType rba_IoSigIcu_StopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigIcu_GetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                        uint16* idTimestamp_pu16);
extern Std_ReturnType rba_IoSigIcu_GetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                                uint8* stLevel_pu8);
extern Std_ReturnType rba_IoSigIcu_TicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                uint32 tiTicks_u32,
                                                                uint32* tiMicroseconds_pu32);
extern Std_ReturnType rba_IoSigIcu_UsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                uint32 tiMicroseconds_u32,
                                                                uint32* tiTicks_pu32);
extern Std_ReturnType rba_IoSigIcu_Rb_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                 rba_IoSigIcu_FullResult_tst* xResult_pst);
extern Std_ReturnType rba_IoSigIcu_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                                rba_IoSigIcu_FullResult_tst* rba_IoSigIcu_xResult_pst);

#define  RBA_IOSIGICU_STOP_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

#endif

#endif


