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

//-----------------------------------------------------------------------------
//! \file Pwm_Rb.c
//! \brief Implementation of the RB PWM driver enhancements
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time.
//-----------------------------------------------------------------------------


//- Includes ------------------------------------------------------------------

#include "Pwm.h"

#include "SchM_Pwm.h"

#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

// Include private PWM header (microcontroller hardware specific PWM
// driver etc.)
#include "Pwm_Prv.h"


//- Macros --------------------------------------------------------------------


// 64 bit integer data types
typedef unsigned long long Pwm_Rb_uint64;

#define  PWM_START_SEC_CODE
#include PWM_MEMMAP_H

// ---------------------------------------
//! \brief PWM channel duty cycle setting immediate
//!
//! This function aborts the current Pwm channel output and re-starts immediately with the new duty cycle.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM channel
//! \param DutyCycle_u16 [in]: PWM duty cycle value
//!                            (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre \li PWM_Init must have been executed, otherwise this function reports
//!      an error to the DET. \n
//!      \li ARREF: PWM070 \n
//!      All time units used within the API services of the PWM module shall be
//!      of the unit ticks.
//!      \li ARREF: PWM059 \n
//!      The Pwm module shall comply with the following scaling scheme for the
//!      duty cycle:
//!                 - 0x0000 means 0%.
//!                 - 0x8000 means 100%. \n
//!      0x8000 gives the highest resolution while allowing 100% duty cycle to
//!      be represented with a 16 bit value.
//!
//! \post PWM duty cycle setting has changed for the respective channel.
//!
// ---------------------------------------
#if (PWM_CFG_SET_DUTY_CYCLE_API == STD_ON) // ARREF: AR 4.0 PWM082a, PWM082b
void Pwm_RbSetDutyCycleImmediate( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 )
{
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: AR 3.1 PWM051
        // ARREF: AR 4.0 PWM051a
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // report the error to the Development Error Tracer.
        // ARREF: AR 4.0 PWM051b
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // skip the desired functionality in order to avoid any corruptions of
        // data or hardware registers leaving the function without any actions.
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
        if ((ChannelNumber_uo >= Pwm_UsedConfig_pcst->Pwm_Cfg_NumberOfChannels_uo) ||
            (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelIsUsed_b == FALSE))
        {
            // ARREF: PWM047
            // If development error detection for the Pwm module is enabled: the
            // PWM functions shall check the parameter ChannelNumber and raise
            // development error PWM_E_PARAM_CHANNEL if the parameter
            // ChannelNumber is invalid.
            // ARREF: AR 3.1 PWM002
            // ARREF: AR 4.0 PWM002c
            // The PWM Driver module shall report the development error
            // "PWM_E_PARAM_CHANNEL (0x12)", when API service is used with an
            // invalid channel identifier.
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLEIMMEDIATE, PWM_E_PARAM_CHANNEL);
        }
        else if (DutyCycle_u16 > PWM_PRV_DUTY_CYCLE_100)
        {
            // ARREF: AR 3.1 PWM051
            // ARREF: AR 4.0 PWM051a
            // If development error detection for the Pwm module is enabled, and
            // a development error occurs, then the corresponding PWM function
            // shall report the error to the Development Error Tracer.
            // ARREF: AR 4.0 PWM051b
            // If development error detection for the Pwm module is enabled, and
            // a development error occurs, then the corresponding PWM function
            // shall skip the desired functionality in order to avoid any
            // corruptions of data or hardware registers leaving the function
            // without any actions.
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLEIMMEDIATE, PWM_E_DUTYCYCLE_RANGE);
        }
        else
        {
# endif // PWM_CFG_DEV_ERROR_DETECT

            // ARREF: PWM013
            // The function Pwm_SetDutyCycle shall set the duty cycle of the PWM
            // channel.
            // ARREF: PWM014
            // When the requested duty cycle is either 0% or 100%, the function
            // Pwm_SetDutyCycle shall set the PWM output state to either
            // PWM_HIGH or PWM_LOW, with regard to both the configured polarity
            // parameter and the requested duty cycle.
            // Thus for 0% requested Duty Cycle the output will be the inverse
            // of the configured polarity parameter, and for 100% Duty Cycle
            // the output will be equal to the configured polarity parameter.
            // ARREF: PWM016
            // The function Pwm_SetDutyCycle shall modulate the PWM output
            // signal according to parameters period, duty cycle and configured
            // polarity, when the duty cycle > 0 % and < 100%.
            // ARREF: PWM017
            // The function Pwm_SetDutyCycle shall update the duty cycle always
            // at the end of the period if supported by the implementation and
            // configured with PwmDutycycleUpdatedEndperiod.
            // ARREF: PWM018
            // The driver shall forbid the spike on the PWM output signal.

            // -----------------------------------------------------------------
            // Update duty cycle (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral#
            Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].immediate = 1;
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_SetDutyCycle_pfct
                                (
                                 ChannelNumber_uo,
                                 DutyCycle_u16
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
    }
    else
    {
        // ARREF: PWM117
        // If development error detection for the Pwm module is enabled: if any
        // function (except Pwm_Init) is called before Pwm_Init has been called,
        // the called function shall raise development error PWM_E_UNINIT.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002b
        // The PWM Driver module shall report the development error
        // "PWM_E_UNINIT (0x11)", when API service is used without module
        // initialization.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLEIMMEDIATE, PWM_E_UNINIT);
    }
