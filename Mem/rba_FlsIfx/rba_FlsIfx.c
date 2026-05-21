/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:rba_FlsIfx$
 * $Variant___:AR40.3.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for Infineon TriCore Flash
 *
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_FlsIfx.h"

#ifdef RBA_FLSIFX_FLASH
#include "rba_FlsIfx_Prv.h"
#include "Mcu.h"
#include "Mcu_Fls.h"


/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */


/**
 *********************************************************************
 * rba_FlsIfx_ModifyEndInit(): Modifies the ENDINIT protection
 *
 * In case of the chosen Operation the ENDINIT protection is either
 * set or reset.
 *
 * \param    ActionType_uo: RBA_FLSIFX_ENDINIT_RESET
 *                          RBA_FLSIFX_ENDINIT_SET
 * \param    Watchdog_uo:   MCU_RB_NORMAL_WDT
 *                          MCU_RB_SAFETY_WDT
 * \return   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
#if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
void rba_FlsIfx_ModifyEndInit(uint8 ActionType_uo, uint8 Watchdog_uo)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(Watchdog_uo);

    /* Modifies the ENDINIT protection */
    /* -> Either reset or set */
    Mcu_Rb_ModifyWDTCON0(ActionType_uo, 0x1UL, Watchdog_uo);
}
/* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
#endif

/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
