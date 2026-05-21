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
//! \file Gpt.c
//! \brief Public interface of the AUTOSAR GPT driver
//!
//! \par Module Description
//! The GPT driver is part of the microcontroller abstraction layer (MCAL).
//! It initializes and controls the internal General Purpose Timer(s) (GPT) of
//! the microcontroller. The GPT driver provides services and configuration
//! parameters for:
//!    Starting and stopping hardware timers
//!    Getting timer values
//!    Controlling time triggered interrupt notifications
//!    Controlling time triggered wakeup interrupts, if supported by hardware
//-----------------------------------------------------------------------------
#include "Gpt.h"
#include "Gpt_Prv_Gtm.h"
#include "Det.h"
#include "Mcu.h"
#include "Mfx.h"

#ifdef GPT_CFG_RB_GPT_IS_CONFIGURED

#define GPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include GPT_CFG_MEMMAP_H

Gpt_Driver_RunTime_Data gpt_DriverRun_TimeData_st;

#if (GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS > 0)
Gpt_Channel_RunTime_Data gpt_ChannelRun_TimeData_st[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS];
#endif

const Gpt_ConfigType* gpt_UsedConfig_pcst = NULL_PTR;

#define GPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include GPT_CFG_MEMMAP_H


#define GPT_START_SEC_CODE
#include GPT_CFG_MEMMAP_H


/* GPT181:
 * The function Gpt_GetVersionInfo shall return the version information of this
 * module according to the definition of Std_VersionInfoType
 */
/* GPT182: The function Gpt_GetVersionInfo shall be pre compile time
 * configurable On/Off by the configuration parameter: GptVersionInfoApi
 * */
/*!
 ***********************************************************************************************************************
 * \brief Return the version information of this
 * module according to the definition of Std_VersionInfoType.
 *
 * The function Gpt_GetVersionInfo shall return the version information of this module
 * according to the definition of Std_VersionInfoTyp
 *
 * \param[in]   VersionInfoPtr   Pointer to where to store the version information of this module
 ***********************************************************************************************************************
 */
#if (GPT_CFG_VERSION_INFO_API == STD_ON)
void Gpt_GetVersionInfo( Std_VersionInfoType* VersionInfoPtr )
{

# if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    if (VersionInfoPtr != NULL_PTR)
    {
# endif /* GPT_CFG_DEV_ERROR_DETECT */


        VersionInfoPtr->vendorID = GPT_VENDOR_ID;
        VersionInfoPtr->moduleID = GPT_MODULE_ID;
        VersionInfoPtr->sw_major_version = GPT_AR_RELEASE_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = GPT_AR_RELEASE_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = GPT_AR_RELEASE_REVISION_VERSION;


#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
    else
    {
        /*
         * GPT338: If development error detection for the GPT module is enabled:
         * If the parameter VersionInfoPtr is a null pointer, the function
         * Gpt_GetVersionInfo shall raise the error GPT_E_PARAM_POINTER
         */
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_GETVERSIONINFO, GPT_E_PARAM_POINTER);
    }
#endif /* GPT_CFG_DEV_ERROR_DETECT */
}
#endif /* GPT_CFG_VERSION_INFO_API */

/*!
 ***********************************************************************************************************************
 * \brief Initializes the hardware timer module.
 *
 * The function Gpt_Init shall initialize the hardware timer module according to a configuration set referenced by ConfigPtr
 *
 * \param[in]   ConfigPtr_pcst   Pointer to a selected configuration structure
 ***********************************************************************************************************************
 */
void Gpt_Init( const Gpt_ConfigType* ConfigPtr_pcst )
{

    uint8 xCount_u8;
#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    if (GPT_MODE_NORMAL == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        // ARREF: GPT307
        // If development error detection for the GPT module is enabled:
        // If the GPT driver is not in operation mode uninitialized,
        // the function Gpt_Init shall raise the error GPT_E_ALREADY_INITIALIZED.
        // The desired functionality shall be left without any action.
        // The GPT Driver module shall report the development error
        // GPT_E_ALREADY_INITIALIZED(0x14), when API Gpt_Init service is
        // called while the GPT driver has already been initialized.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_INIT, GPT_E_ALREADY_INITIALIZED);

    }

