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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Wdg_6_IfxUc1Safety.h"
#include "Wdg.h"
#include "SchM_rba_WdgIfx.h"
#include "rba_Reg.h"
#include "rba_Gtm.h"
#include RBA_REG_SCU_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

void Wdg_6_IfxUc1SafetyIsr(void)
{
#if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_OFF)
    volatile uint32 Wdg_Isr_Temp, Wdg_Isr_Val, Wdg_Isr_Val_Temp;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    uint32 stGtmTomReg_IrqNotifyVal_u32;
    Std_ReturnType stRet;
    Wdg_Isr_Temp = WDG_CONST_ZERO;

    xWDT0_pu32 = &SCU.WDTSCON0;

    /* Check whether interrupt is due its own configured Gtm Tom channel
     and not due to neighbour channel that can be shared with channel configured for Wdg*/
    stRet = rba_Gtm_GetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_IRQ_NOTIFY, &stGtmTomReg_IrqNotifyVal_u32);
    if( stRet == E_OK)
    {
        if ((stGtmTomReg_IrqNotifyVal_u32 & WDG_CONST_ONE) == WDG_CONST_ONE)
        {
            /* Clear notification bit in the IRQ_NOTIFY register to be able to check in next call of the
             ISR if the GTM TOM channel configured for Wdg is the interrupt source */
            (void) rba_Gtm_SetTomReg(rba_Gtm_Tom_Wdg_6_IfxUc1Safety, RBA_GTM_TOM_CH_IRQ_NOTIFY, WDG_CONST_ONE);
            /* Enter the interrupt protected area */
            SchM_Enter_rba_WdgIfx_Driver();
            if (Wdg_6_IfxUc1Safety_TriggerCtr > 0u)
            {
                /* Decrement the trigger counter */
                Wdg_6_IfxUc1Safety_TriggerCtr--;

                /* 1. Unlock the wdg control register - WDTCPU0CON0
                * 2. Do a Modify access in which following bits are modified:
                *      bit     0 : 1 (ENDINIT)
                *      bit     1 : 1 (LCK)
                *      bits [3:2]: 0 (HPW0)
                *      bits [7:4]: 1 (HPW1)
                *      Modify value = 11110011b = 0xF3 */

                /* 1. unlock WDT_CON0 register */
                /* load value from WDT_CON0   */
                Wdg_Isr_Val = *xWDT0_pu32;

                /* Add fixed part for bit [7:0] to password */
                 Wdg_Isr_Val_Temp = (Wdg_Isr_Val & 0xFFFFFF00UL);
                 Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0x000000F1UL);

                /* write password */
                *xWDT0_pu32 = Wdg_Isr_Val;

                /* Readback to ensure it is written */
                Wdg_Isr_Temp = *xWDT0_pu32;

                /* 2. Modify the bits as required by WDT servicing requirements */
                Wdg_Isr_Val = *xWDT0_pu32;
                Wdg_Isr_Val_Temp = (Wdg_Isr_Val & 0xFFFFFF00UL);
                Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0x000000F3UL);
                *xWDT0_pu32 = Wdg_Isr_Val;
                /* Do a readback to ensure it is written */
                Wdg_Isr_Temp = *xWDT0_pu32;
            }
            /* Exit the interrupt protection */
            SchM_Exit_rba_WdgIfx_Driver();
        }
    }
    WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_Isr_Temp);
#endif
}

void Wdg_6_IfxUc1SafetyNonIsr(void)
{
#if(WDG_6_IFXUC1SAFETY_LEGACY_SERVICE == STD_ON)
    volatile uint32 Wdg_Isr_Temp, Wdg_Isr_Val, Wdg_Isr_Val_Temp;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;

    xWDT0_pu32 = &SCU.WDTSCON0;

    /* Enter the interrupt protected area */
    SchM_Enter_rba_WdgIfx_Driver();
    // Check for Watchdog Manager counter value to do the servicing
    if (Wdg_6_IfxUc1Safety_TriggerCtr > 0u)
    {
        /* Decrement the trigger counter */
        Wdg_6_IfxUc1Safety_TriggerCtr--;

        /* 1. Unlock the wdg control register - WDTCPU0CON0
         * 2. Do a Modify access in which following bits are modified:
         *      bit     0 : 1 (ENDINIT)
         *      bit     1 : 1 (LCK)
         *      bits [3:2]: 0 (HPW0)
         *      bits [7:4]: 1 (HPW1)
         *      Modify value = 11110011b = 0xF3 */

        /* 1. unlock WDT_CON0 register */
        /* load value from WDT_CON0   */
        Wdg_Isr_Val = *xWDT0_pu32;

        /* Add fixed part for bit [7:0] to password */
        Wdg_Isr_Val_Temp = (Wdg_Isr_Val & 0xFFFFFF00UL);
        Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0x000000F1UL);

        /* write password */
        *xWDT0_pu32 = Wdg_Isr_Val;

        /* Readback to ensure it is written */
        Wdg_Isr_Temp = *xWDT0_pu32;

        /* 2. Modify the bits as required by WDT servicing requirements */
        Wdg_Isr_Val = *xWDT0_pu32;
        Wdg_Isr_Val_Temp = (Wdg_Isr_Val & 0xFFFFFF00UL);
        Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0x000000F3UL);
        *xWDT0_pu32 = Wdg_Isr_Val;
        /* Do a readback to ensure it is written */
        Wdg_Isr_Temp = *xWDT0_pu32;

        WDG_6_IFXUC1SAFETY_PARAM_UNUSED(Wdg_Isr_Temp);
    }
    /* Exit the interrupt protection */
    SchM_Exit_rba_WdgIfx_Driver();

#endif
}

#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
