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
//! \file Pwm.c
//! \brief Implementation of the AUTOSAR PWM driver
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time.
//-----------------------------------------------------------------------------


//- Includes ------------------------------------------------------------------

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075e
#include "Pwm.h"

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075e
#include "SchM_Pwm.h"

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075e
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

// Include private PWM header (microcontroller hardware specific PWM
// driver etc.)
#include "Pwm_Prv.h"


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define PWM_VENDOR_ID_C                     (6)   //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define PWM_AR_RELEASE_MAJOR_VERSION_C      (4)   //!< AUTOSAR major version
#define PWM_AR_RELEASE_MINOR_VERSION_C      (0)   //!< AUTOSAR minor version
#define PWM_AR_RELEASE_REVISION_VERSION_C   (2)   //!< AUTOSAR revision version
//@}

//! @name Software version
//@{
#define PWM_SW_MAJOR_VERSION_C              (3)   //!< Software major version
#define PWM_SW_MINOR_VERSION_C              (0)   //!< Software minor version
#define PWM_SW_PATCH_VERSION_C              (0)   //!< Software patch version
//@}


//- File checks ---------------------------------------------------------------

// Module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: PWM029

#if (PWM_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and PWM header file
# if ((!defined(PWM_AR_RELEASE_MAJOR_VERSION)) || \
     (PWM_AR_RELEASE_MAJOR_VERSION_C != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (!defined(PWM_AR_RELEASE_MINOR_VERSION)) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C != PWM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR version numbers of Pwm.h undefined or numbers of Pwm.c and Pwm.h are different."
# endif

    // -------------------------------------------------------------------------
    // Optional include of Dem.h if production errors are issued
    // -------------------------------------------------------------------------

    // Check this file and DET header file
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON)
#  if ((!defined(DET_AR_RELEASE_MAJOR_VERSION)) || \
     (PWM_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
     (!defined(DET_AR_RELEASE_MINOR_VERSION)) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR version numbers of Det.h undefined or numbers of Pwm.c and Det.h are different."
#  endif
# endif

    // Check this file and Schedule Manager PWM header
#endif /* PWM_CFG_CHECK_AUTOSAR_VERSION */


//- Typedefs ------------------------------------------------------------------



//- Variables -----------------------------------------------------------------

#define  PWM_START_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H

// ---------------------------------------
//! \brief Pointer to PWM configuration structure
//!
//! \var Pwm_UsedConfig_pcst
//!
//! This pointer is used to point to the PWM configuration that is actually
//! used.
// ---------------------------------------
const Pwm_ConfigType* Pwm_UsedConfig_pcst = NULL_PTR;

#define  PWM_STOP_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H


//- Functions -----------------------------------------------------------------

#define  PWM_START_SEC_CODE
#include PWM_MEMMAP_H

// ---------------------------------------
//! \brief PWM driver initialization
//!
//! This function initializes all internal variables and the PWM structure of
//! the microcontroller according to the parameters specified in ConfigPtr_pcst.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param ConfigPtr_pcst [in]: Pointer to PWM driver configuration set
//!
//! \return void
//!
//! \pre \li ARREF: PWM093 \n
//!      The users of the Pwm module shall not call the function Pwm_Init during
//!      a running operation. \n
//!      \li ARREF: PWM116 \n
//!      The Pwm module's environment shall not call any function of the Pwm
//!      module before having called Pwm_Init. \n
//!      \li ARREF: PWM121 \n
//!      A re-initialization of the Pwm driver by executing the Pwm_Init()
//!      function requires a de-initialization before by executing a
//!      Pwm_DeInit().
//!
//! \post PWM driver settings are initialized (ARREF: PWM007, PWM062). All
//!       notifications are disabled (ARREF: PWM052).
//!
//! ARREF: PWM095, PWM007, PWM062, PWM052, PWM046, PWM051, PWM064, PWM117 \n
//         PWM118, PWM121 \n
//! ARREF: AR 3.1 PWM009, PWM120 \n
//! ARREF: AR 4.0 PWM009a, PWM009b, PWM009c, PWM120a, PWM120b
// ---------------------------------------
void Pwm_Init( const Pwm_ConfigType* ConfigPtr_pcst )
{
#if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: PWM118
        // If development error detection is enabled, calling the routine
        // Pwm_Init while the PWM driver and hardware are already initialized
        // will cause a development error PWM_E_ALREADY_INITIALIZED. The desired
        // functionality shall be left without any action.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002e
        // The PWM Driver module shall report the development error
        // "PWM_E_ALREADY_INITIALIZED(0x14)", when API Pwm_Init service is
        // called while the PWM driver has already been initialized.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_INIT, PWM_E_ALREADY_INITIALIZED);
    }
# if (PWM_CFG_PRECOMPILE_SUPPORT == STD_OFF)
    else if (ConfigPtr_pcst == NULL_PTR)
    {
        // ARREF: PWM046
        // If development error detection is enabled for the Pwm module,
        // the function Pwm_Init shall raise development error
        // PWM_E_PARAM_CONFIG if ConfigPtr is a null pointer.
        // ARREF: AR 3.1 PWM002
        // ARREF: AR 4.0 PWM002a
        // The PWM Driver module shall report the development error
        // "PWM_E_PARAM_CONFIG (0x10)", when API Pwm_Init service is called
        // with wrong parameter.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_INIT, PWM_E_PARAM_CONFIG);
    }
    else
    {
# endif /* PWM_CFG_PRECOMPILE_SUPPORT */
#endif /* PWM_CFG_DEV_ERROR_DETECT */

#if (PWM_CFG_PRECOMPILE_SUPPORT == STD_ON)
        if (ConfigPtr_pcst == NULL_PTR)
        {
            // ARREF: AR 3.1 PWM120
            // ARREF: AR 4.0 PWM120a
            // For pre-compile and link time configuration variants, a NULL
            // pointer shall be passed to the initialization routine.
            // ARREF: AR 4.0 PWM120b
            // In this case the check for this NULL pointer has to be omitted.
            // See PWM046 above.
            //
            // Configure PWM pre-compile time parameters:
            // ARREF: PWM007
            // The function Pwm_Init shall initialize all internals variables
            // and the used PWM structure of the microcontroller according to
            // the parameters specified in ConfigPtr.
            Pwm_UsedConfig_pcst = &Pwm_Cfg_ConfigInit_cst;
        }
        else
#endif /* PWM_CFG_PRECOMPILE_SUPPORT */
        {
            // ARREF: PWM007
            // The function Pwm_Init shall initialize all internals variables
            // and the used PWM structure of the microcontroller according to
            // the parameters specified in ConfigPtr.
            Pwm_UsedConfig_pcst = ConfigPtr_pcst;
        }

        // ---------------------------------------------------------------------
        // Additonal initialization (uC-specific etc.) for the used timer
        // hardware utilizing the actual configuration Pwm_UsedConfig_pcst
        PWM_CFG_HW_TIMER_INIT(Pwm_UsedConfig_pcst);
        // ---------------------------------------------------------------------

#if (PWM_CFG_PRECOMPILE_SUPPORT == STD_OFF)
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON)
	}