# endif // PWM_CFG_DEV_ERROR_DETECT
}
#endif // PWM_CFG_SET_DUTY_CYCLE_API



// ---------------------------------------
 //! \brief PWM channel period and duty cycle setting immediate
 //!
 //! This function aborts the current Pwm channel output and re-starts immediately with the new duty cycle and period
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Period_uo [in]: Period of the PWM signal [ticks]
//! \param DutyCycle_u16 [in]: PWM duty cycle value
//!                            (0x0000 for 0% ... 0x8000 for 100%)
//!
//! \return void
//!
//! \pre \li PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!      \li ARREF: PWM070 \n
//!      All time units used within the API services of the PWM module shall be
//!      of the unit ticks.
//!      \li ARREF: PWM059 \n
//!      The Pwm module shall comply with the following scaling scheme for the
//!      duty cycle:
//!                 - 0x0000 means 0%.
//!                 - 0x8000 means 100%. \n
//!      0x8000 gives the highest resolution while allowing 100% duty cycle to
//!      be represented with a 16 bit value.
//!
//! \post PWM period and duty cycle setting changed for the respective channel.
//!
// ---------------------------------------
#if (PWM_CFG_SET_PERIOD_AND_DUTY_API == STD_ON) // ARREF: AR 4.0 PWM083a, PWM083b
void Pwm_RbSetPeriodAndDutyImmediate( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 )
{
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: AR 3.1 PWM051
        // ARREF: AR 4.0 PWM051a
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // report the error to the Development Error Tracer.
        // ARREF: AR 4.0 PWM051b
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // skip the desired functionality in order to avoid any corruptions of
        // data or hardware registers leaving the function without any actions.
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
        if ((ChannelNumber_uo >= Pwm_UsedConfig_pcst->Pwm_Cfg_NumberOfChannels_uo) ||
            (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelIsUsed_b == FALSE))
        {
            // ARREF: PWM047
            // If development error detection for the Pwm module is enabled:
            // the PWM functions shall check the parameter ChannelNumber and
            // raise development error PWM_E_PARAM_CHANNEL if the parameter
            // ChannelNumber is invalid.
            // ARREF: AR 3.1 PWM002
            // ARREF: AR 4.0 PWM002c
            // The PWM Driver module shall report the development error
            // "PWM_E_PARAM_CHANNEL (0x12)", when API service is used with an
            // invalid channel identifier.
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTYIMMEDIATE, PWM_E_PARAM_CHANNEL);
        }
        else if (DutyCycle_u16 > PWM_PRV_DUTY_CYCLE_100)
        {
            // ARREF: PWM064, PWM006a
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTYIMMEDIATE, PWM_E_DUTYCYCLE_RANGE);
        }
