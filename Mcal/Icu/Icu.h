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


#ifndef ICU_H
# define ICU_H


//! \page Icu_Mainpage ICU Documentation Main Page
//!
//! \section Icu_Contents Contents
//! - \ref Icu_MainIntro
//! \n
//! \n
//! - \ref Icu_Configuration
//! \n
//! \n
//! - \ref Icu_Interface
//! \n
//! \n
//!
//! \section Icu_MainIntro  Introduction
//!
//! The ICU AUTOSAR module provides the functionality, API and configuration
//! of the input capture unit of a microcontroller.
//!
//! The ICU driver is a module using the input capture unit (ICU) for demodulation of a
//! PWM signal, counting pulses, measuring of frequency and duty cycle and generating
//! simple and wake-up interrupts.
//!
//! The ICU driver provides services for
//! \li Signal edge notification
//! \li Controlling wake-up interrupts
//! \li Periodic signal time measurement (period, low, high time)
//! \li Edge time stamping usable for the acquisition of non-periodic signals
//! \li Edge detection and counting

//! The ICU AUTOSAR module Icu.c needs a low level driver module (Icu_6_LL.c)
//! to function correctly.
//!
//! \section Icu_Configuration Configuration
//!
//! Several configuration options exist for the ICU driver. For details please
//! refer to the sections of the provided configuration files (Icu_Cfg.h,
//! Icu_PBcfg.c etc.).
//!
//! Basic AUTOSAR definitions:
//! \li #ICU_DEV_ERROR_DETECT Enables/Disables development error detection.
//! \li #ICU_DE_INIT_API Adds/removes the service Icu_DeInit() from the code.
//! \li #ICU_DISABLE_WAKEUP_API Adds/removes the service Icu_DisableWakeup()
//!                             from the code.
//! \li #ICU_EDGE_COUNT_API Adds/removes all services related to the edge
//!                         counting functionality as listed below, from the
//!                         code: Icu_ResetEdgeCount(), Icu_EnableEdgeCount(),
//!                         Icu_DisableEdgeCount(), Icu_GetEdgeNumbers().
//! \li #ICU_ENABLE_WAKEUP_API Adds/removes the service Icu_EnableWakeup() from
//!                            the code.
//! \li #ICU_GET_DUTY_CYCLE_VALUES_API Adds/removes the service
//!                                    Icu_GetDutyCycleValues() from the code.
//! \li #ICU_GET_INPUT_STATE_API Adds/removes the service Icu_GetInputState()
//!                              from the code.
//! \li #ICU_GET_TIME_ELAPSED_API Adds/removes the service Icu_GetTimeElapsed()
//!                               from the code.
//! \li #ICU_GET_VERSION_INFO_API Adds/removes the service Icu_GetVersionInfo()
//!                               from the code.
//! \li #ICU_SET_MODE_API Adds/removes the service Icu_SetMode() from the code.
//! \li #ICU_SIGNAL_MEASUREMENT_API Adds/removes the services
//!                                 Icu_StartSignalMeasurement() and
//!                                 Icu_StopSignalMeasurement() from the code.
//! \li #ICU_TIMESTAMP_API Adds/removes all services related to the timestamping
//!                        functionality as listed below from the code:
//!                        Icu_StartTimestamp(), Icu_StopTimestamp(),
//!                        Icu_GetTimestampIndex().
//! \li #ICU_WAKEUP_FUNCTIONALITY_API Adds/removes the service
//!                                   Icu_CheckWakeup() from the code (AR4.0 only).
//! \li #ICU_EDGE_DETECT_API Adds/removes the services Icu_EnableEdgeDetection()
//!                          and Icu_DisableEdgeDetection() from the code (AR4.0 only).
//!
//! Note that the availability of certain files (Icu_Cfg.c, Icu_PBcfg.c, Icu_Lcfg.c,
//! SchM_Icu.h, Icu_Irq.c etc.) depends on the actual implementation and project
//! configuration. That is, some files may not be available even though they are
//! listed in the documentation.
//!
//! \section Icu_Interface Interface
//!
//! \li Icu_Init
//! \li Icu_DeInit
//! \li Icu_SetMode
//! \li Icu_DisableWakeup
//! \li Icu_EnableWakeup
//! \li Icu_SetActivationCondition
//! \li Icu_DisableNotification
//! \li Icu_EnableNotification
//! \li Icu_GetInputState
//! \li Icu_StartTimestamp
//! \li Icu_StopTimestamp
//! \li Icu_GetTimestampIndex
//! \li Icu_ResetEdgeCount
//! \li Icu_EnableEdgeCount
//! \li Icu_DisableEdgeCount
//! \li Icu_GetEdgeNumbers
//! \li Icu_StartSignalMeasurement
//! \li Icu_StopSignalMeasurement
//! \li Icu_GetTimeElapsed
//! \li Icu_GetDutyCycleValues
//! \li Icu_GetVersionInfo
//!
//!