#if (GPT_CFG_PRECOMPILE_SUPPORT == STD_OFF)
    else if (ConfigPtr_pcst == NULL_PTR)
    {
        /* GPT294: If development error detection for the GPT module is enabled: If VARIANT-POST-BUILD is supported by
         * implementation and the parameter ConfigPtr is a null pointer, the function Gpt_Init shall
         * raise the error GPT_E_PARAM_POINTER.
         */
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_INIT, GPT_E_PARAM_POINTER);

    }
#endif /* GPT_CFG_PRECOMPILE_SUPPORT */

    else
    {

#endif /* GPT_CFG_DEV_ERROR_DETECT */

#if (GPT_CFG_PRECOMPILE_SUPPORT == STD_ON)
        if (ConfigPtr_pcst == NULL_PTR)
        {
            gpt_UsedConfig_pcst = &Gpt_Cfg_ConfigInit_cst;
        }
        else
#endif /* GPT_CFG_PRECOMPILE_SUPPORT */
        {

            gpt_UsedConfig_pcst = ConfigPtr_pcst;

        }

        Gpt_GtmInit(gpt_UsedConfig_pcst);



    for (xCount_u8 = 0;xCount_u8 < GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS; xCount_u8++)
    {
        gpt_ChannelRun_TimeData_st[xCount_u8].gptChannelState_e = GPT_CHANNEL_INITIALIZED;
        gpt_ChannelRun_TimeData_st[xCount_u8].gptChannelNotificationState_e = GPT_CHANNEL_NOTIFICATION_DISABLED;
        gpt_ChannelRun_TimeData_st[xCount_u8].Gpt_Channel_TargetTime = 0;
    }

    //GPT339
    //The function Gpt_Init shall set the operation mode of the GPT driver to normal mode.
    //This leads to a behavior like Gpt_SetMode is called with parameter GPT_MODE_NORMAL.
    gpt_DriverRun_TimeData_st.gptDriverState_e = GPT_MODE_NORMAL;


#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* GPT_CFG_DEV_ERROR_DETECT */

}


//ARREF: GPT008
//The function Gpt_DeInit shall deinitialize the hardware used by the GPT driver
//(depending on configuration) to the power on reset state.
//Values of registers which are not writeable are excluded. It is the responsibility
//of the hardware design that the state does not lead to undefined activities in the uC.
//(BSW00336, BSW12163, BSW12116).

// ARREF: GPT194
// The function Gpt_DeInit shall be pre compile time configurable On/Off by the
// configuration parameter: GptDeInitApi.(BSW171)
/*!
 ***********************************************************************************************************************
 * \brief Deinitializes all hardware timer channels..
 *
 * The function The function Gpt_DeInit shall deinitialize the hardware used by the GPT driver
 * (depending on configuration) to the power on reset state
 *
 *\param[in]    None
 *\param[inout] None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_DEINIT_API == STD_ON)
void Gpt_DeInit( void )
{
    Gpt_ChannelType gpt_Channel_Max_No;
    Gpt_ChannelType channelCount;

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    //ARREF: GPT220
    // If development error detection for the GPT module is enabled:
    // If the driver is not initialized, the function Gpt_DeInit shall raise the
    // error GPT_E_UNINIT.(BSW00406).
    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {

        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_DEINIT, GPT_E_UNINIT);
        return;

    }

#endif

    gpt_Channel_Max_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

    for (channelCount = 0; channelCount < gpt_Channel_Max_No; channelCount++)
    {

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
        if (Gpt_GtmCheckChannelState(channelCount) == GPT_CHANNEL_RUNNING)
        {
            // ARREF: GPT234
            // If development error detection for the GPT module is enabled:
            // If any timer channel is in state running, the function Gpt_DeInit shall
            // raise the error GPT_E_BUSY.
            (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_DEINIT, GPT_E_BUSY);
            return;

        }
#endif


#if (GPT_CFG_NOTIFICATION_API == STD_ON)

        // ARREF: GPT105
        // The function Gpt_DeInit shall disable all interrupt notifications and wakeup interrupts,
        // controlled by the GPT driver.
        Gpt_DisableNotification(channelCount);

#endif

    }



    // TO-DO
    // ARREF: GPT162
    // The function Gpt_DeInit shall influence only the peripherals, which are allocated by
    // the static configuration.(BSW12116).

    // TO-DO
    // ARREF: GPT308]
    // If a postbuild multiple selectable configuration variant was used, the function
    // Gpt_DeInit shall further influence only the peripherals, which are allocated by
    // the runtime configuration set passed by the previous call of the function Gpt_Init.(BSW12116)

    // ARREF: GPT363
    // The function Gpt_DeInit shall set the operation mode of the GPT driver to uninitialized.

    /* GPT363: The function Gpt_DeInit shall set the operation mode of the GPT driver to "uninitialized */
    gpt_DriverRun_TimeData_st.gptDriverState_e = GPT_MODE_UNINITIALIZED;


}
#endif /* #if (GPT_CFG_DEINIT_API == STD_ON) */

