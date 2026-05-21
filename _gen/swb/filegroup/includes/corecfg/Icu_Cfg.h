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
//! \file Icu_Cfg.h
//! \brief Pre-compile time configuration header file of the ICU driver
//!
//! \par Module Description
//! The ICU driver provides functions for initialization and control of the
//! microcontroller internal ICU (Pulse Width Modulation) stage. The ICU module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This file allows to configure the
//! ICU (pre-compile time).
//-----------------------------------------------------------------------------



#ifndef ICU_CFG_H
#define ICU_CFG_H


//- Includes ------------------------------------------------------------------
#include "rba_Gtm.h"  // for type definitions

//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define ICU_VENDOR_ID_CFG_H          (6)      //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION_CFG_H      (4)   //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION_CFG_H      (0)   //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION_CFG_H   (2)   //!< AUTOSAR revision version
//@}


//! @name Variant switch
//! Configuration options: \n
//! STD_ON: Variant pre-compile time is selected \n
//! STD_OFF: Variant post-build is selected \n
//! ARREF:
//@{
#define ICU_CFG_PRECOMPILE_SUPPORT   (STD_OFF)
//@}

//! @name File checking switches
//! Switch for enabling AR file version checking \n
//! Configuration options: \n
//! STD_ON: Respective AR file versions are checked. In case of a missmatch an
//!         error is reported during compilaton. \n
//! STD_OFF: Versions are not checked. Use this option, for example, if you want
//!          to mix AUTOSAR versions.
//@{
#define ICU_CFG_CHECK_AUTOSAR_VERSION    (STD_ON)  //!< Enable/disable AUTOSAR version checking
//@}



//! @name IcuGeneralConfiguration
//! ARREF: AR3.1 ICU026
//! ARREF: AR4.0 ICU026_Conf

#define ICU_CFG_DEV_ERROR_DETECT                 (STD_ON)
#define ICU_CFG_REPORT_WAKEUP_SOURCE             (STD_ON)
#define ICU_CFG_DE_INIT_API                      (STD_ON)
#define ICU_CFG_DISABLE_WAKEUP_API               (STD_ON)
#define ICU_CFG_EDGE_COUNT_API                   (STD_ON)
#define ICU_CFG_EDGE_DETECT_API                  (STD_ON)
#define ICU_CFG_ENABLE_WAKEUP_API                (STD_ON)
#define ICU_CFG_GET_DUTY_CYCLE_VALUES_API        (STD_ON)
#define ICU_CFG_GET_INPUT_STATE_API              (STD_ON)
#define ICU_CFG_GET_TIME_ELAPSED_API             (STD_ON)
#define ICU_CFG_SET_MODE_API                     (STD_ON)
#define ICU_CFG_SIGNAL_MEASUREMENT_API           (STD_ON)
#define ICU_CFG_TIMESTAMP_API                    (STD_ON)
#define ICU_CFG_GET_VERSION_INFO_API             (STD_ON)
#define ICU_CFG_WAKEUP_FUNCTIONALITY_API         (STD_ON)
#define ICU_CFG_INDEX                            0


//! @name ICU hardware peripheral modules
//! \brief Definition of hardware peripheral modules which are actually used
//!        to realized the ICU functionality
#define ICU_CFG_HW_GTM_USED      (STD_ON) //!< HW timer peripheral GTM is used
#define ICU_CFG_HW_TAUJ_USED     (STD_OFF) //!< HW timer peripheral TAUJ is not used
//@}


//! @name ICU hardware peripheral module initialization macro
//! \brief Definition of the hardware peripheral module specific ICU
//!        initialization functions to be called in Icu_Init
#define ICU_CFG_HW_TIMER_INIT(CONFIG_PTR) do                              \
                                          {                               \
                                              Icu_GtmInit(CONFIG_PTR); \
                                          } while(0)
//@}


//! @name ICU hardware peripheral module de-initialization macro
//! \brief Definition of the hardware peripheral module specific ICU
//!        de-initialization functions to be called in Icu_DeInit
#define ICU_CFG_HW_TIMER_DEINIT() do                      \
                                  {                       \
                                      Icu_GtmDeInit(); \
                                  } while(0)
//@}


//- File checks ---------------------------------------------------------------



//- Typedefs ------------------------------------------------------------------

// Configuration dependent type definitions