// disabled for now, because adapter uses PwmSetOutV4 mapped to Pwm_SetPeriodAndDuty for all signals
//        else if (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelClassValue_cen != PWM_VARIABLE_PERIOD)
//        {
            // ARREF: PWM041
            // The function Pwm_SetPeriodAndDuty shall allow changing the period
            // only for the PWM channel declared as variable period type.
            // ARREF: PWM045
            // If development error detection for the Pwm module is enabled:
            // the PWM functions shall check the channel class type and raise
            // development error PWM_E_PERIOD_UNCHANGEABLE if the PWM channel
            // is not declared as a variable period type.
            // ARREF: AR 3.1 PWM002
            // ARREF: AR 4.0 PWM002d
            // The PWM Driver module shall report the development error
            // "PWM_E_PERIOD_UNCHANGEABLE (0x13)", on usage of unauthorized PWM
            // service on PWM channel configured a fixed period.
//            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTYIMMEDIATE, PWM_E_PERIOD_UNCHANGEABLE);
//        }
        else
        {
# endif // PWM_CFG_DEV_ERROR_DETECT

            // ARREF: PWM019
            // The function Pwm_SetPeriodAndDuty shall set the period and the
            // duty cycle of a PWM channel.
            // ARREF: PWM076
            // The function Pwm_SetPeriodAndDuty shall update the period always
            // at the end of the current period if supported by the
            // implementation and configured with PwmPeriodUpdatedEndperiod.
            // ARREF: PWM020
            // When updating the PWM period and duty, the driver shall repress
            // any spikes on the PWM output signal.
            // ARREF: PWM150
            // If the period is set to zero the setting of the duty-cycle is not
            // relevant. In this case the output shall be zero (zero percent
            // duty-cycle).

            // -----------------------------------------------------------------
            // Update period and duty cycle (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].immediate = 1;
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_SetPeriodAndDuty_pfct
                                (
                                 ChannelNumber_uo,
                                 Period_uo,
                                 DutyCycle_u16
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
    }
    else
    {
        // ARREF: PWM117
        // If development error detection for the Pwm module is enabled: if any
        // function (except Pwm_Init) is called before Pwm_Init has been called,
        // the called function shall raise development error PWM_E_UNINIT.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002b
        // The PWM Driver module shall report the development error
        // "PWM_E_UNINIT (0x11)", when API service is used without module
        // initialization.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTYIMMEDIATE, PWM_E_UNINIT);
    }
# endif // PWM_CFG_DEV_ERROR_DETECT
}
#endif // PWM_CFG_SET_PERIOD_AND_DUTY_API


