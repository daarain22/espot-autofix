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
#include "Mcu.h"
// code in this file is only valid for IFX family
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_WdgIfx.h"
#if (!defined(RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION) || (RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_WDGIFX_AR_RELEASE_MINOR_VERSION) || (RBA_WDGIFX_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Reg.h"
#include RBA_REG_SCU_H

#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_WDGIFX_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_Gtm.h"
#if (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION) || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != RBA_WDGIFX_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION) || (RBA_GTM_AR_RELEASE_MINOR_VERSION != RBA_WDGIFX_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "rba_BswSrv.h"

#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H
uint8 rba_WdgIfx_Cpu0_TimeoutInit;
uint8 rba_WdgIfx_Safety_TimeoutInit;
uint8 rba_WdgIfx_Cpu1_TimeoutInit;
uint8 rba_WdgIfx_Cpu2_TimeoutInit;
uint8 rba_WdgIfx_ShutdownStarted;
#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_8BIT
#include RBA_WDGIFX_MEMMAP_H

#define  RBA_WDGIFX_START_SEC_VAR_CLEARED_32BIT
#include RBA_WDGIFX_MEMMAP_H
uint32 rba_WdgIfx_Cpu0_ReloadValue;
uint32 rba_WdgIfx_Safety_ReloadValue;
uint32 rba_WdgIfx_Cpu1_ReloadValue;
uint32 rba_WdgIfx_Cpu2_ReloadValue;
uint32 rba_WdgIfx_Cpu0_IR;
uint32 rba_WdgIfx_Safety_IR;
uint32 rba_WdgIfx_Cpu1_IR;
uint32 rba_WdgIfx_Cpu2_IR;
#define  RBA_WDGIFX_STOP_SEC_VAR_CLEARED_32BIT
#include RBA_WDGIFX_MEMMAP_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  RBA_WDGIFX_START_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H


/*!
 ***************************************************************************************************
 * \brief Shall initialize the global variables used in this module
 *
 * \param[in]: None
 *
 * \retval None
 ***************************************************************************************************
 */
void rba_WdgIfx_Init(void)
{
    /* initialize all the Global variables */
	rba_WdgIfx_Cpu0_TimeoutInit = 0;
	rba_WdgIfx_Safety_TimeoutInit = 0;
    rba_WdgIfx_Cpu1_TimeoutInit = 0;
    rba_WdgIfx_Cpu2_TimeoutInit = 0;
    rba_WdgIfx_ShutdownStarted = 0;
    rba_WdgIfx_Cpu0_ReloadValue = 0;
	rba_WdgIfx_Safety_ReloadValue = 0;
    rba_WdgIfx_Cpu1_ReloadValue = 0;
    rba_WdgIfx_Cpu2_ReloadValue = 0;
    rba_WdgIfx_Cpu0_IR = 0;
	rba_WdgIfx_Safety_IR = 0;
    rba_WdgIfx_Cpu1_IR = 0;
    rba_WdgIfx_Cpu2_IR = 0;
}


/*!
 ***************************************************************************************************
 * \brief Shall indicate the start of shutdown
 *
 * \param[in]: None
 *
 * \retval None
 *
 ***************************************************************************************************
 */
void rba_WdgIfx_IndicateShutdown(void)
{
    rba_WdgIfx_ShutdownStarted = RBA_WDGIFX_SHUTDWN_BEGIN;
}


void rba_WdgIfx_TurnOffWdt(void)
{
    uint32 xCoreID_u32;

    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
    /* initialize the pointers based on the core to which the WDT belong */
    switch(xCoreID_u32)
    {
        case CPU0:
        {
            /* Disable CPU0 and Safety watchdog */
            rba_WdgIfx_DisableWdt(RBA_WDGIFX_CPU0_WDT);
            rba_WdgIfx_DisableWdt(RBA_WDGIFX_SAFETY_WDT);
            break;
        }

        case CPU1:
        {
            /* Disable CPU1 and watchdog */
            rba_WdgIfx_DisableWdt(RBA_WDGIFX_CPU1_WDT);
            break;
        }

        case CPU2:
        {
            /* Disable CPU2 and watchdog */
            rba_WdgIfx_DisableWdt(RBA_WDGIFX_CPU2_WDT);
            break;
        }

        default:
        {
            break;
        }
    }
}

/*!
 ***************************************************************************************************
 * \brief Shall reset the watchdog timeout counter according to the timeout value passed
 *
 * \param[in]:  WdtTyp: Type of the watchdog(CPU0/CPU1/CPU2/SAFETY)
 *
 * \retval None
 *
 ***************************************************************************************************
 */
