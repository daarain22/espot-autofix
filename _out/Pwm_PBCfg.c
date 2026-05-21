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
//! \file Pwm_PBcfg.c
//! \brief Post-build time configuration file of the PWM driver
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This files allows to configure
//! the PWM.
//-----------------------------------------------------------------------------



//- Includes ------------------------------------------------------------------

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075f
#include "Pwm.h"

// Include private PWM header (microcontroller hardware specific PWM
// driver etc.)
#include "Pwm_Prv.h"
#include "Pwm_Cbk.h"


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define PWM_VENDOR_ID_PB_CFG_C          (6)      //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define PWM_AR_RELEASE_MAJOR_VERSION_PB_CFG_C     (4) //!< AUTOSAR major version
#define PWM_AR_RELEASE_MINOR_VERSION_PB_CFG_C     (0) //!< AUTOSAR minor version
#define PWM_AR_RELEASE_REVISION_VERSION_PB_CFG_C  (2) //!< AUTOSAR revision version
//@}

//- File checks ---------------------------------------------------------------

// Inter module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: PWM029

#if (PWM_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and PWM header file
# if ((!defined(PWM_AR_RELEASE_MAJOR_VERSION)) || \
         (PWM_AR_RELEASE_MAJOR_VERSION_PB_CFG_C != PWM_AR_RELEASE_MAJOR_VERSION) || \
         (!defined(PWM_AR_RELEASE_MINOR_VERSION)) || \
         (PWM_AR_RELEASE_MINOR_VERSION_PB_CFG_C != PWM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR version numbers of Pwm.h undefined or numbers of Pwm_PBcfg.c and Pwm.h are different."
# endif
#endif // PWM_CFG_CHECK_AUTOSAR_VERSION


//- Typedefs ------------------------------------------------------------------



//- Variables -----------------------------------------------------------------


// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075f
#define  PWM_START_SEC_CONST_32
#include PWM_MEMMAP_H
//! \brief Function pointer interface on a per HW timer peripheral basis
const Pwm_Prv_HwTimerApi_tst Pwm_Prv_HwTimer_cast[Pwm_Prv_HwTimerEndList_e] =
{
#if (PWM_CFG_HW_GTM_USED == STD_ON)
    {
    &Pwm_GtmSetDutyCycle,
    &Pwm_GtmSetPeriodAndDuty,
    &Pwm_GtmSetOutputToIdle,
    &Pwm_GtmGetOutputState,
    &Pwm_GtmDisableNotification,
    &Pwm_GtmEnableNotification
    },
#endif
};
#define  PWM_STOP_SEC_CONST_32
#include PWM_MEMMAP_H


//- Functions -----------------------------------------------------------------

#define  PWM_START_SEC_CODE_FAST
#include PWM_MEMMAP_H
// As a preparation all signals with a configured notification function get their OS routine here
// Implicit naming convention for interrupt service routine: Pwm_<shortname>_Isr_Proc

#define  PWM_STOP_SEC_CODE_FAST
#include PWM_MEMMAP_H

#define  PWM_START_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H
#if (PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS > 0)
// init values of runtime buffer depend on postbuild config and will be filled during init
Pwm_ChannelBufferType_tst Pwm_PBcfg_ChannelBuffer_ast[PWM_CFG_PB_NUMBER_OF_LOGIC_GTM_PWM_CHANNELS] =
{ // period, pulse, per_old, pul_old, next_per, tb0, offset, notification,      master, notif_enable, stop, immediate
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 },
   { 0,      0,     0,       0,       0,        0,     0,    PWM_RB_INVALID_EDGE,    0,      FALSE,  FALSE,    0 }
};
#else
Pwm_ChannelBufferType_tst Pwm_PBcfg_ChannelBuffer_ast[1] =
{{ 0, 0, 0, 0, 0, 0, 0, PWM_RB_INVALID_EDGE, 0, FALSE, FALSE, 0 }};
#endif