// ---------------------------------------
//! \brief PWM channel read back period and duty cycle setting
//!
//! This function reads back the period and duty cycle setting from active timer cell
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param DutyCycleValues_ps [out]: Pointer to value structure of the PWM signal
//!                                  tiPulse
//!                                  tiPeriod
//!
//! \return void
//!
//! \pre \li PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
// ---------------------------------------
void Pwm_RbGetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_DutyCycleType *DutyCycleValues_ps )
{
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: AR 3.1 PWM051
        // ARREF: AR 4.0 PWM051a
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // report the error to the Development Error Tracer.
        // ARREF: AR 4.0 PWM051b
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // skip the desired functionality in order to avoid any corruptions of
        // data or hardware registers leaving the function without any actions.
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
        if ((ChannelNumber_uo >= Pwm_UsedConfig_pcst->Pwm_Cfg_NumberOfChannels_uo) ||
            (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelIsUsed_b == FALSE))
        {
            // ARREF: PWM047
            // If development error detection for the Pwm module is enabled:
            // the PWM functions shall check the parameter ChannelNumber and
            // raise development error PWM_E_PARAM_CHANNEL if the parameter
            // ChannelNumber is invalid.
            // ARREF: AR 3.1 PWM002
            // ARREF: AR 4.0 PWM002c
            // The PWM Driver module shall report the development error
            // "PWM_E_PARAM_CHANNEL (0x12)", when API service is used with an
            // invalid channel identifier.
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETPERIODANDDUTY, PWM_E_PARAM_CHANNEL);
        }
        else
        {
#endif // PWM_CFG_DEV_ERROR_DETECT

            // -----------------------------------------------------------------
            // Get period and pulse time for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_GtmGetPeriodAndDuty ( ChannelNumber_uo, DutyCycleValues_ps );
            // -----------------------------------------------------------------
        }
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
    }
    else
    {
        // ARREF: PWM117
        // If development error detection for the Pwm module is enabled: if any
        // function (except Pwm_Init) is called before Pwm_Init has been called,
        // the called function shall raise development error PWM_E_UNINIT.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002b
        // The PWM Driver module shall report the development error
        // "PWM_E_UNINIT (0x11)", when API service is used without module
        // initialization.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETPERIODANDDUTY, PWM_E_UNINIT);
    }
#endif // PWM_CFG_DEV_ERROR_DETECT
}