//- Includes ------------------------------------------------------------------

// ARREF: AR4.0 ICU275
# include "Std_Types.h"

# define ICU_MEMMAP_H    "Icu_Cfg_MemMap.h"

# include "Icu_Types.h"

// ARREF: AR4.0 ICU256, AR4.0 ICU276, AR4.0 ICU244, do not include public header but directly this one
# include "EcuM_Cbk.h"   // for EcuM_WakeupSourceType

# include "Icu_Rb.h"
// ARREF: AR4.0 ICU245
# include "Icu_Cfg.h"    // needs EcuM_WakeupSourceType

// ARREF: AR4.0 ICU256, AR4.0 ICU276, AR4.0 ICU244, do not include public header but directly this one
//#if ((ICU_ENABLE_WAKEUP_API == STD_ON) || (ICU_DISABLE_WAKEUP_API == STD_ON))
//    #include "EcuM_Cbk.h"
//#endif

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION      (4)     //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION      (0)     //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION   (2)     //!< AUTOSAR revision version
//@}



/*******************************************************************************
**                      Global Macro Definitions                              **
*******************************************************************************/
//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379, BSW00407
//@{
# define ICU_VENDOR_ID                     (6)     //!< AUTOSAR vendor ID
# define ICU_MODULE_ID                     (122)   //!< AUTOSAR module ID
//@}

//! @name Software version
//! ARREF: BSW00318
//! Version of the vendor specific implementation of the module
//@{
# define ICU_SW_MAJOR_VERSION              (4)     //!< Software major version
# define ICU_SW_MINOR_VERSION              (22)    //!< Software minor version
# define ICU_SW_PATCH_VERSION              (0)     //!< Software patch version
//@}



//! @name Error IDs for reporting to DET
//! ARREF: ICU118
//@{
//! \brief DET error: API Icu_Init service called with wrong parameter
# define ICU_E_PARAM_CONFIG                 ((uint8) 0x0A)  //!< ARREF: AR4.0 ICU001
//! \brief DET error: API service used with an invalid channel identifier or
//! channel was not configured for the functionality of the calling API
# define ICU_E_PARAM_CHANNEL                ((uint8) 0x0B)  //!< ARREF: AR4.0 ICU272
//! \brief DET error: API service used with an invalid or not feasible activation
# define ICU_E_PARAM_ACTIVATION             ((uint8) 0x0C)  //!< ARREF: AR4.0 ICU264
//! \brief DET error: API service used with an invalid application-buffer pointer
# define ICU_E_PARAM_BUFFER_PTR             ((uint8) 0x0D)  //!< ARREF: AR4.0 ICU265
//! \brief DET error: API service used with an invalid buffer size
# define ICU_E_PARAM_BUFFER_SIZE            ((uint8) 0x0E)  //!< ARREF: AR4.0 ICU266
//! \brief DET error: API service Icu_SetMode used with an invalid mode
# define ICU_E_PARAM_MODE                   ((uint8) 0x0F)  //!< ARREF: AR4.0 ICU267
//! \brief DET error: API service used without module initialization
# define ICU_E_UNINIT                       ((uint8) 0x14)  //!< ARREF: AR4.0 ICU268
//! \brief DET error: API service Icu_StopTimestamp called on a channel which
//! was not started or already stopped
# define ICU_E_NOT_STARTED                  ((uint8) 0x15)  //!< ARREF: AR4.0 ICU269
//! \brief DET error: API service Icu_SetMode is called while a running operation
# define ICU_E_BUSY_OPERATION               ((uint8) 0x16)  //!< ARREF: AR4.0 ICU270
//! \brief DET error: API Icu_Init service called when the ICU driver and the
//! hardware are already initialized
# define ICU_E_ALREADY_INITIALIZED          ((uint8) 0x17)  //!< ARREF: AR4.0 ICU271
//! \brief DET error: API Icu_StartTimeStamp is called and the parameter
// NotifyInterval is invalid (e.g. 0, NotifyInterval < 1)
# define ICU_E_PARAM_NOTIFY_INTERVAL        ((uint8) 0x18)  //!< ARREF: AR4.0 ICU355
//! \brief DET error: API Icu_GetVersionInfo is called and the parameter
//! versioninfo is is invalid ( e.g. NULL )
# define ICU_E_PARAM_VINFO                  ((uint8) 0x19)  //!< ARREF: AR4.0 ICU357

