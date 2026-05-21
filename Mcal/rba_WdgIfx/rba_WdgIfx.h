/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_WDGIFX_H
#define RBA_WDGIFX_H

/* Autosar version information */
#define RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_WDGIFX_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_WDGIFX_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define RBA_WDGIFX_SW_MAJOR_VERSION (1)
#define RBA_WDGIFX_SW_MINOR_VERSION (0)
#define RBA_WDGIFX_SW_PATCH_VERSION (0)

/* Definition to avaoid compilation warning when a local variable is declared but not used */
#ifndef RBA_WDGIFX_PARAM_UNUSED
#define RBA_WDGIFX_PARAM_UNUSED(param) ((void)(param))
#endif

// Include definition
#define RBA_WDGIFX_MEMMAP_H "rba_WdgIfx_MemMap.h"

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_WDGIFX_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_BootCtrl_Cfg.h"
#include "SchM_rba_WdgIfx.h"
#include "WdgIf_Types.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Defines
 *-------------------------------------------------------------------------------------------------------------------*/
#define WDG_NORMAL_WDT 0
#define WDG_SAFETY_WDT 1


#define RBA_WDGIFX_FSPB             ((uint32)(RBA_BootCtrl_GetFreq(F_SPB)))
#define RBA_WDGIFX_NORMAL_WDT       ((uint32)0x0)
#define RBA_WDGIFX_CPU0_WDT         ((uint32)0x0)
#define RBA_WDGIFX_CPU1_WDT         ((uint32)0x1)
#define RBA_WDGIFX_CPU2_WDT         ((uint32)0x2)
#define RBA_WDGIFX_SAFETY_WDT       ((uint32)0x4)

#define RBA_WDGIFX_RELOADWDT        0xAA
#define RBA_WDGIFX_SHUTDWN_BEGIN    0x55

#define CPU0 ((uint32)0x0)
#define CPU1 ((uint32)0x1)
#define CPU2 ((uint32)0x2)

typedef struct
{
    WdgIf_ModeType      WdgMode;
    uint16              TriggerFreq_u16;
    uint16              TriggerFreq_ticks_u16;
} rba_WdgIfx_ModeSettings_tst;

#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H

extern uint8 rba_WdgIfx_ShutdownStarted;
extern uint8 rba_WdgIfx_Cpu0_TimeoutInit;
extern uint8 rba_WdgIfx_Safety_TimeoutInit;
extern uint8 rba_WdgIfx_Cpu1_TimeoutInit;
extern uint8 rba_WdgIfx_Cpu2_TimeoutInit;

#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H


#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_32BIT
#include RBA_WDGIFX_MEMMAP_H

extern uint32 rba_WdgIfx_Cpu0_ReloadValue;
extern uint32 rba_WdgIfx_Safety_ReloadValue;
extern uint32 rba_WdgIfx_Cpu1_ReloadValue;
extern uint32 rba_WdgIfx_Cpu2_ReloadValue;
extern uint32 rba_WdgIfx_Cpu0_IR;
extern uint32 rba_WdgIfx_Safety_IR;
extern uint32 rba_WdgIfx_Cpu1_IR;
extern uint32 rba_WdgIfx_Cpu2_IR;

#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_32BIT
#include RBA_WDGIFX_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/
#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

void    rba_WdgIfx_Init(void);
void    rba_WdgIfx_IndicateShutdown(void);
void    rba_WdgIfx_TurnOffWdt(void);
void    rba_WdgIfx_DisableWdt(uint32 WdtTyp);
void    rba_WdgIfx_SetHwTimeout(uint32 WdtTyp, uint16 WdtTimeout);
void    rba_WdgIfx_InitSetHwTimeout(uint32 WdtTyp, uint16 WdtTimeout);
void    rba_WdgIfx_CPU0SetHwTimeout(void);
void    rba_WdgIfx_SafetySetHwTimeout(void);
void    rba_WdgIfx_CPU1SetHwTimeout(void);
void    rba_WdgIfx_CPU2SetHwTimeout(void);
uint16  rba_WdgIfx_GetHwTimeOut(uint32 WdtTyp);
void    rba_WdgIfx_ServiceWDT_Prv(uint32 WdtTyp);
void    rba_WdgIfx_ServiceWDT(void);
void    rba_WdgIfx_CalWup_Init_Prv(uint32 WdtTyp);
void    rba_WdgIfx_CalWup_Init(void);

#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H


#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