# endif /* PWM_CFG_DEV_ERROR_DETECT */
#endif /* PWM_CFG_PRECOMPILE_SUPPORT */
}


// ---------------------------------------
//! \brief PWM driver de-initialization
//!
//! This function de-initializes the PWM driver. It sets the PWM output signals
//! to idle state and disables the PWM interrupts and PWM signal edge
//! notifications.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \return void
//!
//! \pre PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
//! \post PWM driver settings are de-initialized (ARREF: PWM010, PWM011,
//!       PWM012).
//!
//! ARREF: PWM096, PWM010, PWM011, PWM012, PWM064, PWM117, PWM078 \n
//! ARREF: AR 3.1 PWM051, PWM080 \n
//! ARREF: AR 4.0 PWM080a, PWM080b, PWM051a, PWM051b
// ---------------------------------------
#if (PWM_CFG_DE_INIT_API == STD_ON) /* ARREF: AR 4.0 PWM080a, PWM080b */
void Pwm_DeInit( void )
{
    if (Pwm_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: AR 4.0 PWM010
        // The function Pwm_DeInit shall de-initialize the PWM module.
        // ARREF: AR 4.0 PWM011
        // The function Pwm_DeInit shall set the state of the PWM output signals
        // to the idle state.
        // ARREF: AR 4.0 PWM012
        // The function Pwm_DeInit shall disable PWM interrupts and PWM signal
        // edge notifications.

        // ---------------------------------------------------------------------
        // Additonal de-initialization (uC-specific etc.) for the used timer
        // hardware
        PWM_CFG_HW_TIMER_DEINIT();
        // ---------------------------------------------------------------------

        Pwm_UsedConfig_pcst = NULL_PTR;
    }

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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_DEINIT, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_DE_INIT_API */


// ---------------------------------------
//! \brief PWM channel duty cycle setting
//!
//! This function sets the duty cycle of a PWM channel.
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
//! ARREF: PWM097, PWM013, PWM014, PWM016, PWM017, PWM047, PWM058, PWM059,
//!        PWM064, PWM070, PWM088, PWM117, PWM119, PWM018, PWM078 \n
//! ARREF: AR 3.1 PWM002, PWM051, PWM082, PWM086 \n
//! ARREF: AR 4.0 PWM002c, PWM082a, PWM082b, PWM086b, PWM051a, PWM051b
// ---------------------------------------
#if (PWM_CFG_SET_DUTY_CYCLE_API == STD_ON) /* ARREF: AR 4.0 PWM082a, PWM082b */
void Pwm_SetDutyCycle( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLE, PWM_E_PARAM_CHANNEL);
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLE, PWM_E_DUTYCYCLE_RANGE);
        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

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
            //   configured HW timer peripheral
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_SetDutyCycle_pfct
                                (
                                 ChannelNumber_uo,
                                 DutyCycle_u16
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETDUTYCYCLE, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_SET_DUTY_CYCLE_API */


// ---------------------------------------
//! \brief PWM channel period and duty cycle setting
//!
//! This function sets the period and the duty cycle of a PWM channel.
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
//! ARREF: PWM098, PWM019, PWM076, PWM020, PWM041, PWM045, PWM047, PWM058,
//!        PWM059, PWM064, PWM070, PWM088, PWM117, PWM078 \n
//! ARREF: AR 3.1 PWM083, PWM051, PWM086 \n
//! ARREF: AR 4.0 PWM083a, PWM083b, PWM150, PWM086a, PWM051a, PWM051b
// ---------------------------------------
#if (PWM_CFG_SET_PERIOD_AND_DUTY_API == STD_ON) /* ARREF: AR 4.0 PWM083a, PWM083b */
void Pwm_SetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTY, PWM_E_PARAM_CHANNEL);
        }
        else if (DutyCycle_u16 > PWM_PRV_DUTY_CYCLE_100)
        {
            // ARREF: PWM064, PWM006a
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTY, PWM_E_DUTYCYCLE_RANGE);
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
//            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTY, PWM_E_PERIOD_UNCHANGEABLE);
//        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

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
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_SetPeriodAndDuty_pfct
                                (
                                 ChannelNumber_uo,
                                 Period_uo,
                                 DutyCycle_u16
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETPERIODANDDUTY, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_SET_PERIOD_AND_DUTY_API */


// ---------------------------------------
//! \brief PWM output idle state setting
//!
//! This function sets the PWM output to the configured idle state.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return void
//!
//! \pre PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
//! \post \li PWM output is set to idle state. \n
//!       \li ARREF: PWM086a \n
//!       After the call of the function Pwm_SetOutputToIdle, variable period
//!       type channels shall be reactivated using the Api
//!       Pwm_SetPeriodAndDuty( ) to activate the PWM channel with the new
//!       passed period. \n
//!       \li ARREF: PWM086b \n
//!       After the call of the function Pwm_SetOutputToIdle, channels shall be
//!       reactivated using the Api Pwm_SetDutyCycle( ) to activate the PWM
//!       channel with the old period. \n
//!       \li ARREF: PWM119 \n
//!       After the call of the function Pwm_SetOutputToIdle, fixed period type
//!       channels shall be reactivated using only the API Pwm_SetDutyCycle()
//!       to activate the PWM channel with the old period.
//!
//! ARREF: PWM099, PWM021, PWM047, PWM064, PWM084, PWM088, PWM117, PWM119,
//!        PWM078 \n
//! ARREF: AR 3.1 PWM051, PWM086 \n
//! ARREF: AR 4.0 PWM084a, PWM084b, PWM086a, PWM086b, PWM051a, PWM051b
// ---------------------------------------
#if (PWM_CFG_SET_OUTPUT_TO_IDLE_API == STD_ON) /* ARREF: AR 4.0 PWM084a, PWM084b */
void Pwm_SetOutputToIdle( Pwm_ChannelType ChannelNumber_uo )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON)  /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETOUTPUTTOIDLE, PWM_E_PARAM_CHANNEL);
        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

            // ARREF: PWM021
            // The function Pwm_SetOutputToIdle shall set immediately the PWM
            // output to the configured Idle state.

            // -----------------------------------------------------------------
            // Set output to idle (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast.
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_SetOutputToIdle_pfct
                                (
                                 ChannelNumber_uo
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_SETOUTPUTTOIDLE, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_SET_OUTPUT_TO_IDLE_API */


// ---------------------------------------
//! \brief PWM internal output signal state reading
//!
//! This function reads the internal state of the PWM output signal.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return Pwm_OutputStateType
//!         \li PWM_HIGH The PWM output state is high.
//!         \li PWM_LOW  The PWM output state is low.
//!
//! \pre PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
//! \post PWM output signal state is provided to the caller.
//!
//! ARREF: PWM100, PWM022, PWM047, PWM051, PWM064, PWM088, PWM117, PWM078 \n
//! ARREF: AR 3.1 PWM085, PWM051 \n
//! ARREF: AR 4.0 PWM085a, PWM085b, PWM051a, PWM051b, PWM051c
// ---------------------------------------
#if (PWM_CFG_GET_OUTPUT_STATE_API == STD_ON) /* ARREF: AR 4.0 PWM085a, PWM085b */
Pwm_OutputStateType Pwm_GetOutputState( Pwm_ChannelType ChannelNumber_uo )
{
    // ARREF: AR 3.1 PWM051
    // ARREF: AR 4.0 PWM051c
    // If development error detection for the Pwm module is enabled, and a
    // development error occurs, then the corresponding PWM function shall
    // return PWM_LOW for the function Pwm_GetOutputState.
    Pwm_OutputStateType RtnOutputState_en = PWM_LOW;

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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETOUTPUTSTATE, PWM_E_PARAM_CHANNEL);
        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

            // ARREF: PWM022
            // The function Pwm_GetOutputState shall read the internal state of
            // the PWM output signal and return it as defined in the diagram
            // below PWM022.

            // -----------------------------------------------------------------
            // Get output signal state (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast.
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            RtnOutputState_en =
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_GetOutputState_pfct
                                (
                                 ChannelNumber_uo
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETOUTPUTSTATE, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
      return (RtnOutputState_en);
}
#endif /* PWM_CFG_GET_OUTPUT_STATE_API */


// ---------------------------------------
//! \brief PWM signal edge notification disable
//!
//! This function disables the PWM signal edge notification.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//!
//! \return void
//!
//! \pre PWM_Init must have been executed, otherwise this function reports an
//!      error to the DET.
//!
//! \post No PWM signal edge notification is provided.
//!
//! ARREF: PWM101, PWM023, PWM047, PWM064, PWM088, PWM117, PWM078 \n
//! ARREF: AR 3.1 PWM112, PWM051 \n
//! ARREF: AR 4.0 PWM112a, PWM112b, PWM051a, PWM051b
// ---------------------------------------
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON) /* ARREF: AR 4.0 PWM112a, PWM112b */
void Pwm_DisableNotification( Pwm_ChannelType ChannelNumber_uo )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_DISABLENOTIFICATION, PWM_E_PARAM_CHANNEL);
        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

            // ARREF: PWM023
            // The function Pwm_DisableNotification shall disable the PWM signal
            // edge notification.

            // -----------------------------------------------------------------
            // Disable notification (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast.
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_DisableNotification_pfct
                                (
                                 ChannelNumber_uo
                                );
            // -----------------------------------------------------------------
        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_DISABLENOTIFICATION, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_NOTIFICATION_SUPPORTED */


