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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Mcu.h"
#include "rba_Reg.h"

#ifdef MCU_RB_ENABLE_GETLOCKSTEPSTATUS
#include RBA_REG_SCU_H


#define MCU_START_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

/* MISRA RULE 11.3 VIOLATION: Cast between a pointer to object and an integral type. Is needed for invalid marker (if one exist)*/
volatile uint32* const Mcu_Rb_LockStep_acpvu32[3] =
{
    (uint32*)0x00000004UL,                   // Address of LCLCON register for Core 0
    &SCU.LCLCON1,                            // Address of LCLCON register for Core 1
    (uint32*)0x00000004UL,                   // Address of LCLCON register for Core 2

};

#define MCU_STOP_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
