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
//! \file Pwm_Cfg.h
//! \brief Pre-compile time configuration header file of the PWM driver
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This file allows to configure the
//! PWM (pre-compile time).
//-----------------------------------------------------------------------------



#ifndef PWM_CFG_H
#define PWM_CFG_H


//- Includes ------------------------------------------------------------------
#include "rba_Gtm.h"  // for type definitions

//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define PWM_VENDOR_ID_CFG_H          (6)      //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define PWM_AR_RELEASE_MAJOR_VERSION_CFG_H      (4)   //!< AUTOSAR major version
#define PWM_AR_RELEASE_MINOR_VERSION_CFG_H      (0)   //!< AUTOSAR minor version
#define PWM_AR_RELEASE_REVISION_VERSION_CFG_H   (2)   //!< AUTOSAR revision version
//@}

//! @name Variant switch
//! Configuration options: \n
//! STD_ON: Variant pre-compile time is selected \n
//! STD_OFF: Variant post-build is selected \n
//! ARREF: PWM077, PWM079
//@{
#define PWM_CFG_PRECOMPILE_SUPPORT   (STD_OFF) //!< PWM driver variant switch
//@}

//! @name File checking switches
//! Switch for enabling AR file version checking \n
//! Configuration options: \n
//! STD_ON: Respective AR file versions are checked. In case of a missmatch an
//!         error is reported during compilaton. \n
//! STD_OFF: Versions are not checked. Use this option, for example, if you want
//!          to mix AUTOSAR versions.
//@{
#define PWM_CFG_CHECK_AUTOSAR_VERSION   (STD_ON) //!< PWM driver AR interface check
//@}

//! \brief Specifies the Instance Id of this module instance. If only one
//!        instance is present it shall have the Id 0. \n
//! ARREF: AR 4.0 PWM139_Conf \n
//! AR name: PwmIndex \n
//! Configuration options: \n
//! Set to 0 for this implementation.
#define PWM_CFG_INDEX                           ((uint8) 0)

//! @name PwmGeneral
//! ARREF: AR 4.0 PWM004_Conf

#define PWM_CFG_DEV_ERROR_DETECT                 (STD_ON)
#define PWM_CFG_DUTYCYCLE_UPDATED_ENDPERIOD      (STD_ON)
#define PWM_CFG_PERIOD_UPDATED_ENDPERIOD         (STD_ON)
#define PWM_CFG_NOTIFICATION_SUPPORTED           (STD_ON)
#define PWM_CFG_VERSION_INFO_API                 (STD_ON)
#define PWM_CFG_DE_INIT_API                      (STD_ON)
#define PWM_CFG_SET_DUTY_CYCLE_API               (STD_ON)
#define PWM_CFG_SET_PERIOD_AND_DUTY_API          (STD_ON)
#define PWM_CFG_SET_OUTPUT_TO_IDLE_API           (STD_ON)
#define PWM_CFG_GET_OUTPUT_STATE_API             (STD_ON)
#define PWM_RB_CFG_ENABLE_MEDC17_LEGACY          (STD_ON)


//! @name PWM hardware peripheral modules
//! \brief Definition of hardware peripheral modules which are actually used
//!        to realized the PWM functionality
#define PWM_CFG_HW_GTM_USED      (STD_ON) //!< HW timer peripheral GTM is used
#define PWM_CFG_HW_TAUJ_USED     (STD_OFF) //!< HW timer peripheral TAUJ is not used
//@}


//! @name PWM hardware peripheral module initialization macro
//! \brief Definition of the hardware peripheral module specific PWM
//!        initialization functions to be called in Pwm_Init
#define PWM_CFG_HW_TIMER_INIT(CONFIG_PTR) do                              \
                                          {                               \
                                              Pwm_GtmInit(CONFIG_PTR); \
                                          } while(0)
//@}