// For IoMcuPwm layer calculate microseconds to (Gtm)clock ticks
// Pwm_Prv_GtmClockRes_cu32 is given in [ns]
uint32 Pwm_RbUsToTicks( Pwm_ChannelType ChannelNumber_uo, uint32 tiValue )
{
    uint32 Pwm_ticks_u32;
    uint32 Pwm_ClockRes_u32;

    Pwm_ClockRes_u32 = (Pwm_UsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Pwm_Prv_GtmClockRes_cu32;
    switch (Pwm_ClockRes_u32) // [ns]
    {
        case 25u: if (tiValue < 0x66666uL) // < ((uint24-1)*(2**-3)/5)
                {
                    // max ( 0x66666 * 40 ) = 0xFFFFF0
                    Pwm_ticks_u32 = tiValue * 40u;  // FXCLK0, CLK0
                }
                else
                {
                    Pwm_ticks_u32 = 0xFFFFFFuL;  // max value 24bit

                }
            break;
        case 400u: if (tiValue < 0x666666uL) // < ((uint24-1)*(2**1)/5)
                {
                    // max ( 0x666666 * 5 ) = 0x1FFFFFE
                    Pwm_ticks_u32 = (tiValue * 5u) >> 1u;  // FXCLK1, CLK2
                }
                else
                {
                    Pwm_ticks_u32 = 0xFFFFFFuL;  // max value 24bit

                }
            break;
        case 6400u:  if (tiValue < 0x6666660uL) // < ((uint24-1)*(2**5)/5)
                {
                    // max ( 0x6666660 * 5 ) = 0x1FFFFFE0
                    Pwm_ticks_u32 = (tiValue * 5u) >> 5u;  // FXCLK2
                }
                else
                {
                    Pwm_ticks_u32 = 0xFFFFFFuL;  // max value 24bit

                }
            break;
        case 102400u: if (tiValue < 0x33333333uL) // < (uint32/5)
                {
                    // ((uint24-1)*(2**9)/5) = 0x66666600
                    // max ( 0x66666600 * 5 ) = 0x1FFFFFE00 > uint32 !
                    Pwm_ticks_u32 = (tiValue * 5u) >> 9u;  // FXCLK3
                }
                else
                {
                    Pwm_ticks_u32 = 0x7FFFFFuL;  // max value for 0x33333333us

                }
            break;
        case 1638400u: if (tiValue < 0x33333333uL) // < (uint32/5)
                {
                    // ((uint24-1)*(2**13)/5) = 0x666666000 > uint32 !
                    // max ( 0x666666000 * 5 ) = 0x1FFFFFE000 > uint32 !
                    Pwm_ticks_u32 = (tiValue * 5u) >> 13u;  // FXCLK4
                }
                else
                {
                    Pwm_ticks_u32 = 0x7FFFFuL;  // max value for 0x33333333us
                }
            break;
        default: Pwm_ticks_u32 = 0xFFFFFFuL;
            break;
    }
    return (Pwm_ticks_u32);
}

// For IoMcuPwm layer calculate (Gtm)clock ticks to microseconds
// Pwm_Prv_GtmClockRes_cu32 is given in [ns]
uint32 Pwm_RbTicksToUs( Pwm_ChannelType ChannelNumber_uo, uint32 tiTicks )
{
    uint32 Pwm_ClockRes_u32;
    Pwm_Rb_uint64 mytiNanoSec_u64;

    Pwm_ClockRes_u32 = (Pwm_UsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo].Pwm_Prv_GtmClockRes_cu32;

    // Clk           CLK0    CLK2                                for ATOM
    // FixClock     FXCLK0  FXCLK1  FXCLK2  FXCLK3      FXCLK4   for TOM
    // Resolution   25ns    400ns   6400ns  102400ns    1638400ns
    // [us] = [ns]/1000, replace 1/1000 by 131/2^17(=1/1000.55)
    mytiNanoSec_u64 = (Pwm_Rb_uint64)tiTicks * Pwm_ClockRes_u32;

    // return [us] = ticks * clockres[ns]/1000, register values CMx are max 24bit
    return ((uint32)((Pwm_Rb_uint64)(mytiNanoSec_u64 * 131u ) >> 17u));
}


// ---------------------------------------
//! \brief PWM channel read back current timing and timestamp values
//!
//! This function reads back counter, compare registers, signal level and buffer values from
//! last period
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param tiSignalValues_ps [out]: Pointer to value structure of the PWM signal
//!                                  all timings are [us]
//!                                  tiCounter_u32  value of free running counter
//!                                  tiEdge_u32[0]  tn distance to last edge
//!                                  tiEdge_u32[1]  tn-1 pulse time
//!                                  tiEdge_u32[2]  tn-2 pulse time
//!                                  stLevel_u8     current signal level 0,1
//!
//! \return void
//!
//! \pre \li PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
// ---------------------------------------
void Pwm_RbGetSnapshot( Pwm_ChannelType ChannelNumber_uo, Pwm_SnapshotType* tiSignalValues_ps )
{
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: AR 3.1 PWM051
        // ARREF: AR 4.0 PWM051a
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // report the error to the Development Error Tracer.
        // ARREF: AR 4.0 PWM051b
        // If development error detection for the Pwm module is enabled, and a
        // development error occurs, then the corresponding PWM function shall
        // skip the desired functionality in order to avoid any corruptions of
        // data or hardware registers leaving the function without any actions.
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
        if ((ChannelNumber_uo >= Pwm_UsedConfig_pcst->Pwm_Cfg_NumberOfChannels_uo) ||
            (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelIsUsed_b == FALSE))
        {
            // ARREF: PWM047
            // If development error detection for the Pwm module is enabled:
            // the PWM functions shall check the parameter ChannelNumber and
            // raise development error PWM_E_PARAM_CHANNEL if the parameter
            // ChannelNumber is invalid.
            // ARREF: AR 3.1 PWM002
            // ARREF: AR 4.0 PWM002c
            // The PWM Driver module shall report the development error
            // "PWM_E_PARAM_CHANNEL (0x12)", when API service is used with an
            // invalid channel identifier.
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETSNAPSHOT, PWM_E_PARAM_CHANNEL);
        }
        else
        {
#endif // PWM_CFG_DEV_ERROR_DETECT

            // -----------------------------------------------------------------
            // Get all timings for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_GtmGetSnapshot ( ChannelNumber_uo, tiSignalValues_ps );
            // -----------------------------------------------------------------
        }
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) // ARREF: PWM064, PWM078
    }
    else
    {
        // ARREF: PWM117
        // If development error detection for the Pwm module is enabled: if any
        // function (except Pwm_Init) is called before Pwm_Init has been called,
        // the called function shall raise development error PWM_E_UNINIT.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002b
        // The PWM Driver module shall report the development error
        // "PWM_E_UNINIT (0x11)", when API service is used without module
        // initialization.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETSNAPSHOT, PWM_E_UNINIT);
    }
