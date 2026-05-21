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
//! \file Pwm.h
//! \brief Public interface of the AUTOSAR PWM driver
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. The PWM header file contains
//! variables and APIs that are exported by the PWM driver.
//-----------------------------------------------------------------------------


#ifndef PWM_H
# define PWM_H


//! \page Pwm_Mainpage Documentation Main page
//!
//! \section Pwm_Contents Contents
//! - \ref Pwm_MainIntro
//! \n
//! \n
//! - \ref Pwm_Dependencies
//! \n
//! \n
//! - \ref Pwm_FileStructure
//! \n
//! \n
//! - \ref Pwm_Configuration
//! \n
//! \n
//! - \ref Pwm_Interface
//! \n
//! \n
//! - \ref Pwm_Limitations
//! \n
//! \n
//! - \ref Pwm_Acronyms
//! \n
//! \n
//! - \ref Pwm_Abbreviations
//! \n
//! \n
//! - \ref Pwm_References
//! \n
//! \n
//!
//! \section Pwm_MainIntro  Introduction
//!
//! This documentation describes the functionality, API and configuration of the
//! AUTOSAR Basic Software module PWM (Pulse Width Modulation) driver. Each PWM
//! channel is linked to a hardware PWM (e.g. microcontroller peripheral timer
//! module configured as PWM). Note that the AUTOSAR specification does not
//! include PWM emulation on general purpose I/O pins (ARREF: PWM001).
//!
//! The AUTOSAR PWM module provides access to the PWM (Pulse Width Modulation)
//! peripherals of the microcontroller. The driver includes functions for
//! initialization and control of the microcontroller PWM stage. The period/
//! frequency and duty cylce/ pulse width of the PWM can be adapted to provide
//! the functionality needed by the application.
//!
//! \section Pwm_Dependencies  Dependencies to other modules
//!
//! The PWM driver depends on the following AUTOSAR modules:
//! \li Port driver to set the port pin functionality (ARREF: AR 4.0 PWM141)
//! \li MCU driver to set prescaler, system clock and PLL (ARREF: AR 4.0 PWM142)
//! \li DET (Development Error Tracer) in development mode (ARREF: AR 4.0 PWM143)
//!
//! Depending on the Bosch specific implementation, the PWM AUTOSAR module might
//! rely on various other modules to function correctly, i.e.,
//! \li lower level PWM driver modules,
//! \li microcontroller hardware peripheral timer modules,
//! \li ...
//!
//! \section Pwm_FileStructure  File Structure
//!
//! While the code file structure is not defined by AUTOSAR (ARREF: PWM065) the
//! header file structure of this implementation follows
//! \li ARREF: AR3.1 PWM075, PWM066
//! \li ARREF: AR 4.0 PWM075a, PWM075b, PWM075c, PWM075d, PWM075e, PWM075f,
//!            PWM075g, PWM066a, PWM066b, PWM066c
//!
//! \section Pwm_Configuration Configuration
//!
//! Several configuration options exist for the PWM. For details please refer to
//! the sections of the provided configuration files (Pwm_Cfg.h,
//! Pwm_PBcfg.c etc.).
//!
//! Basic AUTOSAR definitions:
//! \li #PWM_CFG_DEV_ERROR_DETECT Set this to STD_ON to enable DET functionality.
//! \li #PWM_CFG_VERSION_INFO_API Set this to STD_ON to enable this API.
//! \li #PWM_CFG_SET_DUTY_CYCLE_API  Set this to STD_ON to enable this API.
//! \li #PWM_CFG_SET_PERIOD_AND_DUTY_API  Set this to STD_ON to enable this API.
//! \li #PWM_CFG_SET_OUTPUT_TO_IDLE_API  Set this to STD_ON to enable this API.
//! \li #PWM_CFG_GET_OUTPUT_STATE_API  Set this to STD_ON to enable this API.
//! \li #PWM_CFG_NOTIFICATION_SUPPORTED  Set this to STD_ON to enable this API.
//!
//! Note that the availability of certain files (Pwm_Cfg.c, Pwm_PBcfg.c,
//! Pwm_Lcfg.c, SchM_Pwm.h, Pwm_Irq.c etc.) depends on the actual implementation
//! and project configuration.That is, some files may not be available even
//! though they are listed in the documentation.
//!
//! \section Pwm_Interface Interface
//!
//! The APIs defined by AUTOSAR for the PWM are as follows:
//!
//! \li Pwm_Init()
//! \li Pwm_DeInit()
//! \li Pwm_SetDutyCycle()
//! \li Pwm_SetPeriodAndDuty()
//! \li Pwm_SetOutputToIdle()
//! \li Pwm_OutputStateType()
//! \li Pwm_GetVersionInfo()
//!
//! For details, please refer to the respective API description.
//!
//! \section Pwm_References References
//!
//! For details, please refer to
//! \li AUTOSAR_SWS_PWMDriver.pdf: Specification of PWM Driver, V2.4.0,
//!     R4.0 Rev 2
//! \li Specification of the respective microcontroller for a description of
//!     the affected timer peripheral hardware etc.3
//!
//! \section Pwm_Limitations Limitations
//!
//! The limitations of the current PWM implementation are as follows:
//!
//! \li ...
//!
//! \section Pwm_Acronyms Acronyms
//!
//! \li <b>PWM channel:</b> Numeric identifier linked to a hardware PWM.
//! \li <b>PWM output state:</b> Defines the output state for a PWM signal
//!                             (high, low).
//! \li <b>PWM idle state:</b> The idle state represents the output state of the
//!                            PWM channel after the call of Pwm_SetOutputToIdle
//!                            or Pwm_DeInit
//! \li <b>PWM polarity:</b> Defines the starting output state of each PWM
//!                          channel.
//! \li <b>PWM duty cycle:</b> Defines a percentage of the starting level
//!                            (eitherhigh or low) related to the period.
//! \li <b>PWM period:</b> Defines the period of the PWM signal.
//!
//! \section Pwm_Abbreviations Abbreviations
//!
//! <table>
//!        <tr>
//!            <td>
//!            PWM
//!            </td>
//!            <td>
//!            Pulse Width Modulation
//!            </td>
//!        </tr>
//!        <tr>
//!            <td>
//!            DEM
//!            </td>
//!            <td>
//!            Diagnostic Event Manager
//!            </td>
//!        </tr>
//!        <tr>
//!            <td>
//!            DET
//!            </td>
//!            <td>
//!            Development Error Tracer
//!            </td>
//!        </tr>
//!        <tr>
//!            <td>
//!            MCU
//!            </td>
//!            <td>
//!            Microcontroller Unit
//!            </td>
//!        </tr>
//!        <tr>
//!            <td>
//!            PLL
//!            </td>
//!            <td>
//!            Phase Locked Loop
//!            </td>
//!        </tr>
//!        <tr>
//!            <td>
//!            ISR
//!            </td>
//!            <td>
//!            Interrupt Service Routine
//!            </td>
//!        </tr>
//! </table>