// TODO ----------------------------------------------------------------
// Implementation specific, possibly move to Icu_6_LL.h!
// ARREF: ICU004
// Additional errors that are  detected because of specific implementation  and/or specific
// hardware properties  shall be  added in  the ICU  device specific  implementation specification.
// The classification and enumeration shall be compatible with the errors listed above.
//! \brief DET error: Edge number counter overflow in API Icu_GetEdgeNumbers
// ---------------------------------------------------------------------
# define ICU_E_EDGE_OVERFLOW               ((uint8) 0x1A)  //!< ARREF: ICU004
//@}


//- File checks ---------------------------------------------------------------

// ARREF: ICU005
// The Icu module shall avoid the integration of incompatible files by
// implementating the following version check of the header file.


# if (ICU_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and standard types file
#  if ((!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
         (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION)) || \
         (ICU_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR version numbers of Std_Types.h undefined or numbers of Pwm.h and Std_Types.h are different."
#  endif

    // Check this file and PWM types definiton header file
#  if ((!defined(ICU_AR_RELEASE_MAJOR_VERSION_TYPES_H)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION != ICU_AR_RELEASE_MAJOR_VERSION_TYPES_H) || \
         (!defined(ICU_AR_RELEASE_MINOR_VERSION_TYPES_H)) || \
         (ICU_AR_RELEASE_MINOR_VERSION != ICU_AR_RELEASE_MINOR_VERSION_TYPES_H))
#  error "AUTOSAR version numbers of Icu_Types.h undefined or numbers of Pwm.h and Icu_Types.h are different."
#  endif

    // Check if file and PWM configuration header file
#  if ((!defined(ICU_AR_RELEASE_MAJOR_VERSION_CFG_H)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION != ICU_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
         (!defined(ICU_AR_RELEASE_MINOR_VERSION_CFG_H)) || \
         (ICU_AR_RELEASE_MINOR_VERSION != ICU_AR_RELEASE_MINOR_VERSION_CFG_H))
#  error "AUTOSAR version numbers of Icu_Cfg.h undefined or numbers of Pwm.h and Icu_Cfg.h are different."
#  endif
# endif /* ICU_CFG_CHECK_AUTOSAR_VERSION */



/* #define for wakeup capable or not */
# define ICU_WAKEUPCAPABLE                      ((Icu_WakeupCapableType)1)
# define ICU_NOT_WAKEUPCAPABLE                  ((Icu_WakeupCapableType)0)


# define ICU_WAKEUP_NO_CALL           (0)
/* Define if wakeup call is configured for EcuM module */
# define ICU_WAKEUP_CALL_ECUM         (1U)

# define  ICU_START_SEC_CODE
# include ICU_MEMMAP_H

extern void Icu_Init( const Icu_ConfigType *ConfigPtr_pcst );

// Special function which validates given pointer to PB-config
extern Std_ReturnType Icu_RbMoInitCheck(const Icu_ConfigType* ConfigPtr_pcst);

# if (ICU_CFG_DE_INIT_API == STD_ON) /* ARREF: ICU092, AR4.0 ICU301, AR4.0 ICU234_Conf */
extern void Icu_DeInit( void );
# endif

# if ( ICU_CFG_SET_MODE_API == STD_ON) /* ARREF: ICU095, AR4.0 ICU303, AR4.0 ICU241_Conf */
extern void Icu_SetMode( Icu_ModeType Mode );
# endif

# if (ICU_CFG_DISABLE_WAKEUP_API == STD_ON) /* ARREF: ICU096, AR4.0 ICU306, AR4.0 ICU235_Conf */
extern void Icu_DisableWakeup( Icu_ChannelType ChannelNumber_uo );
# endif

# if ( ICU_CFG_ENABLE_WAKEUP_API == STD_ON) /* ARREF: ICU097, AR4.0 ICU308, AR4.0 ICU236_Conf */
extern void Icu_EnableWakeup( Icu_ChannelType ChannelNumber_uo );
# endif