void rba_WdgIfx_DisableWdt(uint32 WdtTyp)
{
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    /* initialize the pointers based on the core to which the WDT belong */
    if (WdtTyp == RBA_WDGIFX_CPU0_WDT)
    {
        /* Initialize the ptr with registers of CPU0 */
        xWDT0_pu32 = &SCU.WDTCPU0CON0;
        xWDT1_pu32 = &SCU.WDTCPU0CON1;

    }
    else if (WdtTyp == RBA_WDGIFX_SAFETY_WDT)
    {
        /* Initialize the ptr with registers of safety watchdog */
        xWDT0_pu32 = &SCU.WDTSCON0;
        xWDT1_pu32 = &SCU.WDTSCON1;
    }
    else if (WdtTyp == RBA_WDGIFX_CPU1_WDT)
    {
        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTCPU1CON0;
        xWDT1_pu32 = &SCU.WDTCPU1CON1;
    }
#if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    else if (WdtTyp == RBA_WDGIFX_CPU2_WDT)
    {
        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTCPU2CON0;
        xWDT1_pu32 = &SCU.WDTCPU2CON1;
    }
#endif
    else
    {
        return;
    }

    /* Disabling the WDT from the Wdtcon1 register */
    /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
     * 2. Now WDTCON1 is unlocked, write to the DR bit
     * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/
    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_ResetEndInit();
    }
    else
    {
        Mcu_Rb_ResetEndInitSfty();
    }

    /* load value from WDT_CON1   */
    Wdg_reg_Val = *xWDT1_pu32;
    /* Modify the bit as required
     * value of DR = 1 */
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF7UL) | (0x00000008UL);
    /* Write to the register */
    *xWDT1_pu32 = Wdg_reg_Val;
    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT1_pu32;

    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_SetEndInit();
    }
    else
    {
        Mcu_Rb_SetEndInitSfty();
    }
    RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
    RBA_WDGIFX_PARAM_UNUSED(xWDT0_pu32);
}

/*!
 ***************************************************************************************************
 * \brief Shall reset the watchdog timeout counter according to the timeout value passed
 *
 * \param[in]:  WdtTimeout: Timeout value (milliseconds) for setting the trigger counter.
 *              WdtTyp: Type of the watchdog(CPU0/CPU1/CPU2/SAFETY)
 *
 * \retval None
 *
 * \example
 * \code
 * void main(void)
 * {
 *      rba_WdgIfx_InitSetHwTimeout(RBA_WDGIFX_CPUx_WDT, Timeout);
 * }
 * \endcode
 ***************************************************************************************************
 */
void rba_WdgIfx_InitSetHwTimeout(uint32 WdtTyp, uint16 WdtTimeout)
{
    uint32 Wdg_temp_u32, Wdg_ReloadVal_u32;
    uint32 WdgIR_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    /* Decide the prescaler required to count to the desired timeout */
    /* (Period * fCPU <= 2^24) for prescalar fSPB/256
     * Based on the prescaler, compute the reload value of the watchdog
     * Also select the input frequency accordingly */

    /* Convert the ms of 'timeout'into ticks - WDG138
     * even a Zero value of timeout is allowed - WDG140 */
    Wdg_temp_u32 = (uint32)WdtTimeout * RBA_WDGIFX_FSPB;
    if (Wdg_temp_u32 < (uint32)(1UL << 24UL))
    {
        /* Calculate reload value for fSPB/256 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 8UL)) << 16UL;
        WdgIR_u32 = 0x4UL;
    }
    else
    {
        /* Calculate reload value for fSPB/16384 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 14UL)) << 16UL;
        WdgIR_u32 = 0x0UL;
    }

    /* initialize the pointers based on the core to which the WDT belong */
    if (WdtTyp == RBA_WDGIFX_CPU0_WDT)
    {
        /* Initialize the ptr with registers of CPU0 */
        xWDT0_pu32 = &SCU.WDTCPU0CON0;
        xWDT1_pu32 = &SCU.WDTCPU0CON1;

    }
    else if (WdtTyp == RBA_WDGIFX_SAFETY_WDT)
    {
        /* Initialize the ptr with registers of safety watchdog */
        xWDT0_pu32 = &SCU.WDTSCON0;
        xWDT1_pu32 = &SCU.WDTSCON1;
    }
    else if (WdtTyp == RBA_WDGIFX_CPU1_WDT)
    {
        /* Initialize the ptr with registers of CPU0 */
        xWDT0_pu32 = &SCU.WDTCPU1CON0;
        xWDT1_pu32 = &SCU.WDTCPU1CON1;
    }
#if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    else if (WdtTyp == RBA_WDGIFX_CPU2_WDT)
    {
        /* Initialize the ptr with registers of CPU0 */
        xWDT0_pu32 = &SCU.WDTCPU2CON0;
        xWDT1_pu32 = &SCU.WDTCPU2CON1;
    }
#endif
    else
    {
        return;
    }

    /* Now follow the process for reloading the wdg timer and re-set ENDINIT */

    /* 1.  Modifying the contents of the WDTCON0 */
    /* 1.a Unlock the wdg control register - WDTCPU0CON0
     *     Do a Modify access in which following bits are modified:
     *      bit     0 : 1 (ENDINIT)
     *      bit     1 : 1 (LCK)
     *      bits [3:2]: 0 (HPW0)
     *      bits [7:4]: 1 (HPW1)
     *      Modify value = 11110011b = 0xF3
     *      Mofify mask  = 11111111b = 0xFF */

    /* load value from WDT_CON0   */
    Wdg_reg_Val = *xWDT0_pu32;

    /* Add fixed part for bit [7:0] to password */
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

    /* write password */
    *xWDT0_pu32 = Wdg_reg_Val;

    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT0_pu32;

    /**********************************************************************************************/

    /* 2. Modify the bits as required by WDT servicing requirements */
    Wdg_reg_Val = *xWDT0_pu32;
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

    /* Add the reload value to the contents */
    Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

    /* Write to the register */
    *xWDT0_pu32 = Wdg_reg_Val;
    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT0_pu32;

    /**********************************************************************************************/

    /* Loading the IR bit in the WDTCON1 */
    /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
     * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
     * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
     * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/
    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_ResetEndInit();
    }
    else
    {
        Mcu_Rb_ResetEndInitSfty();
    }

    /* load value from WDT_CON1   */
    Wdg_reg_Val = *xWDT1_pu32;
    /* Modify the bits as required
     * mask  = 1100b - 0xC
     * value = DR = 0, IR = Wdg_TestCd_IR */
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
    /* Write to the register */
    *xWDT1_pu32 = Wdg_reg_Val;
    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT1_pu32;

    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_SetEndInit();
    }
    else
    {
        Mcu_Rb_SetEndInitSfty();
    }

    RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
}