//- Includes ------------------------------------------------------------------

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075b
# include "Std_Types.h"

# define PWM_MEMMAP_H    "Pwm_Cfg_MemMap.h"

// Include type definitions for PWM
# include "Pwm_Types.h"

# include "Pwm_Rb.h"

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075a
# include "Pwm_Cfg.h"

//! @name AUTOSAR version 4.02 put in front of Adapter include, because it is checked there
//! ARREF: BSW00318
//@{
# define PWM_AR_RELEASE_MAJOR_VERSION      (4)     //!< AUTOSAR major version
# define PWM_AR_RELEASE_MINOR_VERSION      (0)     //!< AUTOSAR minor version
# define PWM_AR_RELEASE_REVISION_VERSION   (2)     //!< AUTOSAR revision version
//@}

# if (defined PWM_RB_CFG_ENABLE_MEDC17_LEGACY) && (PWM_RB_CFG_ENABLE_MEDC17_LEGACY == STD_ON)
#  include "rba_IoSigIfAdapt_PwmIn.h"
#  include "rba_IoSigIfAdapt_PwmOut.h"
#  include "rba_IoDiagAdapt_PwmOut.h"    // for old PwmOut_GetErrorInfo()
# endif


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379, BSW00407
//@{
/* MISRA RULE 19.15 VIOLATION: not protected against repeated inclusion (DiagAdapt), no pwm responsibility */
# define PWM_VENDOR_ID                     (6)     //!< AUTOSAR vendor ID
# define PWM_MODULE_ID                     (121)   //!< AUTOSAR module ID
//@}