#define  PWM_STOP_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H

#define  PWM_START_SEC_CONST_32
#include PWM_MEMMAP_H
//- structures for PWM_FIXED_PERIOD_SHIFTED ------------------------------------


//------------------------------------- structures for PWM_FIXED_PERIOD_SHIFTED 

static const Pwm_Prv_ChannelConfig_tst Pwm_Cfg_PbChannelConfig_4Cyl_cast[PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS] =
{
    //  Notification function pointer
    //  HW peripheral  HW peripheral  Channel used/  Default/init    Default/init DC  Polarity              Idle state            Channel class        Shift information
    //                 channel index     active?     period [ticks]  pulse [ticks]
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    0,          TRUE,          40000,            20000,   PWM_LOW,              PWM_LOW,             PWM_FIXED_PERIOD,     NULL_PTR   },  // Adc_Trigger_Background
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    1,          TRUE,          72000,            36000,   PWM_HIGH,             PWM_HIGH,            PWM_VARIABLE_PERIOD,  NULL_PTR   },  // EngSpd_O_P
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    2,          TRUE,           6250,                0,   PWM_HIGH,             PWM_HIGH,            PWM_VARIABLE_PERIOD,  NULL_PTR   },  // Fan0_O_P
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    3,          TRUE,           7812,                0,   PWM_HIGH,             PWM_HIGH,            PWM_FIXED_PERIOD,     NULL_PTR   },  // KPE_O_P
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    4,          TRUE,           3125,                0,   PWM_LOW,              PWM_HIGH,            PWM_VARIABLE_PERIOD,  NULL_PTR   },  // P_TEV
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    5,          TRUE,          10000,                0,   PWM_LOW,              PWM_HIGH,            PWM_FIXED_PERIOD,     NULL_PTR   },  // PortPhaIntkB1
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    6,          TRUE,          20000,                0,   PWM_HIGH,             PWM_LOW,             PWM_VARIABLE_PERIOD,  NULL_PTR   },  // ThrVlv_O_T_B1
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    7,          TRUE,          20000,                0,   PWM_HIGH,             PWM_LOW,             PWM_VARIABLE_PERIOD,  NULL_PTR   },  // TrbCh_O_T_B1
    {
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        NULL_PTR,
#endif
        Pwm_Prv_HwGtm_e,    8,          TRUE,             40,               20,   PWM_LOW,              PWM_LOW,             PWM_FIXED_PERIOD,     NULL_PTR   },  // rba_IoExtCj135_Clock
};



static const Pwm_Prv_GtmChannelConfig_tst Pwm_Cfg_GtmPbChannelConfig_4Cyl_cast[PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS] =
{
   // Timer,           rba_Gtm_ChanId,                                ClockRes
    { GTM_ATOM,        {(uint32)rba_Gtm_Atom_Adc_Trigger_Background},       25 },
    { GTM_ATOM,        {(uint32)rba_Gtm_Atom_EngSpd_O_P},                  25 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_Fan0_O_P},                   6400 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_KPE_O_P},                    6400 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_P_TEV},                      6400 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_PortPhaIntkB1},               400 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_ThrVlv_O_T_B1},                25 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_TrbCh_O_T_B1},                 25 },
    { GTM_TOM,         {(uint32)rba_Gtm_Tom_rba_IoExtCj135_Clock},         25 }
};



const Pwm_ConfigType PwmChannelConfigSet_4Cyl =
{
    PWM_CFG_PB_NUMBER_OF_LOGIC_PWM_CHANNELS,
    Pwm_Cfg_PbChannelConfig_4Cyl_cast,
    Pwm_Cfg_GtmPbChannelConfig_4Cyl_cast,
    PWM_CFG_PB_STARTOFFSET_CHANNEL_ENABLE_4CYL
};


#define  PWM_STOP_SEC_CONST_32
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
