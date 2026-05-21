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

/*---------------------------------------------------------------------------------------------------------------------
 * Includes
 *---------------------------------------------------------------------------------------------------------------------
 */

#include "rba_IoSigIfAdapt_PwmOut.h"

#if (RBA_IOSIGIFADAPT_CFG_PWMOUT_ACTIVE == STD_ON)

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/**
 ***************************************************************************************************
 * Run time function for all Mx17-PWM out functions.
 *
 * Debug range of parameters
 * Calculate period based on Requested period and Period resolution factor
 * Calculate Duty Cycle with the values of requested Duty value, Duty resolution and MDG1 MaxDuty(0x8000)
 * Write through rba_IoSigPwm function to out requested period and duty cycle
 *
 * \param [in]  ChannelNumber_u16  Identifies the ECU input pin whose state shall be read
 * \param [in]  DutyCycle_s16 duty cycle
 * \param [in]  Appar_cpcs  Pointer to calibration data
 * \return  void
 * \retval  -
 ***************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) PwmSetOutV4(uint16 ChannelNumber_u16,
                                              sint16 DutyCycle_s16, const Pwmout_appar_t* Appar_cpcs)
{
    rba_IoSigPwm_ratDuty_tu16 ratDuty_u16;
    rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32;
    Std_ReturnType retVal_uo;

    if(DutyCycle_s16 > Appar_cpcs->Pwmout_rMaxDuty)
    {
        DutyCycle_s16 = Appar_cpcs->Pwmout_rMaxDuty;
    }

    /* No processing of negative duty cycle in rba_IoSigPwm, therefore duty cycle value is limited to "greater 0", as
     * negative duty cycle was allowed in MEDC17 only for H-bridge control.
     * but MDG1 H-bridge control does not use PwmSetOutV4 interface */

    if (DutyCycle_s16 < 0)
    {
        DutyCycle_s16 = 0;
    }

    /* check duty cycle inversion
     * function table for DutyCycle_s16:
     *  -------------------------------
     *  DutyCycle_s16 |  PWMOUT_NINV_E  |        PWMOUT_INV_E
     *  --------------+-----------------+----------------------------
     *      >= 0      |  DutyCycle_s16  |   (Pwmout_rMaxDuty - DutyCycle_s16)
     *  <      0      |  0              |    Pwmout_rMaxDuty
     */

    if ( Appar_cpcs->Pwmout_stLevel == PWMOUT_INV_E )
    {
        DutyCycle_s16 = Appar_cpcs->Pwmout_rMaxDuty - DutyCycle_s16;
    }

    // Duty cycle value is converted in 0x8000 resolution
    ratDuty_u16=Mfx_MulDiv_s16u16s16_u16(DutyCycle_s16, RBA_IOSIGIFADAPTPWMOUT_MAXDUTYCYCLE,
                                         Appar_cpcs->Pwmout_rMaxDuty);

    tiPeriod_u32=Mfx_Mul_s32s32_u32((sint32)Appar_cpcs->Pwmout_tiPeriod , (sint32)Appar_cpcs->Pwmout_rusPerUnit);



    retVal_uo=rba_IoSigPwm_SetPeriodAndDuty((rba_IoSigPwm_idSignal_tu16)ChannelNumber_u16,
                                     (rba_IoSigPwm_tiPeriod_tu32) tiPeriod_u32,(rba_IoSigPwm_ratDuty_tu16) ratDuty_u16);
    (void)retVal_uo; // Avoid unused variable warning
}

/**
 ***************************************************************************************************
 * Run time function for all Mx17-PWM Immediate functions.
 *
 * Debug range of parameters
 * Calculate period based on Requested period and Period resolution factor
 * Calculate Duty Cycle with the values of requested Duty value, Duty resolution and MDG1 MaxDuty(0x8000)
 * Write through rba_IoSigPwm Immediated function to out requested period and duty cycle Immediatly
 *
 * \param [in]  ChannelNumber_u16  Identifies the ECU input pin whose state shall be read
 * \param [in]  DutyCycle_s16 duty cycle
 * \param [in]  Appar_cpcs  Pointer to calibration data
 * \return  void
 * \retval  -
 ***************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) PwmSetOutV4Immediate(uint16 ChannelNumber_u16,
                                                       sint16 DutyCycle_s16, const Pwmout_appar_t* Appar_cpcs)
{
    rba_IoSigPwm_ratDuty_tu16 ratDuty_u16;
    rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32;
    Std_ReturnType retVal_uo;

    if(DutyCycle_s16 > Appar_cpcs->Pwmout_rMaxDuty)
    {
        DutyCycle_s16 = Appar_cpcs->Pwmout_rMaxDuty;
    }

    /* No processing of negative duty cycle in rba_IoSigPwm, therefore duty cycle value is limited to "greater 0", as
     * negative duty cycle was allowed in MEDC17 only for H-bridge control.
     * but MDG1 H-bridge control does not use PwmSetOutV4Immediate interface */

    if (DutyCycle_s16 < 0)
    {
        DutyCycle_s16 = 0;
    }

    /* check duty cycle inversion
     * function table for DutyCycle_s16:
     *  -------------------------------
     *  DutyCycle_s16 |  PWMOUT_NINV_E  |        PWMOUT_INV_E
     *  --------------+-----------------+----------------------------
     *      >= 0      |  DutyCycle_s16  |   (Pwmout_rMaxDuty - DutyCycle_s16)
     *  <      0      |  0              |    Pwmout_rMaxDuty
     */

    if ( Appar_cpcs->Pwmout_stLevel == PWMOUT_INV_E )
    {
        DutyCycle_s16 = Appar_cpcs->Pwmout_rMaxDuty - DutyCycle_s16;
    }

    // Duty cycle value is converted in 0x8000 resolution
    ratDuty_u16=Mfx_MulDiv_s16u16s16_u16(DutyCycle_s16, RBA_IOSIGIFADAPTPWMOUT_MAXDUTYCYCLE,
                                         Appar_cpcs->Pwmout_rMaxDuty);

    tiPeriod_u32=Mfx_Mul_s32s32_u32((sint32)Appar_cpcs->Pwmout_tiPeriod , (sint32)Appar_cpcs->Pwmout_rusPerUnit);
    retVal_uo=rba_IoSigPwm_SetPeriodAndDutyImmediate((rba_IoSigPwm_idSignal_tu16)ChannelNumber_u16,
                                    (rba_IoSigPwm_tiPeriod_tu32) tiPeriod_u32,(rba_IoSigPwm_ratDuty_tu16) ratDuty_u16);
    (void)retVal_uo; // Avoid unused variable warning
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
