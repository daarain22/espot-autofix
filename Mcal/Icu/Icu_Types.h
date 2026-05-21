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
//! \file Icu_Types.h
//! \brief Type definition file of the ICU driver
//!
//! \par Module Description
//! The ICU driver provides functions for initialization and control of the
//! microcontroller internal ICU (Pulse Width Modulation) stage. The ICU module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. The ICU types definition file
//! contains the required ICU type definitions.
//-----------------------------------------------------------------------------


#ifndef ICU_TYPES_H
#define ICU_TYPES_H


//- Includes ------------------------------------------------------------------


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define ICU_VENDOR_ID_TYPES_H          (6)    //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION_TYPES_H     (4) //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION_TYPES_H     (0) //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION_TYPES_H  (2) //!< AUTOSAR revision version
//@}

//! @name Software version
//@{
#define ICU_SW_MAJOR_VERSION_TYPES_H   (3)    //!< Software major version
#define ICU_SW_MINOR_VERSION_TYPES_H   (0)    //!< Software minor version
#define ICU_SW_PATCH_VERSION_TYPES_H   (0)    //!< Software patch version
//@}


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------

// See ICU SWS section 8.2

//! \brief Allows enabling/disabling of all interrupts which are not required
//! for the ECU wakeup.
//! SWS section 8.2.1 \n
//! ARREF: AR4.0 ICU258, AR4.0 ICU277
typedef enum
{
  ICU_MODE_NORMAL,   //!< Normal operation, all used interrupts are enabled
                     //!< according to the notification requests.
                     //!< ARREF: ICU011 \n
                     //!< In ICU_MODE_NORMAL all notifications are
                     //!< available as \n
                     //!< ARREF: AR4.0 ICU011 \n
                     //!< - configured by service Icu_SetActivationCondition()
                     //!< or IcuDefaultStartEdge. \n
                     //!< ARREF: AR4.0 ICU259 \n
                     //!< - selected by the Icu_DisableNotification() and
                     //!< Icu_EnableNotification() services before or after
                     //!< the call of Icu_SetMode().
  ICU_MODE_SLEEP     //!< Reduced power operation. In sleep mode only those
                     //!< notifications are available which are configured
                     //!< as wakeup capable. \n
                     //!< ARREF: ICU012 \n
                     //!< In ICU_MODE_SLEEP \n
                     //!< ARREF: AR4.0 ICU012 \n
                     //!< - only those wakeup events are available which are
                     //!< configured as wakeup capable, enabled via
                     //!< Icu_EnableWakeup() after Icu_Init() and which are not
                     //!< disabled via service Icu_DisableWakeup() \n
                     //!< ARREF: AR4.0 ICU260 \n
                     //!< - all other interrupts handled by this module are
                     //!< disabled and must not lead to an exit from the reduced
                     //!< power mode state (e.g. idle, halt) of the MCU if the
                     //!< event occurs. \n
                     //!< ARREF: AR4.0 ICU261 \n
                     //!< - All channels are stopped except those channels \n
                     //!< -- which have been configured as wakeup capable and \n
                     //!< -- which were explicitly enabled by the call of
                     //!< Icu_EnableWakeup.
} Icu_ModeType;

//! \brief Numeric identifier of a ICU channel \n
//! ARREF: ICU278 \n
//! Range: 8..32 bit, this is implementation specific but not all values may be
//! valid within the type. This type shall be chosen in order to have the most
//! efficient implementation on a specific microcontroller platform.
typedef uint16 Icu_ChannelType;

//! \brief Input state of an ICU channel \n
//! ARREF: ICU279 \n
typedef enum
{
  ICU_IDLE,               //!< No activation edge has been detected since the last call of Icu_GetInputState() or Icu_Init().
  ICU_ACTIVE              //!< An activation edge has been detected
} Icu_InputStateType;

//! \brief Definition of the type of activation of an ICU channel. \n
//! ARREF: ICU289 \n
typedef enum
{
    ICU_RB_INVALID_EDGE = 0,  //!< Default 0 , invalid setup for initialization

    ICU_RISING_EDGE,       //!< An appropriate action shall be executed when a rising edge
                           //!< occurs on the ICU input signal.
    ICU_FALLING_EDGE,      //!< An appropriate action shall be executed when a falling edge
                           //!< occurs on the ICU input signal.
    ICU_BOTH_EDGES         //!< An appropriate action shall be executed when either a rising
                           //!< or falling edge occur on the ICU input signal.
} Icu_ActivationType;