typedef enum
{
  GTM_TIM_UNUSED, //!< unused mark
  GTM_TIM         //!< 24bit register GTM
} Icu_Prv_HwTimerFeature_ten;


// TODO: List available HW timer modules
//! \brief HW timer peripheral enum
typedef enum
{
# if (ICU_CFG_HW_GTM_USED == STD_ON)
    Icu_Prv_HwGtm_e,                //!< TODO: Timer peripheral GTM
# endif /* ICU_CFG_HW_GTM_USED */

# if (ICU_CFG_HW_TAUJ_USED == STD_ON)
    Icu_Prv_HwTauj_e,                //!< TODO: Timer peripheral TAUJ
# endif /* ICU_CFG_HW_TAUJ_USED */

    Icu_Prv_HwTimerEndList_e           //!< End of timer peripheral list
} Icu_Prv_HwTimer_ten;

//! \brief Icu_ChannelBufferType for runtime signal values
typedef struct
{
    uint16 NotifyInterval;
    uint16 MeasurementIndex;       // bufferindex or measurement counter
    uint32 *BufferPtr;
    uint32 tiEdgeStamp_u32;
    uint16 BufferSize;
    boolean MeasurementEnable;        // activated timestamp, measurement, edgedetect, edgecount
    boolean NotificationEnable;             //
    Icu_ActivationType    ActivationEdge_en;
    Icu_InputStateType    InputState_en;
} Icu_ChannelBufferType_tst;

/*
  Wakeup Capable Channels
*/
/* The following type informs whether the channel is wakeup capable or not*/
typedef boolean Icu_WakeupCapableType;

/* ICU126: container for wakeup channels */
typedef struct
{
  /* The following parameter will be used to provide the wakeup reason value.
    The type EcuM_WakeupSourceType should have been declared in EcuM.h      */
  EcuM_WakeupSourceType  Icu_Cfg_ChannelWakeupInfo;
} Icu_WakeupType;


/* ICU...: container for  */
typedef struct
{
    Icu_ChannelNotification_tpfct Icu_Cfg_SignalNotification_pfct;
} Icu_SignalEdgeDetectionType;

/* ICU...: container for  */
typedef struct
{
    Icu_SignalMeasurementPropertyType Icu_Cfg_SignalMeasurementProperty_en;
} Icu_SignalMeasurementType;

/* ICU...: container for  */
typedef struct
{
    Icu_TimestampBufferType Icu_Cfg_TimestampBuffer_en;
    Icu_ChannelNotification_tpfct Icu_Cfg_TimestampNotification_pfct;
} Icu_TimestampMeasurementType;


//! \brief Configuration of an individual ICU channel \n
//! AR Name: IcuChannel{IcuChannelConfiguration} \n
//! Icu_Prv_ChannelConfig_tst includes specific characteristics of a logical
//! ICU channel. \n
//! ARREF: ICU061 \n
//! ARREF: AR 3.1 ICU027 \n
//! ARREF: AR 4.0 ICU027_Conf
typedef struct
{
    // ----------------------
    // Mandatory parameters:
    // ----------------------

    //! \brief Assigned HW peripheral for this logical ICU channel
    //! Range: See Icu_Prv_HwTimer_ten
    const Icu_Prv_HwTimer_ten           Icu_Cfg_HwTimerPeripheralOfChannel_en;

    //! \brief Index of channel within timer unit Icu array
    const Icu_ChannelType               Icu_Cfg_HwTimerChannelIndex_uo;

    //! \brief Specifies whether the respective channel in the configuration set
    //!        is actually used or not \n
    //! TRUE: Configured channel is used/active in the configuration set \n
    //! FALSE:  Configured channel is unused/inactive in the configuration set
    const boolean                       Icu_Cfg_ChannelIsUsed_b;


    //! \brief measurement mode of this channel \n
    //! Value of duty cycle used for initialization where 0 represents 0% and
    //! 0x8000 represents 100% \n
    //! AR Name: IcuMeasurementMode \n
    //! ICU_MODE_EDGE_COUNTER
    //! ICU_MODE_SIGNAL_EDGE_DETECT
    //! ICU_MODE_SIGNAL_MEASUREMENT
    //! ICU_MODE_TIMESTAMP
    const Icu_MeasurementModeType       Icu_Cfg_MeasurementMode_cen;

    const Icu_WakeupCapableType         Icu_Cfg_WakeupCapable_b;

    const Icu_WakeupType*               Icu_Cfg_WakeupInfo_pcst;

    const Icu_SignalEdgeDetectionType*  Icu_Cfg_SignalEdgeDetection_pcst;

    const Icu_SignalMeasurementType*    Icu_Cfg_SignalMeasurement_pcst;

    const Icu_TimestampMeasurementType* Icu_Cfg_TimestampMeasurement_pcst;

    //! \brief maximum valid range of input period \n
    //! Used to check error status MAX_PERIOD_VIOLATION. \n
    //! Can be removed when Gtm timeout unit (TDU) is implemented for period edge event only
    const uint32 Icu_MaxPeriod_u32;

    // ----------------------
    // Optional parameters (if supported by hardware):
    // ----------------------
    // These parameters are defined in the low level driver portion!

} Icu_Prv_ChannelConfig_tst;


