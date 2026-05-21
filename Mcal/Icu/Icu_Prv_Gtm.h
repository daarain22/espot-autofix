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

#ifndef ICU_PRV_GTM_H
#define ICU_PRV_GTM_H

#include "rba_Gtm.h"


#define  ICU_START_SEC_CODE
#include ICU_MEMMAP_H

void    Icu_GtmInit( const Icu_ConfigType* ConfigPtr_pcst );
void    Icu_GtmDeInit( void );
void    Icu_GtmDisableWakeup      ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmEnableWakeup       ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmSetActivationCondition ( Icu_ChannelType ChannelNumber_uo, Icu_ActivationType Activation );
void    Icu_GtmDisableNotification    ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmEnableNotification     ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmStartTimestamp     ( Icu_ChannelType ChannelNumber_uo, Icu_ValueType* BufferPtr, uint16 BufferSize, uint16 NotifyInterval );
void    Icu_GtmStopTimestamp      ( Icu_ChannelType ChannelNumber_uo );
Icu_IndexType        Icu_GtmGetTimestampIndex  ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmResetEdgeCount     ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmEnableEdgeCount    ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmEnableEdgeDetection    ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmDisableEdgeDetection   ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmDisableEdgeCount       ( Icu_ChannelType ChannelNumber_uo );
Icu_EdgeNumberType   Icu_GtmGetEdgeNumbers     ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmStartSignalMeasurement ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmStopSignalMeasurement  ( Icu_ChannelType ChannelNumber_uo );
Icu_ValueType        Icu_GtmGetTimeElapsed     ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmGetDutyCycleValues ( Icu_ChannelType ChannelNumber_uo, Icu_DutyCycleType* DutyCycleValues );
Icu_InputStateType   Icu_GtmGetInputState      ( Icu_ChannelType ChannelNumber_uo );
void    Icu_GtmGetFullSignalTimings ( Icu_ChannelType ChannelNumber_uo, Icu_FullResult_t* xResult_ps );
uint8   Icu_GtmGetChannelLevel ( Icu_ChannelType ChannelNumber_uo );

#define  ICU_STOP_SEC_CODE
#include ICU_MEMMAP_H

#endif /* ICU_PRV_GTM_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