#endif // PWM_CFG_DEV_ERROR_DETECT
}

// ---------------------------------------
//! \brief Start shifted PWM channel at next master period event
//!
//! This function sets the duty cycle for the shifted channel, it is enabled at next master period event
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//! \param Period_uo [in]: Period value [ticks] of the master channel (necessary only if ChannelNumber_uo = shifted pwm,
//!                        will be ignored if ChannelNumber_uo = master pwm, because it is taken from master working buffer)
//! \param DutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbStartShiftedSignal( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16)
{
    Pwm_GtmStartShiftedSignal( ChannelNumber_uo, Period_uo, DutyCycle_u16);
}

// ---------------------------------------
//! \brief Stop shifted PWM channel immediately
//!
//! This function stops the output of the shifted channel, it is immediately set to passive level
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbStopShiftedSignal( Pwm_ChannelType ChannelNumber_uo )
{
    Pwm_GtmStopShiftedSignal( ChannelNumber_uo );
}

// ---------------------------------------
//! \brief Set duty cycle of both channels, master and shifted
//!
//! This function sets the duty cycle for the master channel and shifted channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetShiftedDutyCycle( Pwm_ChannelType MasterChannelNumber_uo,
                                uint16 MasterDutyCycle_u16,
                                uint16 ShiftDutyCycle_u16 )
{
    Pwm_GtmSetShiftedDutyCycle( MasterChannelNumber_uo, MasterDutyCycle_u16, ShiftDutyCycle_u16 );
}

// ---------------------------------------
//! \brief Set period and duty cycle of both channels, master and shifted
//!
//! This function sets the period and duty cycle for the master channel and shifted channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param Period_uo [in]: period [ticks] of master and shift channel
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetShiftedPeriodAndDuty( Pwm_ChannelType MasterChannelNumber_uo,
                                    Pwm_PeriodType Period_uo,
                                    uint16 MasterDutyCycle_u16,
                                    uint16 ShiftDutyCycle_u16 )
{
    Pwm_GtmSetShiftedPeriodAndDuty( MasterChannelNumber_uo, Period_uo, MasterDutyCycle_u16, ShiftDutyCycle_u16 );
}

// ---------------------------------------
//! \brief Set duty cycle of both channels, master and shifted immediately
//!
//! Aborts current output of the master channel and restarts with new duty cycles for master and shifted PWM channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetShiftedDutyCycleImmediate( Pwm_ChannelType MasterChannelNumber_uo,
                                         uint16 MasterDutyCycle_u16,
                                         uint16 ShiftDutyCycle_u16 )
{
    Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo].immediate = 1;
    Pwm_GtmSetShiftedDutyCycle( MasterChannelNumber_uo, MasterDutyCycle_u16, ShiftDutyCycle_u16 );
}

// ---------------------------------------
//! \brief Set period and duty cycle of both channels, master and shifted immediately
//!
//! Aborts current output of the master channel and restarts with new duty cycles for master and shifted PWM channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param MasterChannelNumber_uo [in]: Numeric identifier of the PWM master
//! \param Period_uo [in]: period [ticks] of master and shift channel
//! \param MasterDutyCycle_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ShiftDutyCycle_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetShiftedPeriodAndDutyImmediate( Pwm_ChannelType MasterChannelNumber_uo,
                                             Pwm_PeriodType Period_uo,
                                             uint16 MasterDutyCycle_u16,
                                             uint16 ShiftDutyCycle_u16 )
{
    Pwm_PBcfg_ChannelBuffer_ast[MasterChannelNumber_uo].immediate = 1;
    Pwm_GtmSetShiftedPeriodAndDuty( MasterChannelNumber_uo, Period_uo, MasterDutyCycle_u16, ShiftDutyCycle_u16 );
}


