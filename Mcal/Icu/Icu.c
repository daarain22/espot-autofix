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



//- Includes ------------------------------------------------------------------

// ARREF: ICU219
#include "Icu.h"
// ARREF: AR4.0 ICU251
#include "SchM_Icu.h"

// ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273
#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
// ARREF: AR4.0 ICU243, ICU251
#include "Det.h"
#endif

// Include private PWM header (microcontroller hardware specific PWM
// driver etc.)
#include "Icu_Prv.h"


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define ICU_VENDOR_ID_C                     (6)   //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION_C      (4)   //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION_C      (0)   //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION_C   (2)   //!< AUTOSAR revision version
//@}

//! @name Software version
//@{
#define ICU_SW_MAJOR_VERSION_C              (3)   //!< Software major version
#define ICU_SW_MINOR_VERSION_C              (0)   //!< Software minor version
#define ICU_SW_PATCH_VERSION_C              (0)   //!< Software patch version
//@}


//- File checks ---------------------------------------------------------------

// Module checks to avoid integraton of incompatible files

#if (ICU_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and PWM header file
# if ((!defined(ICU_AR_RELEASE_MAJOR_VERSION)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION_C != ICU_AR_RELEASE_MAJOR_VERSION) || \
         (!defined(ICU_AR_RELEASE_MINOR_VERSION)) || \
         (ICU_AR_RELEASE_MINOR_VERSION_C != ICU_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR version numbers of Icu.h undefined or numbers of Icu.c and Icu.h are different."
# endif

    // -------------------------------------------------------------------------
    // Optional include of Dem.h if production errors are issued
    // -------------------------------------------------------------------------

    // Check this file and DET header file
# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
#  if ((!defined(DET_AR_RELEASE_MAJOR_VERSION)) || \
             (ICU_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
             (!defined(DET_AR_RELEASE_MINOR_VERSION)) || \
             (ICU_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR version numbers of Det.h undefined or numbers of Icu.c and Det.h are different."
#  endif
# endif

#endif /* ICU_CFG_CHECK_AUTOSAR_VERSION */



/* Bit Positions in Icu_GlbIndexStatus */
/*Position 0
  Used to provide information on channel status when Icu_GetInputState()
  called
*/

///static volatile   uint32 Icu_GlbIndexStatus[ICU_MAX_CHANNELS];
/* To store the information on Mode of ICU */
///static Icu_ModeType Icu_GlobMode;
/* Init Status Variable. It has to be initialized to "0" after every reset as 0
represents the initialized state */
///static uint8 Icu_InitStatus;

#if ((ICU_CFG_GET_TIME_ELAPSED_API == STD_ON) || \
     (ICU_CFG_GET_DUTY_CYCLE_VALUES_API == STD_ON))
 /*
This structure has all the Signal measurement data.
*/
//static volatile Icu_SigMeasurementParasType
//             Icu_MeasurementParas[ICU_MAX_SIGNAL_MEASURE_CHANNELS];
#endif
#if (ICU_CFG_TIMESTAMP_API == STD_ON)
/*
This structure has the Time capturing measurement data.
*/
//static volatile Icu_TimeCaptureParasType
//          Icu_TimeStampParas[ICU_MAX_TIMESTAMP_CHANNELS];
#endif

#if (ICU_CFG_EDGE_COUNT_API == STD_ON)
/*
This variable has the count of edges occurred.
*/
//static volatile Icu_EdgeNumberType
//       Icu_EdgeCountParas[ICU_MAX_EDGE_COUNT_CHANNELS];
//uint32 Icu_EdgeCountValuePtr[ICU_MAX_EDGE_COUNT_CHANNELS];
#endif

#define  ICU_START_SEC_DEFAULT_PBS_CLEARED_32
#include ICU_MEMMAP_H
// ---------------------------------------
//! \brief Pointer to ICU configuration structure
//!
//! \var Icu_UsedConfig_pcst
//!
//! This pointer is used to point to the ICU configuration that is actually
//! used.
// ---------------------------------------
const Icu_ConfigType* Icu_UsedConfig_pcst;
#define  ICU_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include ICU_MEMMAP_H


#define  ICU_START_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H
//! \brief Current mode (ICU_MODE_NORMAL or ICU_MODE_SLEEP)
Icu_ModeType Icu_CurrentMode_en; // no static for ITF perl access
#define  ICU_STOP_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H

//- Functions -----------------------------------------------------------------

#define  ICU_START_SEC_CODE
#include ICU_MEMMAP_H

// ---------------------------------------
//! \brief ICU driver initialization
//!
//! This function initializes all internal variables and the ICU structure of the
//! microcontroller according to the parameters specified in ConfigPtr.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \param ConfigPtr [in]: Pointer to selected ICU driver configuration structure
//!
//! \return void
//!
//! \pre The Icu module environment shall not call Icu_Init during a running
//!      operation (e. g. timestamp measurement or edge counting).
//!
//! \post ICU driver settings are initialized.
//!
//! See Icu_GtmInitChannel for low level driver specific notes!
//!
//! ARREF: ICU192, ICU051, ICU052, ICU53, ICU128, ICU129, ICU061, ICU121, ICU040,
//!        ICU060, ICU054, ICU054, ICU023, ICU220, ICU138, ICU148
//! ARREF: AR3.1 ICU151
//! ARREF: AR4.0 ICU297, ICU298
// ---------------------------------------
void Icu_Init( const Icu_ConfigType* ConfigPtr_pcst )
{
    // ARREEF: AR4.0 ICU297
    // The function Icu_Init shall be non re-entrant.
    // ARREEF: AR4.0 ICU298
    // The function Icu_Init initializes the driver.

    // ARREF: AR3.1 ICU151
    // The Icu module environment shall not call Icu_Init during a running
    // operation (e. g. timestamp measurement or edge counting).

    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    ////const Icu_Prv_ChannelConfig_tst* TempChannelConfig_pcst;

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst != NULL_PTR)
    {
        // ARREF: ICU220
        // If development error detection for the ICU module is enabled and the
        // function Icu_Init is called when the ICU driver and hardware are already initialized,
        // the function Icu_Init shall raise development error ICU_E_ALREADY_INITIALIZED
        // and return without any action.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_INIT, ICU_E_ALREADY_INITIALIZED);
    }
    else
    {
# if (ICU_CFG_PRECOMPILE_SUPPORT == STD_OFF)
        if (ConfigPtr_pcst == NULL_PTR)
        {
            // ARREF: ICU023
            // If development error detection for the Icu module is enabled: The function
            // Icu_Init shall check the parameter ConfigPtr_pcst for not being NULL and shall raise the
            // development error code ICU_E_PARAM_CONFIG if the check fails.
            (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_INIT, ICU_E_PARAM_CONFIG);
        }
        else
        {
# endif /* ICU_CFG_PRECOMPILE_SUPPORT */
#endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREEF: ICU138
        // The initialization function of this module shall always have a pointer as a parameter,
        // even though for Variant PC no configuration set shall be given. Instead a NULL pointer
        // shall be passed to the initialization function.
        // ARREEF: ICU148
        // If not applicable, a NULL pointer shall be passed to the initialization routine. In this
        // case the check for this NULL pointer (ICU023) has to be omitted.
#if(ICU_CFG_PRECOMPILE_SUPPORT == STD_ON)
            if (ConfigPtr_pcst == NULL_PTR)
            {
                // Precompile configuration is used
                Icu_UsedConfig_pcst = &Icu_Cfg_ChannelConfigInit_cast;
            }
            else
#endif /* ICU_CFG_PRECOMPILE_SUPPORT */
            {
                // ARREF: ICU006
                // The function Icu_Init shall initialize all relevant registers of the configured
                // hardware with the values of the structure referenced by the parameter ConfigPtr_pcst.

                // Post-build configuration is used
                Icu_UsedConfig_pcst = ConfigPtr_pcst;
            }

            // The following rules regarding initialization of controller registers shall apply to this
            // driver implementation:
            // ARREF: ICU051: If the hardware allows for only one usage of the register, the driver
            // module implementing that functionality is responsible for initializing the register.
            // ARREF: ICU052: If the register can affect several hardware modules and if it is an I/O
            // register it shall be initialized by the PORT driver.
            // ARREF: ICU053: If the register can affect several hardware modules and if it is not an I/O
            // register it shall be initialized by the MCU driver.
            // ARREF: ICU128: One-time writable registers that require initialization directly after reset
            // shall be initialized by the start-up code.
            // ARREF: ICU129: All other registers shall be initialized by the startup code.

            // ARREF: ICU061
            // The function Icu_Init shall disable all notifications.
            // ARREF: ICU121
            // The function Icu_Init shall disable the wakeup-capability of all channels.
            // ARREF: ICU040
            // The function Icu_Init shall set all used ICU channels to status ICU_IDLE.

            // ARREF: ICU054
            // The function Icu_Init shall only set the resources that are configured in the
            // configuration file (including clearing of pending interrupt flags).

            // ---------------------------------------------------------------------
            // Additonal initialization (uC-specific etc.) for the used timer
            // hardware utilizing the actual configuration Icu_UsedConfig_pcst
            ICU_CFG_HW_TIMER_INIT(Icu_UsedConfig_pcst);

                // ARREF: ICU060
            // The function Icu_Init shall set the module mode to ICU_MODE_NORMAL.
            Icu_CurrentMode_en = ICU_MODE_NORMAL;

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
# if (ICU_CFG_PRECOMPILE_SUPPORT == STD_OFF)
        }
# endif /* ICU_CFG_PRECOMPILE_SUPPORT */
    }
#endif /* ICU_CFG_DEV_ERROR_DETECT */
}


// ---------------------------------------
//! \brief ICU driver de-initialization
//!
//! This function de-initializes the GPT driver by setting the affected
//! peripherals to their power on reset state.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \return void
//!
//! \pre The Icu module environment shall not call Icu_DeInit during a running
//!      operation (e. g. timestamp measurement or edge counting). \n
//!      A re-initialization of the ICU module by executing the Icu_Init() function
//!      requires a de-initialization before by executing the Icu_DeInit() function.
//!
//! \post ICU driver settings are de-initialized.
//!
//! See Icu_GtmDeInitChannel for low level driver specific notes!
//!
//! ARREF: ICU035, ICU036, ICU091, ICU037, ICU152, ICU092, ICU221
//! ARREF: AR4.0 ICU300, ICU301, ICU299
// ---------------------------------------
#if (ICU_CFG_DE_INIT_API == STD_ON)
void Icu_DeInit( void )
{
    // ARREF: ICU035
    // The function Icu_DeInit shall de-initialize the ICU module.

    // ARREF: ICU152
    // The Icu module environment shall not call Icu_DeInit during a running
    // operation (e. g. timestamp measurement or edge counting).

    // ARREF: ICU221
    // A re-initialization of the ICU module by executing the Icu_Init()
    // function requires a de-initialization before by executing the
    // Icu_DeInit() function.

    // ARREF: AR4.0 ICU299
    // Icu_DeInit operation is non re-entrant.

    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DEINIT, ICU_E_UNINIT);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU091
        // The function Icu_DeInit shall influence only the peripherals which are
        // allocated by static configuration and/or the runtime configuration set passed by the
        // previous call of Icu_Init().


        // ARREF: AR4.0 ICU036
        // The function Icu_DeInit shall set the state of the peripherals used by configuration
        // as the same after power on reset.
        // ARREF: AR4.0 ICU300
        // Values of registers which are not writeable are excluded from setting the state by
        // the function Icu_DeInit.

        // ARREF: ICU037
        // The function Icu_DeInit shall disable all used interrupts and notifications.

        // ---------------------------------------------------------------------
        // Additonal de-initialization (uC-specific etc.) for the used timer
        // hardware utilizing the actual configuration Icu_UsedConfig_pcst
        ICU_CFG_HW_TIMER_DEINIT();

        Icu_UsedConfig_pcst = NULL_PTR;
        Icu_CurrentMode_en = ICU_MODE_NORMAL;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_DE_INIT_API */

// ---------------------------------------
//! \brief ICU mode setting
//!
//! This function sets the ICU mode to the given mode parameter.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \param Mode [in]: ICU_MODE_NORMAL: Normal operation, all used interrupts are
//!                                    enabled according to the notification
//!                                    requests. \n
//!                   ICU_MODE_SLEEP: Reduced power mode. In sleep mode only
//!                                   those notifications are available which
//!                                   are configured as wakeup capable.
//!
//! \return void
//!
//! \pre This service can be called during running operations. If so, an ongoing
//!      operation that generates interrupts on a wakeup capable channel like
//!      e.g. time stamping or edge counting might lead to the ICU module not
//!      being able to properly enter sleep mode. This is then a system or ECU
//!      configuration issue not a problem of this specification. \n
//!      This function influences the functionality of the ICU channels.
//!      Therefore the mode switching of the module shall be compatible to the
//!      overall state of the ECU. \n
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//!
//! \post ICU driver mode is set.
//!
//! See Icu_GtmSetSleepMode and Icu_GtmSetNormalMode for low level driver
//! specific notes!
//!
//! ARREF: ICU008, ICU095, ICU125, ICU133
//! ARREF: AR4.0 ICU302, ICU303
// ---------------------------------------
#if (ICU_CFG_SET_MODE_API == STD_ON) /* ARREF: ICU095, AR4.0 ICU303, AR3.1 ICU241, AR4.0 ICU241_Conf */
void Icu_SetMode( Icu_ModeType Mode )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU302
    // The function Icu_SetMode shall be non re-entrant.

    // ARREF: ICU133
    // This service can be called during running operations. If so, an ongoing
    // operation that generates interrupts on a wakeup capable channel like e.g.
    // time stamping or edge counting might lead to the ICU module not being
    // able to properly enter sleep mode. This is then a system or ECU
    // configuration issue not a problem of this specification.

    uint32 HwChannel_u32;
///    Icu_ChannelType ChannelNumber_uo;
///    boolean ChannelActive_b = (boolean) FALSE;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_SETMODE, ICU_E_UNINIT);
    }
    else if ((Mode != ICU_MODE_NORMAL) && (Mode != ICU_MODE_SLEEP))
    {
        // ARREF: ICU125
        // If development error detection is enabled for the module Icu: the function
        // Icu_SetMode shall check the parameter Mode and shall raise the error
        // ICU_E_PARAM_MODE if the parameter Mode is not within the allowed range set in
        // the configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_SETMODE, ICU_E_PARAM_MODE);
    }
    else
    {
# endif
        // Cycle through all hardware channels and set channels in the requested
        // mode taking their configuration into account
        for (HwChannel_u32 = 0; HwChannel_u32 < Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo; HwChannel_u32++)
        {
///            if (Icu_UsedConfig_pcst->Icu_HwMap_cpuo[HwChannel_u32] != 0)
            {
///                ChannelNumber_uo = Icu_UsedConfig_pcst->Icu_HwMap_cpuo[HwChannel_u32];

                switch (Mode)
                {
                    case ICU_MODE_SLEEP:
                        // Call low level driver
                        // TODO ----------------------------------------------------------------
                        // ChannelActive_b = (boolean)(((Icu_GtmChannelState[ChannelNumber_uo] & Icu_GtmCHANNEL_STATE_NOTIFICATION) != 0U) ? TRUE : FALSE);
                        // Icu_GtmSetSleepMode(ChannelNumber_uo, ChannelActive_b);
//                        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_SetMode_pfct
//                                            (
//                                             ChannelNumber_uo,
//                                             DutyCycle_u16
//                                            );
                        // ---------------------------------------------------------------------
                        // ARREF: ICU008
                        // The function Icu_SetMode shall set the operation mode to the given mode parameter.
                        Icu_CurrentMode_en = ICU_MODE_SLEEP;
                        break;

                    case ICU_MODE_NORMAL:
                        // Call low level driver
                        // TODO ----------------------------------------------------------------
                        // ChannelActive_b = (boolean)((( (Icu_GtmChannelState[ChannelNumber_uo] & Icu_GtmCHANNEL_STATE_NOTIFICATION) != 0U) &&
                        //                                (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen == ICU_MODE_SIGNAL_EDGE_DETECT)) ? TRUE : FALSE);
                        // Icu_GtmSetNormalMode(ChannelNumber_uo, ChannelActive_b);
                        // ---------------------------------------------------------------------
                        // ARREF: ICU008
                        // The function Icu_SetMode shall set the operation mode to the given mode parameter.
                        Icu_CurrentMode_en = ICU_MODE_NORMAL;
                        break;

                    default:
                        break; // Do nothing, only possible if DET disabled
                }
            }
        }
# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif
}
#endif /* ICU_CFG_SET_MODE_API */