//ARREF: GPT010
//The function Gpt_GetTimeElapsed shall return the time already elapsed. When the channel
//is in mode one-shot mode, this is the value relative to the point in time, the channel
//has been started.
/*!
 ***********************************************************************************************************************
 * \brief Returns the time already elapsed.
 *
 * The function Gpt_GetTimeElapsed shall return the time already elapsed
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_TIME_ELAPSED_API == STD_ON)
Gpt_ValueType Gpt_GetTimeElapsed( Gpt_ChannelType Channel)
{

    Gpt_ValueType return_value = 0;
    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    Gpt_ChannelType gptChannel_No;

    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //GPT222
        //If development error detection for the GPT module is enabled:
        //If the driver is not initialized, the function Gpt_GetTimeElapsed shall raise the error
        //GPT_E_UNINIT and shall return the value 0.(BSW00406)
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_GETTIMEELAPSED, GPT_E_UNINIT);
        return return_value;
    }

    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

#endif

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    if ( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {
       //ARRFE:GPT210
       //If development error detection for the GPT module is enabled: If the parameter Channel
       //is invalid (not within the range specified by configuration), the function Gpt_GetTimeElapsed
       //shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_GETTIMEELAPSED, GPT_E_PARAM_CHANNEL);
    }
    else
    {
#endif /* GPT_CFG_DEV_ERROR_DETECT */

    //ARREF: GPT295
    //If the function Gpt_GetTimeElapsed is called on a timer channel in state initialized
    //(channel started never before), the function shall return the value 0.
    if (gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_INITIALIZED)
    {
        return_value = 0;
    }

    //ARREF: GPT299
    //If the function Gpt_GetTimeElapsed is called on a channel configured for
    //one-shot mode in state expired (timer has reached the target time),
    //the function shall return the target time.
    else if (gptChannelConfig_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
    {
        if (Gpt_GtmIsTimerExpired(Channel))
        {
            return_value =  gpt_ChannelRun_TimeData_st[Channel].Gpt_Channel_TargetTime;
        }
        else
        {
            return_value = Gpt_GtmGetTimeElapsed(Channel);
        }

    }
    //ARREF: GPT010
    //The function Gpt_GetTimeElapsed shall return the time already elapsed. When the channel is in
    //mode one-shot mode, this is the value relative to the point in time, the channel has been started.

    //ARREF: GPT361
    //When the channel is in mode continuous mode, the return value of Gpt_GetTimeElapsed is the value
    //relative to the last recurrence (target time reached) or to the start of the channel before
    //the first recurrence occurs.

    //ARREF: GPT297
    //If the function Gpt_GetTimeElapsed is called on a timer channel in state
    //stopped, the function shall return the time value at the moment of stopping.
    else
    {

        return_value = Gpt_GtmGetTimeElapsed(Channel);
    }

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

    return return_value;

}
#endif




