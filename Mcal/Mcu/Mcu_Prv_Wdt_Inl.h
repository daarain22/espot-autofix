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

#ifndef MCU_PRV_WDT_INL_H
#define MCU_PRV_WDT_INL_H
/*!
 * \rba_comp Mcu
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "rba_Reg.h"
#include RBA_REG_SCU_H
#include RBA_REG_CSFR_H
#include "rba_BswSrv.h"

/* Valid parameters for Mcu_Rb_UnlockWDTCON0 and Mcu_Rb_ModifyWDTCON0 */
#define MCU_RB_NORMAL_WDT 0u
#define MCU_RB_SAFETY_WDT 1u

/*
 ***************************************************************************************************
 * Prototypes of inline functions
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_UnlockWDTCON0(uint32 xMode_u32);
LOCAL_INLINE void Mcu_Rb_ModifyWDTCON0(uint32 xValue_u32, uint32 xMask_u32, uint32 xMode_u32);

/*
 ***************************************************************************************************
 * Inline function declarations
 ***************************************************************************************************
 */
/*!
 ***************************************************************************************************
 * \rba_internal
 * \brief Unlock the WDCTCON0 register
 *
 *  Unlocks WDTCON0, handles all normal WDTCON0 for all cpu's and the WDTCON0 from the safety WDT.
 *
 * \param[in]   xMode_u32   MCU_RB_SAFETY_WDT for safety WDG
 *                          MCU_RB_NORMAL_WDT for normal WDG
 *
 * \return      void
 *
 * \attention This function is made inline because it is used by Reset and BootCtrl when no CSA is
 * available. So inline can not be removed here
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_UnlockWDTCON0(uint32 xMode_u32)
{
    volatile uint32 *xWDT0_pvu32 = NULL_PTR;

    uint32 dPasswd_u32;
    uint32 xCoreID_u32;

    if (xMode_u32 == MCU_RB_NORMAL_WDT)
    {
        xCoreID_u32 = rba_BswSrv_GetPhysCore();

        // No switch case is used here, since a switch case generates lookup tables which are located in flash.
        // Since this function is used in rba_BootCtrl in RAMOS mode where the flash chip is not accessible this leads
        // to problems. In detail the compiler generates an array
        // 0: &SCU.WDTCPU0CON0
        // 1: &SCU.WDTCPU1CON0
        // 2: &SCU.WDTCPU2CON0
        // and uses xCoreID_u32 to access the array.
        // The IF ELSE construct does not generate the array so the function can be used in RAMOS mode

        if(xCoreID_u32 == 0u)
        {
            /* Unlockes WDT of CPU0 */
            xWDT0_pvu32 = &SCU.WDTCPU0CON0;
        }
        else if(xCoreID_u32 == 1u)
        {
            /* Unlockes WDT of CPU1 */
            xWDT0_pvu32 = &SCU.WDTCPU1CON0;
        }
        else if(xCoreID_u32 == 2u)
        {
            /* Unlockes WDT of CPU2 */
            xWDT0_pvu32 = &SCU.WDTCPU2CON0;
        }
        else
        {
            RBA_BSWSRV_DEBUG_HALT();
        }

    }
    else
    {
        /* Unlockes WDT of safety watchdog */
        xWDT0_pvu32 = &SCU.WDTSCON0;
    }

    /* load value from WDT_CON0   */
    dPasswd_u32 = *xWDT0_pvu32;

    /* Add fixed part for bit [7:0] to password */
    dPasswd_u32 = (dPasswd_u32 & 0xFFFFFF00UL) | (0xF1UL);

    /* write password */
    *xWDT0_pvu32 = dPasswd_u32;

    /* Readback to ensure it is written */
    (void)*xWDT0_pvu32;
}

/*!
 ***************************************************************************************************
 * \rba_internal
 * \brief Mofify WDTCON0 register
 *
 *  Modifies WDTCON0, handles all normal WDTCON0 for all cpu's and the WDTCON0 from the safety WDT.
 *
 * \param[in]   xValue_u32  Value to be written to the masked bits
 * \param[in]   xMask_u32   Mask of the bits which should be modified
 * \param[in]   xMode_u32   MCU_RB_SAFETY_WDT for safety WDG
 *                          MCU_RB_NORMAL_WDT for normal WDG
 *
 * \return      void
 *
 * \attention This function is made inline because it is used by Reset and BootCtrl when no CSA is
 * available. So inline can not be removed here
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_ModifyWDTCON0(uint32 xValue_u32, uint32 xMask_u32, uint32 xMode_u32)
{
    volatile uint32 *xWDT0_pvu32 = NULL_PTR;
    uint32 xNewVal_u32;
    uint32 xCoreID_u32;

    if (xMode_u32 == MCU_RB_NORMAL_WDT)
    {
        xCoreID_u32 = rba_BswSrv_GetPhysCore();

        // No switch case is used here, since a switch case generates lookup tables which are located in flash.
        // Since this function is used in rba_BootCtrl in RAMOS mode where the flash chip is not accessible this leads
        // to problems. In detail the compiler generates an array
        // 0: &SCU.WDTCPU0CON0
        // 1: &SCU.WDTCPU1CON0
        // 2: &SCU.WDTCPU2CON0
        // and uses xCoreID_u32 to access the array.
        // The IF ELSE construct does not generate the array so the function can be used in RAMOS mode

        if(xCoreID_u32 == 0u)
        {
            /* Unlockes WDT of CPU0 */
            xWDT0_pvu32 = &SCU.WDTCPU0CON0;
        }
        else if(xCoreID_u32 == 1u)
        {
            /* Unlockes WDT of CPU1 */
            xWDT0_pvu32 = &SCU.WDTCPU1CON0;
        }
        else if(xCoreID_u32 == 2u)
        {
            /* Unlockes WDT of CPU2 */
            xWDT0_pvu32 = &SCU.WDTCPU2CON0;
        }
        else
        {
            RBA_BSWSRV_DEBUG_HALT();
        }
    }
    else
    {
        /* Unlockes WDT of safety watchdog */
        xWDT0_pvu32 = &SCU.WDTSCON0;
    }

    /* Add fixed part for bit [7:1] to password */
    xNewVal_u32 = (*xWDT0_pvu32 & 0xFFFFFF00uL) | 0xF2uL;

    /* bits selected by the mask will be changed */
    xNewVal_u32 = xNewVal_u32 & ~xMask_u32;
    xNewVal_u32 = xNewVal_u32 | (xValue_u32 & xMask_u32);

    /* write new value to WDT_CON0 */
    *xWDT0_pvu32 = xNewVal_u32;

    /* Readback to ensure it is written */
    (void)*xWDT0_pvu32;
}

/* MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 */
#endif

/* MCU_PRV_WDT_INL_H */
#endif

/*! @} */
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