// ---------------------------------------
//! \brief PWM signal edge notification enable
//!
//! This function enables the PWM signal edge notification according to the
//! provided notification parameter.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different channel numbers
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the PWM
//! \param Notification_en [in]: Type of notification
//!                              \li PWM_RISING_EDGE
//!                              \li PWM_FALLING_EDGE
//!                              \li PWM_BOTH_EDGES
//!
//! \return void
//!
//! \pre PWM_Init must have been executed, otherwise this function reports an
//!     error to the DET.
//!
//! \post PWM signal edge notification is provided.
//!
//! ARREF: PWM102, PWM024, PWM047,  PWM064, PWM081, PWM088, PWM117, PWM078 \n
//! ARREF: AR 3.1 PWM051, PWM113, \n
//! ARREF: AR 4.0 PWM051a, PWM051b, PWM113a, PWM113b
// ---------------------------------------
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON) /* ARREF: AR 4.0 PWM113a, PWM113b */
void Pwm_EnableNotification( Pwm_ChannelType ChannelNumber_uo, Pwm_EdgeNotificationType Notification_en )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
            (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_ENABLENOTIFICATION, PWM_E_PARAM_CHANNEL);
        }
        else if (Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_ChannelNotification_cpfct == NULL_PTR)
        {
          // If the configured notification for this channel equals NULL_PTR even
          // though Pwm_EnableNotification is called, an error will be reported.
          // ARREF: PWM051, AR 4.0 PWM051a, PWM051b, PWM051c
          (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_ENABLENOTIFICATION, PWM_E_PARAM_NOTIFICATION_NULL_PTR);
        }
        else
        {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

            // ARREF: PWM024
            // The function Pwm_EnableNotification shall enable the PWM signal
            // edge notification according to notification parameter.
            // ARREF: PWM081
            // The function Pwm_EnableNotification shall cancel pending
            // interrupts.

            // -----------------------------------------------------------------
            // Enable notification (uC-specific etc.) for channel
            // ChannelNumber_uo:
            // - Find the function of the HW timer peripheral configured for
            //   channel ChannelNumber_uo using function pointer within
            //   Pwm_Prv_HwTimer_cast.
            // - Map channel ChannelNumber_uo to the channel index of the
            //   configured HW timer peripheral
            Pwm_Prv_HwTimer_cast[Pwm_UsedConfig_pcst->Pwm_Cfg_Channels_cpcst[ChannelNumber_uo].Pwm_Cfg_HwTimerPeripheralOfChannel_en].Pwm_EnableNotification_pfct
                                (
                                 ChannelNumber_uo,
                                 Notification_en
                                );
            // -----------------------------------------------------------------

        }
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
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
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_ENABLENOTIFICATION, PWM_E_UNINIT);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_NOTIFICATION_SUPPORTED */


