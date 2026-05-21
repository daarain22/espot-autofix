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

#ifndef PWM_PRV_GTM_H
#define PWM_PRV_GTM_H

#include "rba_Gtm.h"


#define  PWM_START_SEC_CODE
#include PWM_MEMMAP_H

void    Pwm_GtmInit( const Pwm_ConfigType* ConfigPtr_pcst );
void    Pwm_GtmDeInit( void );
void    Pwm_GtmSetDutyCycle       ( Pwm_ChannelType ChannelNumber_uo, uint16 DutyCycle_u16 );
void    Pwm_GtmSetPeriodAndDuty   ( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16 );
void    Pwm_GtmSetOutputToIdle    ( Pwm_ChannelType ChannelNumber_uo );
Pwm_OutputStateType  Pwm_GtmGetOutputState( Pwm_ChannelType ChannelNumber_uo );
void    Pwm_GtmDisableNotification( Pwm_ChannelType ChannelNumber_uo );
void    Pwm_GtmEnableNotification ( Pwm_ChannelType ChannelNumber_uo, Pwm_EdgeNotificationType Notification_en );
void    Pwm_GtmGetPeriodAndDuty   ( Pwm_ChannelType ChannelNumber_uo, Pwm_DutyCycleType *DutyCycleValues_ps );
void    Pwm_GtmGetSnapshot        ( Pwm_ChannelType ChannelNumber_uo, Pwm_SnapshotType* tiSignalValues_ps );
uint32  Pwm_GtmGetTbu0Ticks       ( uint32 channelticks, uint32 clockres);
void    Pwm_GtmStartShiftedSignal  ( Pwm_ChannelType ChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 DutyCycle_u16);
void    Pwm_GtmStopShiftedSignal   ( Pwm_ChannelType ChannelNumber_uo );
void    Pwm_GtmSetShiftedDutyCycle    ( Pwm_ChannelType MasterChannelNumber_uo, uint16 MasterDutyCycle_u16, uint16 ShiftDutyCycle_u16 );
void    Pwm_GtmSetShiftedPeriodAndDuty( Pwm_ChannelType MasterChannelNumber_uo, Pwm_PeriodType Period_uo, uint16 MasterDutyCycle_u16, uint16 ShiftDutyCycle_u16 );
void    Pwm_GtmAtomSetPeriodAndDuty( Pwm_ChannelType ChannelNumber_uo, uint32 tiPeriod_u32, uint16 DutyCycle_u16 );
void    Pwm_GtmTomSetPeriodAndDuty ( Pwm_ChannelType ChannelNumber_uo, uint32 tiPeriod_u32, uint16 DutyCycle_u16 );
void    Pwm_GtmSetGroupPeriodAndDuty( const Pwm_ChannelType* ChannelNumber_pcauo, Pwm_PeriodType Period_uo, const uint16* DutyCycle_pcau16 );



#define  PWM_STOP_SEC_CODE
#include PWM_MEMMAP_H

#endif /* PWM_PRV_GTM_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