# if (ICU_CFG_WAKEUP_FUNCTIONALITY_API == STD_ON) /* AR4.0 ICU362, AR4.0 ICU355_Conf */
extern void Icu_CheckWakeup( EcuM_WakeupSourceType WakeupSource );
# endif /* ICU_WAKEUP_FUNCTIONALITY_API */

extern void Icu_SetActivationCondition( Icu_ChannelType ChannelNumber_uo, Icu_ActivationType Activation );

extern void Icu_DisableNotification( Icu_ChannelType ChannelNumber_uo );

extern void Icu_EnableNotification( Icu_ChannelType ChannelNumber_uo );

# if (ICU_CFG_GET_INPUT_STATE_API == STD_ON) /* ARREF: ICU122, AR4.0 ICU315, AR4.0 ICU238_Conf */
extern Icu_InputStateType Icu_GetInputState( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU098, AR4.0 ICU321, AR4.0 ICU123_Conf */
extern void Icu_StartTimestamp( Icu_ChannelType ChannelNumber_uo, Icu_ValueType *BufferPtr, uint16 BufferSize, uint16 NotifyInterval );
# endif

# if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU099, AR4.0 ICU323, AR4.0 ICU123_Conf */
extern void Icu_StopTimestamp( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_TIMESTAMP_API == STD_ON) /* ARREF: ICU100, AR4.0 ICU325, AR4.0 ICU123_Conf */
extern Icu_IndexType Icu_GetTimestampIndex( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_COUNT_API ==STD_ON) /* ARREF: ICU101, AR4.0 ICU327, AR4.0 ICU124_Conf */
extern void Icu_ResetEdgeCount( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_COUNT_API ==STD_ON) /* ARREF: ICU102, AR4.0 ICU329, AR4.0 ICU124_Conf */
extern void Icu_EnableEdgeCount( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_COUNT_API ==STD_ON) /* ARREF: AR4.0 ICU369, AR4.0 ICU370 */
extern void Icu_DisableEdgeCount( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_COUNT_API == STD_ON) /* ARREF: AR4.0 ICU374, AR4.0 ICU375 */
extern Icu_EdgeNumberType Icu_GetEdgeNumbers( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_GET_TIME_ELAPSED_API == STD_ON) /* ARREF: ICU103, AR4.0 ICU331, AR4.0 ICU124_Conf */
extern Icu_ValueType Icu_GetTimeElapsed( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_GET_DUTY_CYCLE_VALUES_API == STD_ON) /* ARREF: ICU104, AR4.0 ICU333, AR4.0 ICU124_Conf */
extern void Icu_GetDutyCycleValues( Icu_ChannelType ChannelNumber_uo, Icu_DutyCycleType *DutyCycleValues );
# endif

# if (ICU_CFG_GET_VERSION_INFO_API == STD_ON) /* ARREF: ICU142, AR4.0 ICU335, AR4.0 ICU242_Conf */
extern void Icu_GetVersionInfo( Std_VersionInfoType* versioninfo );
# endif

# if (ICU_CFG_SIGNAL_MEASUREMENT_API == STD_ON) /* ARREF: ICU145, AR4.0 ICU337, AR4.0 ICU239_Conf */
extern void Icu_StartSignalMeasurement( Icu_ChannelType ChannelNumber_uo );
# endif


# if (ICU_CFG_SIGNAL_MEASUREMENT_API == STD_ON) /* ARREF: ICU105, AR4.0 ICU341, AR4.0 ICU239_Conf */
extern void Icu_StopSignalMeasurement( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_DETECT_API == STD_ON) /* ARREF: ICU106, AR4.0 ICU345, AR4.0 ICU237_Conf */
extern void Icu_EnableEdgeDetection( Icu_ChannelType ChannelNumber_uo );
# endif

# if (ICU_CFG_EDGE_DETECT_API == STD_ON)
extern void Icu_DisableEdgeDetection( Icu_ChannelType ChannelNumber_uo );
# endif

# define  ICU_STOP_SEC_CODE
# include ICU_MEMMAP_H

# define  ICU_START_SEC_CODE_FAST
# include ICU_MEMMAP_H
extern void Icu_Generic_Isr(Icu_ChannelType ChannelNumber_uo);
# define  ICU_STOP_SEC_CODE_FAST
# include ICU_MEMMAP_H


#endif /* ICU_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
