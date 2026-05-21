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
//! \file Pwm_Rb.h
//! \brief Public interface of the RB PWM driver enhancements
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. The PWM header file contains
//! variables and APIs that are exported by the PWM driver.
//-----------------------------------------------------------------------------


#ifndef PWM_RB_H
#define PWM_RB_H


//- Includes ------------------------------------------------------------------

// types are included inside pwm.h before include of this header
// #include "Std_Types.h"
// #include "Pwm_Types.h"

//- Typedefs ------------------------------------------------------------------
//! \brief Type which shall contain the current timer cell values. \n
typedef struct
{
  uint32  tiPulse_u32;   //!< This shall be the coherent startpulse-time [us] inside active timer cell
  uint32  tiPeriod_u32;  //!< This shall be the coherent period-time [us] inside active timer cell
} Pwm_DutyCycleType;

typedef struct
{
  uint32  tiCounter_u32;  //!< current CN0 value
  uint32  tiEdge_u32[3];  //!< last three pulse values
  uint8   stLevel_u8;     //!< output level 0,1
  uint8   stOutControl_u8;   //!< active (1), idle (0) info derived from polarity and level
} Pwm_SnapshotType;


//- Functions -----------------------------------------------------------------

#define  PWM_START_SEC_CODE
#include PWM_MEMMAP_H


// ---------------------------------------
// For IoMcuPwm layer calculate microseconds to (Gtm)clock ticks
// ---------------------------------------
extern uint32 Pwm_RbUsToTicks( Pwm_ChannelType ChannelNumber_uo, uint32 tiValue );

// ---------------------------------------
// For IoMcuPwm layer calculate microseconds to (Gtm)clock ticks
// ---------------------------------------
extern uint32 Pwm_RbTicksToUs( Pwm_ChannelType ChannelNumber_uo, uint32 tiTicks );

extern void Pwm_RbSetDutyCycleImmediate( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 );

extern void Pwm_RbSetPeriodAndDutyImmediate( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 );

extern void Pwm_RbGetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, Pwm_DutyCycleType* DutyCycleValues_ps );

extern void Pwm_RbGetSnapshot( Pwm_ChannelType ChannelNumber_uo, Pwm_SnapshotType* tiSignalValues_ps );

extern void Pwm_RbStartShiftedSignal( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16);

extern void Pwm_RbStopShiftedSignal( Pwm_ChannelType ChannelNumber_uo );

extern void Pwm_RbSetShiftedDutyCycle( Pwm_ChannelType MasterChannelNumber_uo,
                                       uint16 MasterDutyCycle_u16,
                                       uint16 ShiftDutyCycle_u16 );

extern void Pwm_RbSetShiftedPeriodAndDuty( Pwm_ChannelType MasterChannelNumber_uo,
                                           Pwm_PeriodType Period_uo,
                                           uint16 MasterDutyCycle_u16,
                                           uint16 ShiftDutyCycle_u16 );

extern void Pwm_RbSetShiftedDutyCycleImmediate( Pwm_ChannelType MasterChannelNumber_uo,
                                                uint16 MasterDutyCycle_u16,
                                                uint16 ShiftDutyCycle_u16 );

extern void Pwm_RbSetShiftedPeriodAndDutyImmediate( Pwm_ChannelType MasterChannelNumber_uo,
                                                    Pwm_PeriodType Period_uo,
                                                    uint16 MasterDutyCycle_u16,
                                                    uint16 ShiftDutyCycle_u16 );

extern void Pwm_RbSetGroupDutyCycle( const Pwm_ChannelType* ChannelNumber_pcauo,
                                              const uint16* DutyCycle_pcau16 );

extern void Pwm_RbSetGroupPeriodAndDuty( const Pwm_ChannelType* ChannelNumber_pcauo,
                                                 Pwm_PeriodType Period_uo,
                                                  const uint16* DutyCycle_pcau16 );

extern void Pwm_RbSetGroupDutyCycleImmediate( const Pwm_ChannelType* ChannelNumber_pcauo,
                                                       const uint16* DutyCycle_pcau16 );

extern void Pwm_RbSetGroupPeriodAndDutyImmediate( const Pwm_ChannelType* ChannelNumber_pcauo,
                                                          Pwm_PeriodType Period_uo,
                                                           const uint16* DutyCycle_pcau16 );

#define  PWM_STOP_SEC_CODE
#include PWM_MEMMAP_H

#endif /* PWM_RB_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