//! @name Software version
//! ARREF: BSW00318
//! Version of the vendor specific implementation of the module
//@{
# define PWM_SW_MAJOR_VERSION              (4)     //!< Software major version
# define PWM_SW_MINOR_VERSION              (22)    //!< Software minor version
# define PWM_SW_PATCH_VERSION              (0)     //!< Software patch version
//@}


//! @name API IDs for reporting to DET
//@{
//! \brief DET error API Pwm_Init service called with wrong parameter \n
//! ARREF: AR 3.1 PWM002 \n
//! ARREF: AR 4.0 PWM002a \n
//! The PWM Driver module shall report the development error
//! "PWM_E_PARAM_CONFIG (0x10)", when API Pwm_Init service is called with wrong
//! parameter.
# define PWM_E_PARAM_CONFIG                  ((uint8) 0x10)
//! \brief DET error API service used without module initialization \n
//! ARREF: AR 3.1 PWM002 \n
//! ARREF: AR 4.0 PWM002b \n
//! The PWM Driver module shall report the development error
//! "PWM_E_UNINIT (0x11)", when API service is used without module
//!  initialization.
# define PWM_E_UNINIT                        ((uint8) 0x11)
//! \brief DET error API service used with an invalid channel identifier \n
//! ARREF: AR 3.1 PWM002 \n
//! ARREF: AR 4.0 PWM002c \n
//! The PWM Driver module shall report the development error
//! "PWM_E_PARAM_CHANNEL (0x12)", when API service is used with an invalid
//! channel Identifier.
# define PWM_E_PARAM_CHANNEL                 ((uint8) 0x12)
//! \brief DET error usage of unauthorized PWM service on PWM channel
//!        configured with a fixed period \n
//! ARREF: AR 3.1 PWM002 \n
//! ARREF: AR 4.0 PWM002d
//! The PWM Driver module shall report the development error
//! "PWM_E_PERIOD_UNCHANGEABLE (0x13)", on usage of unauthorized PWM service on
//! PWM channel configured a fixed period.
# define PWM_E_PERIOD_UNCHANGEABLE           ((uint8) 0x13)
//! \brief DET error API Pwm_Init service called while the PWM driver has
//! already been initialised \n
//! ARREF: AR 3.1 PWM002 \n
//! ARREF: AR 4.0 PWM002e
//! The PWM Driver module shall report the development error
//! "PWM_E_ALREADY_INITIALIZED(0x14)", when API Pwm_Init service is called while
//! the PWM driver has already been initialized.
# define PWM_E_ALREADY_INITIALIZED           ((uint8) 0x14)
//! \brief DET error API Pwm_GetVersionInfo called with a NULL parameter \n
//! ARREF: AR 4.0 PWM151 \n
//! The PWM Driver module shall report the development error
//! "PWM_E_PARAM_POINTER (0x15)", when API Pwm_GetVersionInfo service is called
//! with a NULL parameter.
# define PWM_E_PARAM_POINTER                 ((uint8) 0x15)
//@}

//! @name Additional API IDs for reporting to DET (not specified by AR)
//@{
//! \brief DET error enable notification with null pointer \n
//! ARREF: AR 3.1 PWM006 \n
//! ARREF: AR 4.0 PWM006a, PWM006b
# define PWM_E_PARAM_NOTIFICATION_NULL_PTR   ((uint8) 0x16)
//! \brief DET error duty cycle out of range \n
//! ARREF: AR 3.1 PWM006 \n
//! ARREF: AR 4.0 PWM006a, PWM006b
# define PWM_E_DUTYCYCLE_RANGE               ((uint8) 0x17)
//@}


//- File checks ---------------------------------------------------------------

// Module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: PWM029

# if (PWM_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and standard types file
#  if ((!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION)) || \
         (PWM_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
         (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION)) || \
         (PWM_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
#   error "AUTOSAR version numbers of Std_Types.h undefined or numbers of Pwm.h and Std_Types.h are different."
#  endif

    // Check this file and PWM types definiton header file
#  if ((!defined(PWM_AR_RELEASE_MAJOR_VERSION_TYPES_H)) || \
         (PWM_AR_RELEASE_MAJOR_VERSION != PWM_AR_RELEASE_MAJOR_VERSION_TYPES_H) || \
         (!defined(PWM_AR_RELEASE_MINOR_VERSION_TYPES_H)) || \
         (PWM_AR_RELEASE_MINOR_VERSION != PWM_AR_RELEASE_MINOR_VERSION_TYPES_H))
