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

#ifndef GPT_TYPES_H
#define GPT_TYPES_H

//-----------------------------------------------------------------------------
//! \file Gpt_Types.h
//! \brief  Type definition file of the GPT driver
//!
//-----------------------------------------------------------------------------

#include "Std_Types.h"

typedef void (*Gpt_ChannelNotification_tpfct)(void);


//! Specifies the behaviour of the timer channel after the target time is reached.
typedef enum{
    GPT_CH_MODE_ONESHOT = 0, //!<Timer stops after reaching the target time
    GPT_CH_MODE_CONTINUOUS   //!<Timer restarts after reaching the target time

}Gpt_ChannelModeType;

typedef enum {
    GPT_MODE_UNINITIALIZED = 0,  //!< Uninitialized mode
    GPT_MODE_NORMAL,             //!<Normal operation mode of the GPT
    GPT_MODE_SLEEP               //!<Operation for reduced power operation mode.
                                 //!<In sleep mode only wakeup capable channels are available.
}Gpt_ModeType;

typedef uint32 Gpt_ChannelTickFreq;

typedef uint32 GptChannelTickValueMax;

typedef uint32 Gpt_ChannelType;

typedef uint32 Gpt_ValueType;

//! Specifies the states of GPT channel.
typedef enum {
    GPT_CHANNEL_INITIALIZED = 0,//!< Gpt Channel is not running
    GPT_CHANNEL_RUNNING, //!< Gpt Channel is running.
    GPT_CHANNEL_STOPPED,  //!< Gpt Channel is stopped.
    GPT_CHANNEL_EXPIRED
}Gpt_Channel_State;

typedef enum {
    GPT_CHANNEL_NOTIFICATION_ENABLED = 0, //!< Notification for the channel is enabled
    GPT_CHANNEL_NOTIFICATION_DISABLED
}Gpt_Channel_Notification_State;
typedef struct {
    Gpt_Channel_State gptChannelState_e;
    Gpt_Channel_Notification_State gptChannelNotificationState_e;
    Gpt_ValueType Gpt_Channel_TargetTime;
}Gpt_Channel_RunTime_Data;
typedef struct{
    Gpt_ModeType gptDriverState_e;
}Gpt_Driver_RunTime_Data;

// Specifies the GTM Timer module.
typedef enum {
                ATOM0,
                ATOM1,
                ATOM2,
                ATOM3,
                ATOM4,
                TOM0,
                TOM1,
                TOM2,
                TOM3
}Gtm_Timer_Module;

// Specifies the GTM Timer channel.
typedef enum {
                CH0,
                CH1,
                CH2,
                CH3,
                CH4,
                CH5,
                CH6,
                CH7,
                CH8,
                CH9,
                CH10,
                CH11,
                CH12,
                CH13,
                CH14,
                CH15
}Gtm_Timer_Channel;

// Specifies the GTM Timer module type
// Either ATOM or TOM
typedef enum {
                ATOM,
                TOM
}Gtm_Timer_Module_Type;


#endif /* GPT_TYPES_H */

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
