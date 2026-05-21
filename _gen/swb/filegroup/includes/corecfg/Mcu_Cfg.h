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

#ifndef MCU_CFG_H
#define MCU_CFG_H

#define Mcu_Config                                                                       McuModuleConfiguration_4Cyl

#define MCU_START_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"

extern const Mcu_ConfigType McuModuleConfiguration_4Cyl;

#define MCU_STOP_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"


#ifdef MCU_RB_ENABLE_GETLOCKSTEPSTATUS
#define MCU_START_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

extern volatile uint32* const Mcu_Rb_LockStep_acpvu32[3];

#define MCU_STOP_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

#endif

#define MCU_VERSION_INFO_API                                                             STD_ON
#define MCU_DEV_ERROR_DETECT                                                             STD_ON
#define MCU_PERFORM_RESET_API                                                            STD_OFF
#define MCU_RB_LEGACY_GETECUTYPE_INTERNAL                                                0
#define MCU_RB_LEGACY_GETECUTYPE_INTEGRATION_CODE                                        1
#define MCU_RB_LEGACY_GETECUTYPE                                                         MCU_RB_LEGACY_GETECUTYPE_INTERNAL
#define MCU_RB_ERROR_INTERRUPTS                                                          STD_ON


#define MCU_PRV_RB_ARBCON_INIT()                                                    \
    /* MISRA RULE 1.1 VIOLATION: statement expression is required by function */    \
    Mcu_Prv_Or(XBAR.ARBCON0, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON1, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON2, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON4, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON5, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON6, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON7, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON8, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON9, 0x13uL);                                               \
    Mcu_Prv_Or(XBAR.ARBCON10, 0x13uL);                                               \


#define MCU_PRV_RB_DBCON_INIT()                                                     \
    /* MISRA RULE 1.1 VIOLATION: statement expression is required by function */    \
    Mcu_Prv_SetBit(XBAR, DBCON0, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON1, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON2, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON4, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON5, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON6, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON7, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON8, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON9, DBCOND_REARM);                                     \
    Mcu_Prv_SetBit(XBAR, DBCON10, DBCOND_REARM);                                     \


#endif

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
