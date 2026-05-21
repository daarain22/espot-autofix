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
 * rba_Emm_Prv_Ecc_Inl.h
 *
 *  Created on: 23.10.2013
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Emm_Ecc
 *  @{
 */

#ifndef RBA_EMM_PRV_ECC_INL_H
#define RBA_EMM_PRV_ECC_INL_H

#include "Mcu.h"
#include "Mcu_rba_Emm.h"
#include "rba_Reg.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_MTU_H      // MTU hardware specific addressing inclution
#include RBA_REG_PMI_H
#include RBA_REG_DMI_H

LOCAL_INLINE void rba_Emm_ResetEndInit(void);
LOCAL_INLINE void rba_Emm_SetEndInit(void);

LOCAL_INLINE void rba_Emm_ResetEndInitSfty(void);
LOCAL_INLINE void rba_Emm_SetEndInitSfty(void);

LOCAL_INLINE void rba_Emm_EnableMbistControllerInl(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32);
LOCAL_INLINE void rba_Emm_DisableMbistControllerInl(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32);

LOCAL_INLINE void rba_Emm_SetEccTracking(uint32 mbistSelect_u32);
LOCAL_INLINE void rba_Emm_SetEccTrackingGroup(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32);
LOCAL_INLINE void rba_Emm_EccErrorTrackingEnable(void);

LOCAL_INLINE Std_ReturnType rba_Emm_CheckForEnabledController(uint32 mbistSelect_u32);

LOCAL_INLINE void rba_Emm_VoltageMonitoringInl(void);

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief private reset end init inline function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function opens the end init protection.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ResetEndInit();
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_ResetEndInit(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_NORMAL_WDT);

    /* reset ENDINIT protection  */
    Mcu_Rb_ModifyWDTCON0(0x0, 0x1UL, MCU_RB_NORMAL_WDT);
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief private set end init inline function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function closes the end init protection.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetEndInit();
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_SetEndInit(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_NORMAL_WDT);

    /* set ENDINIT bit */
    Mcu_Rb_ModifyWDTCON0(0x1UL, 0x1UL, MCU_RB_NORMAL_WDT);
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief private reset end init safety inline function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function opens the end init safety protection.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_ResetEndInitSfty();
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_ResetEndInitSfty(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_SAFETY_WDT);

    /* reset ENDINIT protection  */
    Mcu_Rb_ModifyWDTCON0(0x0, 0x1UL, MCU_RB_SAFETY_WDT);
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief private set end init safety inline function
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function closes the end init safety protection.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetEndInitSfty();
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_SetEndInitSfty(void)
{
    /* unlock WDT_CON0 register */
    Mcu_Rb_UnlockWDTCON0(MCU_RB_SAFETY_WDT);

    /* set ENDINIT bit */
    Mcu_Rb_ModifyWDTCON0(0x1UL, 0x1UL, MCU_RB_SAFETY_WDT);
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief enable multiple MBist controller
 *
 * \param[in]       uint32 mbistGroupSelect_u32     which controller shall be activated
 * \param[in]       uint32 mbistGroup_u32           which mbist controller group it is
 *
 * \return void
 *
 * This function enables multiple mbist controller through the MTU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EnableMbistControllerInl(0xF0404B6D, 0);
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_EnableMbistControllerInl(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32)
{
    rba_Emm_ResetEndInitSfty();

    MTU.MEMTEST[mbistGroup_u32] |= mbistGroupSelect_u32;      //writing value to MTU_MEMTESTx to enable the mbist.

    rba_Emm_SetEndInitSfty();

    /* This bit indicates whether an automatic data initialization of Memory x has been triggered by a
     * change of state of MEMTEST.MEMxEN or MEMxMAP but that the intialization sequence has not yet completed.
     * 0 Memory x MBIST not running autoinitialize
     * 1 Memory x MBIST running autoinitialize */
    while((MTU.MEMSTAT[mbistGroup_u32] & mbistGroupSelect_u32) != 0x0u)
    {

    }
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief disable multiple MBist controller
 *
 * \param[in]       uint32 mbistGroupSelect_u32     which controller shall be activated
 * \param[in]       uint32 mbistGroup_u32           which mbist controller group it is
 *
 * \return void
 *
 * This function disables multiple mbist controller through the MTU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_DisableMbistControllerInl(0xF0404B6D, 0);
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_DisableMbistControllerInl(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32)
{
    rba_Emm_ResetEndInitSfty();

    MTU.MEMTEST[mbistGroup_u32] &= ~mbistGroupSelect_u32;        //deleting value in MTU_MEMTESTx to enable the mbist.

    rba_Emm_SetEndInitSfty();


    /* This bit indicates whether an automatic data initialization of Memory x has been triggered by a
     * change of state of MEMTEST.MEMxEN or MEMxMAP but that the intialization sequence has not yet completed.
     * 0 Memory x MBIST not running autoinitialize
     * 1 Memory x MBIST running autoinitialize */
    while((MTU.MEMSTAT[mbistGroup_u32] & mbistGroupSelect_u32) != 0x0u)
    {

    }
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief set the ECC tracking for one MBist
 *
 * \param[in]       uint32 mbistSelect_u32      mbist controller
 *
 * \return void
 *
 * This function sets the ECC tracking for one mbist controller.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetEccTracking(0);
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_SetEccTracking(uint32 mbistSelect_u32)
{
    /* Reset Safety ENDINIT */
    rba_Emm_ResetEndInitSfty();

    MTU.MC[mbistSelect_u32].ECCS = (uint16)((1uL << RBA_REG_MTU_MCx_ECCS_TRE_POS)        // Tracking Enable: All errors will be tracked, if the associated notification enable bit is set
                                          | (1uL << RBA_REG_MTU_MCx_ECCS_ECE_POS)        // Error Correction Enable
                                          | (1uL << RBA_REG_MTU_MCx_ECCS_AENE_POS)       // Address Error Notification Enable
                                          | (1uL << RBA_REG_MTU_MCx_ECCS_UENE_POS)       // Uncorrectable Error Notification Enable
                                          | (1uL << RBA_REG_MTU_MCx_ECCS_CENE_POS));      // Correctable Error Notification Enable

    /* Set Safety ENDINIT */
    rba_Emm_SetEndInitSfty();
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief set the ECC tracking for multiple MBist
 *
 * \param[in]       uint32 mbistGroupSelect_u32     which mbist controller
 *                  uint32 mbistGroup               which mbist controller group (MEMTESTx)
 *
 * \return void
 *
 * This function sets the ECC tracking for multiple mbist controller.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_SetEccTrackingGroup(0xF0404B6D, 0);
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_SetEccTrackingGroup(uint32 mbistGroupSelect_u32, uint32 mbistGroup_u32)
{
    uint32 bitPosition_u32 = 0;
    uint32 i_u32 = 0;

    if(mbistGroup_u32 < 3u)
    {
        for(i_u32 = (mbistGroup_u32 * 32u); i_u32 < ((mbistGroup_u32 * 32u) + 32u); i_u32++)
        {
            if((mbistGroupSelect_u32 & (1UL<<bitPosition_u32)) == (1UL<<bitPosition_u32))
            {
                rba_Emm_SetEccTracking(i_u32);
            }
            bitPosition_u32++;
        }
    }
}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief enables the ECC tracking for all possible MBist controller
 *
 * \param[in,out]	void
 *
 * \return void
 *
 * This function enables the ECC tracking for all possible MBist controller.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_EccErrorTrackingEnable();
 * }
 * \endcode
 *
 * \note Don't use this function. It is only a private function!
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_EccErrorTrackingEnable(void)
{

#if (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3)

    rba_Emm_ResetEndInit();
    RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 2u);       // disable instruction cache
    RBA_BSWSRV_IFX_ISYNC();
    rba_Emm_SetEndInit();

    rba_Emm_EnableMbistControllerInl((1uL << 16u), 0u);
    rba_Emm_SetEccTracking(16);     // CPU0 PSPR MBIST
    rba_Emm_DisableMbistControllerInl((1uL << 16u), 0u);
    rba_Emm_EnableMbistControllerInl((1uL << 17u), 0u);
    rba_Emm_SetEccTracking(17);     // CPU0 PTAG MBIST
    rba_Emm_DisableMbistControllerInl((1uL << 17u), 0u);

    rba_Emm_ResetEndInit();
    RBA_BSWSRV_IFX_MTCR(RBA_REG_PMI_CON0_MXCR_OFFSET, 0u);       // enable instruction cache
    RBA_BSWSRV_IFX_ISYNC();
    rba_Emm_SetEndInit();
#endif

#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL))
    /* parallel activation */
    /* MBIST 0-31 == 0xF0404B6D */
    rba_Emm_EnableMbistControllerInl(0xF0404B40u, 0u);        // dev2 specific
    rba_Emm_SetEccTrackingGroup(0xF0404B40u, 0u);             // dev2 specific
    rba_Emm_DisableMbistControllerInl(0xF0404B40u, 0u);       // dev2 specific

    /* parallel activation */
    /* MBIST 32-63 == 0x000001D7 */
    rba_Emm_EnableMbistControllerInl(0x000001D7u, 1u);        // dev2 specific
    rba_Emm_SetEccTrackingGroup(0x000001D7u, 1u);             // dev2 specific
    rba_Emm_DisableMbistControllerInl(0x000001D7u, 1u);       // dev2 specific

    /* parallel activation */
    /* MBIST 64-95 == 0x00088000 */
    rba_Emm_EnableMbistControllerInl(0x00080000u, 2u);
    rba_Emm_SetEccTrackingGroup(0x00080000u, 2u);
    rba_Emm_DisableMbistControllerInl(0x00080000u, 2u);
#endif

#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
    /* parallel activation */
    /* MBIST 0-31 == 0xF0404B6D */
    rba_Emm_EnableMbistControllerInl(0xF0404B6Du, 0u);        // dev3 specific
    rba_Emm_SetEccTrackingGroup(0xF0404B6Du, 0u);             // dev3 specific
    rba_Emm_DisableMbistControllerInl(0xF0404B6Du, 0u);       // dev3 specific

    /* parallel activation */
    /* MBIST 32-63 == 0x000001D7 */
    rba_Emm_EnableMbistControllerInl(0x000001D7u, 1u);        // dev3 specific
    rba_Emm_SetEccTrackingGroup(0x000001D7u, 1u);             // dev3 specific
    rba_Emm_DisableMbistControllerInl(0x000001D7u, 1u);       // dev3 specific

    /* parallel activation */
    /* MBIST 64-95 == 0x00088000 */
    rba_Emm_EnableMbistControllerInl(0x00088000u, 2u);
    rba_Emm_SetEccTrackingGroup(0x00088000u, 2u);
    rba_Emm_DisableMbistControllerInl(0x00088000u, 2u);
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
    /* parallel activation */
    /* MBIST 0-31 == 0xF0786B6D */
    rba_Emm_EnableMbistControllerInl(0xF0786B6Du, 0u);        // dev4 specific
    rba_Emm_SetEccTrackingGroup(0xF0786B6Du, 0u);             // dev4 specific
    rba_Emm_DisableMbistControllerInl(0xF0786B6Du, 0u);       // dev4 specific

    /* parallel activation */
    /* MBIST 32-63 == 0x00000FF7 */
    rba_Emm_EnableMbistControllerInl(0x00000FF7u, 1u);        // dev4 specific
    rba_Emm_SetEccTrackingGroup(0x00000FF7u, 1u);             // dev4 specific
    rba_Emm_DisableMbistControllerInl(0x00000FF7u, 1u);       // dev4 specific

    /* parallel activation */
    /* MBIST 64-95 == 0x00088000 */
    rba_Emm_EnableMbistControllerInl(0x00088000u, 2u);
    rba_Emm_SetEccTrackingGroup(0x00088000u, 2u);
    rba_Emm_DisableMbistControllerInl(0x00088000u, 2u);
#endif

}

/**
 ***************************************************************************************************
 * \rba_internal
 * \brief check for an enabled MBist controller
 *
 * \param[in]       uint32 mbistSelect_u32     which controller shall be checked
 *
 * \return Std_ReturnType   E_OK or E_NOT_OK
 *
 * This function enables multiple mbist controller through the MTU.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      Std_ReturnType xRet;
 *      xRet = rba_Emm_CheckForEnabledController(0);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
LOCAL_INLINE Std_ReturnType rba_Emm_CheckForEnabledController(uint32 mbistSelect_u32)
{
    Std_ReturnType xRet = E_NOT_OK;

    if(mbistSelect_u32 < 32u)
    {
        if((MTU.MEMTEST[0] & (1uL << mbistSelect_u32)) == (1uL << mbistSelect_u32))
        {
            xRet = E_OK;
        }
    }
    else if (mbistSelect_u32 < 64u)
    {
        if((MTU.MEMTEST[1] & (1uL << (mbistSelect_u32 - 32u))) == (1uL << (mbistSelect_u32 - 32u)))
        {
            xRet = E_OK;
        }
    }
    else if (mbistSelect_u32 < 96u)
    {
        if((MTU.MEMTEST[2] & (1uL << (mbistSelect_u32 - 64u))) == (1uL << (mbistSelect_u32 - 64u)))
        {
            xRet = E_OK;
        }
    }
    else
    {
        // unknown mbist controller
        xRet = E_NOT_OK;
    }

    return xRet;
}


/**
 ***************************************************************************************************
 * \brief voltage monitoring configuration
 *
 * \param[in,out]   void
 *
 * \return void
 *
 * This function sets the values for the voltage monitoring.
 *
 * \rb_example Example:
 * \code
 * void main(void)
 * {
 *      rba_Emm_VoltageMonitoringInl();
 * }
 * \endcode
 *
 * \attention The use of this function is at your own risk. Not for series.
 *            The function was implemented for the first test and empirical values.
 * \note Use this function only in the main function.
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_Emm_VoltageMonitoringInl(void)
{
    /* Reset Safety ENDINIT */
    rba_Emm_ResetEndInitSfty();

    if((SCU.EVRRSTCON & (1uL << RBA_REG_SCU_EVRRSTCON_LCK_POS)) == (1uL << RBA_REG_SCU_EVRRSTCON_LCK_POS))
    {
        SCU.EVRRSTCON |= (1UL << RBA_REG_SCU_EVRRSTCON_BPRSTSWDOFF_POS)
                      |  (1UL << RBA_REG_SCU_EVRRSTCON_BPRST33OFF_POS);
    }
    /* Set Safety ENDINIT */
    rba_Emm_SetEndInitSfty();

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((SCU.EVROVMON & (1uL << RBA_REG_SCU_EVROVMON_LCK_POS)) == (1uL << RBA_REG_SCU_EVROVMON_LCK_POS))
    {

    }
    /* Reset Safety ENDINIT */
    rba_Emm_ResetEndInitSfty();
    /* Over-voltage Configuration Register */
    SCU.EVROVMON = 0x00F29FFD;      // 5V (10.5%); 3.3V (10.7%); 1.3V (11.0%) --> tested values from Infineon
    /* Set Safety ENDINIT */
    rba_Emm_SetEndInitSfty();

    /* MR12 RULE 14.2 VIOLATION: register polling needed here as loop condition */
    while((SCU.EVROVMON & (1uL << RBA_REG_SCU_EVROVMON_LCK_POS)) == (1uL << RBA_REG_SCU_EVROVMON_LCK_POS))
    {

    }
    /* Reset Safety ENDINIT */
    rba_Emm_ResetEndInitSfty();
    /* Under-voltage Configuration Register */
    SCU.EVRUVMON = 0x00CF89D6u;      // default values from user manual... 5V (5%); 3.3V (5%); 1.3V (5%)

    SCU.EVRMONCTRL = 0x00212121u;    /* An over-voltage event is triggered when the threshold is crossed in a lower to higher voltage transition
                                     * An under-voltage event is triggered when the threshold is crossed in a higher to lower voltage transition */
    /* Set Safety ENDINIT */
    rba_Emm_SetEndInitSfty();
}


/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/* RBA_EMM_PRV_ECC_INL_H */
#endif
/* ********************* */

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
