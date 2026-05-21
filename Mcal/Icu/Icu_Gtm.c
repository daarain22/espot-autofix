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

//- Includes ------------------------------------------------------------------

#include "Icu.h"

#ifdef ICU_CFG_HW_GTM_USED

// Include private ICU header (microcontroller hardware specific ICU
// driver etc.)
# include "Icu_Prv.h"
# include "rba_Gtm.h"


// ARREF: AR4.0 ICU251
# include "SchM_Icu.h"


# define ICU_GTM_DEBUG_ON  0

//- Macros --------------------------------------------------------------------

/*
 ***************************************************************************************************
 * Compiler dependent macro for unused parameter to avoid compiler warnings.
 *
 * Usage:   ICU_PARAM_UNUSED(xNotUsed_u16);
 *
 *          for structures:
 *          ICU_PARAM_UNUSED(&xNotUsed_s);
 *
 ***************************************************************************************************
*/
# define ICU_PARAM_UNUSED(param) ((void)(param))

# if (ICU_GTM_DEBUG_ON > 0)

#  define ICU_FST_ARRAY_SIZE 10

#  define  ICU_START_SEC_VAR_CLEARED_32
#  include ICU_MEMMAP_H
static uint32 Icu_GtmNotifyReg;
static volatile uint32 Icu_ISR_enable_delay_StartValue=0;
static volatile uint32 Icu_ISR_enable_delay;