//ARREF: GPT083
//The function Gpt_GetTimeRemaining shall return the timer value remaining until the target time will
//be reached next time. The remaining time is the target time minus the time already elapsed.
//ARREF: GPT196
//The function Gpt_GetTimeRemaining shall be pre compile time configurable On/Off by the configuration parameter:
//GptTimeRemainingApi.(BSW171)
/*!
 ***********************************************************************************************************************
 * \brief Returns the time remaining until the target time is reached.
 *
 * The function Gpt_GetTimeRemaining shall return the timer value remaining until the target time will be reached
 * next time. The remaining time is the "target time" minus the time already elapsed
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_TIME_REMAINING_API == STD_ON)
Gpt_ValueType Gpt_GetTimeRemaining( Gpt_ChannelType Channel)
{

    Gpt_ValueType return_value = 0;
    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    Gpt_ChannelType gptChannel_No;

    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //ARREF: GPT223
        //If development error detection for the GPT module is enabled: If the driver is not initialized,
        //the function Gpt_GetTimeRemaining shall raise the error GPT_E_UNINIT and shall return the value 0.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_GETTIMEREMAINING, GPT_E_UNINIT);
        return return_value;
    }

    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

#endif /* GPT_CFG_DEV_ERROR_DETECT */

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    if ( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {

        //ARREF: GPT211
        //If development error detection for the GPT module is enabled: If the parameter Channel is invalid
        //(not within the range specified by configuration), the function Gpt_GetTimeRemaining shall
        //raise the error GPT_E_PARAM_CHANNEL and shall return the value 0.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_GETTIMEREMAINING, GPT_E_PARAM_CHANNEL);
    }
    else
    {

#endif /* GPT_CFG_DEV_ERROR_DETECT */

    //ARREF: GPT301
    //If the function Gpt_GetTimeRemaining is called on a timer channel in state initialized
    //(channel started never before), the function shall return the value 0.
    if (gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_INITIALIZED)
    {
        return 0;
    }

    //ARREF: GPT305
    //If the function Gpt_GetTimeRemaining is called on a channel configured for one-shot mode
    //in state expired (timer has reached the target time), the function shall return the value 0.
    else if (gptChannelConfig_pcst[Channel].Gpt_ChannelMode_en == GPT_CH_MODE_ONESHOT)
    {
        if (Gpt_GtmIsTimerExpired(Channel))
           {
                return 0;
           }

    }
    //ARREF: GPT303
    //If the function Gpt_GetTimeRemaining is called on a timer channel in state stopped,
    //the function shall return the remaining time value at the moment of stopping.

    //ARREF: GPT083
    //The function Gpt_GetTimeRemaining shall return the timer value remaining until the target time will
    //be reached next time. The remaining time is the target time minus the time already elapsed.
    else
    {
        return_value = Gpt_GtmGetTimeRemaining(Channel);
    }


#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* GPT_CFG_DEV_ERROR_DETECT */

    return return_value;

}
#endif /* GPT_CFG_TIME_REMAINING_API */




//ARREF: GPT013
//The function Gpt_StopTimer shall stop the selected timer channel. (BSW12119)
/*!
 ***********************************************************************************************************************
 * \brief Stops a timer channel.
 *
 * The function Gpt_StopTimer shall stop the selected timer channel.
 *
 *\param[in]    Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
void Gpt_StopTimer( Gpt_ChannelType Channel )
{

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;
    Gpt_ChannelType gptChannel_No;

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;


    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //ARREF: GPT224
        //If development error detection for the GPT module is enabled:
        //If the driver is not initialized, the function Gpt_StartTimer shall raise the error GPT_E_UNINIT.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STOPTIMER, GPT_E_UNINIT);

    }


    else if ( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {
        //ARRFE:GPT212
        //If development error detection for the GPT module is enabled:
        //If the parameter Channel is invalid (not within the range specified by configuration),
        //the function Gpt_StartTimer shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STOPTIMER, GPT_E_PARAM_CHANNEL);

    }

    else
    {

#endif

    //ARREF: GPT099
    //If development error detection for the GPT module is enabled:
    //If the function Gpt_StopTimer is called on a channel in state initialized,
    //stopped or expired, the function shall not raise a development error.

    //ARREF: GPT344
    //If the function Gpt_StopTimer is called on a channel in state initialized,
    //stopped or expired, the function shall leave without any action
    //(no change of the channel state
    if(( gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_INITIALIZED) ||
       ( gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_STOPPED) ||
       ( gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e == GPT_CHANNEL_EXPIRED) )
    {
        return;
    }

    //ARREF:GPT343
    //The state of the selected timer channel shall be changed to stopped
    //if Gpt_StopTimer is called.
    gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e = GPT_CHANNEL_STOPPED;

    //ARREF:GPT013
    //The function Gpt_StopTimer shall stop the selected timer channel.(BSW12119)
    Gpt_GtmStopTimer(Channel);

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}


//GPT013: The function Gpt_StopTimer shall stop the selected timer channel
/*!
 ***********************************************************************************************************************
 * \brief Starts a timer channel.
 *
 * The function Gpt_StartTimer shall start the selected timer channel with a defined target time
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *               Value     Target time in number of ticks.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
void Gpt_StartTimer( Gpt_ChannelType Channel, Gpt_ValueType Value )
{

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    Gpt_ChannelType gptChannel_No;
    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;

    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //ARREF: GPT224
        //If development error detection for the GPT module is enabled: If the driver is not initialized,
        //the function Gpt_StartTimer shall raise the error GPT_E_UNINIT.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STARTTIMER, GPT_E_UNINIT);
        return;

    }

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;


    if ( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {

        //ARRFE:GPT212
        //If development error detection for the GPT module is enabled: If the parameter Channel
        //is invalid (not within the range specified by configuration), the function Gpt_StartTimer
        //shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STARTTIMER, GPT_E_PARAM_CHANNEL);

    }


    else if( (0 == Value ) || ( Value > gptChannelConfig_pcst[Channel].Gpt_channelTickValueMax_cu32) )
    {

        //GPT218
        //If development error detection for the GPT module is enabled: The function Gpt_StartTimer shall
        //raise the error GPT_E_PARAM_VALUE if the parameter Value is 0 or not within the allowed range
        //(exceeding the maximum timer resolution).
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STARTTIMER, GPT_E_PARAM_VALUE);

    }


    else if ( Gpt_GtmCheckChannelState(Channel) == GPT_CHANNEL_RUNNING )
    {
        // Check the real Gpt channel state befor processing further.
        // It can be possible that after started the timer, it can got expired
        // in the cases of One-shot timer.
        //ARREF: GPT084
        //If development error detection for the GPT module is enabled: If the function Gpt_StartTimer is
        //called on a channel in state running, the function shall raise the error GPT_E_BUSY.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_STARTTIMER, GPT_E_BUSY);

    }

    else
    {

#endif

    //ARREF:GPT364
    //The state of the selected timer channel shall be changed to running if Gpt_StartTimer is called.
    gpt_ChannelRun_TimeData_st[Channel].gptChannelState_e = GPT_CHANNEL_RUNNING;


    gpt_ChannelRun_TimeData_st[Channel].Gpt_Channel_TargetTime = Value;


    Gpt_GtmStartTimer(Channel,Value);

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif

}



//GPT014
//The function Gpt_EnableNotification shall enable the interrupt notification of the
//referenced channel configured for notification (see also GPT233). The function shall
//save an attribute like notification enabled of the channel. Comment: This attribute
//affects the interrupt notification always when the driver is in normal mode.
//In sleep mode the attribute has no influence. (BSW157, BSW12067, BSW12121)

//GPT199
//The function Gpt_EnableNotification shall be pre compile time configurable On/Off by
//the configuration parameter:
//GptEnableDisableNotificationApi(BSW171)
/*!
 ***********************************************************************************************************************
 * \brief Enables the interrupt notification for a channel (relevant in normal mode).
 *
 * The function Gpt_EnableNotification shall enable the interrupt notification of the referenced channel configured
 * for notification
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_NOTIFICATION_API == STD_ON)
void Gpt_EnableNotification( Gpt_ChannelType Channel )
{

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;
    Gpt_ChannelType gptChannel_No;

    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //ARREF: GPT226
        //If development error detection for the GPT module is enabled:
        //If the driver is not initialized, the function Gpt_EnableNotification shall raise
        //the error GPT_E_UNINIT.(BSW00406)
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_ENABLENOTIFICATION, GPT_E_UNINIT);
        return;
    }

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

    if( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {
        //ARREF: GPT214
        //If development error detection for the GPT module is enabled:
        //If the parameter Channel is invalid (not within the range specified by configuration),
        //the function Gpt_EnableNotification shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_ENABLENOTIFICATION, GPT_E_PARAM_CHANNEL);
    }


    else if (gptChannelConfig_pcst[Channel].Gpt_ChannelNotification_cpfct == NULL_PTR)
    {
        //ARREF: GPT377
        //If development error detection for the GPT module is enabled:
        //If no valid notification function is configured (GptNotification), the function
        //Gpt_EnableNotification shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_ENABLENOTIFICATION, GPT_E_PARAM_CHANNEL);
    }

    else
    {

#endif /* GPT_CFG_DEV_ERROR_DETECT */

    //ARREF: GPT014
    //The function Gpt_EnableNotification shall enable the interrupt notification of the referenced
    //channel configured for notification (see also GPT233). The function shall save an attribute
    //like notification enabled of the channel.
    //Comment: This attribute affects the interrupt notification always when the driver is in normal mode.
    //In sleep mode the attribute has no influence. (BSW157, BSW12067, BSW12121

    if (gpt_DriverRun_TimeData_st.gptDriverState_e == GPT_MODE_NORMAL)
    {
        gpt_ChannelRun_TimeData_st[Channel].gptChannelNotificationState_e = GPT_CHANNEL_NOTIFICATION_ENABLED;

        Gpt_GtmEnableNotification(Channel);
    }

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* GPT_CFG_DEV_ERROR_DETECT */

}
#endif /* GPT_CFG_NOTIFICATION_API */