//! @name PWM hardware peripheral module de-initialization macro
//! \brief Definition of the hardware peripheral module specific PWM
//!        de-initialization functions to be called in Pwm_DeInit
#define PWM_CFG_HW_TIMER_DEINIT() do                      \
                                  {                       \
                                      Pwm_GtmDeInit(); \
                                  } while(0)
//@}


//- File checks ---------------------------------------------------------------



//- Typedefs ------------------------------------------------------------------

// Configuration dependent type definitions

typedef enum
{
  GTM_XTOM_UNUSED, //!< unused mark
  GTM_TOM,         //!< 16bit register GTM
  GTM_ATOM         //!< 24bit register GTM
} Pwm_Prv_HwTimerFeature_ten;


// TODO: List available HW timer modules
//! \brief HW timer peripheral enum
typedef enum
{
# if (PWM_CFG_HW_GTM_USED == STD_ON)
    Pwm_Prv_HwGtm_e,                //!< TODO: Timer peripheral GTM
# endif /* PWM_CFG_HW_GTM_USED */

# if (PWM_CFG_HW_TAUJ_USED == STD_ON)
    Pwm_Prv_HwTauj_e,                //!< TODO: Timer peripheral TAUJ
# endif /* PWM_CFG_HW_TAUJ_USED */

    Pwm_Prv_HwTimerEndList_e           //!< End of timer peripheral list
} Pwm_Prv_HwTimer_ten;

//! \brief Shift channel structure type
typedef struct
{
    uint32 slave_id;
    uint32 offset;
    boolean manual_start;
} Pwm_ShiftChanInfo_tst;

//! \brief Shift container structure type for master signals
typedef struct
{
    const Pwm_ShiftChanInfo_tst *Pwm_Cfg_ShiftChanInfo_pst;
    const uint8 Pwm_Cfg_ShiftChanNum_cu8;
} Pwm_ShiftConfig_tst;

//! \brief Pwm_ChannelBufferType for runtime signal values
typedef struct
{
    uint32 period;
    uint32 pulse;
    uint32 period_old;
    uint32 pulse_old;
    uint32 next_period_distance;
    uint32 tb0_new_sr;
    uint32 slave_offset;
    Pwm_EdgeNotificationType NotificationEdge;
    Pwm_ChannelType master_id;
    boolean NotificationEnable;
    boolean ChanStop;
    uint8  immediate;
} Pwm_ChannelBufferType_tst;