/*!
 ***************************************************************************************************
 * \brief Shall reset the watchdog timeout counter according to the timeout value passed
 *
 * \param[in]:  WdtTimeout: Timeout value (milliseconds) for setting the trigger counter.
 *              WdtTyp: Type of the watchdog(CPU0/CPU1/CPU2/SAFETY)
 *
 * \retval None
 *
 * \example
 * \code
 * void main(void)
 * {
 *      rba_WdgIfx_SetHwTimeout(RBA_WDGIFX_CPU0_WDT, 1000U);
 * }
 * \endcode
 ***************************************************************************************************
 */
void rba_WdgIfx_SetHwTimeout(uint32 WdtTyp, uint16 WdtTimeout)
{
    uint32 Wdg_temp_u32, Wdg_ReloadVal_u32;
    uint32 WdgIR_u32;

    /* Decide the prescaler required to count to the desired timeout */
    /* (Period * fCPU <= 2^24) for prescalar fSPB/256
     * Based on the prescaler, compute the reload value of the watchdog
     * Also select the input frequency accordingly */

    /* Convert the ms of 'timeout'into ticks - WDG138
     * even a Zero value of timeout is allowed - WDG140 */
    Wdg_temp_u32 = (uint32)WdtTimeout * RBA_WDGIFX_FSPB;
    if (Wdg_temp_u32 < (uint32)(1UL << 24UL))
    {
        /* Calculate reload value for fSPB/256 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 8UL)) << 16UL;
        WdgIR_u32 = 0x4UL;
    }
    else
    {
        /* Calculate reload value for fSPB/16384 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 14UL)) << 16UL;
        WdgIR_u32 = 0x0UL;
    }

    /* initialize the pointers based on the core to which the WDT belong */
    if (WdtTyp == RBA_WDGIFX_CPU0_WDT)
    {
		/* Enter the interrupt protected area */
        SchM_Enter_rba_WdgIfx_Driver();
        /* Initialize the global variables and set the flag for loading the WDT */
        rba_WdgIfx_Cpu0_TimeoutInit = RBA_WDGIFX_RELOADWDT;
        rba_WdgIfx_Cpu0_ReloadValue = Wdg_ReloadVal_u32;
        rba_WdgIfx_Cpu0_IR = WdgIR_u32;
		/* Exit the interrupt protection */
        SchM_Exit_rba_WdgIfx_Driver();

    }
    else if (WdtTyp == RBA_WDGIFX_SAFETY_WDT)
    {
		/* Enter the interrupt protected area */
        SchM_Enter_rba_WdgIfx_Driver();
        /* Initialize the global variables and set the flag for loading the WDT */
        rba_WdgIfx_Safety_TimeoutInit = RBA_WDGIFX_RELOADWDT;
        rba_WdgIfx_Safety_ReloadValue = Wdg_ReloadVal_u32;
        rba_WdgIfx_Safety_IR = WdgIR_u32;
		/* Exit the interrupt protection */
        SchM_Exit_rba_WdgIfx_Driver();
    }
    else if (WdtTyp == RBA_WDGIFX_CPU1_WDT)
    {
		/* Enter the interrupt protected area */
        SchM_Enter_rba_WdgIfx_Driver();
        /* Initialize the global variables and set the flag for loading the WDT */
        rba_WdgIfx_Cpu1_TimeoutInit = RBA_WDGIFX_RELOADWDT;
        rba_WdgIfx_Cpu1_ReloadValue = Wdg_ReloadVal_u32;
        rba_WdgIfx_Cpu1_IR = WdgIR_u32;
		/* Exit the interrupt protection */
        SchM_Exit_rba_WdgIfx_Driver();
    }
    else if (WdtTyp == RBA_WDGIFX_CPU2_WDT)
    {
		/* Enter the interrupt protected area */
        SchM_Enter_rba_WdgIfx_Driver();
        /* Initialize the global variables and set the flag for loading the WDT */
        rba_WdgIfx_Cpu2_TimeoutInit = RBA_WDGIFX_RELOADWDT;
        rba_WdgIfx_Cpu2_ReloadValue = Wdg_ReloadVal_u32;
        rba_WdgIfx_Cpu2_IR = WdgIR_u32;
		/* Exit the interrupt protection */
        SchM_Exit_rba_WdgIfx_Driver();
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }

}

/*!
 ***************************************************************************************************
 * \brief
 * Shall reset the watchdog timeout counter according to the timeout value initialised in the global
 * variable based on polling method.
 *
 * \param[in]:  none
 *
 * \retval: None
 *
 ***************************************************************************************************
 */
void rba_WdgIfx_CPU0SetHwTimeout(void)
{
    uint32 WdgIR_u32, Wdg_ReloadVal_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    if (rba_WdgIfx_Cpu0_TimeoutInit == RBA_WDGIFX_RELOADWDT)
    {
        /* First reset the trigger flag */
        rba_WdgIfx_Cpu0_TimeoutInit = 0x0;
        /* Store the value from Global variables to local variables */
        Wdg_ReloadVal_u32 = rba_WdgIfx_Cpu0_ReloadValue;
        WdgIR_u32 = rba_WdgIfx_Cpu0_IR;

        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTCPU0CON0;
        xWDT1_pu32 = &SCU.WDTCPU0CON1;

        /* 1.  Modifying the contents of the WDTCON0 */
        /* 1.a Unlock the wdg control register - WDTCPU0CON0
         *     Do a Modify access in which following bits are modified:
         *      bit     0 : 1 (ENDINIT)
         *      bit     1 : 1 (LCK)
         *      bits [3:2]: 0 (HPW0)
         *      bits [7:4]: 1 (HPW1)
         *      Modify value = 11110011b = 0xF3
         *      Mofify mask  = 11111111b = 0xFF */
		
		/* Enter the interrupt protected area */
		SchM_Enter_rba_WdgIfx_InterruptLock();

        /* load value from WDT_CON0   */
        Wdg_reg_Val = *xWDT0_pu32;

        /* Add fixed part for bit [7:0] to password */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

        /* write password */
        *xWDT0_pu32 = Wdg_reg_Val;

        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

        /**********************************************************************************************/

        /* 2. Modify the bits as required by WDT servicing requirements */
        Wdg_reg_Val = *xWDT0_pu32;
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

        /* Add the reload value to the contents */
        Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

        /* Write to the register */
        *xWDT0_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

		/* Exit the interrupt protection */
		SchM_Exit_rba_WdgIfx_InterruptLock();

        /**********************************************************************************************/

        /* Loading the IR bit in the WDTCON1 */
        /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
         * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
         * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
         * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/

        Mcu_Rb_ResetEndInit();

        /* load value from WDT_CON1   */
        Wdg_reg_Val = *xWDT1_pu32;
        /* Modify the bits as required
         * mask  = 1100b - 0xC
         * value = DR = 0, IR = Wdg_TestCd_IR */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
        /* Write to the register */
        *xWDT1_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT1_pu32;

        Mcu_Rb_SetEndInit();
        
        RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }
}

/*!
 ***************************************************************************************************
 * \brief
 * Shall reset the watchdog timeout counter according to the timeout value initialised in the global
 * variable based on polling method.
 *
 * \param[in]:  none
 *
 * \retval: None
 *
 ***************************************************************************************************
 */
void rba_WdgIfx_SafetySetHwTimeout(void)
{
    uint32 WdgIR_u32, Wdg_ReloadVal_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    if (rba_WdgIfx_Safety_TimeoutInit == RBA_WDGIFX_RELOADWDT)
    {
        /* First reset the trigger flag */
        rba_WdgIfx_Safety_TimeoutInit = 0x0;
        /* Store the value from Global variables to local variables */
        Wdg_ReloadVal_u32 = rba_WdgIfx_Safety_ReloadValue;
        WdgIR_u32 = rba_WdgIfx_Safety_IR;

        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTSCON0;
        xWDT1_pu32 = &SCU.WDTSCON1;

        /* 1.  Modifying the contents of the WDTCON0 */
        /* 1.a Unlock the wdg control register - WDTCPU0CON0
         *     Do a Modify access in which following bits are modified:
         *      bit     0 : 1 (ENDINIT)
         *      bit     1 : 1 (LCK)
         *      bits [3:2]: 0 (HPW0)
         *      bits [7:4]: 1 (HPW1)
         *      Modify value = 11110011b = 0xF3
         *      Mofify mask  = 11111111b = 0xFF */

		/* Enter the interrupt protected area */
		SchM_Enter_rba_WdgIfx_InterruptLock();

        /* load value from WDT_CON0   */
        Wdg_reg_Val = *xWDT0_pu32;

        /* Add fixed part for bit [7:0] to password */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

        /* write password */
        *xWDT0_pu32 = Wdg_reg_Val;

        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

        /**********************************************************************************************/

        /* 2. Modify the bits as required by WDT servicing requirements */
        Wdg_reg_Val = *xWDT0_pu32;
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

        /* Add the reload value to the contents */
        Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

        /* Write to the register */
        *xWDT0_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

		/* Exit the interrupt protection */
		SchM_Exit_rba_WdgIfx_InterruptLock();
		
        /**********************************************************************************************/

        /* Loading the IR bit in the WDTCON1 */
        /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
         * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
         * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
         * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/

        Mcu_Rb_ResetEndInitSfty();

        /* load value from WDT_CON1   */
        Wdg_reg_Val = *xWDT1_pu32;
        /* Modify the bits as required
         * mask  = 1100b - 0xC
         * value = DR = 0, IR = Wdg_TestCd_IR */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
        /* Write to the register */
        *xWDT1_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT1_pu32;

        Mcu_Rb_SetEndInitSfty();
        
        RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }
}

/*!
 ***************************************************************************************************
 * \brief
 * Shall reset the watchdog timeout counter according to the timeout value initialised in the global
 * variable based on polling method.
 *
 * \param[in]:  none
 *
 * \retval: None
 *
 ***************************************************************************************************
 */
void rba_WdgIfx_CPU1SetHwTimeout(void)
{
    uint32 WdgIR_u32, Wdg_ReloadVal_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    if (rba_WdgIfx_Cpu1_TimeoutInit == RBA_WDGIFX_RELOADWDT)
    {
        /* First reset the trigger flag */
        rba_WdgIfx_Cpu1_TimeoutInit = 0x0;
        /* Store the value from Global variables to local variables */
        Wdg_ReloadVal_u32 = rba_WdgIfx_Cpu1_ReloadValue;
        WdgIR_u32 = rba_WdgIfx_Cpu1_IR;

        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTCPU1CON0;
        xWDT1_pu32 = &SCU.WDTCPU1CON1;

        /* 1.  Modifying the contents of the WDTCON0 */
        /* 1.a Unlock the wdg control register - WDTCPU0CON0
         *     Do a Modify access in which following bits are modified:
         *      bit     0 : 1 (ENDINIT)
         *      bit     1 : 1 (LCK)
         *      bits [3:2]: 0 (HPW0)
         *      bits [7:4]: 1 (HPW1)
         *      Modify value = 11110011b = 0xF3
         *      Mofify mask  = 11111111b = 0xFF */

		/* Enter the interrupt protected area */
		SchM_Enter_rba_WdgIfx_InterruptLock();

        /* load value from WDT_CON0   */
        Wdg_reg_Val = *xWDT0_pu32;

        /* Add fixed part for bit [7:0] to password */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

        /* write password */
        *xWDT0_pu32 = Wdg_reg_Val;

        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

        /**********************************************************************************************/

        /* 2. Modify the bits as required by WDT servicing requirements */
        Wdg_reg_Val = *xWDT0_pu32;
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

        /* Add the reload value to the contents */
        Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

        /* Write to the register */
        *xWDT0_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

		/* Exit the interrupt protection */
		SchM_Exit_rba_WdgIfx_InterruptLock();

        /**********************************************************************************************/

        /* Loading the IR bit in the WDTCON1 */
        /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
         * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
         * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
         * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/

        Mcu_Rb_ResetEndInit();

        /* load value from WDT_CON1   */
        Wdg_reg_Val = *xWDT1_pu32;
        /* Modify the bits as required
         * mask  = 1100b - 0xC
         * value = DR = 0, IR = Wdg_TestCd_IR */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
        /* Write to the register */
        *xWDT1_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT1_pu32;

        Mcu_Rb_SetEndInit();
        
        RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }
}


/*!
 ***************************************************************************************************
 * \brief
 * Shall reset the watchdog timeout counter according to the timeout value initialised in the global
 * variable based on polling method.
 *
 * \param[in]:  none
 *
 * \retval: None
 *
 ***************************************************************************************************
 */
 #if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
void rba_WdgIfx_CPU2SetHwTimeout(void)
{
    uint32 WdgIR_u32, Wdg_ReloadVal_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    if (rba_WdgIfx_Cpu2_TimeoutInit == RBA_WDGIFX_RELOADWDT)
    {
        /* First reset the trigger flag */
        rba_WdgIfx_Cpu2_TimeoutInit = 0x0;
        /* Store the value from Global variables to local variables */
        Wdg_ReloadVal_u32 = rba_WdgIfx_Cpu2_ReloadValue;
        WdgIR_u32 = rba_WdgIfx_Cpu2_IR;

        /* Initialize the ptr with registers of CPU2 */
        xWDT0_pu32 = &SCU.WDTCPU2CON0;
        xWDT1_pu32 = &SCU.WDTCPU2CON1;

        /* 1.  Modifying the contents of the WDTCON0 */
        /* 1.a Unlock the wdg control register - WDTCPU0CON0
         *     Do a Modify access in which following bits are modified:
         *      bit     0 : 1 (ENDINIT)
         *      bit     1 : 1 (LCK)
         *      bits [3:2]: 0 (HPW0)
         *      bits [7:4]: 1 (HPW1)
         *      Modify value = 11110011b = 0xF3
         *      Mofify mask  = 11111111b = 0xFF */

		/* Enter the interrupt protected area */
		SchM_Enter_rba_WdgIfx_InterruptLock();

        /* load value from WDT_CON0   */
        Wdg_reg_Val = *xWDT0_pu32;

        /* Add fixed part for bit [7:0] to password */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

        /* write password */
        *xWDT0_pu32 = Wdg_reg_Val;

        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;

        /**********************************************************************************************/

        /* 2. Modify the bits as required by WDT servicing requirements */
        Wdg_reg_Val = *xWDT0_pu32;
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

        /* Add the reload value to the contents */
        Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

        /* Write to the register */
        *xWDT0_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT0_pu32;
		
		/* Exit the interrupt protection */
		SchM_Exit_rba_WdgIfx_InterruptLock();

        /**********************************************************************************************/

        /* Loading the IR bit in the WDTCON1 */
        /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
         * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
         * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
         * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/

        Mcu_Rb_ResetEndInit();

        /* load value from WDT_CON1   */
        Wdg_reg_Val = *xWDT1_pu32;
        /* Modify the bits as required
         * mask  = 1100b - 0xC
         * value = DR = 0, IR = Wdg_TestCd_IR */
        Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
        /* Write to the register */
        *xWDT1_pu32 = Wdg_reg_Val;
        /* Readback from register to ensure it is written */
        Wdg_Temp = *xWDT1_pu32;

        Mcu_Rb_SetEndInit();

        RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);
    }
    else
    {
        // MISRA-C:2004 Rule 14.10: concluding 'else' must exist
    }
}
#endif