// ---------------------------------------
//! \brief ICU wakeup capability disable of a single ICU channel
//!
//! This function disables the wakeup capability of a single ICU channel
//! but only for ICU channels configured statically as wakeup capable true.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function Icu_DisableWakeup shall disable the wakeup capability
//!      of a single ICU channel only for ICU channels configured statically
//!      as wakeup capable true. \n
//!      The settings done by this function are only relevant after the
//!      ICU_MODE_SLEEP is set. \n
//!      The function is re-entrant only for different channel numbers. \n
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Wakeup capability of respective channel is disabled.
//!
//! ARREF: ICU195, ICU013, ICU096, ICU024, ICU059
//! ARREF: AR4.0 ICU305, ICU304, ICU306
// ---------------------------------------
#if (ICU_CFG_DISABLE_WAKEUP_API == STD_ON) /* ARREF: ICU096, AR4.0 ICU306, AR3.1 ICU235, AR4.0 ICU235_Conf */
void Icu_DisableWakeup( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU304
    // The function Icu_DisableWakeup shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEWAKEUP, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU024
        // If development error detection is enabled: The function Icu_DisableWakeup
        // shall check the parameter ChannelNumber_uo and shall raise development error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is not within the allowed range set in the
        // configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEWAKEUP, ICU_E_PARAM_CHANNEL);
    }
    else if (!(Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_WakeupCapable_b ))
    {
        // ARREF: ICU059
        // If development error detection is enabled: The function Icu_DisableWakeup
        // shall check the parameter ChannelNumber_uo. The function Icu_DisableWakeup shall raise
        // development error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is indexing an ICU channel
        // statically not configured as wakeup capable.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEWAKEUP, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        if (Icu_CurrentMode_en == ICU_MODE_NORMAL)
        {
            // ARREF: ICU013
            // The function Icu_DisableWakeup shall disable the wakeup capability of a
            // single ICU channel but only for ICU channels configured statically as wakeup
            // capable true.

            // ARREF: AR4.0 ICU013
            // The function Icu_DisableWakeup shall disable the wakeup capability of a
            // single ICU channel.
            // ARREF: AR4.0 ICU305
            // The function Icu_DisableWakeup shall disable the wakeup capability of a
            // single ICU channel only for ICU channels configured statically as wakeup
            // capable true.

            // Call low level driver
            // TODO ----------------------------------------------------------------
            Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_DisableWakeup_pfct
                                (
                                 ChannelNumber_uo
                                );
            // ---------------------------------------------------------------------
        }
# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_DISABLE_WAKEUP_API */




// ---------------------------------------
//! \brief ICU wakeup capability (re-)enable of a single ICU channel
//!
//! This function (re-)enables the wakeup capability of the given ICU channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre This service is only feasible for ICU channels configured as wakeup
//!      capable true. \n
//!      To make the selection effective a call of the function Icu_SetMode,
//!      requesting the mode ICU_MODE_SLEEP is required. \n
//!      The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Wakeup capability of respective channel is enabled.
//!
//! ARREF: ICU196, ICU014, ICU097, ICU155, ICU156
//! ARREF: AR4.0 ICU307, ICU308
// ---------------------------------------
#if (ICU_CFG_ENABLE_WAKEUP_API == STD_ON) /* ICU097, AR4.0 ICU308, AR3.1 ICU236, AR4.0 ICU236_Conf */
void Icu_EnableWakeup( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU307
    // The function Icu_EnableWakeup shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEWAKEUP, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU155
        // If development error detection is enabled: The function Icu_EnableWakeup
        // shall check the parameter ChannelNumber_uo and shall raise the error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEWAKEUP, ICU_E_PARAM_CHANNEL);
    }
    else if (!(Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_WakeupCapable_b ))
    {
        // ARREF: ICU156: If development error detection is enabled: The function Icu_EnableWakeup shall check the
        // parameter ChannelNumber_uo. The function Icu_EnableWakeup shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo
        // is indexing an ICU channel statically not configured as wakeup capable.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEWAKEUP, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# else /* ICU_CFG_DEV_ERROR_DETECT */

    if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_WakeupCapable_b )
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU014
        // The function Icu_EnableWakeup shall re-enable the wakeup capability of a
        // single ICU channel for the following ICU mode selection(s). This service is only
        // feasible for ICU channels configured as wakeup capable true.

        if (Icu_CurrentMode_en == ICU_MODE_NORMAL)
        {
            // Call low level driver
            // TODO ----------------------------------------------------------------
            Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_EnableWakeup_pfct
                                (
                                 ChannelNumber_uo
                                );
            // ---------------------------------------------------------------------
        }

# if (ICU_CFG_DEV_ERROR_DETECT == STD_OFF)
    }