static uint32 Icu_FST_newval[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_ecntper[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_ecntofl[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_cntofl[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_glitchdet[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_ecntpuls[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_ecntcnts[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_notify[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_period[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_pulse[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_cnts[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_stlevel[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_diffecntpulse[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_diffpulse[ICU_FST_ARRAY_SIZE]={0};
static uint32 Icu_FST_systime[ICU_FST_ARRAY_SIZE]={0};
#  define  ICU_STOP_SEC_VAR_CLEARED_32
#  include ICU_MEMMAP_H

#  define  ICU_START_SEC_VAR_CLEARED_16
#  include ICU_MEMMAP_H
static uint16 Icu_ErrEcnt=0;
static uint16 Icu_array_cnt=0;
static uint16 Icu_ErrNewPulseShadow=0;
#  define  ICU_STOP_SEC_VAR_CLEARED_16
#  include ICU_MEMMAP_H

#  define  ICU_START_SEC_VAR_INIT_16
#  include ICU_MEMMAP_H
static volatile uint16 Icu_TrackingChannel=255;  // 0 = E_F_HFM1 in BSW test environment
#  define  ICU_STOP_SEC_VAR_INIT_16
#  include ICU_MEMMAP_H

# endif

# define  ICU_START_SEC_VAR_CLEARED_16
# include ICU_MEMMAP_H
static uint16 Icu_Errnonewval=0;
static uint16 Icu_Errtodet=0;
static uint16 Icu_Errcntofl=0;
static uint16 Icu_ReportNewval=0;
# define  ICU_STOP_SEC_VAR_CLEARED_16
# include ICU_MEMMAP_H



# define  ICU_START_SEC_CODE
# include ICU_MEMMAP_H

// ---------------------------------------
//! \brief ICU low level driver initialization for Gtm peripheral
//!
//! This function initializes all internal variables and the ICU structure of the
//! microcontroller according to the parameters specified in ConfigPtr_pcst.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \param ConfigPtr_pcst [in]: Pointer to ICU driver configuration set
//!
//! \return void
//!
//! \pre N/A
//!
//! \post ICU driver settings are initialized.
// ---------------------------------------
void Icu_GtmInit( const Icu_ConfigType* ConfigPtr_pcst )
{
    //const Icu_Prv_ChannelConfig_tst* SignalTab_pcst;
    Icu_ChannelType ChannelNumberMax_uo;
    Icu_ChannelType ChannelNumber_uo;

    ChannelNumberMax_uo = ConfigPtr_pcst->Icu_Cfg_NumberOfChannels_uo;

    for (ChannelNumber_uo=0; ChannelNumber_uo < ChannelNumberMax_uo; ChannelNumber_uo++ )
    {
        //SignalTab_pcst = &(ConfigPtr_pcst->Icu_Cfg_Channels_cpcst)[ChannelNumber_uo];

        // fill working buffer with config values
        Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].MeasurementEnable = FALSE;
        Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].NotificationEnable = FALSE;
        Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].InputState_en = ICU_IDLE;
        Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].tiEdgeStamp_u32 = ICU_Rb_MAXUINT32;
        //Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].ActivationEdge_en = ;
    }
}


// ---------------------------------------
//! \brief ICU driver de-initialization
//!
//! This function de-initializes the ICU driver. It sets the ICU output signals to
//! idle state and disables the ICU interrupts and ICU signal edge notifications.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Non-reentrant
//!
//! \return void
//!
//! \pre N/A
//!
//! \post ICU driver settings are de-initialized.
// ---------------------------------------
void Icu_GtmDeInit( void )
{
}


// ---------------------------------------
//! \brief ICU wakeup capability disable of a single ICU channel
//!
//! This function disables the wakeup capability of a single ICU channel
//! but only for ICU channels configured statically as wakeup capable true.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function Icu_GtmDisableWakeup shall disable the wakeup capability
//!      of a single ICU channel only for ICU channels configured statically
//!      as wakeup capable true. \n
//!      The settings done by this function are only relevant after the
//!      ICU_MODE_SLEEP is set. \n
//!      The function is re-entrant only for different channel numbers. \n
//!
//! \post Wakeup capability of respective channel is disabled.
// ---------------------------------------
void Icu_GtmDisableWakeup( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU wakeup capability (re-)enable of a single ICU channel
//!
//! This function (re-)enables the wakeup capability of the given ICU channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre This service is only feasible for ICU channels configured as wakeup
//!      capable true. \n
//!      To make the selection effective a call of the function Icu_SetMode,
//!      requesting the mode ICU_MODE_SLEEP is required. \n
//!      The function is re-entrant only for different channel numbers.
//!
//! \post Wakeup capability of respective channel is enabled.
//!
// ---------------------------------------
void Icu_GtmEnableWakeup( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU low level channel activation edge setting
//!
//! This function sets the activation-edge for the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param Activation [in]: Type of activation (if supported by hardware) \n
//!                         - ICU_RISING_EDGE \n
//!                         - ICU_FALLING_EDGE \n
//!                         - ICU_BOTH_EDGES \n
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post This service supports channels which are configured for the following
//!       IcuMeasurementMode: ICU_MODE_SIGNAL_EDGE_DETECT, ICU_MODE_TIMESTAMP,
//!       ICU_MODE_EDGE_COUNTER and ICU_MODE_SIGNAL_MEASUREMENT (autosar deviation).\n
// ---------------------------------------
void Icu_GtmSetActivationCondition( Icu_ChannelType ChannelNumber_uo, Icu_ActivationType Activation )
{
    const Icu_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Icu_ChannelBufferType_tst*          SignalBuffer_pst;
    uint32 gtm_reg_u32;

    SignalTabGtm_pcst  = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    SignalBuffer_pst = &Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    // read ctrl register
    (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_CTRL, &gtm_reg_u32 );

    // responsible for starting edge are flags DSL, ISL inside CTRL-register
    // ISL[14] DSL[13]
    //    0   |  0    low level measurement
    //    0   |  1    high level measurement
    //    1   |  0    ignore DSL and treat both edges as active edge (only applicable in TIEM)
    //    1   |  1    ignore DSL and treat both edges as active edge (only applicable in TIEM)
    // switch in ICU_MODE_SIGNAL_MEASUREMENT (TPWM) only possible by channel disable - enable sequence

    switch (Activation){
        case ICU_RISING_EDGE:
        {
            gtm_reg_u32 &= (uint32)~0x6000uL;      // reset ISL, DSL [14:13]
            gtm_reg_u32 |= ((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS); // DSL = 1
            if ((gtm_reg_u32 & (uint32)0xE) == 0u)  // check for TIM_MODE == TPWM (0)
            {
                // TIM_EN = disable
                gtm_reg_u32 &= (uint32)~((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
                // write CTRL
                (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_CTRL, gtm_reg_u32 );
                // clear NOTIFY_NEWVAL + NOTIFY_CNTOFL bit by writing a '1', leave all other bits unchanged
                (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY,
                                         ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                       + ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS) );
                // TIM_EN = enable, write CTRL follows
                gtm_reg_u32 |= ((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
            }
            break;
        }
        case ICU_FALLING_EDGE:
        {
            gtm_reg_u32 &= (uint32)~0x6000uL;      // reset ISL, DSL [14:13],
                                                   // DSL =  0
            if ((gtm_reg_u32 & (uint32)0xE) == 0u)  // check for TIM_MODE == TPWM (0)
            {
                // TIM_EN = disable
                gtm_reg_u32 &= (uint32)~((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
                // write CTRL
                (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_CTRL, gtm_reg_u32 );
                // clear NOTIFY_NEWVAL + NOTIFY_CNTOFL bit by writing a '1', leave all other bits unchanged
                (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY,
                                         ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                       + ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS) );
                // TIM_EN = enable, write CTRL follows
                gtm_reg_u32 |= ((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS);
            }
            break;
        }
        case ICU_BOTH_EDGES:
        // only applicable in TIEM
        // makes no sense for TPWM, even HW ignores ISL setting, avoid disable-enable sequence
        {
            gtm_reg_u32 |= ((uint32)1 << RBA_REG_GTM_TIMx_CHy_CTRL_ISL_POS); // ISL = 1
            break;                                                           // DSL = dont care (old value)
         }
        default: //ICU_RB_INVALID_EDGE, can only be reached if DET is disabled
            break;
    }
    // write ctrl register
    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_CTRL, gtm_reg_u32 );

    SignalBuffer_pst->ActivationEdge_en = Activation;
    SignalBuffer_pst->InputState_en = ICU_IDLE;
}

// ---------------------------------------
//! \brief ICU notification disable
//!
//! This function disables the notification of a channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post The notification for the given channel is disabled.
//!
// ---------------------------------------
void Icu_GtmDisableNotification( Icu_ChannelType ChannelNumber_uo )
{
    // Timestamp ISR is enabled generally, only notification flag in buffer must be reset
    Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].NotificationEnable = FALSE;
}

// ---------------------------------------
//! \brief ICU notification enable
//!
//! This function enables the notification on the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post The notification for the given channel is enabled.
//!
// ---------------------------------------
void Icu_GtmEnableNotification( Icu_ChannelType ChannelNumber_uo )
{
    // Timestamp ISR is enabled generally, only notification flag in buffer must be set
    Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].NotificationEnable = TRUE;
}

// ---------------------------------------
//! \brief ICU start timer value capture
//!
//! This function starts the capturing of timer values on the edges.
//!
//! Sync/Async: Asynchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param BufferPtr [in]: Pointer to the buffer-array where the timestamp
//!                        values shall be placed.
//! \param BufferSize [in]: Size of the external buffer (number of entries)
//! \param NotifyInterval [in]: Notification interval (number of events)
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Capturing of timer values has been started.
//!
// ---------------------------------------
void Icu_GtmStartTimestamp( Icu_ChannelType ChannelNumber_uo, Icu_ValueType* BufferPtr, uint16 BufferSize, uint16 NotifyInterval )
{
    const Icu_Prv_GtmChannelConfig_tst*    SignalTabGtm_pcst;
    Icu_ChannelBufferType_tst*             SignalBuffer_pst;

# if (ICU_GTM_DEBUG_ON > 0)
    Icu_GtmNotifyReg=0xFFFF;
    Icu_ISR_enable_delay=Icu_ISR_enable_delay_StartValue;
# endif
    SignalTabGtm_pcst  = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    SignalBuffer_pst = &Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    SignalBuffer_pst->MeasurementEnable = TRUE;
    SignalBuffer_pst->NotifyInterval = NotifyInterval;
    SignalBuffer_pst->MeasurementIndex = 0;
    SignalBuffer_pst->BufferPtr = BufferPtr;
    SignalBuffer_pst->BufferSize = BufferSize;

    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY, 0x1 ); // clear NEWVAL
# if (ICU_GTM_DEBUG_ON > 0)
    // workaround to add a delay before IRQ enable
    if (Icu_ISR_enable_delay == 0u)
# endif
    {
        (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_EN, 0x1 ); // enable NEWVAL IRQ
    }
# if (ICU_GTM_DEBUG_ON > 0)
    else if (Icu_ISR_enable_delay == 1u)
    {
        do
        {
            (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY, &Icu_GtmNotifyReg );
        } while ((Icu_GtmNotifyReg & 1u) != 0u);

        (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_EN, 0x1 ); // enable NEWVAL IRQ
    }
    else
    {
        do
        {
            Icu_ISR_enable_delay--;
        } while (Icu_ISR_enable_delay > 0u);

        (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY, &Icu_GtmNotifyReg );
        (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_EN, 0x1 ); // enable NEWVAL IRQ
    }
# endif
}

// ---------------------------------------
//! \brief ICU stop timer value capture
//!
//! This function stops the timestamp measurement of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Capturing of timer values has been stopped.
//!
// ---------------------------------------
void Icu_GtmStopTimestamp( Icu_ChannelType ChannelNumber_uo )
{
    const Icu_Prv_GtmChannelConfig_tst*    SignalTabGtm_pcst;
    Icu_ChannelBufferType_tst*             SignalBuffer_pst;

    SignalTabGtm_pcst  = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    SignalBuffer_pst = &Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    SignalBuffer_pst->MeasurementEnable = FALSE;
    SignalBuffer_pst->NotifyInterval = 0;
    SignalBuffer_pst->MeasurementIndex = 0;
    SignalBuffer_pst->BufferPtr = NULL_PTR;

    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_EN, 0x0 );     // disable NEWVAL IRQ
    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY, 0x1 ); // clear NEWVAL
}

// ---------------------------------------
//! \brief ICU timestamp index reading
//!
//! This function reads the timestamp index of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return ICU_CFG_INDEXType: Abstract return type to cover different
//!                        microcontrollers.
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post ICU timestamp index is provided to the caller.
//!
// ---------------------------------------
Icu_IndexType Icu_GtmGetTimestampIndex( Icu_ChannelType ChannelNumber_uo )
{
    // timestamp buffersize (and notifyinterval) is given as uint16, so there is no real choice for Icu_IndexType
    return ((Icu_IndexType)Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo].MeasurementIndex );
}

// ---------------------------------------
//! \brief ICU edge counter reset
//!
//! This function resets the value of the counted edges to zero.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post ICU edge counter is reset.
//!
// ---------------------------------------
void Icu_GtmResetEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU edge counter enable
//!
//! This function enables the counting of edges of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is available for each ICU channel in
//!      Measurement Mode Edge Counter. \n
//!      The function is re-entrant only for different channel numbers.
//!
//! \post Counting of edges is enabled for the provided channel.
//!
// ---------------------------------------
void Icu_GtmEnableEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU edge detection (re-)enable (AR4.0)
//!
//! This function enables / re-enables the detection of edges of the given
//! channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Edge detection is enabled for the provided channel.
//!
// ---------------------------------------
void Icu_GtmEnableEdgeDetection( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU edge detection disable (AR4.0)
//!
//! This function disables the detection of edges of the given
//! channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Edge detection is disabled for the provided channel.
//!
// ---------------------------------------
void Icu_GtmDisableEdgeDetection( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU edge counter disable
//!
//! This function disables the counting of edges of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!      To reset the edge counter, the service Icu_ResetEdgeCount()
//!      is available.
//!
//! \post Counting of edges is disabled for the provided channel.
//!
// ---------------------------------------
void Icu_GtmDisableEdgeCount( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU edge counter reading
//!
//! This function reads the number of counted edges.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_EdgeNumberType: Number of counted edges after the last call of
//!                             Icu_ResetEdgeCount()
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post The number of counted edges for a given channel is provided to the
//!       caller.
//!
// ---------------------------------------
Icu_EdgeNumberType Icu_GtmGetEdgeNumbers( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
    return (0);
}

// ---------------------------------------
//! \brief ICU signal measurement start
//!
//! This function starts the measurement of signals.
//!
//! Sync/Async: Asynchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post The measurement of signals beginning with the configured default start
//!       edge which occurs first after the call of this service has been
//!       started.
//!
// ---------------------------------------
void Icu_GtmStartSignalMeasurement( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU signal measurement stop
//!
//! This function stops the measurement of signals of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post The measurement of signals for the provided channel has been stopped.
//!
// ---------------------------------------
void Icu_GtmStopSignalMeasurement( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
}

// ---------------------------------------
//! \brief ICU elapsed signal time reading
//!
//! This function reads the elapsed signal time for the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_ValueType: Signal time measured between a falling/rising edge
//!                        and the consecutive rising/falling edge of the
//!                        channel (in number of ticks)!
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Elapsed time of the respective channel is provided to the caller.
//!
// ---------------------------------------
Icu_ValueType Icu_GtmGetTimeElapsed( Icu_ChannelType ChannelNumber_uo )
{
    // Check that ICU_LOW_TIME, ICU_HIGH_TIME, ICU_PERIOD_TIME but not ICU_ACTIVE_TIME is configured
    // Enter critical section
    SchM_Enter_Icu_Driver();

    if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_SignalMeasurement_pcst->Icu_Cfg_SignalMeasurementProperty_en == ICU_PERIOD_TIME)
    {
        // ARREF: ICU083
        // The function Icu_GetTimeElapsed shall read the elapsed Signal Period Time for the given channel
        // that is configured in Measurement Mode Signal Measurement, Signal Period Time. The elapsed time
        // is measured between consecutive rising (or falling) edges of the channel. The period start edge
        // is configurable.
///                TempValue_uo = Icu_Period_uo[MsChannel_uo];
///                Icu_Period_uo[MsChannel_uo] = 0;
    }
    else
    {   // ICU_LOW_TIME, ICU_HIGH_TIME
        // ARREF: ICU081
        // The function Icu_GetTimeElapsed shall read the elapsed Signal Low Time for the given channel that
        // is configured in Measurement Mode Signal Measurement, Signal Low Time. The elapsed time is measured
        // between a falling edge and the consecutive rising edge of the channel.
        // ARREF: ICU082
        // The function Icu_GetTimeElapsed shall read the elapsed Signal High Time for the given channel that
        // is configured in Measurement Mode Signal Measurement, Signal High Time. The elapsed time is measured
        // between a rising edge and the consecutive falling edge of the channel.
///             TempValue_uo = Icu_ActivePulseWidth_uo[MsChannel_uo];
///             Icu_ActivePulseWidth_uo[MsChannel_uo] = 0;
    }

    // Exit critical section
    SchM_Exit_Icu_Driver();

    return (0);
}

/* MISRA RULE 16.7 VIOLATION: temporary param unused */
// ---------------------------------------
//! \brief ICU coherent active time and period time reading
//!
//! This function reads the coherent active time and period time for the given
//! ICU ChannelNumber_uo.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//! \param DutyCycleValues [out]: Pointer to a buffer where the results (active time
//!                       and period time) shall be placed.
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post Active time and period time for the given channel is provided to
//!       the caller.
//!
// ---------------------------------------
void Icu_GtmGetDutyCycleValues( Icu_ChannelType ChannelNumber_uo, Icu_DutyCycleType* DutyCycleValues )
{
    if (Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst[ChannelNumber_uo].Icu_Cfg_SignalMeasurement_pcst->Icu_Cfg_SignalMeasurementProperty_en == ICU_DUTY_CYCLE)
    {
        // ARREF: ICU084
        // The function Icu_GetDutyCycleValues shall read the coherent active time
        // and period time for the given ICU ChannelNumber_uo, if it is configured in Measurement Mode
        // Signal Measurement, Duty Cycle Values.

        // ARREF: ICU137
        // The function Icu_GetDutyCycleValues shall return 0 in case no coherent active- and period time has been
        // captured (similar to Figure 9.19, letter A).
        // ARREF: AR3.1 ICU137, AR4.0 ICU343
        // The function Icu_GetDutyCycleValues shall return 0 in case the capturing of a requested high- and period
        // time is ongoing and not finished (meant: the function shall return 0 until the first valid value has been
        // captured and the captured value shall be stored until a new value is captured) (similar to Figure 9.19,
        // letter B).
        // ARREF: AR3.1 ICU137, AR4.0 ICU344
        // The function Icu_GetDutyCycleValues shall return 0 in case captured duty cycle values were already returned
        // once by this service and this service is called again (similar to Figure 9.19, letter D)

//        MsChannel_uo = Icu_UsedConfig_pcst->Icu_ChannelIndex_cpuo[ChannelNumber_uo];
//
//        // Enter critical section
//        SchM_Enter_Icu_Driver();
//
//        if (Icu_Period_uo[MsChannel_uo] != 0)
//        {
//            DutyCycleValues->ActiveTime = (Icu_ValueType) Icu_ActivePulseWidth_uo[MsChannel_uo];
//            DutyCycleValues->PeriodTime = (Icu_ValueType) Icu_Period_uo[MsChannel_uo];
//            Icu_ActivePulseWidth_uo[MsChannel_uo] = 0;
//            Icu_Period_uo[MsChannel_uo] = 0;
//        }
//        else
//        {
//           DutyCycleValues->ActiveTime = (Icu_ValueType) 0;
//           DutyCycleValues->PeriodTime = (Icu_ValueType) 0;
//        }
//
//        // Exit critical section
//        SchM_Exit_Icu_Driver();
    }
    else
    {
        // Do nothing!
    }
    DutyCycleValues->ActiveTime = 0;
    DutyCycleValues->PeriodTime = 0;
}

// ---------------------------------------
//! \brief ICU input status
//!
//! This function returns the status of the ICU input.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return Icu_InputStateType: ICU_ACTIVE: An activation edge has been detected
//!                             ICU_IDLE: No activation edge has been detected
//!                                       since the last call of
//!                                       Icu_GetInputState() or Icu_Init().
//!
//! \pre Only channels which are configured for the following IcuMeasurementMode
//!      are supported: ICU_MODE_SIGNAL_EDGE_DETECT and
//!      ICU_MODE_SIGNAL_MEASUREMENT. \n
//!      The function is re-entrant only for different channel numbers.
//!
//! \post The input state of a channel is provided to the caller.
//!
// ---------------------------------------
Icu_InputStateType Icu_GtmGetInputState( Icu_ChannelType ChannelNumber_uo )
{
    ICU_PARAM_UNUSED(ChannelNumber_uo);
    return (ICU_IDLE);
}


// ---------------------------------------
//! \brief ICU low level channel get all possible signal timings
//!
//! This function calculates all signal timings supported by Gtm module
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \param xResult_ps       [in/out]: Pointer to result structure to store values into \n
//!                          - Icu_rDutycycle;  current dutycycle      [100%=0x8000] \n
//!                          - Icu_tiPulse;     last high_time duration      [ticks] \n
//!                          - Icu_tiPeriod;    period duration              [ticks] \n
//!                          - Icu_tiTrandur;   time since last level change, unavailable always 0xFFFFFFFF \n
//!                          - Icu_ctPeriod;    signal period counter                \n
//!                          - Icu_stSignal;    current state of the signal          \n
//!
//! \return void
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post This service supports channels which are configured for the following
//!       IcuMeasurementMode: ICU_MODE_SIGNAL_MEASUREMENT
// ---------------------------------------
void Icu_GtmGetFullSignalTimings( Icu_ChannelType ChannelNumber_uo, Icu_FullResult_t* xResult_ps )
{
    uint32 tiPeriod_u32;         // local result for period
    uint32 tiPulseDur_u32;       // local result for highdur
    uint32 rDutycycle_u32 = 0;   // local result for dutycycle
    uint32 tiGpr1_u32=0;         // local storage for period time
    uint32 tiGpr0_u32=0;         // local storage for pulse time
    uint8  stSignal_u8 = 0;      // signal state bitfield
    uint32 stCnts_u32;           // edge count ECNT and pulse shadow register
    uint32 stCnt_u32;            // actual duration of Icu signal
    uint32 stChannel_u32;        // signal status (newval, overflow) before reading capture values
    uint32 stNewVal_u32;         // new value detected
    uint32 stTimerOfl_u32;       // timer overflow detected
    uint8  ctEdge_u8;            // edge counter, starts with rising 1
    uint8  GtmUnit_u8;           // Tim Unit
    uint8  GtmChannel_u8;        // Tim channel number
    const Icu_Prv_ChannelConfig_tst*      SignalTab_pcst;
    const Icu_Prv_GtmChannelConfig_tst*   SignalTabGtm_pcst;

    SignalTabGtm_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];

    if (rba_Gtm_GetTimIdx(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
    {
        // Read always GPR1 before GPR0, because GPR0 triggers read out acknowledge
        stChannel_u32 = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].IRQ_NOTIFY; // read status register
        tiGpr1_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].GPR1;       // read ECNT + Period
        tiGpr0_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].GPR0;       // read ECNT + Pulse
        stCnts_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].CNTS;       // read ECNT + Pulse shadow
        stCnt_u32     = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].CNT & 0x00FFFFFFuL;        // read actual duration of Icu signal
        stNewVal_u32 = (stChannel_u32 & (1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
        if (stNewVal_u32 != 0u)
        {
            // clear NOTIFY_NEWVAL + NOTIFY_CNTOFL bit by writing a '1', leave all other bits unchanged
           GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].IRQ_NOTIFY =   ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                                              + ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS);
            //tiOverflowTicksSummary_u32 = 0;
        }
        stTimerOfl_u32 = (stChannel_u32 & (1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS;
        tiPeriod_u32   = tiGpr1_u32 & 0x00FFFFFFuL;
        tiPulseDur_u32 = tiGpr0_u32 & 0x00FFFFFFuL;
        ctEdge_u8 = (uint8)((stCnts_u32 & 0xFF000000uL) >> RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS);

        if ((GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].CTRL & (1uL << RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS)) != 0u)
        {
            // high level measurement
            // ctPeriod for ctEdge pairs (1,2)(3,4)(5,6),...
            xResult_ps->Icu_ctPeriod = ( (uint8)(ctEdge_u8+1u) ) >> 1u;     // ECNT+1 / 2
            // (uint8) because edge 255 and 0 shall have same ctPeriod=0
        }
        else
        {
            // low level measurement
            // ctPeriod for ctEdge pairs (2,3)(4,5)(6,7),...
            xResult_ps->Icu_ctPeriod = (ctEdge_u8 >> 1u);     // ECNT / 2
        }

# if (ICU_GTM_DEBUG_ON > 0)
    if ((ChannelNumber_uo == Icu_TrackingChannel) || (Icu_TrackingChannel == (uint16)255) )
        {
            uint32          tiEdgeCount_u32[2];

            Icu_FST_newval[Icu_array_cnt] = stNewVal_u32;
            tiEdgeCount_u32[0] = Icu_FST_ecntpuls[Icu_array_cnt] = (tiGpr0_u32 & 0xFF000000uL) >> RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS;
            tiEdgeCount_u32[1] = Icu_FST_ecntper[Icu_array_cnt] = (tiGpr1_u32 & 0xFF000000uL) >> RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS;
            Icu_FST_period[Icu_array_cnt] = tiPeriod_u32;
            Icu_FST_pulse[Icu_array_cnt] = tiPulseDur_u32;
            Icu_FST_notify[Icu_array_cnt] = stChannel_u32;
            Icu_FST_cnts[Icu_array_cnt] = stCnts_u32 & 0x00FFFFFFuL;
            Icu_FST_ecntcnts[Icu_array_cnt]= ctEdge_u8;
            Icu_FST_ecntofl[Icu_array_cnt] = (stChannel_u32 & (1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS;
            Icu_FST_cntofl[Icu_array_cnt] = stTimerOfl_u32;
            Icu_FST_glitchdet[Icu_array_cnt] = (stChannel_u32 & (1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS;
            Icu_FST_diffecntpulse[Icu_array_cnt] = Icu_FST_ecntcnts[Icu_array_cnt] - Icu_FST_ecntper[Icu_array_cnt];
            Icu_FST_diffpulse[Icu_array_cnt] = Icu_FST_cnts[Icu_array_cnt] - tiPulseDur_u32;
            Icu_FST_stlevel[Icu_array_cnt] = ctEdge_u8 & ICU_ECNT_RISINGEDGE_MASK;
            Icu_FST_systime[Icu_array_cnt] = Mcu_Rb_GetSysTicks();

            if (tiEdgeCount_u32[0] != tiEdgeCount_u32[1])  // pulse_edge_cnt != period_edge_cnt
            {
                Icu_ErrEcnt++;
            }
            if (Icu_FST_diffpulse[Icu_array_cnt] != 0u)
            {
                Icu_ErrNewPulseShadow++;
            }
        }
# endif

        if (stNewVal_u32 == 0u)
        {
            // No new values
            Icu_Errnonewval++;
            stSignal_u8 |= (uint8)(1u << ICU_NONEWPERIOD_POS);
            if ((tiPeriod_u32 == 0u) && (tiPulseDur_u32 == 0u))
            {
                // check old TIM values, if still 0 there was no edge at all, CNT is not incrementing, OFL bit is not set
                Icu_Errtodet++;
                stSignal_u8 |= (uint8)(1u << ICU_MAX_PERIOD_VIOLATION_POS);
                // pinlevel represented by ECNT (DSL dependend)
            }
        }
        else
        {
            if (stTimerOfl_u32 == 0u)
            {
                // NewVal and NOT TimerOverflow means valid measurement
                Icu_ReportNewval++;
            }
        }

        SignalTab_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst)[ChannelNumber_uo];

        // check measured period value against configured MaxPeriod [ticks]
        // and for a missing signal check actual duration CNT against configured MaxPeriod
        if ( (SignalTab_pcst->Icu_MaxPeriod_u32 < tiPeriod_u32 )
          || (SignalTab_pcst->Icu_MaxPeriod_u32 < stCnt_u32) )
        {
            Icu_Errtodet++;
            stSignal_u8 |= (uint8)(1u << ICU_MAX_PERIOD_VIOLATION_POS);
        }

        if (stTimerOfl_u32 != 0u)
        {
            Icu_Errcntofl++;
            stSignal_u8 |= (uint8)(1u << ICU_TIMEROVERFLOW_POS);
            stSignal_u8 |= (uint8)(1u << ICU_MAX_PERIOD_VIOLATION_POS);
        }

        // ecnt is updated in all 3 registers simultanously, no need for special algorithm
        // even without any edge event ECNT (0,1) represents pin state
        stSignal_u8 |= (uint8)((ctEdge_u8 & ICU_ECNT_RISINGEDGE_MASK) << ICU_PINSTATE_POS);

        /**************************/
        /* calculating duty cycle */
        /**************************/
        if ( (stSignal_u8 & (uint8)(1u << ICU_MAX_PERIOD_VIOLATION_POS)) == 0u)  // no ICU_MAX_PERIOD_VIOLATION ?
        {
            // tiPulseDur_u32 is always ActiveDuration, single DSL change during runtime not allowed
            // duty = 0x8000 * Pulse / Period;   0x8000 = 100%
            if (tiPeriod_u32 > 0uL)  // pulse and period edge detected ?
            {
                if (tiPulseDur_u32 < (uint32)0x20000)
                {
                    rDutycycle_u32 = (tiPulseDur_u32 << 15u) / tiPeriod_u32;
                }
                else
                {
                    rDutycycle_u32 = Icu_Prv_Div_u64u32_u32_Inl((Icu_uint64)tiPulseDur_u32 << 15u, tiPeriod_u32);
                }
            }
            else
            {
                // only (ini) pulse edge detected but tiPeriod_u32=0 and maybe tiPulseDur_u32=0
                rDutycycle_u32 = 0;
                tiPulseDur_u32 = 0;
            }
        }
        else
        {   // ICU_MAX_PERIOD_VIOLATION
            tiPeriod_u32   = 0;
            tiPulseDur_u32 = 0;
            rDutycycle_u32 = 0;
        }
        /************************************/
        /* writing data to output structure */
        /************************************/
        xResult_ps->Icu_tiPeriod   = tiPeriod_u32;      // period  [ticks]
        xResult_ps->Icu_tiPulse    = tiPulseDur_u32;    // pulse duration [ticks]
        xResult_ps->Icu_rDutycycle = rDutycycle_u32;    // dutycycle
        xResult_ps->Icu_stSignal   = stSignal_u8;       // status bitfield
        // xResult_ps->Icu_ctPeriod   is written above
        xResult_ps->Icu_tiTrandur  = 0xFFFFFFFFuL;     // time since last trans
    } // rba_Gtm_GetTimIdx()
    else
    {
        // unknown rba_Gtm identifier, shall never happen
        /************************************/
        /* writing data to output structure */
        /************************************/
        xResult_ps->Icu_tiPeriod   = 0;      // period  [ticks]
        xResult_ps->Icu_tiPulse    = 0;    // pulse duration [ticks]
        xResult_ps->Icu_rDutycycle = 0;    // dutycycle
        xResult_ps->Icu_stSignal   = (uint8)( (1uL << ICU_NONEWPERIOD_POS)
                                            | (1uL << ICU_TIMEROVERFLOW_POS)
                                            | (1uL << ICU_MAX_PERIOD_VIOLATION_POS) );
        xResult_ps->Icu_ctPeriod   = 0;     // ECNT / 2
        xResult_ps->Icu_tiTrandur  = 0xFFFFFFFFuL;     // time since last trans
    }

# if (ICU_GTM_DEBUG_ON > 0)
    Icu_array_cnt++;
    if(Icu_array_cnt > (ICU_FST_ARRAY_SIZE-1))
    {
        Icu_array_cnt = 0;
    }
# endif
}

// ---------------------------------------
//! \brief ICU level channel level read
//!
//! This function reads the current Gtm input level of the given channel.
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant (limited according to ICU050)
//!
//! \param ChannelNumber_uo [in]: Numeric identifier of the ICU channel
//!
//! \return uint8: Gtm input level \n
//!                1 - high level \n
//!                0 - low  level \n
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post This service supports all IcuMeasurementMode
// ---------------------------------------
uint8 Icu_GtmGetChannelLevel( Icu_ChannelType ChannelNumber_uo )
{
    uint8    stSignal_u8 = 0;            // signal state bitfield
    uint32   stCnts_u32;                 // pinstate before reading capture values
    uint32   ctEdge_u32;
    const Icu_Prv_GtmChannelConfig_tst*   SignalTabGtm_pcst;

    SignalTabGtm_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    // read current signal/pin state
    (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_CNTS, &stCnts_u32);

    ctEdge_u32 = (stCnts_u32 & 0xFF000000uL) >> RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS;

    // ecnt is updated in all 3 registers simultanously, no need for special algorithm
    stSignal_u8 |= (uint8)((ctEdge_u32 & ICU_ECNT_RISINGEDGE_MASK) << ICU_PINSTATE_POS);

    return (stSignal_u8);
}

# define  ICU_STOP_SEC_CODE
# include ICU_MEMMAP_H

//-------------------- End of Code -------------------------------------------

#endif

//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