/*!
 ***************************************************************************************************
 * \brief Shall return the timeout in ms of the watchdog
 *
 * \param[in]: WdtTyp: Type of the watchdog(CPU0/CPU1/CPU2/SAFETY)
 *
 * \note   None
 *
 * \retval Timeout value in ms
 *
 * \example
 * \code
 * void main(void)
 * {
 *      uint16 Timeout;
 *
 *      Timeout = rba_WdgIfx_GetHwTimeOut(RBA_WDGIFX_CPU0_WDT);
 * }
 * \endcode
 ***************************************************************************************************
 */
uint16 rba_WdgIfx_GetHwTimeOut(uint32 WdtTyp)
{
    uint32 Wdg_TimerVal_u32;
    uint32 Wdg_temp_u32;
    uint32 WdgIR_u32;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDTSR_pu32 = NULL_PTR;
    volatile uint16 Wdg_RetVal;

    /* initialize the pointers based on the core to which the WDT belong */
    switch(WdtTyp)
    {
        case RBA_WDGIFX_CPU0_WDT:
        {
            /* Unlocks WDT of CPU0 */
            xWDT0_pu32  = &SCU.WDTCPU0CON0;
            xWDTSR_pu32 = &SCU.WDTCPU0SR;
            break;
        }

        case RBA_WDGIFX_CPU1_WDT:
        {
            /* Unlocks WDT of CPU1 */
            xWDT0_pu32  = &SCU.WDTCPU1CON0;
            xWDTSR_pu32 = &SCU.WDTCPU1SR;
            break;
        }
#if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
        case RBA_WDGIFX_CPU2_WDT:
        {
            /* Unlocks WDT of CPU2 */
            xWDT0_pu32  = &SCU.WDTCPU2CON0;
            xWDTSR_pu32 = &SCU.WDTCPU2SR;
            break;
        }
#endif
        case RBA_WDGIFX_SAFETY_WDT:
        {
            /* Unlocks WDT of safety watchdog */
            xWDT0_pu32  = &SCU.WDTSCON0;
            xWDTSR_pu32 = &SCU.WDTSSR;
            break;
        }

        default:
        {
            /* should not come here */
            xWDT0_pu32  = NULL_PTR;
            xWDTSR_pu32 = NULL_PTR;
            break;
        }
    }


    /* Get the current reload value of the watchdog */
    Wdg_TimerVal_u32 = (*xWDT0_pu32 & 0xFFFF0000UL) >> 16UL;

    /* Get the Prescalar selection (0: fSPB/16384 or 1: fSPB/256) */
    WdgIR_u32 = (*xWDTSR_pu32 & 0x00000004UL) >> 2UL;

    /* Calculate the watchdog timout in system ticks */
    Wdg_temp_u32 = ((0x10000UL - Wdg_TimerVal_u32) << ((8UL) + ((1UL - WdgIR_u32)*(6UL))));

    /* Convert into ms  */
    Wdg_RetVal = (uint16)((Wdg_temp_u32 + (RBA_WDGIFX_FSPB >> 1UL)) / RBA_WDGIFX_FSPB);

    return(Wdg_RetVal);

}