//! \brief Width of the buffer for timestamp ticks and measured elapsed timeticks \n
//! ARREF: ICU290 \n
//! Range: 8..32 bit, implementation specific. This type shall be chosen in
//! order to have the most efficient implementation on a specific
//! microcontroller platform.
typedef uint32 Icu_ValueType;

//! \brief Type which shall contain the values, needed for calculating duty cycles. \n
//! ARREF: ICU291 \n
typedef struct
{
  Icu_ValueType  ActiveTime;  //!< This shall be the coherent active-time [ticks] measured on a channel
  Icu_ValueType  PeriodTime;  //!< This shall be the coherent period-time [ticks] measured on a channel
} Icu_DutyCycleType;

//! \brief Type, to abstract the return value of the service Icu_GetTimestampIndex(). \n
//! ARREF: ICU292 \n
//! Range: 8..32 bit, implementation specific. This type shall be chosen in
//! order to have the most efficient implementation on a specific
//! microcontroller platform.
//! Unfortunatelly timestamp buffersize (and notifyinterval) is given as uint16, so there is no real choice here
typedef uint16 Icu_IndexType;

//! \brief Type, to abstract the return value of the service Icu_GetEdgeNumbers(). \n
//! ARREF: ICU293 \n
//! Range: 8..32 bit, implementation specific. This type shall be chosen in
//! order to have the most efficient implementation on a specific
//! microcontroller platform.
typedef uint8 Icu_EdgeNumberType;

//! \brief Definition of the measurement mode type. \n
//! ARREF: ICU294 \n
typedef enum
{
    ICU_RB_INVALID_MODE = 0,       //!< channel class invalid.

    ICU_MODE_SIGNAL_EDGE_DETECT,   //!< Mode for detecting edges:
                                   //!< The channel is used for detecting the
                                   //!< edges which are configured by the call of
                                   //!< the service Icu_SetActivationCondition().
                                   //!< The following API services support this mode:
                                   //!< Icu_EnableNotification(),
                                   //!< Icu_DisableNotification(), Icu_GetInputState()
    ICU_MODE_SIGNAL_MEASUREMENT,   //!< Mode for measuring different times
                                   //!< between various configurable edges:
                                   //!< The channel is used to measure different times
                                   //!< between various configurable edges. The
                                   //!< configuration of the period-start edges are
                                   //!< done by configuration and cannot be changed
                                   //!< during runtime. The following API services
                                   //!< support this mode: Icu_GetTimeElapsed(),
                                   //!< Icu_GetDutyCycleValues(), Icu_GetInputState().
                                   //!< This mode can only be configured if at least
                                   //!< one of the following switches are set to
                                   //!< true: IcuGetDutyCycleValuesApi,
                                   //!< IcuGetTimeElapsedApi.
    ICU_MODE_TIMESTAMP,            //!< Mode for capturing timer values on
                                   //!< configurable edges:
                                   //!< The channel is used to capture timer values
                                   //!< on the edges which are configured by the
                                   //!< call of the service Icu_SetActivationCondition().
                                   //!< The following API services support this mode:
                                   //!< Icu_StartTimestamp(), Icu_StopTimestamp(),
                                   //!< Icu_GetTimestampIndex(). This mode can only
                                   //!< be configured if IcuTimeStampApi is switched on.
    ICU_MODE_EDGE_COUNTER          //!< Mode for counting edges on configurable
                                   //!< edges:
                                   //!< The channnel is used to count the edges
                                   //!< which are configured by the call of the
                                   //!< service Icu_SetActivationCondition().
                                   //!< The following API services support this
                                   //!< mode: Icu_EnableEdgeCount(),
                                   //!< Icu_DisableEdgeCount(), Icu_GetEdgeNumbers()
                                   //!< Icu_ResetEdgeCount(). This mode can only
                                   //!< be configured if IcuEdgeCountApi is switched on.
} Icu_MeasurementModeType;

//! \brief Definition of the measurement property type. \n
//! ARREF: ICU295 \n
typedef enum
{
    ICU_LOW_TIME,      //!< The channel is configured for reading the elapsed Signal Low Time
    ICU_HIGH_TIME,     //!< The channel is configured for reading the elapsed Signal High Time
    ICU_ACTIVE_TIME,   //!< The channel is configured for reading the elapsed Signal Active Time
    ICU_PERIOD_TIME,   //!< The channel is configured for reading the elapsed Signal Period Time
    ICU_DUTY_CYCLE     //!< The channel is configured for reading the Period and DutyCycle Values
} Icu_SignalMeasurementPropertyType;