# else /* ICU_CFG_DEV_ERROR_DETECT */
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_ENABLE_WAKEUP_API */


// ---------------------------------------
//! \brief ICU wakeup capable source determination (AR4.0)
//!
//! This function checks if a wakeup capable ICU channel is the source for a
//! wakeup event and calls the ECU state manager service EcuM_SetWakeupEvent
//! in case of a valid ICU channel wakeup event.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param WakeupSource [in]: Information on wakeup source to be checked. The
//!                           associated ICU channel can be determined from
//!                           configuration data.
//!
//! \return void
//!
//! \pre The ICU module environment shall only use the re-entrant capability
//!      of the function Icu_CheckWakeup if the ICU module environment takes
//!      care that there is no simultaneous usage of the same channel.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post In case of a valid timer channel a wakeup event is indicated to the
//!       ECU State Manager.
//!
//! ARREF: AR4.0 ICU358, ICU359, ICU360, ICU361, ICU362, ICU363
// ---------------------------------------
#if (ICU_CFG_WAKEUP_FUNCTIONALITY_API == STD_ON) /* AR4.0 ICU362, AR4.0 ICU355_Conf */
void Icu_CheckWakeup( EcuM_WakeupSourceType WakeupSource )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU360
    // The function Icu_CheckWakeup is only feasible, if IcuReportWakeupSource is statically
    // configured available.
# if (ICU_CFG_REPORT_WAKEUP_SOURCE == STD_ON) /* ARREF: AR4.0 ICU360 */
#  if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU363
        // If development error detection for the ICU module is enabled: if the function
        // Icu_CheckWakeup is called before the ICU module was initialized, the function Icu_CheckWakeup
        // shall raise the development error ICU_E_UNINIT.

        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_CHECKWAKEUP, ICU_E_UNINIT);
    }
    else
    {
#  endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU359:
        // The function Icu_CheckWakeup shall check if a wakeup
        // capable ICU channel is the source for a wakeup event and call
        // EcuM_SetWakeupEvent to indicate a valid timer wakeup event to the
        // ECU State Manager.

        // TODO ---------- needful implementation expected -----------
        if ((WakeupSource) != 0u) {}
//        if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_WakeupCapable_b)
//        {
//            EcuM_SetWakeupEvent(0);
//        }
        // ---------------------------------------------------------------------

#  if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#  endif /* ICU_CFG_DEV_ERROR_DETECT */
# endif /* ICU_REPORT_WAKEUP_SOURCE */
}
#endif /* ICU_CFG_WAKEUP_FUNCTIONALITY_API */

