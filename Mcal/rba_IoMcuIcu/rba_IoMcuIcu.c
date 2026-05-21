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

#include "rba_IoMcuIcu.h"
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUICU_START_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUICU_MEMMAP_H

const rba_IoSigIcu_DeviceInterface_tst rba_IoMcuIcu_DeviceInterface_cst =
{
    &rba_IoMcuIcu_GetInPutState,
    &rba_IoMcuIcu_GetTimeElapsed,
    &rba_IoMcuIcu_GetDutyCycleValues,
    &rba_IoMcuIcu_SetActivationCondition,
    &rba_IoMcuIcu_EnableNotification,
    &rba_IoMcuIcu_DisableNotification,
    &rba_IoMcuIcu_StartTimestamp,
    &rba_IoMcuIcu_StopTimestamp,
    &rba_IoMcuIcu_GetTimestampIndex,
    &rba_IoMcuIcu_GetChannelLevel,
    &rba_IoMcuIcu_TicksToUs,
    &rba_IoMcuIcu_UsToTicks,
	&rba_IoMcuIcu_Rb_GetFullSignalTimings,
    // new interface structure available from IoSigIcu version(s) 5.0.3 / 5.2.0 / 5.3.z / 6.x.y on
#if (  ((RBA_IOSIGICU_SW_MAJOR_VERSION >= 5) && (RBA_IOSIGICU_SW_MINOR_VERSION >= 0) && (RBA_IOSIGICU_SW_PATCH_VERSION >= 3))  \
	|| ((RBA_IOSIGICU_SW_MAJOR_VERSION >= 5) && (RBA_IOSIGICU_SW_MINOR_VERSION >= 2) && (RBA_IOSIGICU_SW_PATCH_VERSION >= 0))  \
    || ((RBA_IOSIGICU_SW_MAJOR_VERSION >= 5) && (RBA_IOSIGICU_SW_MINOR_VERSION >= 3)                                        )  \
    || ((RBA_IOSIGICU_SW_MAJOR_VERSION >= 6)                                                                                )  \
	)
	&rba_IoMcuIcu_GetFullSignalTimings
#endif
};
#define  RBA_IOMCUICU_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOMCUICU_MEMMAP_H


#define  RBA_IOMCUICU_START_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

Std_ReturnType rba_IoMcuIcu_GetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        rba_IoSigIcu_stSignal_tu8 *stSignal_pu8)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_GET_INPUT_STATE_API == STD_ON)
    *stSignal_pu8 = (uint8)Icu_GetInputState(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}


Std_ReturnType rba_IoMcuIcu_GetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        rba_IoSigIcu_tiValue_tu32 *tiElapsed_u32)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_GET_TIME_ELAPSED_API == STD_ON)
    *tiElapsed_u32 = Icu_GetTimeElapsed(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuIcu_GetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_DutyCycleType *DutyCycle_uo)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_GET_DUTY_CYCLE_VALUES_API == STD_ON)
    Icu_GetDutyCycleValues(idSignal_u16, (Icu_DutyCycleType*)DutyCycle_uo);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuIcu_SetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_ActivationType stActivationType_en)
{
    Icu_SetActivationCondition(idSignal_u16, stActivationType_en);
    return E_OK;
}


Std_ReturnType rba_IoMcuIcu_EnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    Icu_EnableNotification(idSignal_u16);
    return E_OK;
}

Std_ReturnType rba_IoMcuIcu_DisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    Icu_DisableNotification(idSignal_u16);
    return E_OK;
}

Std_ReturnType rba_IoMcuIcu_StartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint32* Buffer_pu32, uint16 BufferSize_u16, uint16 NotifyInterval_u16)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_TIMESTAMP_API == STD_ON)
    Icu_StartTimestamp(idSignal_u16, Buffer_pu32, BufferSize_u16, NotifyInterval_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuIcu_StopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_TIMESTAMP_API == STD_ON)
    Icu_StopTimestamp(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuIcu_GetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint16* idTimestamp_pu16)
{
    Std_ReturnType retVal_u8;
#if (ICU_CFG_TIMESTAMP_API == STD_ON)
    *idTimestamp_pu16 = Icu_GetTimestampIndex(idSignal_u16);
    retVal_u8 = E_OK;
#else
    retVal_u8 = E_NOT_OK;
#endif
    return retVal_u8;
}

Std_ReturnType rba_IoMcuIcu_GetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint8* stLevel_pu8)
{
    *stLevel_pu8 = Icu_RbGetChannelLevel(idSignal_u16);
    return E_OK;
}

Std_ReturnType rba_IoMcuIcu_TicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint32 tiTicks_u32, uint32* tiMicroseconds_pu32)
{
    *tiMicroseconds_pu32 = Icu_RbTicksToUs( idSignal_u16, tiTicks_u32);
    return E_OK;
}

Std_ReturnType rba_IoMcuIcu_UsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        uint32 tiMicroseconds_u32, uint32* tiTicks_pu32)
{
    *tiTicks_pu32 = Icu_RbUsToTicks( idSignal_u16, tiMicroseconds_u32);
    return E_OK;
}

