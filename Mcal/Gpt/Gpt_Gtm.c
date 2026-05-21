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
//! \file Gpt_Gtm.c
//! \brief The GTM layer for GPT driver.
//!
//! \par Module Description
//! The GPT driver is part of the microcontroller abstraction layer (MCAL).
//! This driver implments the GTM layer to GPT APIs.
//!parameters for:
//!    Starting and stopping hardware timers
//!    Getting timer values
//!    Controlling time triggered interrupt notifications
//!    Controlling time triggered wakeup interrupts, if supported by hardware
//-----------------------------------------------------------------------------

#include "Gpt.h"
#include "rba_Gtm.h"
#include "rba_Gtm_PBcfg.h"
#include "Gpt_Prv_Gtm.h"

#ifdef GPT_CFG_RB_GPT_IS_CONFIGURED

//extern const Gpt_ConfigType* Gpt_GtmUsedConfig_pcst = NULL_PTR;

#define GPT_START_SEC_CODE
#include GPT_CFG_MEMMAP_H




/*!
 ***********************************************************************************************************************
 * \brief Initializes the hardware timer module.
 *
 * The function Gpt_GtmInit shall initialize the hardware timer module according to a configuration set referenced by
 * ConfigPtr
 *
 \param[in]   ConfigPtr_pcst   Pointer to a selected configuration structure
 ***********************************************************************************************************************
 */
void Gpt_GtmInit( const Gpt_ConfigType* ConfigPtr_pcst )
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    Gpt_ChannelType SignalNumberMax_u8;
    uint8 SignalNumber_u8 = 0;
    const Gpt_Prv_ChannelConfig_tst* SignalTabChannel_pcst;

    // To suppress the variable unused warning.
    (void)ConfigPtr_pcst;
        //Do nothing