// ---------------------------------------
//! \brief ICU channel activiation edge setting
//!
//! This function sets the activation-edge for the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param Activation [in]: Type of activation (if supported by hardware) \n
//!                         - ICU_RISING_EDGE \n
//!                         - ICU_FALLING_EDGE \n
//!                         - ICU_BOTH_EDGES \n
//!
//! \return void
//!
//! \pre This service supports channels which are configured for the following
//!      IcuMeasurementMode: ICU_MODE_SIGNAL_EDGE_DETECT, ICU_MODE_TIMESTAMP
//!      and ICU_MODE_EDGE_COUNTER.\n
//!      The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Elapsed time of a timer channel is provided to the caller.
//!
//! ARREF: ICU197, ICU090, ICU139, ICU159, ICU043
//!        GPT210
//! ARREF: AR4.0 ICU309
// ---------------------------------------
void Icu_SetActivationCondition( Icu_ChannelType ChannelNumber_uo, Icu_ActivationType Activation )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU309
    // The function Icu_SetActivationCondition shall be re-entrant.

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_SETACTIVATIONCONDITION, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU159:
        // If development error detection is enabled the function Icu_SetActivationCondition shall check the
        // parameter ChannelNumber_uo and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is not within the range set in the
        // configuration.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_SETACTIVATIONCONDITION, ICU_E_PARAM_CHANNEL);
    }
    else if ((Activation != ICU_RISING_EDGE) && (Activation != ICU_FALLING_EDGE) && (Activation != ICU_BOTH_EDGES))
    {
        // ARREF: ICU090 with deviation from Autosar:
        // Additionally allow switch of active edge during runtime also for ICU_MODE_SIGNAL_MEASUREMENT,
        // so now valid for all ICU Modes, no DET anymore

        // ARREF: ICU043
        // If development error detection is enabled the function Icu_SetActivationCondition shall check the parameter
        // Activation. The function Icu_SetActivationCondition shall raise the error ICU_E_PARAM_ACTIVATION if Activation
        // is invalid but only for the requested ICU channel.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_SETACTIVATIONCONDITION, ICU_E_PARAM_ACTIVATION);
    }
    else
    {
#endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU139
        // The function Icu_SetActivationCondition shall reset the state for the
        // given channel to ICU_IDLE.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_SetActivationCondition_pfct
                            (
                             ChannelNumber_uo,
                             Activation
                            );
        // ---------------------------------------------------------------------

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* ICU_CFG_DEV_ERROR_DETECT */
}

// ---------------------------------------
//! \brief ICU notification disable
//!
//! This function disables the notification of a channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The notification for the given channel is disabled.
//!
//! ARREF: ICU198, ICU009, ICU160
// ---------------------------------------
void Icu_DisableNotification( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU310
    // The function Icu_DisableNotification shall be re-entrant.

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLENOTIFICATION, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU160
        // If development error detection is enabled: The function
        // Icu_DisableNotification shall check the parameter ChannelNumber_uo and shall raise the error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLENOTIFICATION, ICU_E_PARAM_CHANNEL);
    }
    else if ((Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_EDGE_DETECT)
             && (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP))
    {
        // ARREF: ICU160
        // If development error detection is enabled: The function
        // Icu_DisableNotification shall check the parameter ChannelNumber_uo and shall raise the error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLENOTIFICATION, ICU_E_PARAM_CHANNEL);
    }
    else
    {
#endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU009
        // The function Icu_DisableNotification shall disable the notification on the given channel.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmDisableNotification(ChannelNumber_uo, (boolean)((Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP) ? TRUE : FALSE));
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_DisableNotification_pfct
                            (
                             ChannelNumber_uo
                            );

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* ICU_CFG_DEV_ERROR_DETECT */
}


// ---------------------------------------
//! \brief ICU notification enable
//!
//! This function enables the notification on the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The notification for the given channel is enabled.
//!
//! ARREF: ICU199, ICU010, ICU161
//! ARREF: AR3.1 ICU127
//! ARREF: AR4.0 ICU311
// ---------------------------------------
void Icu_EnableNotification( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU311
    // The function Icu_EnableNotification shall be re-entrant.

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */

    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLENOTIFICATION, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU161:
        // If development error detection is enabled: The function
        // Icu_EnableNotification shall check the parameter ChannelNumber_uo and shall raise the error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLENOTIFICATION, ICU_E_PARAM_CHANNEL);
    }
    else if ((Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_EDGE_DETECT)
             && (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP))
    {
        // ARREF: ICU161:
        // If development error detection is enabled: The function
        // Icu_EnableNotification shall check the parameter ChannelNumber_uo and shall raise the error
        // ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLENOTIFICATION, ICU_E_PARAM_CHANNEL);
    }
    else
    {
#endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU010
        // The function Icu_EnableNotification shall enable the notification on the
        // given channel.

        // ARREF: AR3.1 ICU127
        // The function Icu_EnableNotification shall cancel pending interrupts in case
        // the channel is configured for edge detection functionality.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmEnableNotification(ChannelNumber_uo, (boolean)((Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP) ? TRUE : FALSE));
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_EnableNotification_pfct
                            (
                             ChannelNumber_uo
                            );

#if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* ICU_CFG_DEV_ERROR_DETECT */
}


// ---------------------------------------
//! \brief ICU input status
//!
//! This function returns the status of the ICU input.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_InputStateType: ICU_ACTIVE: An activation edge has been detected
//!                             ICU_IDLE: No activation edge has been detected
//!                                       since the last call of
//!                                       Icu_GetInputState() or Icu_Init().
//!
//! \pre Only channels which are configured for the following IcuMeasurementMode
//!      are supported: ICU_MODE_SIGNAL_EDGE_DETECT and
//!      ICU_MODE_SIGNAL_MEASUREMENT. \n
//!      The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The input state of a channel is provided to the caller.
//!
//! ARREF: ICU200, ICU030, ICU031, ICU032, ICU122, ICU162, ICU049
//! ARREF: AR3.1 ICU033
//! ARREF: AR4.0 ICU313, ICU312, ICU314, ICU315
// ---------------------------------------
#if (ICU_CFG_GET_INPUT_STATE_API == STD_ON) /* ARREF: ICU122, AR4.0 ICU315, AR3.1 ICU238, AR4.0 ICU238_Conf */
Icu_InputStateType Icu_GetInputState( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU030
    // The function Icu_GetInputState shall return the status of the ICU input.
    // Only channels which are configured for the following IcuMeasurementMode
    // shall be supported:
    // - ICU_MODE_SIGNAL_EDGE_DETECT
    // - ICU_MODE_SIGNAL_MEASUREMENT

    // ARREF: AR4.0 ICU312
    // The function Icu_GetInputState shall be re-entrant.

    // ARREF: AR4.0 ICU313
    // Icu_GetInputState shall return Icu_InputStateType which will have value ICU_IDLE when no
    // activation edge has been detected since the last call of Icu_GetInputState() or Icu_Init().
    // ARREF: ICU049
    // If development error detection is enabled the function Icu_GetInputState shall return ICU_IDLE
    // if an error is detected.
    // ARREF: ICU033
    // If no activation edge has been detected the function Icu_GetInputState
    // shall return ICU_IDLE.
    Icu_InputStateType TempRtn_en = ICU_IDLE;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETINPUTSTATE, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU162
        // If development error detection is enabled the function Icu_GetInputState shall check the parameter ChannelNumber_uo
        // and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for modes ICU_MODE_SIGNAL_EDGE_DETECT or ICU_MODE_SIGNAL_MEASUREMENT).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETINPUTSTATE, ICU_E_PARAM_CHANNEL);
    }
    else if ((Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_EDGE_DETECT)
             && (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_MEASUREMENT))
    {
        // ARREF: ICU162
        // If development error detection is enabled the function Icu_GetInputState shall check the parameter ChannelNumber_uo
        // and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for modes ICU_MODE_SIGNAL_EDGE_DETECT or ICU_MODE_SIGNAL_MEASUREMENT).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETINPUTSTATE, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU031
        // If an activation edge has been detected the function Icu_GetInputState shall
        // return ICU_ACTIVE for Edge Detection channels.
        // ARREF: AR3.1 ICU31, AR4.0 314
        // For Signal Measurement a channel should be set to ICU_ACTIVE not
        // until this measurement has completed and the driver is able to
        // provide useful information on the input signal.

        // ARREF: ICU032:
        // Once the function Icu_GetInputState has returned the status ICU_ACTIVE,
        // the function Icu_GetInputState shall set the stored status to ICU_IDLE
        // until the next edge is detected.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // TempRtn_en = Icu_GtmGetInputState(ChannelNumber_uo);
        TempRtn_en = Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_GetInputState_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
    return(TempRtn_en);
}
#endif /* ICU_CFG_GET_INPUT_STATE_API */