// ---------------------------------------
//! \brief Set duty cycle of given channel array
//!
//! This function sets the period and duty cycle for the shifted channels, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param ChannelNumber_pcauo [in]: Numeric identifier array of the PWM slaves
//! \param DutyCycle_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as ChannelNumber_pcauo
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetGroupDutyCycle( const Pwm_ChannelType* ChannelNumber_pcauo,
                                       const uint16* DutyCycle_pcau16 )
{
    Pwm_PeriodType Period_uo;
    Period_uo = Pwm_PBcfg_ChannelBuffer_ast[Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_pcauo[0]].master_id].period;
    Pwm_GtmSetGroupPeriodAndDuty( ChannelNumber_pcauo, Period_uo, DutyCycle_pcau16 );
}

// ---------------------------------------
//! \brief Set period and duty cycle of given channel array
//!
//! This function sets the period and duty cycle for the shifted channels, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param ChannelNumber_pcauo [in]: Numeric identifier array of the PWM slaves
//! \param Period_uo [in]: period [ticks] of (master and) shift channel
//! \param DutyCycle_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as ChannelNumber_pcauo
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetGroupPeriodAndDuty( const Pwm_ChannelType* ChannelNumber_pcauo,
                                          Pwm_PeriodType Period_uo,
                                           const uint16* DutyCycle_pcau16 )
{
    Pwm_GtmSetGroupPeriodAndDuty( ChannelNumber_pcauo, Period_uo, DutyCycle_pcau16 );
}

// ---------------------------------------
//! \brief Set duty cycle of given channel array immediately
//!
//! Aborts current output of the shifted channels and restarts with new duty cycles, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param ChannelNumber_pcauo [in]: Numeric identifier array of the PWM slaves
//! \param DutyCycle_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as ChannelNumber_pcauo
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetGroupDutyCycleImmediate( const Pwm_ChannelType* ChannelNumber_pcauo,
                                                const uint16* DutyCycle_pcau16 )
{
    Pwm_PeriodType Period_uo;
    Period_uo =
    Pwm_PBcfg_ChannelBuffer_ast[Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_pcauo[0]].master_id].period;
    Pwm_PBcfg_ChannelBuffer_ast[Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_pcauo[0]].master_id].immediate = 1;
    Pwm_GtmSetGroupPeriodAndDuty( ChannelNumber_pcauo, Period_uo, DutyCycle_pcau16 );
}

// ---------------------------------------
//! \brief Set period and duty cycle of given channel array immediately
//!
//! Aborts current output of the shifted channels and restarts with new period and duty cycles, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param ChannelNumber_pcauo [in]: Numeric identifier array of the PWM slaves
//! \param Period_uo [in]: period [ticks] of (master and) shift channel
//! \param DutyCycle_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as ChannelNumber_pcauo
//!
//! \return void
//!
// ---------------------------------------
void Pwm_RbSetGroupPeriodAndDutyImmediate( const Pwm_ChannelType* ChannelNumber_pcauo,
                                                   Pwm_PeriodType Period_uo,
                                                    const uint16* DutyCycle_pcau16 )
{
    Pwm_PBcfg_ChannelBuffer_ast[Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_pcauo[0]].master_id].immediate = 1;
    Pwm_GtmSetGroupPeriodAndDuty( ChannelNumber_pcauo, Period_uo, DutyCycle_pcau16 );
}




#define  PWM_STOP_SEC_CODE
#include PWM_MEMMAP_H

//-------------------- End of Code -------------------------------------------

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
