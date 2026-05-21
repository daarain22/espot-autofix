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
//! \file Pwm_Types.h
//! \brief Type definition file of the PWM driver
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. The PWM types definition file
//! contains the required PWM type definitions.
//-----------------------------------------------------------------------------


#ifndef PWM_TYPES_H
#define PWM_TYPES_H


//- Includes ------------------------------------------------------------------


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define PWM_VENDOR_ID_TYPES_H          (6)    //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define PWM_AR_RELEASE_MAJOR_VERSION_TYPES_H     (4) //!< AUTOSAR major version
#define PWM_AR_RELEASE_MINOR_VERSION_TYPES_H     (0) //!< AUTOSAR minor version
#define PWM_AR_RELEASE_REVISION_VERSION_TYPES_H  (2) //!< AUTOSAR revision version
//@}

//! @name Software version
//@{
#define PWM_SW_MAJOR_VERSION_TYPES_H   (3)    //!< Software major version
#define PWM_SW_MINOR_VERSION_TYPES_H   (0)    //!< Software minor version
#define PWM_SW_PATCH_VERSION_TYPES_H   (0)    //!< Software patch version
//@}


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

// See PWM SWS section 7.8 Debug Support
// ARREF: AR 4.0 PWM147

// See PWM SWS section 8.2 Type definitions

//! \brief Numeric identifier of a PWM channel \n
//! ARREF: PWM106 \n
//! Range: 8..32 bit, this is implementation specific but not all values may be
//! valid within the type. This type shall be chosen in order to have the most
//! efficient implementation on a specific microcontroller platform.
typedef uint16 Pwm_ChannelType;


//! \brief Definition of the period of a PWM channel \n
//! ARREF: PWM107 \n
//! Range: 8..32 bit, implementation specific. This type shall be chosen in
//! order to have the most efficient implementation on a specific
//! microcontroller platform.
typedef uint32 Pwm_PeriodType;


//! \brief Output state of a PWM channel \n
//! ARREF: PWM108
typedef enum
{
  PWM_RB_INVALID_STATE = 0, //!< The PWM channel state is invalid.
  PWM_LOW,               //!< The PWM channel is in low state.
  PWM_HIGH               //!< The PWM channel is in high state.
} Pwm_OutputStateType;


//! \brief Definition of the type of edge notification of a PWM channel \n
//! ARREF: PWM109 \n
//! Note: This is only used if parameter PwmNotificationSupported
//!       (ARREF: AR 4.02 PWM133_Conf) is set to ON.
typedef enum
{
    PWM_RB_INVALID_EDGE = 0,  //!< Notification edge invalid
    PWM_RISING_EDGE,       //!< Notification will be called when a rising edge
                           //!< occurs on the PWM output signal.
    PWM_FALLING_EDGE,      //!< Notification will be called when a falling edge
                           //!< occurs on the PWM output signal.
    PWM_BOTH_EDGES         //!< Notification will be called when either a rising
                           //!< edge or falling edge occur on the PWM output
                           //!< signal.
} Pwm_EdgeNotificationType;


//! \brief  Defines the class of a PWM channel \n
//! ARREF: PWM110
typedef enum
{
    PWM_RB_INVALID_CLASS = 0,     //!< channel class invalid.
    PWM_VARIABLE_PERIOD,       //!< Duty cycle and period can be changed.
    PWM_FIXED_PERIOD,          //!< Only the duty cycle can be changed.
    PWM_FIXED_PERIOD_SHIFTED,  //!< Only the duty cycle can be changed. The
                               //!< period is shifted (only if supported by hardware).
    PWM_RB_SHIFTED_MASTER_FOLLOWER, //!< Slave signal without own function calls, follows Master channel
    PWM_RB_SHIFTED_INDEPENDENT_API, //!< Slave signal using own function calls and duty cycles values independent from Master channel
    PWM_RB_PERIOD_ANGLE       //!< Duty cycle and period can be changed for timebase angle
} Pwm_ChannelClassType;


//! \brief Function pointer type definition for notifications \n
//! ARREF: PWM105
//!
//! ARREF: PWM025
//! The Pwm module shall call the function Pwm_Notification_<#Channel>
//! \code
//!      void Pwm_Notification_<#Channel>( void )
//! \endcode
//! accordingly to the last call of Pwm_EnableNotification for channel
//! <#Channel>.
//!
//! Notes: \n
//! \li These functions are supposed to be provided by the user and configured
//!     on a per channel basis in the respective configuration structure.
//! \li The notification functions are specified as synchronous. The reentrancy
//!     depends on the user's implementation.
//! \li Notifications are only supported if parameter PwmNotificationSupported
//!     (ARREF: AR 4.0 PWM133_Conf) is set to ON.
//! \li This type is not defined by AUTOSAR.
typedef void (*Pwm_ChannelNotification_tpfct)(void);


//! \brief Structure of function pointers to be able to define the respective
//!        channel number based interface on a HW timer peripheral module basis.
//!
//! For each used type of HW timer peripheral a set of functions using the type
//! below is defined. The type of HW timer peripheral is part of the channel
//! configuration such that it is possible to select the correct API based on
//! the channel number.
// TODO conditional element enable by configuration ?
typedef struct
{
  void                 (*Pwm_SetDutyCycle_pfct)       ( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 );
  void                 (*Pwm_SetPeriodAndDuty_pfct)   ( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 );
  void                 (*Pwm_SetOutputToIdle_pfct)    ( Pwm_ChannelType ChannelNumber_uo );
  Pwm_OutputStateType  (*Pwm_GetOutputState_pfct)     ( Pwm_ChannelType ChannelNumber_uo );
  void                 (*Pwm_DisableNotification_pfct)( Pwm_ChannelType ChannelNumber_uo );
  void                 (*Pwm_EnableNotification_pfct) ( Pwm_ChannelType ChannelNumber_uo, Pwm_EdgeNotificationType Notification_en );
} Pwm_Prv_HwTimerApi_tst;



//- Variables -----------------------------------------------------------------


//- Functions -----------------------------------------------------------------


//-------------------- End of Code -------------------------------------------

#endif /* PWM_TYPES_H */

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
