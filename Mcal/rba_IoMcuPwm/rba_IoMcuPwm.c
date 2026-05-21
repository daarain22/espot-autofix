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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUPWM_START_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUPWM_MEMMAP_H

const rba_IoSigPwm_DeviceInterface_tst rba_IoMcuPwm_DeviceInterface_cst =
{
    &rba_IoMcuPwm_GetOutPutState,
    &rba_IoMcuPwm_SetPeriodAndDuty,
    &rba_IoMcuPwm_SetPeriodAndDutyImmediate,
    &rba_IoMcuPwm_SetDutyCycle,
    &rba_IoMcuPwm_SetDutyCycleImmediate,
    &rba_IoMcuPwm_SwitchOff,
    &rba_IoMcuPwm_EnableNotification,
    &rba_IoMcuPwm_DisableNotification
};
#define  RBA_IOMCUPWM_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUPWM_MEMMAP_H


#define  RBA_IOMCUPWM_START_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

Std_ReturnType rba_IoMcuPwm_GetOutPutState(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        rba_IoSigPwm_stSignal_tu8 *stSignal_pu8)
{
    Std_ReturnType retVal_u8;
    Pwm_OutputStateType stLevel_en;
#if (PWM_CFG_GET_OUTPUT_STATE_API == STD_ON)
    stLevel_en = Pwm_GetOutputState(idSignal_u16);
    if (stLevel_en > PWM_RB_INVALID_STATE)
    {
        retVal_u8 = E_OK;
    }
    else
    {
        retVal_u8 = E_NOT_OK;
    }
    // INVALID(0), LOW(1), HIGH(2) to ONE(1), ZERO(0)
    *stSignal_pu8 = (uint8)((uint8)stLevel_en >> 1u);
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_SwitchOff(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_SET_OUTPUT_TO_IDLE_API == STD_ON)
    Pwm_SetOutputToIdle(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_SetPeriodAndDuty(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32, rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_SET_PERIOD_AND_DUTY_API == STD_ON)
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType) idSignal_u16, tiPeriod_u32);
    Pwm_SetPeriodAndDuty(idSignal_u16, tiPeriodTicks_uo, ratDuty_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_SetPeriodAndDutyImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32, rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    Std_ReturnType retVal_u8;
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType) idSignal_u16, tiPeriod_u32);
#if (PWM_CFG_SET_PERIOD_AND_DUTY_API == STD_ON)
    Pwm_RbSetPeriodAndDutyImmediate(idSignal_u16, tiPeriodTicks_uo, ratDuty_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_SetDutyCycle(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_SET_DUTY_CYCLE_API == STD_ON)
    Pwm_SetDutyCycle(idSignal_u16, ratDuty_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_SetDutyCycleImmediate(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_SET_DUTY_CYCLE_API == STD_ON)
    Pwm_RbSetDutyCycleImmediate(idSignal_u16, ratDuty_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_EnableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        Pwm_EdgeNotificationType Notification_en)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
    Pwm_EnableNotification(idSignal_u16, Notification_en);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuPwm_DisableNotification(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retVal_u8;
#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
    Pwm_DisableNotification(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

// not part of McuPwm interface structure, to be called standalone (inside period ISR)
Std_ReturnType rba_IoMcuPwm_GetPeriodAndDuty( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        Pwm_DutyCycleType* tiDutyCycleValues_ps )
{
    Pwm_DutyCycleType tiDCValuesTicks_s;

    Pwm_RbGetPeriodAndDuty( idSignal_u16, &tiDCValuesTicks_s );
    tiDutyCycleValues_ps->tiPeriod_u32 = Pwm_RbTicksToUs( idSignal_u16, tiDCValuesTicks_s.tiPeriod_u32 );
    tiDutyCycleValues_ps->tiPulse_u32  = Pwm_RbTicksToUs( idSignal_u16, tiDCValuesTicks_s.tiPulse_u32 );
    return E_OK;
}

// not part of McuPwm interface structure, to be called standalone
Std_ReturnType rba_IoMcuPwm_GetSnapshot( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
        Pwm_SnapshotType* tiSignalValues_ps )
{
    Pwm_SnapshotType tiValuesTicks_s;

    Pwm_RbGetSnapshot( idSignal_u16, &tiValuesTicks_s );
    // return of stControl_u8 is polarity information
    tiSignalValues_ps->tiCounter_u32 = Pwm_RbTicksToUs( idSignal_u16, tiValuesTicks_s.tiCounter_u32 );
    tiSignalValues_ps->tiEdge_u32[0] = Pwm_RbTicksToUs( idSignal_u16, tiValuesTicks_s.tiEdge_u32[0] );
    tiSignalValues_ps->tiEdge_u32[1] = Pwm_RbTicksToUs( idSignal_u16, tiValuesTicks_s.tiEdge_u32[1] );
    tiSignalValues_ps->tiEdge_u32[2] = Pwm_RbTicksToUs( idSignal_u16, tiValuesTicks_s.tiEdge_u32[2] );
    tiSignalValues_ps->stLevel_u8 = tiValuesTicks_s.stLevel_u8;
    // re-calculate stControl_u8 as active (1) or idle (0) depending on level and polarity
    // active = (level = polarity = 0 or 1)
    tiSignalValues_ps->stOutControl_u8 = ((tiValuesTicks_s.stLevel_u8 == tiValuesTicks_s.stOutControl_u8) ? 1u : 0u);
    return E_OK;
}

// ---------------------------------------
//! \brief Start shifted PWM channel
//!
//! Start shifted PWM channel at next master period event
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//! \param tiPeriod_u32 [in]: Period value [us] of the master channel (necessary only if
//!                           idSignal_u16=shifted pwm, will be ignored if
//!                           idSignal_u16=master pwm, because it is taken from master working buffer)
//! \param ratDutyShift_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_StartShiftedSignal( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                       rba_IoSigPwm_ratDuty_tu16 ratDuty_u16)
{
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType)idSignal_u16, tiPeriod_u32);
    Pwm_RbStartShiftedSignal( idSignal_u16, tiPeriodTicks_uo, ratDuty_u16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Stop shifted PWM channel
//!
//! Stop shifted PWM channel immediately and set level to passive
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master (recommended!) or shifted channel
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_StopShiftedSignal( rba_IoSigPwm_idSignal_tu16 idSignal_u16 )
{
    Pwm_RbStopShiftedSignal( idSignal_u16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set duty cycle of both channels, master and shifted
//!
//! Sets new duty cycles for master and shifted PWM channel at next master period event
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master
//! \param ratDutyMaster_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ratDutyShift_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetShiftedDutyCycle( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDutyMaster_u16,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDutyShift_u16 )
{
    Pwm_RbSetShiftedDutyCycle( idSignal_u16, ratDutyMaster_u16, ratDutyShift_u16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set period and duty cycle of both channels, master and shifted
//!
//! Sets new period and duty cycles for master and shifted PWM channel at next master period event
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master
//! \param tiPeriod_u32 [in]: period [us] of master and shift channel
//! \param ratDutyMaster_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ratDutyShift_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetShiftedPeriodAndDuty( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDutyMaster_u16,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDutyShift_u16 )
{
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType)idSignal_u16, tiPeriod_u32);
    Pwm_RbSetShiftedPeriodAndDuty( idSignal_u16, tiPeriodTicks_uo, ratDutyMaster_u16, ratDutyShift_u16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set duty cycle of both channels, master and shifted, immediately
//!
//! Aborts current output of the master channel and restarts with new duty cycles for master and shifted PWM channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master
//! \param ratDutyMaster_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ratDutyShift_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetShiftedDutyCycleImmediate( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDutyMaster_u16,
                                                        rba_IoSigPwm_ratDuty_tu16 ratDutyShift_u16 )
{
    Pwm_RbSetShiftedDutyCycleImmediate( idSignal_u16, ratDutyMaster_u16, ratDutyShift_u16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set period and duty cycle of both channels, master and shifted, immediately
//!
//! Aborts current output of the master channel and restarts with new period and duty cycles for master and shifted PWM channel
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different master-shift pairs of channel numbers
//!
//! \param idSignal_u16 [in]: Numeric identifier of the PWM master
//! \param tiPeriod_u32 [in]: period [us] of master and shift channel
//! \param ratDutyMaster_u16 [in]: duty cycle of master channel [0...0x8000 (=100%)]
//! \param ratDutyShift_u16 [in]: duty cycle of shifted channel [0...0x8000 (=100%)]
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetShiftedPeriodAndDutyImmediate( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDutyMaster_u16,
                                                            rba_IoSigPwm_ratDuty_tu16 ratDutyShift_u16 )
{
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType)idSignal_u16, tiPeriod_u32);
    Pwm_RbSetShiftedPeriodAndDutyImmediate( idSignal_u16, tiPeriodTicks_uo, ratDutyMaster_u16, ratDutyShift_u16 );
    return E_OK;
}


// ---------------------------------------
//! \brief Set duty cycle of given channel array
//!
//! This function sets the period and duty cycle for the shifted channels, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param idSignal_pcau16 [in]: Numeric identifier array of the PWM slaves (PwmConf_PwmChannel_<shortname>)
//! \param ratDutyGroup_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as idSignal_pcau16
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetGroupDutyCycle( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 )
{
    Pwm_RbSetGroupDutyCycle( idSignal_pcau16, ratDutyGroup_pcau16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set period and duty cycle of given channel array
//!
//! This function sets the period and duty cycle for the shifted channels, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param idSignal_pcau16 [in]: Numeric identifier array of the PWM slaves (PwmConf_PwmChannel_<shortname>)
//! \param tiPeriod_u32 [in]: period [us] of (master and) shift channel
//! \param ratDutyGroup_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as idSignal_pcau16
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetGroupPeriodAndDuty( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                          rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                    const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 )
{
    uint32 tiPeriodTicks_uo=0;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType)idSignal_pcau16[0], tiPeriod_u32);
    Pwm_RbSetGroupPeriodAndDuty( idSignal_pcau16, tiPeriodTicks_uo, ratDutyGroup_pcau16 );
    return E_OK;
}


// ---------------------------------------
//! \brief Set duty cycle of given channel array immediately
//!
//! Aborts current output of the shifted channels and restarts with new duty cycles, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param idSignal_pcau16 [in]: Numeric identifier array of the PWM slaves
//! \param ratDutyGroup_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as idSignal_pcau16
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetGroupDutyCycleImmediate( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                         const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 )
{
    Pwm_RbSetGroupDutyCycleImmediate( idSignal_pcau16, ratDutyGroup_pcau16 );
    return E_OK;
}

// ---------------------------------------
//! \brief Set period and duty cycle of given channel array immediately
//!
//! Aborts current output of the shifted channels and restarts with new period and duty cycles, master duty always 0 only used as sync channel but no output
//!
//! <b>Sync/Async:</b> Synchronous
//!
//! <b>Reentrancy:</b> Reentrant for different shift channel numbers
//!
//! \param idSignal_pcau16 [in]: Numeric identifier array of the PWM slaves (PwmConf_PwmChannel_<shortname>)
//! \param tiPeriod_u32 [in]: period [ticks] of (master and) shift channel
//! \param ratDutyGroup_pcau16 [in]: array of duty cycles of shifted channel [0...0x8000 (=100%)] in same order as idSignal_pcau16
//!
//! \return E_OK
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuPwm_SetGroupPeriodAndDutyImmediate( const rba_IoSigPwm_idSignal_tu16* idSignal_pcau16,
                                                                   rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                             const rba_IoSigPwm_ratDuty_tu16* ratDutyGroup_pcau16 )
{
    uint32 tiPeriodTicks_uo;
    tiPeriodTicks_uo=(uint32)Pwm_RbUsToTicks( (Pwm_ChannelType)idSignal_pcau16[0], tiPeriod_u32);
    Pwm_RbSetGroupPeriodAndDutyImmediate( idSignal_pcau16, tiPeriodTicks_uo, ratDutyGroup_pcau16 );
    return E_OK;
}


#define  RBA_IOMCUPWM_STOP_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