/*!
 ***************************************************************************************************
 * \brief Shall service the watchdog (resets the Watchdog timer to the reload value)
 *
 * \param[in]: WdtTyp (RBA_WDGIFX_CPU0_WDT/RBA_WDGIFX_CPU1_WDT/RBA_WDGIFX_CPU2_WDT/
 *                      RBA_WDGIFX_SAFETY_WDT)
 *
 * \note   None
 *
 * \retval None
 *
 * \example
 * \code
 * void main(void)
 * {
 *      rba_WdgIfx_ServiceWDT_Prv(RBA_WDGIFX_CPU0_WDT);
 * }
 * \endcode
 ***************************************************************************************************
 */
void rba_WdgIfx_ServiceWDT_Prv(uint32 WdtTyp)
{
    volatile uint32 Wdg_Isr_Temp, Wdg_Isr_Val, Wdg_Isr_Val_Temp;
    volatile uint32 *xWDT0_pu32 = NULL_PTR;

    /* initialize the pointers based on the core to which the WDT belong */
    switch(WdtTyp)
    {
        case RBA_WDGIFX_CPU0_WDT:
        {
            /* Unlocks WDT of CPU0 */
            xWDT0_pu32  = &SCU.WDTCPU0CON0;
            break;
        }

        case RBA_WDGIFX_CPU1_WDT:
        {
            /* Unlocks WDT of CPU1 */
            xWDT0_pu32  = &SCU.WDTCPU1CON0;
            break;
        }
#if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
        case RBA_WDGIFX_CPU2_WDT:
        {
            /* Unlocks WDT of CPU2 */
            xWDT0_pu32  = &SCU.WDTCPU2CON0;
            break;
        }
#endif
        case RBA_WDGIFX_SAFETY_WDT:
        {
            /* Unlocks WDT of safety watchdog */
            xWDT0_pu32  = &SCU.WDTSCON0;
            break;
        }

        default:
        {
            break;
        }
    }

	/* Enter the interrupt protected area */
    SchM_Enter_rba_WdgIfx_InterruptLock();
	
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

    Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0xF1UL);
    /* write password */
    *xWDT0_pu32 = Wdg_Isr_Val;

    /* Readback to ensure it is written */
    Wdg_Isr_Temp = *xWDT0_pu32;

    /* 2. Modify the bits as required by WDT servicing requirements */
    Wdg_Isr_Val = *xWDT0_pu32;
    Wdg_Isr_Val_Temp = (Wdg_Isr_Val & 0xFFFFFF00UL);
    Wdg_Isr_Val = (Wdg_Isr_Val_Temp | 0xF3UL);
    *xWDT0_pu32 = Wdg_Isr_Val;
    /* Do a readback to ensure it is written */
    Wdg_Isr_Temp = *xWDT0_pu32;
	
	/* Exit the interrupt protection */
    SchM_Exit_rba_WdgIfx_InterruptLock();

    RBA_WDGIFX_PARAM_UNUSED(Wdg_Isr_Temp);
}