//! \brief Configuration of an individual PWM channel \n
//! AR Name: PwmChannel{PwmChannelConfiguration} \n
//! Pwm_Prv_ChannelConfig_tst includes specific characteristics of a logical
//! PWM channel. \n
//! ARREF: PWM061 \n
//! ARREF: AR 3.1 PWM027 \n
//! ARREF: AR 4.0 PWM027_Conf
typedef struct
{
  // ----------------------
  // Mandatory parameters:
  // ----------------------

# if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
  //! \brief Notification function pointer \n
  //! Definition of the Callback function. \n
  //! AR Name: PwmNotification {Pwm_Notification} \n
  //! Default value: ((void *)0)
  //! ARREF: PWM105
  //! ARREF: AR 3.1 PWM123 \n
  //! ARREF: AR 4.0 PWM123_Conf
  const Pwm_ChannelNotification_tpfct Pwm_Cfg_ChannelNotification_cpfct;
# endif /* PWM_CFG_NOTIFICATION_SUPPORTED */

  //! \brief Assigned HW peripheral for this logical PWM channel
  //! Range: See Pwm_Prv_HwTimer_ten
  const Pwm_Prv_HwTimer_ten           Pwm_Cfg_HwTimerPeripheralOfChannel_en;

  //! \brief Index of channel within timer unit Pwm array
  const Pwm_ChannelType               Pwm_Cfg_HwTimerChannelIndex_uo;

  //! \brief Specifies whether the respective channel in the configuration set
  //!        is actually used or not \n
  //! TRUE: Configured channel is used/active in the configuration set \n
  //! FALSE:  Configured channel is unused/inactive in the configuration set
  const boolean                       Pwm_Cfg_ChannelIsUsed_b;

  //! \brief Default value for period \n
  //! Value of period used for initialization (in seconds for configuration,
  //! ticks in implementaion). \n
  //! AR Name: PwmPeriodDefault {PWM_PERIOD_DEFAULT} \n
  //! Range: 0 ... inf (for configuration, upper limit actually depends on
  //! peripheral)
  //! ARREF: AR 3.1 PWM124 \n
  //! ARREF: AR 4.0 PWM124_Conf
  const Pwm_PeriodType                Pwm_Cfg_DefaultPeriodValue_cuo;

  //! \brief Default value for duty cycle given as pulse time\n
  //! Value of pulse time used for initialization [ticks]
  //! Range: 0 ... period value [ticks]
  //! ARREF: AR 3.1 PWM121 \n
  //! ARREF: AR 4.0 PWM138_Conf
  const Pwm_PeriodType                Pwm_Cfg_DefaultDutyCycleValue_cu16;

  //! \brief Polarity/active state of PWM (high or low) \n
  //! Defines the starting polarity of each PWM channel. \n
  //! AR Name: PwmPolarity {PWM_POLARITY} \n
  //! Range: PWM_LOW, PWM_HIGH
  //! ARREF: AR 3.1 PWM125 \n
  //! ARREF: AR 4.0 PWM125_Conf
  const Pwm_OutputStateType           Pwm_Cfg_PolarityValue_cen;

  //! \brief Idle state (high or low) of PWM \n
  //! The parameter PWM_IDLE_STATE represents the output state of the PWM after
  //! the signal is stopped (e.g. call of Pwm_SetOutputToIdle). \n
  //! AR Name: PwmIdleState {PWM_IDLE_STATE} \n
  //! Range: PWM_LOW, PWM_HIGH
  //! ARREF: AR 3.1 PWM122 \n
  //! ARREF: AR 4.0 PWM122_Conf
  const Pwm_OutputStateType           Pwm_Cfg_IdleStateValue_cen;

  //! \brief Class of PWM Channel with implementation type
  //!        Pwm_ChannelClassType \n
  //! AR Name: PwmChannelClass {PWM_CHANNEL_CLASS} \n
  //! Range:
  //! \li PWM_VARIABLE_PERIOD
  //! \li PWM_FIXED_PERIOD
  //! \li PWM_FIXED_PERIOD_SHIFTED (if supported by hardware) \n
  //! ARREF: AR 3.1 PWM120 \n
  //! ARREF: AR 4.0 PWM137_Conf
  const Pwm_ChannelClassType          Pwm_Cfg_ChannelClassValue_cen;

  //! \brief pointer to Shift container structure for master signals
  const Pwm_ShiftConfig_tst* const    Pwm_Cfg_ShiftContainer_cpcst;

  // ----------------------
  // Optional parameters (if supported by hardware):
  // ----------------------

  // Possible examples are:
  // - Channel phase shift
  // - Reference channel for phase shift
  // - Microcontroller specific channel properties
  //
  // These parameters are defined in the low level driver portion!

} Pwm_Prv_ChannelConfig_tst;

// - Microcontroller specific channel properties
//
// These parameters are defined in the low level driver portion!

typedef union
{
    // first element used as dummy write target for rba_Gtm_xxx id in Cfg, sizeof enum = uint32
    uint32             Pwm_Cfg_WriteId_u32;
    rba_Gtm_TomId_ten  Pwm_Prv_TomId_en;     // Tom signal name
    rba_Gtm_AtomId_ten Pwm_Prv_AtomId_en;    // Atom signal name
} Pwm_Prv_GtmChanId_tun;