//GPT015
//The function Gpt_DisableNotification shall disable the interrupt notification of the referenced channel configured
//for notification (see also GPT233). The function shall save an attribute like notification disabled of the channel.
//Comment: This attribute affects the interrupt notification always when the driver is in normal mode.
//In sleep mode the attribute has no influence.(BSW157, BSW12122, BSW12067)

//GPT200
//The function Gpt_DisableNotification shall be pre compile time configurable On/Off by the configuration parameter:
//GptEnableDisableNotificationApi.(BSW171)
/*!
 ***********************************************************************************************************************
 * \brief Disables the interrupt notification for a channel (relevant in normal mode).
 *
 * The function Gpt_DisableNotification shall disable the interrupt notification of the referenced channel configured
 * for notification
 *
 *\param[in]     Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
#if (GPT_CFG_NOTIFICATION_API == STD_ON)
void Gpt_DisableNotification( Gpt_ChannelType Channel )
{

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)

    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst;
    Gpt_ChannelType gptChannel_No;

    if (GPT_MODE_UNINITIALIZED == gpt_DriverRun_TimeData_st.gptDriverState_e)
    {
        //ARREF: GPT227
        //If development error detection for the GPT module is enabled:
        //If the driver is not initialized, the function Gpt_DisableNotification shall raise
        //the error GPT_E_UNINIT.(BSW00406)
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_DISABLENOTIFICATION, GPT_E_UNINIT);
        return;
    }

    gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

    if ( (Channel > gptChannel_No) || ( gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == FALSE ) )
    {
        //ARREF: GPT217
        //If development error detection for the GPT module is enabled:
        //If the parameter Channel is invalid (not within the range specified by configuration),
        //the function Gpt_DisableNotification shall raise the error GPT_E_PARAM_CHANNEL
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_DISABLENOTIFICATION, GPT_E_PARAM_CHANNEL);
    }


    else if (gptChannelConfig_pcst[Channel].Gpt_ChannelNotification_cpfct == NULL_PTR)
    {
        //ARREF:GPT379
        //If development error detection for the GPT module is enabled:
        //If no valid notification function is configured (GptNotification), the function
        //Gpt_DisableNotification shall raise the error GPT_E_PARAM_CHANNEL.
        (void)Det_ReportError(GPT_MODULE_ID, GPT_CFG_INDEX, GPT_PRV_APIID_DISABLENOTIFICATION, GPT_E_PARAM_CHANNEL);
    }

    else
    {

#endif /* GPT_CFG_DEV_ERROR_DETECT */

    //ARREF: GPT015
    //The function Gpt_DisableNotification shall enable the interrupt notification of the referenced
    //channel configured for notification (see also GPT233). The function shall save an attribute
    //like notification enabled of the channel.
    //Comment: This attribute affects the interrupt notification always when the driver is in normal mode.
    //In sleep mode the attribute has no influence. (BSW157, BSW12122, BSW12067)
    if ( GPT_MODE_NORMAL == gpt_DriverRun_TimeData_st.gptDriverState_e )
    {
        gpt_ChannelRun_TimeData_st[Channel].gptChannelNotificationState_e = GPT_CHANNEL_NOTIFICATION_DISABLED;

        Gpt_GtmDisableNotification(Channel);
    }

