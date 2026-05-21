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

/*
 * rba_Emm_main.h
 *
 *  Created on: 24.09.2013
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Emm_Ecc
 *  @{
 */

#ifndef RBA_EMM_MAIN_H
#define RBA_EMM_MAIN_H

#include "Mcu.h"
#include "rba_Reg.h"
#include "rba_Emm_Prv_Ecc_Inl.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_BswSrv.h"

#include RBA_REG_FLASH_H

LOCAL_INLINE void rba_Emm_MemuInit(void);

LOCAL_INLINE void rba_Emm_MemuInit(void)
{
    uint32 temp_u32 = 0x0u;

    /* Mirror PRAM (IMEM) at address 0x08800000 because call distance is to big with orignal address */
    /* MR12 RULE 1.2, 9.1 VIOLATION: Macro usage needed */
    temp_u32 = RBA_BSWSRV_JDP_MFDCR(497);   // 497 == IMEM Control Register 0 (IMEMCTL0)
    temp_u32 = temp_u32 | 0x0000001Bu;       // enable core ECC detection and correction
    RBA_BSWSRV_JDP_MTDCR(497,temp_u32);

    /* flash address tracking activation */
    FLASH.UT0 = 0xF9F99999u;         // password to remove register protection
    FLASH.UT0 |= 0x40000000u;        // Single Bit Correction observation is enabled
    FLASH.UT0 &= ~(0x80000000u);     // set register protection

}

#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_MTU_H      // MTU hardware specific addressing inclution
#include RBA_REG_PMI_H
#include RBA_REG_SCU_H
#include RBA_REG_FLASH_H    // FLASH hardware specific addressing inclution

LOCAL_INLINE void rba_Emm_MemuInit(void);

/**
 ***************************************************************************************************
 * \brief ECC tracking configuration init function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function starts and cofigure the MTU for the ECC signalisation and address tracking.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_MemuInit();
 * }
 * \endcode
 *
 * \attention This function must be called at the first position in the main function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_MemuInit(void)
{
    /* flash ecc tracking configuration */
    rba_Emm_ResetEndInit();

    FLASH0.CBABCFG0 = 0x00000003u;       // Corrected single-bit and double-bit errors enter the CBAB.
    FLASH0.CBABCFG1 = 0x00000003u;       // Corrected single-bit and double-bit errors enter the CBAB.

    FLASH0.UBABCFG0 = 0x00000004u;       // Detected uncorrectable bit-errors (3-bit or more, address errors, all-0, all-1) enter the UBAB.
    FLASH0.UBABCFG1 = 0x00000004u;       // Detected uncorrectable bit-errors (3-bit or more, address errors, all-0, all-1) enter the UBAB.

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    FLASH0.CBABCFG2 = 0x00000003u;       // Corrected single-bit and double-bit errors enter the CBAB.
    FLASH0.CBABCFG3 = 0x00000003u;       // Corrected single-bit and double-bit errors enter the CBAB.

    FLASH0.UBABCFG2 = 0x00000004u;       // Detected uncorrectable bit-errors (3-bit or more, address errors, all-0, all-1) enter the UBAB.
    FLASH0.UBABCFG3 = 0x00000004u;       // Detected uncorrectable bit-errors (3-bit or more, address errors, all-0, all-1) enter the UBAB.
#endif

    rba_Emm_SetEndInit();
    /* ******************************** */

    /* no support for IFX Dev3 A-Step */
#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)

    /* activation for ECC functionality */
    if(MTU.CLC != 0x00000000u)
    {
        /* Reset ENDINIT */
        rba_Emm_ResetEndInit();

        MTU.CLC = 0x00000000u;       // enable MTU --> should be done in SB

        /* Set ENDINIT */
        rba_Emm_SetEndInit();
    }

    if(MTU.CLC == 0x00000000u)
    {
        rba_Emm_EccErrorTrackingEnable();
    }

    // Reserved 1, 4, 7, 10, 12, 13, 15, 18, 19, 21, 23, 24, 25, 27,
    // Reserved 35, 37, 41, 42, 43, 44, 45...61 (only ED), 62...77, 78, 80, 81, 82, 84...86
#endif

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
    rba_Emm_EccErrorTrackingEnable();
#endif
}

/* #if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)) */
#endif
/* ******************************************** */

/* RBA_EMM_MAIN_H */
#endif
/* ************** */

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