// ---------------------------------------
//! \brief PWM module version information
//!
//! This function returns the version information of the PWM module.
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Non-reentrant
//!
//! \param VersionInfo_pst [out]: Pointer to where to store the version
//!                               information of this module.
//!
//! \return void
//!
//! \pre None
//!
//! \post PWM module version information is provided to the caller.
//!
//! ARREF: PWM103, PWM068, PWM054, PWM114, PWM078 \n
//! ARREF: AR 3.1 PWM069, PWM051 \n
//! ARREF: AR 4.0 PWM069a, PWM069b, PWM051a, PWM051b, PWM151
// ---------------------------------------
#if (PWM_CFG_VERSION_INFO_API == STD_ON) /* ARREF: AR 4.0 PWM069a, PWM069b */
void Pwm_GetVersionInfo( Std_VersionInfoType* VersionInfo_pst )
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
# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
    if (VersionInfo_pst != NULL_PTR)
    {
# endif /* PWM_CFG_DEV_ERROR_DETECT */

        // ARREF: PWM068
        // The function Pwm_GetVersionInfo shall return the version information
        // of this module. The version information includes:
        // - Module Id
        // - Vendor Id
        // - Vendor specific version numbers (BSW00407).
        VersionInfo_pst->vendorID = PWM_VENDOR_ID;
        VersionInfo_pst->moduleID = PWM_MODULE_ID;
        VersionInfo_pst->sw_major_version = PWM_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = PWM_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = PWM_SW_PATCH_VERSION;

        // Note that instanceID is no longer provided as part of
        // Std_VersionInfoType in AR 4.0.

# if (PWM_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: PWM064, PWM078 */
    }
    else
    {
        // ARREF: PWM151
        // The PWM Driver module shall report the development error
        // "PWM_E_PARAM_POINTER (0x15)", when API Pwm_GetVersionInfo service is
        // called with a NULL parameter.
        (void)Det_ReportError(PWM_MODULE_ID, PWM_CFG_INDEX, PWM_PRV_APIID_GETVERSIONINFO, PWM_E_PARAM_POINTER);
    }
# endif /* PWM_CFG_DEV_ERROR_DETECT */
}
#endif /* PWM_CFG_VERSION_INFO_API */



#define  PWM_STOP_SEC_CODE
#include PWM_MEMMAP_H


//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