#if (GPT_CFG_DEV_ERROR_DETECT == STD_ON)
    }
#endif /* GPT_CFG_DEV_ERROR_DETECT */

}
#endif /* GPT_CFG_NOTIFICATION_API */



/*!
 ***********************************************************************************************************************
 * \brief Returns the number of ticks from microseconds for the GPT channel.
 *
 * The function Gpt_Rb_Us2Ticks returns the number of ticks from the time in microseconds for the GPT channel.
 *
 *\param[in]     us_cu32   Time in microseconds.
 *               Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
Gpt_ValueType Gpt_Rb_Us2Ticks(uint32 const us_cu32, uint8 const Channel)
{

    Gpt_ValueType ret_val;
    Gpt_ChannelType gptChannel_No_Max;

    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No_Max = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

    if( (Channel <= gptChannel_No_Max ) && (gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == TRUE) )
    {
        ret_val = Mfx_MulDiv_u32u32u32_u16(us_cu32, gptChannelConfig_pcst[Channel].Gpt_channelTickFreq_uo, 1000000);

        /*
         * If the calculated value is more than the Tick value max then
         * set Max value as the output.
         */
        if(ret_val > gptChannelConfig_pcst[Channel].Gpt_channelTickValueMax_cu32)
        {
            ret_val = gptChannelConfig_pcst[Channel].Gpt_channelTickValueMax_cu32;
        }
    }
    else
    {
        ret_val = 0;
    }

    return ret_val;

}