#   error "AUTOSAR version numbers of Pwm_Types.h undefined or numbers of Pwm.h and Pwm_Types.h are different."
#  endif

    // Check if file and PWM configuration header file
#  if ((!defined(PWM_AR_RELEASE_MAJOR_VERSION_CFG_H)) || \
         (PWM_AR_RELEASE_MAJOR_VERSION != PWM_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
         (!defined(PWM_AR_RELEASE_MINOR_VERSION_CFG_H)) || \
         (PWM_AR_RELEASE_MINOR_VERSION != PWM_AR_RELEASE_MINOR_VERSION_CFG_H))
#   error "AUTOSAR version numbers of Pwm_Cfg.h undefined or numbers of Pwm.h and Pwm_Cfg.h are different."
#  endif
# endif /* PWM_CFG_CHECK_AUTOSAR_VERSION */


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------


//- Functions -----------------------------------------------------------------

# define  PWM_START_SEC_CODE
# include PWM_MEMMAP_H

// ---------------------------------------
// PWM driver initialization
// ---------------------------------------
extern void Pwm_Init( const Pwm_ConfigType* ConfigPtr_pcst );

// ---------------------------------------
// PWM driver de-initialization
// ---------------------------------------
# if (PWM_CFG_DE_INIT_API == STD_ON) /* ARREF: AR 3.1 PWM080, AR 4.0 PWM080a, PWM080b */
    extern void Pwm_DeInit( void );
# endif


// ---------------------------------------
// PWM channel duty cycle setting
// ---------------------------------------
# if (PWM_CFG_SET_DUTY_CYCLE_API == STD_ON) /* ARREF: AR 3.1 PWM082, AR 4.0 PWM082a, PWM082b */
    extern void Pwm_SetDutyCycle( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 );
# endif


// ---------------------------------------
// PWM channel period and duty cycle setting
// ---------------------------------------
# if (PWM_CFG_SET_PERIOD_AND_DUTY_API == STD_ON) /* ARREF: AR 3.1 PWM083, AR 4.0 PWM083a, PWM083b */
    extern void Pwm_SetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 );
# endif


// ---------------------------------------
// PWM output idle state setting
// ---------------------------------------
# if (PWM_CFG_SET_OUTPUT_TO_IDLE_API == STD_ON) /* ARREF: AR 3.1 PWM084, AR 4.0 PWM084a, PWM084b */
    extern void Pwm_SetOutputToIdle( Pwm_ChannelType ChannelNumber_uo );
# endif


// ---------------------------------------
// PWM internal output signal state reading
// ---------------------------------------
# if (PWM_CFG_GET_OUTPUT_STATE_API == STD_ON) /* ARREF: AR 3.1 PWM085, AR 4.0 PWM085a, PWM085b */
    extern Pwm_OutputStateType Pwm_GetOutputState( Pwm_ChannelType ChannelNumber_uo );
# endif


// ---------------------------------------
// PWM signal edge notification disable
// ---------------------------------------
# if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON) /* ARREF: AR 3.1 PWM112, AR 4.0 PWM112a, PWM112b */
    extern void Pwm_DisableNotification( Pwm_ChannelType ChannelNumber_uo );
# endif


// ---------------------------------------
// PWM signal edge notification enable
// ---------------------------------------
# if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON) /* ARREF: AR 3.1 PWM113, AR 4.0 PWM113a, PWM113b */
    extern void Pwm_EnableNotification( Pwm_ChannelType ChannelNumber_uo, Pwm_EdgeNotificationType Notification_en );
# endif


// ---------------------------------------
// PWM module version information
// ---------------------------------------
# if (PWM_CFG_VERSION_INFO_API == STD_ON) /* ARREF: AR 3.1 PWM069, AR 4.0 PWM069a, PWM069b */
    extern void Pwm_GetVersionInfo( Std_VersionInfoType* VersionInfo_pst );
# endif


# define  PWM_STOP_SEC_CODE
# include PWM_MEMMAP_H

# define  PWM_START_SEC_CODE_FAST
# include PWM_MEMMAP_H
extern void Pwm_Generic_Isr(Pwm_ChannelType ChannelNumber_uo);
# define  PWM_STOP_SEC_CODE_FAST
# include PWM_MEMMAP_H

#endif /* PWM_H */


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