//    Gpt_GtmUsedConfig_pcst = ConfigPtr_pcst;
    SignalNumberMax_u8  = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;
    SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;
    SignalTabChannel_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;

    for (SignalNumber_u8 = 0; SignalNumber_u8 < SignalNumberMax_u8; SignalNumber_u8++ )
    {
        //SignalTab_cs = (Gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst)[SignalNumber_u8];

        if ( SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChannelIsUsed_b)
        {
            //[GPT107] The function Gpt_Init shall disable all interrupt notifications,
            //controlled by the GPT driver.
            if(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
            {
                (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_EN, 0);
                if (SignalTabChannel_pcst[SignalNumber_u8].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
                {
                    (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_ENABLE);
                    (void)rba_Gtm_SetTomUpenCtrl(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_DISABLE);
                }
                else
                {
                    (void)rba_Gtm_SetTomUpenCtrl(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_DISABLE);
                }
            }
            else if(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Gtm_Timer_Module_Type_en == ATOM) //For ATOM Modules.
            {
                (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_EN, 0);
                if (SignalTabChannel_pcst[SignalNumber_u8].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
                {
                     (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_ENABLE);
                     (void)rba_Gtm_SetAtomUpenCtrl(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_DISABLE);
                 }
                 else
                 {
                      (void)rba_Gtm_SetAtomUpenCtrl(SignalTabGtm_cpcs[SignalNumber_u8].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_DISABLE);
                 }
            }
			else
			{
            }

        }

    }
}




/*!
 ***********************************************************************************************************************
 * \brief Starts a timer channel.
 *
 * The function Gpt_GtmStartTimer shall start the selected timer channel with a defined target time. It is a low level
 * function.
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *               Value     Target time in number of ticks.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
void Gpt_GtmStartTimer(Gpt_ChannelType Channel,Gpt_ValueType Value)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    const Gpt_Prv_ChannelConfig_tst* SignalTabChannel_pcst;

    SignalTabGtm_cpcs = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;
    SignalTabChannel_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;


    if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {

        if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
        {



            (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CM0, Value);
            (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CN0, 0);




        }
        else
        {


            (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_DISABLE);

            (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CM0, Value);
            (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CM1, 0);
            (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CN0, 0);

            (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_ENABLE);


        }

    }


    else if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) //For ATOM Modules.
    {

        if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
        {



            (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM0, Value);
            (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CN0, 0);




        }
        else
        {

            (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_DISABLE);

            (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM0, Value);
            (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM1, 0);
            (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CN0, 0);

            (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_ENABLE);

        }

    }
	else
	{
	}

}




/*!
 ***********************************************************************************************************************
 * \brief Stops a timer channel.
 *
 * The function Gpt_GtmStopTimer shall stop the selected timer channel.It is a low level function.
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
void Gpt_GtmStopTimer(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    const Gpt_Prv_ChannelConfig_tst* SignalTabChannel_pcst;

    SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;
    SignalTabChannel_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;

    if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {
        if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
        {
            (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_DISABLE);
            (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_ENABLE);
        }
        else
        {
            (void)rba_Gtm_SetTomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, GTM_DISABLE);
        }
    }
    else if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
    {
        if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
        {
            (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_DISABLE);
            (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_ENABLE);
        }
        else
        {
            (void)rba_Gtm_SetAtomEndisStat(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, GTM_DISABLE);
        }

    }
    else
    {
        // Do nothing.
    }



}




/*!
 ***********************************************************************************************************************
 * \brief Enables the interrupt notification for a channel (relevant in normal mode).
 *
 * The function Gpt_GtmEnableNotification shall enable the interrupt notification of the referenced channel configured
 * for notification. It is the low level function for Gpt_EnableNotification.
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_NOTIFICATION_API == STD_ON)
void Gpt_GtmEnableNotification(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;

    SignalTabGtm_cpcs = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;


        if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
        {
        (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_EN, 0x1);
        }
        else if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
        {
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_EN, 0x1);
            // Do nothing.

    }
    else
    {
            // Do nothing.
    }

    gpt_ChannelRun_TimeData_st[Channel].gptChannelNotificationState_e = GPT_CHANNEL_NOTIFICATION_ENABLED;

}
#endif /* GPT_CFG_NOTIFICATION_API */



/*!
 ***********************************************************************************************************************
 * \brief Disables the interrupt notification for a channel (relevant in normal mode).
 *
 * The function Gpt_DisableNotification shall disable the interrupt notification of the referenced channel configured
 * for notification. It is a low level function.
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_NOTIFICATION_API == STD_ON)
void Gpt_GtmDisableNotification(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;

    SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;

    if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {
        (void)rba_Gtm_SetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_EN, 0);
    }
    else if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
    {
        (void)rba_Gtm_SetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_EN, 0);
    }
	else
	{

	}

    gpt_ChannelRun_TimeData_st[Channel].gptChannelNotificationState_e = GPT_CHANNEL_NOTIFICATION_DISABLED;

}
#endif /* GPT_CFG_NOTIFICATION_API */



/*!
 ***********************************************************************************************************************
 * \brief Returns the time already elapsed.
 *
 * The function Gpt_GtmGetTimeElapsed shall return the time already elapsed. It is the low level function for
 * Gpt_GetTimeElapsed
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_TIME_ELAPSED_API == STD_ON)
Gpt_ValueType Gpt_GtmGetTimeElapsed(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    uint32 timerElapsed = 0;

    SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;

    if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {
        (void) rba_Gtm_GetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CN0, &timerElapsed);
    }
    else if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
    {
        (void) rba_Gtm_GetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CN0, &timerElapsed);
    }
    else
    {
        //Do nothing.
    }

    return timerElapsed;

}
#endif /* GPT_CFG_TIME_ELAPSED_API */



/*!
 ***********************************************************************************************************************
 * \brief Returns the whether the GPT channel is in expired state or not
 *
 * Returns the whether the GPT channel is in expired state or not
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
boolean Gpt_GtmIsTimerExpired(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    uint32 irqNotify = 0;
    boolean return_value = FALSE;

/* Only if the notificaton enabled "gptChannelRunTimeData_st[Channel].gptChannelState_e" would be updated.
 * Otherwise we have to check the expiry conditino from the Notify registers.
 */
    if (gpt_ChannelRun_TimeData_st[Channel].gptChannelNotificationState_e == GPT_CHANNEL_NOTIFICATION_ENABLED)
    {
        if (gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_EXPIRED)
        {
            return_value = TRUE;
        }
        else
        {
            return_value = FALSE;
        }

    }
    else
    {

        SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;

        if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
        {
            (void) rba_Gtm_GetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_NOTIFY, &irqNotify);
        }
        else if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
        {
            (void) rba_Gtm_GetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_IRQ_NOTIFY, &irqNotify);
        }
		else
		{
        }

        /*
         * If at least one of the two interupt sources got expired
         */
        if((irqNotify & 0x3U) != 0x0U)
        {
            return_value = TRUE;
        }
        else
        {
            return_value = FALSE;
        }

    }

    return return_value;
}