/*!
 ***************************************************************************************************
 * \brief Shall service the watchdog (resets the Watchdog timer to the reload value)
 *
 * \param[in]: None
 *
 * \note   None
 *
 * \retval None
 *
 * \example
 * \code
 * void main(void)
 * {
 *      rba_WdgIfx_ServiceWDT();
 * }
 * \endcode
 ***************************************************************************************************
 */
void rba_WdgIfx_ServiceWDT(void)
{
    uint32 xCoreID_u32;

    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
    /* initialize the pointers based on the core to which the WDT belong */
    switch(xCoreID_u32)
    {
        case CPU0:
        {
            /* Services CPU0 and Safety watchdog */
            rba_WdgIfx_ServiceWDT_Prv(RBA_WDGIFX_CPU0_WDT);
            rba_WdgIfx_ServiceWDT_Prv(RBA_WDGIFX_SAFETY_WDT);
            break;
        }

        case CPU1:
        {
            /* Services CPU1 and Safety watchdog */
            rba_WdgIfx_ServiceWDT_Prv(RBA_WDGIFX_CPU1_WDT);
            break;
        }

        case CPU2:
        {
            /* Services CPU2 and Safety watchdog */
            rba_WdgIfx_ServiceWDT_Prv(RBA_WDGIFX_CPU2_WDT);
            break;
        }

        default:
        {
            break;
        }
    }

}