//! \brief Microcontroller specific channel properties \n
typedef struct
{
    //! \brief Timer Hw Module for feature set (16bit, 24bit, ...) \n
    //! Possible values TOM, ATOM:
    const Pwm_Prv_HwTimerFeature_ten  Pwm_Cfg_TimerFeature_cen;

    //! \brief channel id used in timer peripheral GTM, Tom_ten or Atom_ten \n
    //! Possible values rba_Gtm_Tom_<signal name>, rba_Gtm_Atom_<signal name>:
    const Pwm_Prv_GtmChanId_tun  Pwm_Prv_GtmChanId_cun;

    //! store the clock resolution here: [ns]
    const uint32  Pwm_Prv_GtmClockRes_cu32;

} Pwm_Prv_GtmChannelConfig_tst;


//! \brief Pwm_ConfigType is the type of data structure containing the
//!        initialization data for the PWM driver \n
//! ARREF: PWM111
typedef struct
{
  //! \brief Number of configured channels
  Pwm_ChannelType Pwm_Cfg_NumberOfChannels_uo;

  //! \brief General properties of the configured channels
  const Pwm_Prv_ChannelConfig_tst* const Pwm_Cfg_Channels_cpcst;

# if (PWM_CFG_HW_GTM_USED == STD_ON)
  //! \brief Timer X specific properties of configured channels of timer X
  const Pwm_Prv_GtmChannelConfig_tst* const   Pwm_Cfg_GtmChannel_cpcst;
  //! \brief
  uint32 Pwm_Cfg_StartOffsetEnable_u32;
# endif

# if (PWM_CFG_HW_TAUJ_USED == STD_ON)
  //! \brief Timer X specific properties of configured channels of timer X
  const Pwm_Prv_TaujPwmChannelConfig_tst* const   Pwm_Cfg_TaujChannel_cpcst;
# endif

} Pwm_ConfigType;


//- Variables -----------------------------------------------------------------

#define  PWM_START_SEC_CONST_32
#include PWM_MEMMAP_H
// Function pointer interface on a per HW timer peripheral basis
extern const Pwm_Prv_HwTimerApi_tst Pwm_Prv_HwTimer_cast[Pwm_Prv_HwTimerEndList_e];
#define  PWM_STOP_SEC_CONST_32
#include PWM_MEMMAP_H

#define  PWM_START_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H
extern Pwm_ChannelBufferType_tst Pwm_PBcfg_ChannelBuffer_ast[];
#define  PWM_STOP_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H

#define PwmConf_PwmChannel_Adc_Trigger_Background 0
#define PwmConf_PwmChannel_EngSpd_O_P            1
#define PwmConf_PwmChannel_Fan0_O_P              2
#define PwmConf_PwmChannel_KPE_O_P               3
#define PwmConf_PwmChannel_P_TEV                 4
#define PwmConf_PwmChannel_PortPhaIntkB1         5
#define PwmConf_PwmChannel_ThrVlv_O_T_B1         6
#define PwmConf_PwmChannel_TrbCh_O_T_B1          7
#define PwmConf_PwmChannel_rba_IoExtCj135_Clock  8

#define PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS  9
#define PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS 9

/* Bit coded channel enable for StartOffset feature */
#define PWM_CFG_PB_STARTOFFSET_CHANNEL_ENABLE_4CYL   0

/* Offset value [ns] of channels with StartOffset=enabled */

/* If one PWM_CENTER_ALIGNED is found, API SetGroup() is set to PWM_CENTER_ALIGNED */
#define PWM_CFG_SETGROUP_CENTER_ALIGNED 0


#define  PWM_START_SEC_CONST_32
#include PWM_MEMMAP_H

#define Pwm_Config                               PwmChannelConfigSet_4Cyl

extern const Pwm_ConfigType PwmChannelConfigSet_4Cyl;

#if (PWM_CFG_PRECOMPILE_SUPPORT == STD_ON)
    // Pre-compile time PWM configuration set structure
    extern const Pwm_ConfigType Pwm_Cfg_ConfigInit_cst;
#endif

#define  PWM_STOP_SEC_CONST_32
#include PWM_MEMMAP_H

#endif /* PWM_CFG_H */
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