/*!
 ***********************************************************************************************************************
 * \brief Returns the time remaining until the target time is reached.
 *
 * The function Gpt_GtmGetTimeRemaining shall return the timer value remaining until the target time will be reached
 * next time. The remaining time is the "target time" minus the time already elapsed. It is the low level function
 * for Gpt_GetTimeRemaining
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_TIME_REMAINING_API == STD_ON)
Gpt_ValueType Gpt_GtmGetTimeRemaining(Gpt_ChannelType Channel)
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    uint32 CN0_value = 0;
    uint32 CM0_value = 0;
    Gpt_ValueType timeRemaining;

    SignalTabGtm_cpcs   = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;

    if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {
        (void) rba_Gtm_GetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CN0, &CN0_value);
        (void) rba_Gtm_GetTomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, RBA_GTM_TOM_CH_CM0, &CM0_value);
    }
    else if ( SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
    {
        (void) rba_Gtm_GetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CN0, &CN0_value);
        (void) rba_Gtm_GetAtomReg(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, RBA_GTM_ATOM_CH_CM0, &CM0_value);
    }
    else
    {
        //Do nothing.
    }

    timeRemaining = CM0_value - CN0_value;

    return timeRemaining;

}
#endif /* GPT_CFG_TIME_REMAINING_API */



