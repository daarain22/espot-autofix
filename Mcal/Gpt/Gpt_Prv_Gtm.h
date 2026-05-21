/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
 </RBHead>*/

//-----------------------------------------------------------------------------
//! \file Gpt_Prv_Gtm.h
//! \brief The Private headers for GTM layer.
//!
//-----------------------------------------------------------------------------

#ifndef GPT_PRV_GTM_H
#define GPT_PRV_GTM_H

#include "Gpt_Cfg.h"

#define GPT_START_SEC_CODE
#include GPT_CFG_MEMMAP_H

extern void Gpt_GtmInit( const Gpt_ConfigType* ConfigPtr_pcst );
extern void Gpt_GtmStartTimer(Gpt_ChannelType Channel,Gpt_ValueType Value);
extern void Gpt_GtmStopTimer(Gpt_ChannelType Channel);
extern void Gpt_GtmEnableNotification(Gpt_ChannelType Channel);
extern void Gpt_GtmDisableNotification(Gpt_ChannelType Channel);
extern Gpt_ValueType Gpt_GtmGetTimeElapsed(Gpt_ChannelType Channel);
extern boolean Gpt_GtmIsTimerExpired(Gpt_ChannelType Channel);
extern Gpt_ValueType Gpt_GtmGetTimeRemaining(Gpt_ChannelType Channel);
extern Gpt_Channel_State Gpt_GtmCheckChannelState(Gpt_ChannelType Channel);

#define GPT_STOP_SEC_CODE
#include GPT_CFG_MEMMAP_H

#define GTM_ENABLE  (2u)
#define GTM_DISABLE (1u)
#endif /* GPT_PRV_GTM_H */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
