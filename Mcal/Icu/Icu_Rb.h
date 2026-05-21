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
//! \file Icu_Rb.h
//! \brief Public interface of the RB PWM driver enhancements
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. The PWM header file contains
//! variables and APIs that are exported by the PWM driver.
//-----------------------------------------------------------------------------

#ifndef ICU_RB_H
#define ICU_RB_H


//- Includes ------------------------------------------------------------------

#include "Std_Types.h"
#include "Icu_Types.h"

//- Functions -----------------------------------------------------------------

#define  ICU_START_SEC_CODE
#include ICU_MEMMAP_H

extern void Icu_RbGetFullSignalTimings( Icu_ChannelType ChannelNumber_uo, Icu_FullResult_t* xResult_ps );

extern uint32 Icu_RbTicksToUs( Icu_ChannelType ChannelNumber_uo, uint32 tiValue_u32 );

extern uint32 Icu_RbUsToTicks( Icu_ChannelType ChannelNumber_uo, uint32 tiValue_u32 );

extern uint8 Icu_RbGetChannelLevel( Icu_ChannelType ChannelNumber_uo );

extern uint16 Icu_RbGetChannelClockRes ( Icu_ChannelType ChannelNumber_uo );

#define  ICU_STOP_SEC_CODE
#include ICU_MEMMAP_H

#endif /* ICU_RB_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