//! \brief Definition of the timestamp measurement property type
//! SWS section 8.2.12 \n
//! ARREF: AR4.0 ICU296, ICU229_Conf
typedef enum
{
    ICU_LINEAR_BUFFER,      //!< The buffer will be filled just once
    ICU_CIRCULAR_BUFFER     //!< After reaching the end of the buffer, the driver restarts at the beginning of the buffer
} Icu_TimestampBufferType;


//! \brief Function pointer type definition for signal notifications \n
//! in measurement mode 'signal edge detection' only
//!
//! ARREF: ICU
//! The Icu module shall call the function Icu_SignalNotification_<#Channel>
//! \code
//!      void Icu_SignalNotification_<Channel>( void )
//! \endcode
//! accordingly to the last call of Icu_EnableNotification for channel
//! <#Channel>.
//!
//! Notes: \n
//! \li These functions are supposed to be provided by the user and configured
//!     on a per channel basis in the respective configuration structure.
//! \li The notification functions are specified as synchronous. The reentrancy
//!     depends on the user's implementation.
//! \li Notifications are only supported if parameter IcuNotificationSupported
//!     (ARREF: AR 4.0 ICU133_Conf) is set to ON.
//! \li This type is not defined by AUTOSAR.
typedef void (*Icu_ChannelNotification_tpfct)(void);

//! \brief Function pointer type definition for signal notifications \n
//! in measurement mode 'signal edge detection' only
//!
//! ARREF: ICU
//! The Icu module shall call the function Icu_TimestampNotification_<#Channel>
//! \code
//!      void Icu_TimestampNotification_<Channel>( void )
//! \endcode
//! accordingly to the last call of Icu_EnableNotification for channel
//! <#Channel>.
//!
//! Notes: \n
//! \li These functions are supposed to be provided by the user and configured
//!     on a per channel basis in the respective configuration structure.
//! \li The notification functions are specified as synchronous. The reentrancy
//!     depends on the user's implementation.
//! \li Notifications are only supported if parameter IcuNotificationSupported
//!     (ARREF: AR 4.0 ICU133_Conf) is set to ON.
//! \li This type is not defined by AUTOSAR.
typedef void (*Icu_TimestampNotification_tpfct)(void);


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
  void                 (*Icu_DisableWakeup_pfct)      ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_EnableWakeup_pfct)       ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_SetActivationCondition_pfct) ( Icu_ChannelType ChannelNumber_uo, Icu_ActivationType Activation );
  void                 (*Icu_DisableNotification_pfct)    ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_EnableNotification_pfct)     ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_StartTimestamp_pfct)     ( Icu_ChannelType ChannelNumber_uo, Icu_ValueType* BufferPtr, uint16 BufferSize, uint16 NotifyInterval );
  void                 (*Icu_StopTimestamp_pfct)      ( Icu_ChannelType ChannelNumber_uo );
  Icu_IndexType        (*Icu_GetTimestampIndex_pfct)  ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_ResetEdgeCount_pfct)     ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_EnableEdgeCount_pfct)    ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_EnableEdgeDetection_pfct)    ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_DisableEdgeDetection_pfct)   ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_DisableEdgeCount_pfct)       ( Icu_ChannelType ChannelNumber_uo );
  Icu_EdgeNumberType   (*Icu_GetEdgeNumbers_pfct)     ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_StartSignalMeasurement_pfct) ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_StopSignalMeasurement_pfct)  ( Icu_ChannelType ChannelNumber_uo );
  Icu_ValueType        (*Icu_GetTimeElapsed_pfct)     ( Icu_ChannelType ChannelNumber_uo );
  void                 (*Icu_GetDutyCycleValues_pfct) ( Icu_ChannelType ChannelNumber_uo, Icu_DutyCycleType* DutyCycleValues );
  Icu_InputStateType   (*Icu_GetInputState_pfct)      ( Icu_ChannelType ChannelNumber_uo );

} Icu_Prv_HwTimerApi_tst;

typedef struct
{
    uint32       Icu_rDutycycle;               /* current dutycycle      [100%=0x8000]     */
    uint32       Icu_tiPulse;                  /* last high_time duration      [ticks]     */
    uint32       Icu_tiPeriod;                 /* period duration              [ticks]     */
    uint32       Icu_tiTrandur;                /* time since last level change [ticks]     */
    uint32       Icu_ctPeriod;                 /* signal period counter                    */
    uint8        Icu_stSignal;                 /* current state of the signal              */
}   Icu_FullResult_t;


//- Variables -----------------------------------------------------------------


//- Functions -----------------------------------------------------------------


//-------------------- End of Code -------------------------------------------

#endif /* ICU_TYPES_H */

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