/*!
 ***********************************************************************************************************************
 * \brief Returns the status of a GPT channel.
 *
 * This function returns whether a channel is running or not.
 * This funciton has two scenarios
 * 1) Notification enabled:
 *  If notification enabled then in the Notification handler, we are setting the
 *  gptChannelRunTimeData_st state to "Expired". So this function will work correctly.
 *
 *  2) Notification Disabled.
 *  In this the gptChannelRunTimeData_st won't be set to the "Expired" state would be in
 *  "Running" state.
 *  But the function, Gpt_GtmIsTimerExpired() is checking the NOTIFfication bit
 *  and it will turns to be true.
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
Gpt_Channel_State Gpt_GtmCheckChannelState(Gpt_ChannelType Channel)
{
    const Gpt_Prv_ChannelConfig_tst* SignalTabChannel_pcst;
    Gpt_Channel_State return_value;


    SignalTabChannel_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;

    if (gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_RUNNING)
    {

        //If the timer is configured in the One-shot timer and the it has reached the
        // limit, then that timer has logically expired.
        // After all, the "Expired" state is defined only for One-shot timer.
        if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
        {

            // If the channel is already expired, means the CN >= CM0 condition reached.
            if (Gpt_GtmIsTimerExpired(Channel))
            {
                return_value = GPT_CHANNEL_EXPIRED;
            }
            else
            {
                return_value = GPT_CHANNEL_RUNNING;
            }

        //If the timer is Continuous mode, reaching limit is normal and can't be
        //considerd as "Expired".
        }
        else
        {
            return_value = GPT_CHANNEL_RUNNING;
        }
    }
    //The channel would be then "Expired", "Stopped" or "Initialized" state. In all of these states, we can start the timer.
    else
    {
        //Then don't touch the state.
        return_value = gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e;
    }

    return return_value;
}





/*!
 ***********************************************************************************************************************
 * \brief  Gpt Generic Notification handler.
 *
 * This is the GPT interrupt handler
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_NOTIFICATION_API == STD_ON)
void Gpt_Notification_Generic( Gpt_ChannelType Channel )
{
    const Gpt_Prv_GtmChannelConfig_tst* SignalTabGtm_cpcs;
    const Gpt_Prv_ChannelConfig_tst* SignalTabChannel_pcst;
    uint8 idxModule_qu8, idxChan_qu8;
    Std_ReturnType stRet;


    SignalTabGtm_cpcs = gpt_UsedConfig_pcst->Gpt_Cfg_GtmChannels_cpcst;
    SignalTabChannel_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;


    // Once the timer got expired, update the state of the timer in the Gpt global structure.
    // This is applicable only for One-Shot mode.
    //
    // GPT185: If a timer channel is configured in "one-shot mode":
    // If the timer has reached the target time (timer value = target time), the timer shall
    // stop automatically and maintain its timer value unchanged. The channel state shall
    // change from "running" to "expired".



    // Now invoke the channel specific user call backs.
    if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == TOM) // For TOM modules
    {
        // get TOM indices for GTM access
        stRet = rba_Gtm_GetTomIdx(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_TomId_en, &idxModule_qu8, &idxChan_qu8);
        // do nothing if TOM is not known (post build might allow this)
        if (stRet != E_NOT_OK)
        {
            // check notify bit to be shareable (only activated IRQ source is CCU0TC)
            if (((GTM.TOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x3U) != 0x0U )
            {
                if( (( GTM.TOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x1U) != 0x0U )
                {
                    // acknowledge IRQ, clear CCU0TC bit
                    GTM.TOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x1;
                }

                if((( GTM.TOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x2U) != 0x0U )
                {
                    // acknowledge IRQ, clear CCU1TC bit
                    GTM.TOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x2;
                }

                if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
                {
                    GTM.TOM[idxModule_qu8].CH[idxChan_qu8].CM0 = 0;
                    GTM.TOM[idxModule_qu8].CH[idxChan_qu8].CN0 = 1;
                    gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e = GPT_CHANNEL_EXPIRED;
                if ( SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct != NULL_PTR )
                {
                    SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct();
                }
            }
                else
                {
                    if ( SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct != NULL_PTR )
                    {
                        SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct();
        }

                }

            }
        }
    }
    else if (SignalTabGtm_cpcs[Channel].Gpt_Gtm_Timer_Module_Type_en == ATOM) // For ATOM modules
    {
        // get ATOM indices for GTM access
        stRet = rba_Gtm_GetAtomIdx(SignalTabGtm_cpcs[Channel].Gpt_Prv_GtmChanId_cu8.Gpt_Prv_AtomId_en, &idxModule_qu8, &idxChan_qu8);
        // do nothing if ATOM is not known (post build might allow this)
        if (stRet != E_NOT_OK)
        {
            // check notify bit to be shareable (only activated IRQ source is CCU0TC)
            if (((GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x3U) != 0x0U)
            {
                if((( GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x1U) != 0x0U )
                {
                    // acknowledge IRQ, clear CCU0TC bit
                    GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x1;
                }

                if((( GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY) & 0x2U) != 0x0U )
                {
                    // acknowledge IRQ, clear CCU1TC bit
                    GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x2;
                }

                if (SignalTabChannel_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
                {
                     GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].CM0 = 0;
                     GTM.ATOM[idxModule_qu8].CH[idxChan_qu8].CN0 = 1;
                     gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e = GPT_CHANNEL_EXPIRED;
                if ( SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct != NULL_PTR )
                     {
                         SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct();
                     }
                }
                else
                {
                    if ( SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct != NULL_PTR )
                    {
                    SignalTabChannel_pcst[Channel].Gpt_ChannelNotification_cpfct();
                    }
                }
            }

        }
    }
	else
	{
		// Do nothing.
	}
}
#endif

#define GPT_STOP_SEC_CODE
#include GPT_CFG_MEMMAP_H

#endif /* #ifdef GPT_CFG_RB_GPT_IS_CONFIGURED */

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