// ---------------------------------------
//! \brief ICU start timer value capture
//!
//! This function starts the capturing of timer values on the edges.
//!
//! Sync/Async: Asynchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param BufferPtr [in]: Pointer to the buffer-array where the timestamp
//!                        values shall be placed.
//! \param BufferSize [in]: Size of the external buffer (number of entries)
//! \param NotifyInterval [in]: Notification interval (number of events)
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Capturing of timer values has been started.
//!
//! ARREF: ICU201, ICU063, ICU064, ICU065, ICU134, ICU066, ICU098, ICU163,
//!        ICU120, ICU108
//! ARREF: AR4.0 ICU317, ICU316, ICU318, ICU319, ICU320, ICU321, ICU354
// ---------------------------------------
#if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU098, AR4.0 ICU321, AR3.1 ICU123, AR4.0 ICU123_Conf */
void Icu_StartTimestamp( Icu_ChannelType ChannelNumber_uo, Icu_ValueType* BufferPtr, uint16 BufferSize, uint16 NotifyInterval )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU316
    // The function Icu_StartTimestamp shall be re-entrant.

///    Icu_ChannelType  MsChannel_uo;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 273*/
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU163
        // If development error detection is enabled the function Icu_StartTimestamp shall check the parameter ChannelNumber_uo
        // and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for mode ICU_MODE_TIMESTAMP).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP)
    {
        // ARREF: ICU066
        // The function Icu_StartTimeStamp shall only be available in Measurement Mode ICU_MODE_TIMESTAMP.

        // ARREF: ICU163
        // If development error detection is enabled the function Icu_StartTimestamp shall check the parameter ChannelNumber_uo
        // and shall raise the error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for mode ICU_MODE_TIMESTAMP).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_CHANNEL);
    }
    else if (BufferPtr == NULL_PTR)
    {
        // ARREF: ICU120:
        // If development error detection is enabled: The function Icu_StartTimestamp shall check the parameter
        // BufferPtr. The function Icu_StartTimestamp shall raise the error ICU_E_PARAM_BUFFER_PTR if BufferPtr
        // is invalid (e.g. 0 means NULL pointer).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_BUFFER_PTR);
    }
    else if (BufferSize == ((uint16) 0))
    {
        // ARREF: ICU108
        // If development error detection is enabled the function Icu_StartTimestamp shall check the parameter BufferSize
        // (check that size > 0). The function Icu_StartTimestamp shall raise the error ICU_E_PARAM_BUFFER_SIZE if
        // BufferSize is invalid (e.g. 0).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_BUFFER_SIZE);
    }
    else if ( (NotifyInterval == ((uint16) 0)) || (NotifyInterval > BufferSize))
    {
        // ARREF: AR4.0 ICU354
        // If development error detection is enabled the function Icu_StartTimestamp shall check the parameter NotifyInterval
        // (check that Interval > 0). The function Icu_StartTimestamp shall raise the error ICU_E_PARAM_NOTIFY_INTERVAL
        // if NotifyInterval is invalid (e.g. 0).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_NOTIFY_INTERVAL);
        // Statement: NotifyInterval > BufferSize makes no sense for linear buffer if it should not be used as "no notify",
        // for circular buffer it is not supported to have the buffer filled twice until notification.
    }
    else if (Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].MeasurementEnable != FALSE)
    {
        // If channel measurement is still started, it makes no sense to start again with buffer reset, etc.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTTIMESTAMP, ICU_E_PARAM_ACTIVATION);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: AR3.1 ICU063, AR4.0 ICU317
        // The function Icu_StartTimestamp shall start the capturing of timer values on the edges
        // to an external buffer, at the beginning of the buffer.
        // ARREF: ICU063
        // The function Icu_StartTimestamp shall start the capturing of timer values on the edges
        // - activated by the service Icu_SetActivationCondition() (rising / falling / both edges)

        // ARREF: ICU064
        // If circular buffer handling is configured (for the given channel), when the capture
        // functionality reaches the end of the buffer, the Icu module shall start at the beginning
        // of the buffer.

        // ARREF: ICU065
        // If linear buffer handling is configured, when the capture functionality reaches
        // the end of the buffer, the Icu module shall stop capturing timer values.

        // ARREF: ICU134
        // The Icu module shall only call a notification function if a notification
        // function is configured.
        // ARREF: AR3.1 ICU134, AR4.0 ICU318
        // The Icu module shall only call a notification function if the notification
        // has been enabled by the call of Icu_EnableNotification().
        // ARREF: AR3.1 ICU134,  AR4.0 ICU319
        // The Icu module shall only call a notification function if NotifyInterval
        // is greater than 0.
        // ARREF: AR3.1 ICU134, AR4.0 ICU320
        // The Icu module shall only call a notification function if the number of
        // events specified by NotifyInterval has been captured.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmStartTimestamp(ChannelNumber_uo, MsChannel_uo, BufferPtr, BufferSize, NotifyInterval);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_StartTimestamp_pfct
                            (
                             ChannelNumber_uo,
                             BufferPtr,
                             BufferSize,
                             NotifyInterval
                             );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_TIMESTAMP_API */


// ---------------------------------------
//! \brief ICU stop timer value capture
//!
//! This function stops the timestamp measurement of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Capturing of timer values has been stopped.
//!
//! ARREF: ICU202, ICU067, ICU165, ICU164, ICU166
//!        GPT210
//! ARREF: AR3.1 ICU168
//! ARREF: AR4.0 ICU322, ICU323
// ---------------------------------------
/*  This service  shall be  pre compile  time configurable  On/Off by  the configuration  parameter:
ICU_CFG_TIMESTAMP_API.
*/
#if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU099, AR4.0 ICU323, AR3.1 ICU123, AR4.0 ICU123_Conf */
void Icu_StopTimestamp( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU322
    // Icu_StopTimestamp operation is Re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */

    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPTIMESTAMP, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU164
        // If development error detection is enabled the function Icu_StopTimestamp shall check the parameter ChannelNumber_uo
        // and shall raise development error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel
        //  not configured for mode ICU_MODE_TIMESTAMP)
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPTIMESTAMP, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP)
    {
        // ARREF: ICU165
        // The function Icu_StopTimestamp shall only be available in Measurement Mode: ICU_MODE_TIMESTAMP.

        // ARREF: ICU164
        // If development error detection is enabled the function Icu_StopTimestamp shall check the parameter ChannelNumber_uo
        // and shall raise development error ICU_E_PARAM_CHANNEL if ChannelNumber_uo is invalid (invalid identifier or channel
        //  not configured for mode ICU_MODE_TIMESTAMP)
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPTIMESTAMP, ICU_E_PARAM_CHANNEL);
    }
    // Channel started?
    else if ( Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].MeasurementEnable == ((boolean) FALSE) )
    {
        // ARREF: ICU168
        // In production mode the function Icu_StopTimestamp shall not return an
        // error when the Channel is not active (has not started or has already stopped).

        // ARREF: ICU166
        // If development error detection is enabled the function Icu_StopTimestamp shall raise development error
        // ICU_E_NOT_STARTED if ChannelNumber_uo is not active (has not started or is already stopped).
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPTIMESTAMP, ICU_E_NOT_STARTED);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU067
        // The function Icu_StopTimestamp shall stop the timestamp measurement of the given channel.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmStopTimestamp(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_StopTimestamp_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_TIMESTAMP_API */