// ---------------------------------------
//! \brief ICU read full signal timings
//!
//! This is a RB enhancement interface to combine all signal information of different
//! measurement modes into one interface, because Gtm provides all information by default
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant
//!
//! \param idSignal_u16 [in]: Numeric identifier of the ICU channel
//! \param xResult_ps   [out]: Pointer to a buffer where the result information shall be placed.
//!
//! \return Std_ReturnType: always E_OK
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post  For the given channel return values are provided
//!     uint32       Icu_rDutycycle  current dutycycle      [100%=0x8000]
//!     uint32       Icu_tiPulse     last active_time duration    [us]
//!     uint32       Icu_tiPeriod    period duration              [us]
//!     uint32       Icu_tiTrandur   always 0xFFFFFFFF
//!     uint32       Icu_ctPeriod    signal period counter
//!     uint8        Icu_stSignal    current state of the signal
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuIcu_Rb_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
        Icu_FullResult_t *xResult_ps)
{
    uint32 clockres_u32;
    Icu_FullResult_t xResultTicks_s;

    Icu_RbGetFullSignalTimings ( idSignal_u16, &xResultTicks_s );
    clockres_u32 = Icu_RbGetChannelClockRes (idSignal_u16);
    // time [us] = ticks * clockres [ns] / 1000
    // range 32bit [us] = 24bit [ticks] * 9bit [400] : check for values 0xFFFFFFFF / 400
    if ((clockres_u32 == 25u) || (xResultTicks_s.Icu_tiPeriod < 0xA3D70BuL))
    {
        xResult_ps->Icu_tiPeriod = (xResultTicks_s.Icu_tiPeriod * clockres_u32) / 1000u;
        xResult_ps->Icu_tiPulse  = (xResultTicks_s.Icu_tiPulse  * clockres_u32) / 1000u;
    }
    else
    {
        xResult_ps->Icu_tiPeriod = (xResultTicks_s.Icu_tiPeriod/1000u) * clockres_u32;
        xResult_ps->Icu_tiPulse  = (xResultTicks_s.Icu_tiPulse /1000u) * clockres_u32;
    }

    xResult_ps->Icu_tiTrandur = 0xFFFFFFFFuL;   // not supported
    xResult_ps->Icu_ctPeriod = xResultTicks_s.Icu_ctPeriod;
    xResult_ps->Icu_rDutycycle = xResultTicks_s.Icu_rDutycycle;
    xResult_ps->Icu_stSignal = xResultTicks_s.Icu_stSignal;

    return E_OK;
}


// ---------------------------------------
//! \brief ICU read full signal timings
//!
//! This is a RB enhancement interface to combine all signal information of different
//! measurement modes into one interface, because Gtm provides all information by default
//!
//! Sync/Async: Synchronous
//!
//! Reentrancy: Reentrant
//!
//! \param idSignal_u16 [in]: Numeric identifier of the ICU channel
//! \param xResult_pst  [out]: Pointer to a buffer where the result information shall be placed.
//!
//! \return Std_ReturnType: always E_OK
//!
//! \pre The function is re-entrant only for different channel numbers.
//!
//! \post  For the given channel return values are provided
//!     uint32       Icu_rDutycycle  current dutycycle      [100%=0x8000]
//!     uint32       Icu_tiPulse     last active_time duration    [25 ns]
//!     uint32       Icu_tiPeriod    period duration              [25 ns]
//!     uint32       Icu_tiTrandur   always 0xFFFFFFFF
//!     uint32       Icu_ctPeriod    signal period counter
//!     uint8        Icu_stSignal    current state of the signal
//!
// ---------------------------------------
Std_ReturnType rba_IoMcuIcu_GetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 Icu_FullResult_t *         xResult_pst)
{
    uint32           clockres_u32;
    Icu_FullResult_t xResultTicks_st;

    // get signal results from HW, get actual resolution of signal
    Icu_RbGetFullSignalTimings ( idSignal_u16, &xResultTicks_st );
    clockres_u32 = Icu_RbGetChannelClockRes (idSignal_u16);

    // convert received times to a common resolution of 25 ns
    // expected and supported clock resolutions are either 25 ns or 400 ns
    if ( clockres_u32 == 400u )
    {
        // convert 400 ns resolution to 25 ns resolution
        // maximum return value is 0x00FFFFFF, so a multiplication by 16 does not cross uint32 boundaries
        xResult_pst->Icu_tiPeriod = xResultTicks_st.Icu_tiPeriod * 16u;
        xResult_pst->Icu_tiPulse  = xResultTicks_st.Icu_tiPulse  * 16u;
    }
    else // clockres_u32 == 25
    {
        // don't change anything for 25 ns resolution
        xResult_pst->Icu_tiPeriod = xResultTicks_st.Icu_tiPeriod;
        xResult_pst->Icu_tiPulse  = xResultTicks_st.Icu_tiPulse;
    }
    // directly fill the rest of the return structure
    xResult_pst->Icu_tiTrandur  = 0xFFFFFFFFuL;   // not supported
    xResult_pst->Icu_ctPeriod   = xResultTicks_st.Icu_ctPeriod;
    xResult_pst->Icu_rDutycycle = xResultTicks_st.Icu_rDutycycle;
    xResult_pst->Icu_stSignal   = xResultTicks_st.Icu_stSignal;

    return E_OK;
}

#define  RBA_IOMCUICU_STOP_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
