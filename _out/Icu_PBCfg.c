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
//! \file Icu_PBcfg.c
//! \brief Post-build time configuration file of the ICU driver
//!
//! \par Module Description
//! The ICU driver provides functions for initialization and control of the
//! microcontroller internal ICU (Pulse Width Modulation) stage. The ICU module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This files allows to configure
//! the ICU.
//-----------------------------------------------------------------------------



//- Includes ------------------------------------------------------------------

// ARREF: AR 4.0 ICU075f
#include "Icu.h"

// Include private ICU header (microcontroller hardware specific ICU
// driver etc.)
#include "Icu_Prv.h"
#include "Icu_Cbk.h"


//- Macros --------------------------------------------------------------------

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define ICU_VENDOR_ID_PB_CFG_C          (6)      //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION_PB_CFG_C     (4) //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION_PB_CFG_C     (0) //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION_PB_CFG_C  (2) //!< AUTOSAR revision version
//@}


//- File checks ---------------------------------------------------------------

// Inter module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: ICU029

#if (ICU_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and ICU header file
# if ((!defined(ICU_AR_RELEASE_MAJOR_VERSION)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION_PB_CFG_C != ICU_AR_RELEASE_MAJOR_VERSION) || \
         (!defined(ICU_AR_RELEASE_MINOR_VERSION)) || \
         (ICU_AR_RELEASE_MINOR_VERSION_PB_CFG_C != ICU_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR version numbers of Icu.h undefined or numbers of Icu_PBcfg.c and Icu.h are different."
# endif
#endif /* ICU_CFG_CHECK_AUTOSAR_VERSION */


//- Typedefs ------------------------------------------------------------------



//- Variables -----------------------------------------------------------------


// ARREF: AR 4.0 ICU075f
#define  ICU_START_SEC_CONST_32
#include ICU_MEMMAP_H
//! \brief Function pointer interface on a per HW timer peripheral basis
const Icu_Prv_HwTimerApi_tst Icu_Prv_HwTimer_cast[Icu_Prv_HwTimerEndList_e] =
{
#if (ICU_CFG_HW_GTM_USED == STD_ON)
    {
            &Icu_GtmDisableWakeup,
            &Icu_GtmEnableWakeup,
            &Icu_GtmSetActivationCondition,
            &Icu_GtmDisableNotification,
            &Icu_GtmEnableNotification,
            &Icu_GtmStartTimestamp,
            &Icu_GtmStopTimestamp,
            &Icu_GtmGetTimestampIndex,
            &Icu_GtmResetEdgeCount,
            &Icu_GtmEnableEdgeCount,
            &Icu_GtmEnableEdgeDetection,
            &Icu_GtmDisableEdgeDetection,
            &Icu_GtmDisableEdgeCount,
            &Icu_GtmGetEdgeNumbers,
            &Icu_GtmStartSignalMeasurement,
            &Icu_GtmStopSignalMeasurement,
            &Icu_GtmGetTimeElapsed,
            &Icu_GtmGetDutyCycleValues,
            &Icu_GtmGetInputState
    },
#endif
};
#define  ICU_STOP_SEC_CONST_32
#include ICU_MEMMAP_H


//- Functions -----------------------------------------------------------------

#define  ICU_START_SEC_CODE_FAST
#include ICU_MEMMAP_H
// implicit naming convention for interrupt service routine Icu_<shortname>_Isr_Proc 

#define  ICU_STOP_SEC_CODE_FAST
#include ICU_MEMMAP_H

#define  ICU_START_SEC_CONST_32
#include ICU_MEMMAP_H
// Generated Timestamp / Measurement / Edgecount structures   IcuConfigSet_4Cyl 

static const Icu_SignalMeasurementType Icu_Cfg_Cont_E_F_FETH_4Cyl_cst =
{
       ICU_PERIOD_TIME
};

static const Icu_SignalMeasurementType Icu_Cfg_Cont_E_F_HFM1_4Cyl_cst =
{
       ICU_PERIOD_TIME
};

static const Icu_SignalMeasurementType Icu_Cfg_Cont_GbxNPos_I_P_4Cyl_cst =
{
       ICU_PERIOD_TIME
};


#define  ICU_STOP_SEC_CONST_32
#include ICU_MEMMAP_H

#define  ICU_START_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H
#if (ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS > 0)
// init values of runtime buffer depend on postbuild config and will be filled during init
Icu_ChannelBufferType_tst Icu_PBcfg_ChannelBuffer_ast[ICU_CFG_PB_NUMBER_OF_LOGIC_GTM_ICU_CHANNELS] =
{ // interval, index, buffer, ti_stamp, bufsize, meas_enable, notif_enable, active_edge,         state
   { 0,        0,    NULL_PTR,    0,       0,       FALSE,      FALSE,      ICU_RB_INVALID_EDGE, ICU_IDLE },
   { 0,        0,    NULL_PTR,    0,       0,       FALSE,      FALSE,      ICU_RB_INVALID_EDGE, ICU_IDLE },
   { 0,        0,    NULL_PTR,    0,       0,       FALSE,      FALSE,      ICU_RB_INVALID_EDGE, ICU_IDLE }
};
#else
Icu_ChannelBufferType_tst Icu_PBcfg_ChannelBuffer_ast[1] =
{ { 0, 0, NULL_PTR, 0, 0, FALSE, FALSE, ICU_RB_INVALID_EDGE, ICU_IDLE } };
#endif


#define  ICU_STOP_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H

#define  ICU_START_SEC_CONST_32
#include ICU_MEMMAP_H
static const Icu_Prv_ChannelConfig_tst Icu_Cfg_PbChannelConfig_4Cyl_cast[ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS] =
{
    //  HW peripheral   HW peripheral  Channel  Measurement                  Wakeup   WakeupStruct  EdgeDetectStruct  MeasurementStruct                     TimestampStruct                        MaxPeriod
    //                  channel index  used     Mode                         Capable
    {
        Icu_Prv_HwGtm_e,     0,        TRUE,    ICU_MODE_SIGNAL_MEASUREMENT, FALSE,   NULL_PTR,     NULL_PTR,         &Icu_Cfg_Cont_E_F_FETH_4Cyl_cst,      NULL_PTR,                               1250000  },  // E_F_FETH
    {
        Icu_Prv_HwGtm_e,     1,        TRUE,    ICU_MODE_SIGNAL_MEASUREMENT, FALSE,   NULL_PTR,     NULL_PTR,         &Icu_Cfg_Cont_E_F_HFM1_4Cyl_cst,      NULL_PTR,                                130800  },  // E_F_HFM1
    {
        Icu_Prv_HwGtm_e,     2,        TRUE,    ICU_MODE_SIGNAL_MEASUREMENT, FALSE,   NULL_PTR,     NULL_PTR,         &Icu_Cfg_Cont_GbxNPos_I_P_4Cyl_cst,   NULL_PTR,                                480000  },  // GbxNPos_I_P
};



static const Icu_Prv_GtmChannelConfig_tst Icu_Cfg_GtmPbChannelConfig_4Cyl_cast[ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS] =
{
   // Timer,          rba_Gtm_ChanId,                 ClockRes
    { GTM_TIM,        rba_Gtm_Tim_E_F_FETH,               400 },
    { GTM_TIM,        rba_Gtm_Tim_E_F_HFM1,                25 },
    { GTM_TIM,        rba_Gtm_Tim_GbxNPos_I_P,             25 }
};



const Icu_ConfigType IcuConfigSet_4Cyl =
{
    ICU_CFG_PB_NUMBER_OF_LOGIC_ICU_CHANNELS,
    Icu_Cfg_PbChannelConfig_4Cyl_cast,
    Icu_Cfg_GtmPbChannelConfig_4Cyl_cast
};


#define  ICU_STOP_SEC_CONST_32
#include ICU_MEMMAP_H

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