// ---------------------------------------
//! \brief ICU timestamp index reading
//!
//! This function reads the timestamp index of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return ICU_CFG_INDEXType: Abstract return type to cover different
//!                        microcontrollers.
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post ICU timestamp index is provided to the caller.
//!
//! ARREF: ICU203, ICU071, ICU135, ICU170, ICU169, ICU107
//! ARREF: AR4.0 ICU324
// ---------------------------------------
#if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU100, AR4.0 ICU325, AR3.1 ICU123, AR4.0 ICU123_Conf */
Icu_IndexType Icu_GetTimestampIndex( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU324
    // The function Icu_GetTimestampIndex shall be re-entrant.

///    Icu_ChannelType MsChannel_uo;

    // ARREF: ICU107
    // If development error detection is enabled the function Icu_GetTimestampIndex
    // shall return 0 if an error is detected.
    Icu_IndexType TempIndex_uo = 0;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMESTAMPINDEX, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU169
        // If development error detection is enabled the function Icu_GetTimestampIndex shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_TIMESTAMP), the function
        // Icu_GetTimestampIndex shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMESTAMPINDEX, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_TIMESTAMP)
    {
        // ARREF: ICU170
        // The function Icu_GetTimestampIndex shall only be available in Measurement Mode ICU_MODE_TIMESTAMP.

        // ARREF: ICU169
        // If development error detection is enabled the function Icu_GetTimestampIndex shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_TIMESTAMP), the function
        // Icu_GetTimestampIndex shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMESTAMPINDEX, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU071
        // The function Icu_GetTimestampIndex shall read the timestamp index of
        // the given channel, which is the next to be written.

        // ARREF: ICU135
        // The function Icu_GetTimestampIndex shall return 0 in case the service is
        // called before Icu_StartTimestamp() (no buffer is defined in this case).

        // Index to Icu_Buffer objects
///        MsChannel_uo = Icu_UsedConfig_pcst->Icu_ChannelIndex_cpuo[ChannelNumber_uo];
        // Call low level driver
        // TODO ----------------------------------------------------------------
        // TempIndex_uo = Icu_GtmGetTimestampIndex(MsChannel_uo);
        TempIndex_uo = Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_GetTimestampIndex_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
    return (TempIndex_uo);
}
#endif /* ICU_CFG_TIMESTAMP_API */


// ---------------------------------------
//! \brief ICU edge counter reset
//!
//! This function resets the value of the counted edges to zero.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post ICU edge counter is reset.
//!
//! ARREF: ICU204, ICU072, ICU101, ICU171
//! ARREF: AR4.0 ICU326, ICU327
// ---------------------------------------
#if (ICU_CFG_EDGE_COUNT_API == STD_ON) /* ARREF: ICU101, AR4.0 ICU327, AR3.1 ICU124, AR4.0 ICU124_Conf */
void Icu_ResetEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU326
    // The function Icu_ResetEdgeCount shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_RESETEDGECOUNT, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU171
        // If development error detection is enabled the function Icu_ResetEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER),
        // then Icu_ResetEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_RESETEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_EDGE_COUNTER)
    {
        // ARREF: ICU171
        // If development error detection is enabled the function Icu_ResetEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER),
        // then Icu_ResetEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_RESETEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU072
        // The function Icu_ResetEdgeCount shall reset the value of the counted edges to zero.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmResetEdgeCount(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_ResetEdgeCount_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_EDGE_COUNT_API */


// ---------------------------------------
//! \brief ICU edge counter enable
//!
//! This function enables the counting of edges of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function Icu_EnableEdgeCount is available for each ICU channel in
//!      Measurement Mode Edge Counter. \n
//!      The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Counting of edges is enabled for the provided channel.
//!
//! ARREF: ICU205, ICU078, ICU073, ICU074, ICU102, ICU172
//! ARREF: AR4.0 ICU328, ICU329
// ---------------------------------------
#if (ICU_CFG_EDGE_COUNT_API == STD_ON) /* ARREF: ICU102, AR4.0 ICU329, AR3.1 ICU124, AR4.0 ICU124_Conf */
void Icu_EnableEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU328
    // The function Icu_EnableEdgeCount shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGECOUNT, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU172
        // If development error detection is enabled, the function Icu_EnableEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), then the
        // function Icu_EnableEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_EDGE_COUNTER)
    {
        // ARREF: ICU074
        // The function Icu_EnableEdgeCount shall be available for each ICU channel in Measurement
        // Mode Edge Counter.

        // ARREF: ICU172
        // If development error detection is enabled, the function Icu_EnableEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), then the
        // function Icu_EnableEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU078
        // The function Icu_EnableEdgeCount shall enable the counting of edges of the given channel.
        // Note: This service does not do the real counting itself. This is done by the hardware.

        // ARREF: ICU073
        // The function Icu_EnableEdgeCount shall only count the configured edges
        // (rising edge / falling edge / both edges).
        // (Configured edge after the call of Icu_Init (default-edge) or
        // Icu_SetActivationCondition)

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmEnableEdgeCount(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_EnableEdgeCount_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_EDGE_COUNT_API */


// ---------------------------------------
//! \brief ICU edge counter disable
//!
//! This function disables the counting of edges of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!      To reset the edge counter, the service Icu_ResetEdgeCount()
//!      is available.
//!
//! \post Counting of edges is disabled for the provided channel.
//!
//! ARREF: ICU206, ICU079, ICU103, ICU173,
//! ARREF: AR4.0 ICU330, ICU331
// ---------------------------------------
#if (ICU_CFG_EDGE_COUNT_API == STD_ON) /* ARREF: ICU103, AR4.0 ICU331, AR3.1 ICU124, AR4.0 ICU124_Conf */
void Icu_DisableEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU330
    // The function Icu_DisableEdgeCount shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGECOUNT, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU173
        // If development error detection is enabled the function Icu_DisableEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), the
        // function Icu_DisableEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_EDGE_COUNTER)
    {
        // ARREF: ICU173
        // If development error detection is enabled the function Icu_DisableEdgeCount shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), the
        // function Icu_DisableEdgeCount shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGECOUNT, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU079
        // The function Icu_DisableEdgeCount shall disable the counting of edges of the given channel.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmDisableEdgeCount(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_DisableEdgeCount_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_EDGE_COUNT_API */


// ---------------------------------------
//! \brief ICU edge counter reading
//!
//! This function reads the number of counted edges.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_EdgeNumberType: Number of counted edges after the last call of
//!                             Icu_ResetEdgeCount()
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The number of counted edges for a given channel is provided to the
//!       caller.
//!
//! ARREF: ICU207, ICU080, ICU104, ICU174, ICU175
//! ARREF: AR4.0 ICU332, ICU333
// ---------------------------------------
#if (ICU_CFG_EDGE_COUNT_API == STD_ON) /* ARREF: ICU104, AR4.0 ICU333, AR3.1 ICU124, AR4.0 ICU124_Conf */
Icu_EdgeNumberType Icu_GetEdgeNumbers( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU332
    // The function Icu_GetEdgeNumbers shall be re-entrant.

    // ARREF: ICU175
    // If development error detection is enabled the function Icu_GetEdgeNumbers
    // shall return 0 if an error is detected.
    Icu_EdgeNumberType TempEdgeNumber_uo = 0;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */

    boolean ChannelOverflow_b = (boolean) FALSE;

    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETEDGENUMBERS, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU174
        // If development error detection is enabled, the function Icu_GetEdgeNumbers shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), the
        // function Icu_GetEdgeNumbers shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETEDGENUMBERS, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_EDGE_COUNTER)
    {
        // ARREF: ICU174
        // If development error detection is enabled, the function Icu_GetEdgeNumbers shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_COUNTER), the
        // function Icu_GetEdgeNumbers shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETEDGENUMBERS, ICU_E_PARAM_CHANNEL);
    }

    // Check for counter overflow
    // Call low level driver
    // TODO ----------------------------------------------------------------
    // ChannelOverflow_b = Icu_GtmGet_Overflow(ChannelNumber_uo);
    // ---------------------------------------------------------------------

    else if ( ChannelOverflow_b == ((boolean) TRUE) )
    {
        // ARREF: ICU004
        // Additional errors that are  detected because of specific implementation  and/or specific
        // hardware properties  shall be  added in  the ICU  device specific  implementation specification.
        // The classification and enumeration shall be compatible with the errors listed above.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETEDGENUMBERS, ICU_E_EDGE_OVERFLOW);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU080
        // The function Icu_GetEdgeNumbers shall read the number of counted edges
        // after the last call of Icu_ResetEdgeCount().

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // TempEdgeNumber_uo = Icu_GtmGetEdgeNumbers(ChannelNumber_uo);
        TempEdgeNumber_uo = Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_GetEdgeNumbers_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
    return (TempEdgeNumber_uo);
}
#endif /* ICU_CFG_EDGE_COUNT_API */



// ---------------------------------------
//! \brief ICU elapsed signal time reading
//!
//! This function reads the elapsed signal time for the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_ValueType: Signal time measured between a falling/rising edge
//!                        and the consecutive rising/falling edge of the
//!                        channel (in number of ticks)!
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Elapsed time of the respective channel is provided to the caller.
//!
//! ARREF: ICU210, ICU081, ICU082, ICU083, ICU136, ICU105, ICU178, ICU179
//! ARREF: AR4.0 ICU338, ICU339, ICU340, ICU341
// ---------------------------------------
#if (ICU_CFG_GET_TIME_ELAPSED_API== STD_ON) /* ARREF: ICU105, AR4.0 ICU341, AR3.1 ICU239, AR4.0 ICU239_Conf */
Icu_ValueType Icu_GetTimeElapsed( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU338
    // The function Icu_GetTimeElapsed shall be re-entrant.

    // ARREF: ICU179
    // If development error detection is enabled and an error is detected this service shall return 0.
    Icu_ValueType TempValue_uo = 0;

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMEELAPSED, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU178
        // If development error detection is enabled, the parameter ChannelNumber_uo shall be checked by this service. If ChannelNumber_uo
        // is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), then the
        // error ICU_E_PARAM_CHANNEL shall be reported to the Development Error Tracer.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMEELAPSED, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_MEASUREMENT)
    {
        // ARREF: ICU178
        // If development error detection is enabled, the parameter ChannelNumber_uo shall be checked by this service. If ChannelNumber_uo
        // is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), then the
        // error ICU_E_PARAM_CHANNEL shall be reported to the Development Error Tracer.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETTIMEELAPSED, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU136
        // The function Icu_GetTimeElapsed shall return 0 in case no requested time has been captured
        // (see Figure 9.19, letter A).
        // ARREF: AR3.1 ICU136, AR4.0 ICU339
        // The function Icu_GetTimeElapsed shall return 0 in case the capturing of a requested time
        // is ongoing and not finished (see Figure 9.19, letter B).
        // ARREF: AR3.1 ICU136, AR4.0 ICU340
        // The function Icu_GetTimeElapsed shall return 0 in case a captured time was already returned
        // once by this service and this service is called again (see Figure 9.19, letter D).
        // No ARREF:
        // There is no statement in AUTOSAR SWS what to do for ACTIVE_TIME, but it is obvious
        // and possible to return a valid value based on DefaultStartEdge, so do it

        TempValue_uo = Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_GetTimeElapsed_pfct
                            (
                             ChannelNumber_uo
                            );

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */

    // Return elapsed signal time
    return (TempValue_uo);
}
#endif /* ICU_GET_TIME_ELAPSED_API */


// ---------------------------------------
//! \brief ICU coherent active time and period time reading
//!
//! This function reads the coherent active time and period time for the given
//! ICU ChannelNumber_uo.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param DutyCycleValues [out]: Pointer to a buffer where the results (active time
//!                       and period time) shall be placed.
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Active time and period time for the given channel is provided to
//!       the caller.
//!
//! ARREF: ICU211, ICU084, ICU137, ICU106, ICU180, ICU181
//! ARREF: AR4.0 ICU342, ICU343, ICU344, ICU345
// ---------------------------------------
#if (ICU_CFG_GET_DUTY_CYCLE_VALUES_API == STD_ON) /* ARREF: ICU106, AR4.0 ICU345, AR3.1 ICU237, AR4.0 ICU237_Conf */
void Icu_GetDutyCycleValues( Icu_ChannelType ChannelNumber_uo, Icu_DutyCycleType* DutyCycleValues )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: ICU342
    // The function Icu_GetDutyCycleValues shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETDUTYCYCLEVALUES, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU180
        // If development error detection is enabled: the function Icu_GetDutyCycleValues shall
        // check the parameter ChannelNumber_uo. If ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for mode ICU_MODE_SIGNAL_MEASUREMENT, Duty Cycle Values), the function
        // Icu_GetDutyCycleValues shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETDUTYCYCLEVALUES, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_MEASUREMENT)
    {
        // ARREF: ICU180
        // If development error detection is enabled: the function Icu_GetDutyCycleValues shall
        // check the parameter ChannelNumber_uo. If ChannelNumber_uo is invalid (invalid identifier or channel not
        // configured for mode ICU_MODE_SIGNAL_MEASUREMENT, Duty Cycle Values), the function
        // Icu_GetDutyCycleValues shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETDUTYCYCLEVALUES, ICU_E_PARAM_CHANNEL);
    }
    else if (DutyCycleValues == NULL_PTR)
    {
        //ARREF: ICU181
        // If development error detection is enabled, the function Icu_GetDutyCycleValues shall check the parameter
        // DutyCycleValues. If DutyCycleValues is invalid, the function Icu_GetDutyCycleValues shall raise development error
        // ICU_E_PARAM_BUFFER_PTR.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETDUTYCYCLEVALUES, ICU_E_PARAM_BUFFER_PTR);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_GetDutyCycleValues_pfct
                            (
                             ChannelNumber_uo,
                             DutyCycleValues
                            );


# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_GET_DUTY_CYCLE_VALUES_API */


// ---------------------------------------
//! \brief ICU module version information
//!
//! This function returns the version information of this module.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \param versioninfo [out]: Pointer to where to store the version information
//!                           of this module.
//!
//! \return void
//!
//! \pre None
//!
//! \post ICU module version information is provided to the caller.
//!
//! ARREF: ICU212, ICU182, ICU183, ICU094
//! ARREF: AR4.0 ICU346, ICU356, ICU347
// ---------------------------------------
#if (ICU_CFG_GET_VERSION_INFO_API == STD_ON) /* ARREF: ICU094, AR4.0 ICU347, AR3.1 ICU240, AR4.0 ICU237_Conf */
void Icu_GetVersionInfo( Std_VersionInfoType* versioninfo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU346
    // Icu_GetVersionInfo operation is Non-Re-entrant.

    // ARREF: ICU183
    // The Icu module environment may call the function Icu_GetVersionInfo at any time.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU356 */
    if (versioninfo == NULL_PTR)
    {
        // ARREF: AR4.0 ICU356
        // If development error detection for the Icu module is enabled: The function Icu_GetVersionInfo shall check
        // the parameter versioninfo for not being NULL and shall raise the development error code ICU_E_PARAM_VINFO
        // if the check fails.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_GETVERSIONINFO, ICU_E_PARAM_VINFO);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU182: The function Icu_GetVersionInfo shall return the version information of this module.
        // The version information includes:
        // - Module Id (See Literature [4])
        // - Vendor Id
        // - Instance Id
        // - Vendor specific version numbers.
        (versioninfo)->vendorID         = ((uint16) ICU_VENDOR_ID);
        (versioninfo)->moduleID         = ((uint16) ICU_MODULE_ID);
        (versioninfo)->sw_major_version = ((uint8)  ICU_SW_MAJOR_VERSION);
        (versioninfo)->sw_minor_version = ((uint8)  ICU_SW_MINOR_VERSION);
        (versioninfo)->sw_patch_version = ((uint8)  ICU_SW_PATCH_VERSION);

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_GET_VERSION_INFO_API */

// ---------------------------------------
//! \brief ICU signal measurement start
//!
//! This function starts the measurement of signals.
//!
//! Sync/Async: Asynchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The measurement of signals beginning with the configured default start
//!       edge which occurs first after the call of this service has been
//!       started.
//!
//! ARREF: ICU208, ICU140, ICU141, ICU146, ICU142, ICU176
//! ARREF: AR4.0 ICU334, ICU335
// ---------------------------------------
#if (ICU_CFG_SIGNAL_MEASUREMENT_API == STD_ON) /* ARREF: ICU142, AR4.0 ICU335, AR3.1 ICU242, AR4.0 ICU242_Conf */
void Icu_StartSignalMeasurement( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU334
    // The function Icu_StartSignalMeasurement shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTSIGNALMEASUREMENT, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU176
        // If development error detection is enabled, the function Icu_StartSignalMeasurement shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), the
        // function Icu_StartSignalMeasurement shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTSIGNALMEASUREMENT, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_MEASUREMENT)
    {
        // ARREF: ICU141
        // The function Icu_StartSignalMeasurement shall only be available in Measurement Mode
        // ICU_MODE_SIGNAL_MEASUREMENT.

        // ARREF: ICU176
        // If development error detection is enabled, the function Icu_StartSignalMeasurement shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), the
        // function Icu_StartSignalMeasurement shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STARTSIGNALMEASUREMENT, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

///        TempChannelConfig_pcst = &Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo];
///        TempProperty_u32 = TempChannelConfig_pcst->Icu_Channel_MsProperty_u8;
///        MsChannel_uo = Icu_UsedConfig_pcst->Icu_ChannelIndex_cpuo[ChannelNumber_uo];

        // ARREF: ICU140
        // The function Icu_StartSignalMeasurement shall start the measurement of signals beginning with the configured default
        // start edge which occurs first after the call of this service.

        // ARREF: ICU146
        // The function Icu_StartSignalMeasurement shall reset the state for the given channel to ICU_IDLE.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmStartSignalMeasurement(TempChannelConfig_pcst, TempChannelNumber_uo, TempProperty_u32, MsChannel_uo, ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_StartSignalMeasurement_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_SIGNAL_MEASUREMENT_API */


// ---------------------------------------
//! \brief ICU signal measurement stop
//!
//! This function stops the measurement of signals of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post The measurement of signals for the provided channel has been stopped.
//!
//! ARREF: ICU209, ICU143, ICU144, ICU145, ICU177
//! ARREF: AR4.0 ICU336, ICU337
// ---------------------------------------
#if (ICU_CFG_SIGNAL_MEASUREMENT_API == STD_ON) /* ARREF: ICU145, AR4.0 ICU337, AR3.1 ICU239, AR4.0 ICU239_Conf */
void Icu_StopSignalMeasurement( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU336
    // The function Icu_StopSignalMeasurement shall be Re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPSIGNALMEASUREMENT, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: ICU177
        // If development error detection is enabled the function Icu_StopSignalMeasurement shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), the
        // function Icu_StopSignalMeasurement shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPSIGNALMEASUREMENT, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_MEASUREMENT)
    {
        // ARREF: ICU144
        // The function Icu_StopSignalMeasurement shall only be available in Measurement Mode
        // ICU_MODE_SIGNAL_MEASUREMENT.

        // ARREF: ICU177
        // If development error detection is enabled the function Icu_StopSignalMeasurement shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_SIGNAL_MEASUREMENT), the
        // function Icu_StopSignalMeasurement shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_STOPSIGNALMEASUREMENT, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: ICU143
        // The function Icu_StopSignalMeasurement shall stop the measurement of signals of the given channel.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmStopSignalMeasurement(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_StopSignalMeasurement_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_SIGNAL_MEASUREMENT_API */


// ---------------------------------------
//! \brief ICU edge detection (re-)enable (AR4.0)
//!
//! This function enables / re-enables the detection of edges of the given
//! channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Edge detection is enabled for the provided channel.
//!
//! ARREF: AR4.0 ICU364, ICU365, ICU366, ICU367, ICU368, ICU369, ICU370, ICU371
// ---------------------------------------
#if (ICU_CFG_EDGE_DETECT_API == STD_ON) /* ARREF: AR4.0 ICU369, AR4.0 ICU370 */
void Icu_EnableEdgeDetection( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU368
    // The function Icu_EnableEdgeDetection shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON) /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGEDETECTION, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: AR4.0 ICU371
        // If development error detection is enabled; the function Icu_EnableEdgeDetection shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_DETECT), then the
        // function Icu_EnableEdgeDetection shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGEDETECTION, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_EDGE_DETECT)
    {
        // ARREF: AR4.0 ICU367
        // the function Icu_EnableEdgeDetection shall be available for each ICU
        // ChannelNumber_uo in Measurement Mode Edge Detection.

        // ARREF: AR4.0 ICU371
        // If development error detection is enabled; the function Icu_EnableEdgeDetection shall check the parameter ChannelNumber_uo.
        // If ChannelNumber_uo is invalid (invalid identifier or channel not configured for mode ICU_MODE_EDGE_DETECT), then the
        // function Icu_EnableEdgeDetection shall raise development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_ENABLEEDGEDETECTION, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: AR4.0 ICU365
        // The function Icu_EnableEdgeDetection shall enable the detection of edges for the
        // given channel.

        // ARREF: AR4.0 ICU366
        // The function Icu_EnableEdgeDetection shall only detect the configured edges
        // (rising edge / falling edge / both edges).

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmEnableEdgeDetection(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_EnableEdgeDetection_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_EDGE_DETECT_API */


// ---------------------------------------
//! \brief ICU edge detection disable (AR4.0)
//!
//! This function disables the detection of edges of the given
//! channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      Icu_Init must have been executed, otherwise this function reports an
//!      error to the DET (if enabled).
//!
//! \post Edge detection is disabled for the provided channel.
//!
//! ARREF: AR4.0 ICU377, ICU372, ICU373, ICU374, ICU375, ICU376
// ---------------------------------------
#if (ICU_CFG_EDGE_DETECT_API == STD_ON) /* ARREF: AR4.0 ICU374, AR4.0 ICU375 */
void Icu_DisableEdgeDetection( Icu_ChannelType ChannelNumber_uo )
{
    // ARREF: ICU048
    // If development error detection for the Icu module is enabled: All Icu module
    // functions shall skip functionality and return without any action (except for raising the
    // development error) if a development error is detected.

    // ARREF: AR4.0 ICU373
    // The function Icu_DisableEdgeDetection shall be re-entrant.

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)  /* ARREF: ICU111, ICU112, ICU002, AR4.0 ICU274, AR4.0 ICU273 */
    if (Icu_UsedConfig_pcst == NULL_PTR)
    {
        // ARREF: ICU022
        // If development error detection for the Icu module is enabled: All Icu module
        // functions, except for Icu_Init and Icu_GetVersionInfo, shall raise development error
        // ICU_E_UNINIT when the function Icu_Init has not been called.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGEDETECTION, ICU_E_UNINIT);
    }
    else if ((ChannelNumber_uo >= Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) ||
            (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_ChannelIsUsed_b == FALSE))
    {
        // ARREF: AR4.0 ICU376
        // If development error detection is enabled the function
        // Icu_DisableEdgeDetection shall check the parameter ChannelNumber_uo. If ChannelNumber_uo is
        // invalid (invalid identifier or channel not configured for mode
        // ICU_MODE_EDGE_DETECT), the function Icu_DisableEdgeDetection shall raise
        // development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGEDETECTION, ICU_E_PARAM_CHANNEL);
    }
    else if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_MeasurementMode_cen != ICU_MODE_SIGNAL_EDGE_DETECT)
    {
        // ARREF: AR4.0 ICU376
        // If development error detection is enabled the function
        // Icu_DisableEdgeDetection shall check the parameter ChannelNumber_uo. If ChannelNumber_uo is
        // invalid (invalid identifier or channel not configured for mode
        // ICU_MODE_EDGE_DETECT), the function Icu_DisableEdgeDetection shall raise
        // development error ICU_E_PARAM_CHANNEL.
        (void)Det_ReportError((uint16) ICU_MODULE_ID, (uint8) ICU_CFG_INDEX, ICU_PRV_APIID_DISABLEEDGEDETECTION, ICU_E_PARAM_CHANNEL);
    }
    else
    {
# endif /* ICU_CFG_DEV_ERROR_DETECT */

        // ARREF: AR4.0 ICU372
        // The function Icu_DisableEdgeDetection shall disable the detection of edges of the given channel.

        // Call low level driver
        // TODO ----------------------------------------------------------------
        // Icu_GtmDisableEdgeDetection(ChannelNumber_uo);
        Icu_Prv_HwTimer_cast[Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_HwTimerPeripheralOfChannel_en].Icu_DisableEdgeDetection_pfct
                            (
                             ChannelNumber_uo
                            );
        // ---------------------------------------------------------------------

# if (ICU_CFG_DEV_ERROR_DETECT == STD_ON)
    }
# endif /* ICU_CFG_DEV_ERROR_DETECT */
}
#endif /* ICU_CFG_EDGE_DETECT_API */

// ---------------------------------------
//! \brief ICU Driver init Check Function
//!
//! This function checks the pointer given to the initialization of the module against
//! the pointer given as parameter to this function.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant
//!
//! \param ConfigPtr_pcst [in]: Pointer to selected ICU driver configuration structure
//!
//! \return E_OK if pointer matches used configuration, otherwise E_NOT_OK
//!
//! \pre  None
//!
//! \post None
//!
// ---------------------------------------
Std_ReturnType Icu_RbMoInitCheck(const Icu_ConfigType* ConfigPtr_pcst)
{
    // Note that Icu_Gtm implementation uses Icu_UsedConfig_pcst, too.
    return (Std_ReturnType)((ConfigPtr_pcst == Icu_UsedConfig_pcst) ? E_OK : E_NOT_OK);
}

#define  ICU_STOP_SEC_CODE
#include ICU_MEMMAP_H


//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