void rba_WdgIfx_CalWup_Init_Prv(uint32 WdtTyp)
{
    uint32 Wdg_temp_u32, Wdg_ReloadVal_u32;
    uint32 WdgIR_u32;
    uint32 Wdg_Temp, Wdg_reg_Val;
    uint32 WdtTimeout = 30; /* Init value of 30ms */
    volatile uint32 *xWDT0_pu32 = NULL_PTR;
    volatile uint32 *xWDT1_pu32 = NULL_PTR;

    /* Decide the prescaler required to count to the desired timeout */
    /* (Period * fCPU <= 2^24) for prescalar fSPB/256
     * Based on the prescaler, compute the reload value of the watchdog
     * Also select the input frequency accordingly */

    /* Convert the ms of 'timeout'into ticks
     * even a Zero value of timeout is allowed */
    Wdg_temp_u32 = WdtTimeout * RBA_WDGIFX_FSPB;
    if (Wdg_temp_u32 < (uint32)(1UL << 24UL))
    {
        /* Calculate reload value for fSPB/256 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 8UL)) << 16UL;
        WdgIR_u32 = 0x4UL;
    }
    else
    {
        /* Calculate reload value for fSPB/16384 prescaler */
        Wdg_ReloadVal_u32 = (0x10000UL - (Wdg_temp_u32 >> 14UL)) << 16UL;
        WdgIR_u32 = 0x0UL;
    }

    /* initialize the pointers based on the core to which the WDT belong */
    if (WdtTyp == RBA_WDGIFX_CPU0_WDT)
    {
        /* Initialize the ptr with registers of CPU0 */
        xWDT0_pu32 = &SCU.WDTCPU0CON0;
        xWDT1_pu32 = &SCU.WDTCPU0CON1;

    }
    else if (WdtTyp == RBA_WDGIFX_SAFETY_WDT)
    {
        /* Initialize the ptr with registers of safety watchdog */
        xWDT0_pu32 = &SCU.WDTSCON0;
        xWDT1_pu32 = &SCU.WDTSCON1;
    }
    else if (WdtTyp == RBA_WDGIFX_CPU1_WDT)
    {
        /* Initialize the ptr with registers of CPU1 */
        xWDT0_pu32 = &SCU.WDTCPU1CON0;
        xWDT1_pu32 = &SCU.WDTCPU1CON1;
    }
#if (MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL)
    else if (WdtTyp == RBA_WDGIFX_CPU2_WDT)
    {
        /* Initialize the ptr with registers of CPU2 */
        xWDT0_pu32 = &SCU.WDTCPU2CON0;
        xWDT1_pu32 = &SCU.WDTCPU2CON1;
    }
#endif
    else
    {
        return;
    }

    /* Now follow the process for reloading the wdg timer and re-set ENDINIT */

	/* Enter the interrupt protected area */
    SchM_Enter_rba_WdgIfx_InterruptLock();
	
    /* 1.  Modifying the contents of the WDTCON0 */
    /* 1.a Unlock the wdg control register - WDTCPU0CON0
     *     Do a Modify access in which following bits are modified:
     *      bit     0 : 1 (ENDINIT)
     *      bit     1 : 1 (LCK)
     *      bits [3:2]: 0 (HPW0)
     *      bits [7:4]: 1 (HPW1)
     *      Modify value = 11110011b = 0xF3
     *      Mofify mask  = 11111111b = 0xFF */
	 
    /* load value from WDT_CON0   */
    Wdg_reg_Val = *xWDT0_pu32;

    /* Add fixed part for bit [7:0] to password */
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | (0xF1UL);

    /* write password */
    *xWDT0_pu32 = Wdg_reg_Val;

    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT0_pu32;

    /**********************************************************************************************/

    /* 2. Modify the bits as required by WDT servicing requirements */
    Wdg_reg_Val = *xWDT0_pu32;
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFF00UL) | 0xF3UL;

    /* Add the reload value to the contents */
    Wdg_reg_Val = (Wdg_reg_Val & 0x0000FFFFUL) | (Wdg_ReloadVal_u32 & 0xFFFF0000UL);

    /* Write to the register */
    *xWDT0_pu32 = Wdg_reg_Val;
    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT0_pu32;

    /* Exit the interrupt protection */
    SchM_Exit_rba_WdgIfx_InterruptLock();
	
    /**********************************************************************************************/

    /* Loading the IR bit in the WDTCON1 */
    /* 1. Perform a valid password access - Mcu_Rb_ResetEndInit()
     * 2. Now WDTCON1 is unlocked, write to the DR and IR bits
     * IR = bit pos 2, Mask = 0100b, value to be set = Wdg_TestCd_IR
     * 3. Set ENDINIT - Mcu_Rb_SetEndInit()*/
    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_ResetEndInit();
    }
    else
    {
        Mcu_Rb_ResetEndInitSfty();
    }

    /* load value from WDT_CON1   */
    Wdg_reg_Val = *xWDT1_pu32;
    /* Modify the bits as required
     * mask  = 1100b - 0xC
     * value = DR = 0, IR = Wdg_TestCd_IR */
    Wdg_reg_Val = (Wdg_reg_Val & 0xFFFFFFF3UL) | (WdgIR_u32 & 0x00000004UL);
    /* Write to the register */
    *xWDT1_pu32 = Wdg_reg_Val;
    /* Readback from register to ensure it is written */
    Wdg_Temp = *xWDT1_pu32;

    if(WdtTyp < RBA_WDGIFX_SAFETY_WDT)
    {
        Mcu_Rb_SetEndInit();
    }
    else
    {
        Mcu_Rb_SetEndInitSfty();
    }
    
    RBA_WDGIFX_PARAM_UNUSED(Wdg_Temp);

}

void rba_WdgIfx_CalWup_Init(void)
{
    uint32 xCoreID_u32;

    /* Fetch the core id of the calling process */
    xCoreID_u32 = rba_BswSrv_GetPhysCore();
    /* initialize the pointers based on the core to which the WDT belong */
    switch(xCoreID_u32)
    {
        case CPU0:
        {
            /* Services CPU0 and Safety watchdog */
            rba_WdgIfx_CalWup_Init_Prv(RBA_WDGIFX_CPU0_WDT);
            rba_WdgIfx_CalWup_Init_Prv(RBA_WDGIFX_SAFETY_WDT);
            break;
        }

        case CPU1:
        {
            /* Services CPU1 and Safety watchdog */
            rba_WdgIfx_CalWup_Init_Prv(RBA_WDGIFX_CPU1_WDT);
            break;
        }

        case CPU2:
        {
            /* Services CPU2 and Safety watchdog */
            rba_WdgIfx_CalWup_Init_Prv(RBA_WDGIFX_CPU2_WDT);
            break;
        }

        default:
        {
            break;
        }
    }
}


#define  RBA_WDGIFX_STOP_SEC_CODE
#include RBA_WDGIFX_MEMMAP_H

/*! @} */

#endif
/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