//! \brief Microcontroller specific channel properties \n
typedef struct
{
    //! \brief Timer Hw Module for feature set (16bit, 24bit, ...) \n
    //! Possible values TIM:
    const Icu_Prv_HwTimerFeature_ten  Icu_Cfg_TimerFeature_cen;

    //! \brief channel id used in timer peripheral GTM, Tim_ten \n
    //! Possible values rba_Gtm_Tim_<signal name>:
    const rba_Gtm_TimId_ten  Icu_Prv_GtmChanId_en;

    //! store the clock resolution here: clk0 [25ns] or clk2 [400ns] ticks
    const uint16  Icu_Prv_GtmClockRes_cu16;
} Icu_Prv_GtmChannelConfig_tst;


//! \brief Icu_ConfigType is the type of data structure containing the
//!        initialization data for the ICU driver \n
//! ARREF: ICU111
typedef struct
{
  //! \brief Number of configured channels
  Icu_ChannelType Icu_Cfg_NumberOfChannels_uo;

  //! \brief General properties of the configured channels
  const Icu_Prv_ChannelConfig_tst* const Icu_Cfg_Channels_cpcst;

# if (ICU_CFG_HW_GTM_USED == STD_ON)
  //! \brief Timer X specific properties of configured channels of timer X
  const Icu_Prv_GtmChannelConfig_tst* const   Icu_Cfg_GtmChannel_cpcst;
# endif

# if (ICU_CFG_HW_TAUJ_USED == STD_ON)
  //! \brief Timer X specific properties of configured channels of timer X
  const Icu_Prv_TaujIcuChannelConfig_tst* const   Icu_Cfg_TaujChannel_cpcst;
# endif

} Icu_ConfigType;


//- Variables -----------------------------------------------------------------

#define  ICU_START_SEC_CONST_32
#include ICU_MEMMAP_H
// Function pointer interface on a per HW timer peripheral basis
extern const Icu_Prv_HwTimerApi_tst Icu_Prv_HwTimer_cast[Icu_Prv_HwTimerEndList_e];
#define  ICU_STOP_SEC_CONST_32
#include ICU_MEMMAP_H

#define  ICU_START_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H
extern Icu_ChannelBufferType_tst Icu_PBcfg_ChannelBuffer_ast[];
#define  ICU_STOP_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H

#define IcuConf_IcuChannel_E_F_FETH              0
#define IcuConf_IcuChannel_E_F_HFM1              1
#define IcuConf_IcuChannel_GbxNPos_I_P           2

#define ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS  3
#define ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS 3

/* Configured signal filter time [us] */
#define ICU_FILTER_E_F_FETH_4Cyl                 50
#define ICU_FILTER_E_F_HFM1_4Cyl                 50
#define ICU_FILTER_GbxNPos_I_P_4Cyl              10



#define  ICU_START_SEC_CONST_32
#include ICU_MEMMAP_H

#define Icu_Config                               IcuConfigSet_4Cyl

extern const Icu_ConfigType IcuConfigSet_4Cyl;

#if (ICU_CFG_PRECOMPILE_SUPPORT == STD_ON)
    // Pre-compile time ICU configuration set structure
    extern const Icu_ConfigType Icu_Cfg_ConfigInit_cst;
#endif

#define  ICU_STOP_SEC_CONST_32
#include ICU_MEMMAP_H

#endif /* ICU_CFG_H */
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