/*!
 ***********************************************************************************************************************
 * \brief Returns the time in microseconds from the number of ticks for the GPT channel.
 *
 * The function Gpt_Rb_Ticks2Us returns the time in microseconds from the number of ticks for the GPT channel.
 *
 *\param[in]     Ticks_cu16   Number of ticks.
 *               Channel   Numeric identifier of the GPT channel.
 *\param[inout]  None
 *\param[out]    None
 ***********************************************************************************************************************
 */
uint32 Gpt_Rb_Ticks2Us(Gpt_ValueType const Ticks_cu16, uint8 const Channel)
{

    uint32 tiUs_u32;
    Gpt_ChannelType gptChannel_No_Max;

    const Gpt_Prv_ChannelConfig_tst* gptChannelConfig_pcst = gpt_UsedConfig_pcst->Gpt_Cfg_Channels_cpcst;
    gptChannel_No_Max = gpt_UsedConfig_pcst->Gpt_Cfg_NumberOfChannels_uo;

    if( (Channel <= gptChannel_No_Max ) && (gptChannelConfig_pcst[Channel].Gpt_Cfg_ChannelIsUsed_b == TRUE) )
    {
        tiUs_u32 = Mfx_MulDiv_u32u32u32_u32(Ticks_cu16, 1000000, gptChannelConfig_pcst[Channel].Gpt_channelTickFreq_uo);
    }
    else
    {
        tiUs_u32 = 0;
    }

    return tiUs_u32;

}

/*
 * These functions are not yet implemented.
 */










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
