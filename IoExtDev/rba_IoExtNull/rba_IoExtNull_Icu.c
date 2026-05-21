/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtNull_Icu
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of ICU API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Icu.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ICU_API == STD_ON)
static Std_ReturnType rba_IoExtNull_IcuGetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigIcu_stSignal_tu8 *stSignal_pu8);
static Std_ReturnType rba_IoExtNull_IcuGetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                      rba_IoSigIcu_tiValue_tu32 *tiElapsed_u32);
static Std_ReturnType rba_IoExtNull_IcuGetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                          Icu_DutyCycleType *DutyCycle_uo);
static Std_ReturnType rba_IoExtNull_IcuSetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                              Icu_ActivationType stActivationType_en);
static Std_ReturnType rba_IoExtNull_IcuEnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IcuDisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IcuStartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                      uint32* Buffer_pu32,
                                                      uint16 BufferSize_u16,
                                                      uint16 NotifyInterval_u16);
static Std_ReturnType rba_IoExtNull_IcuStopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IcuGetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                         uint16* idTimestamp_pu16);
static Std_ReturnType rba_IoExtNull_IcuGetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                       uint8* stLevel_pu8);
static Std_ReturnType rba_IoExtNull_IcuTicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 uint32 tiTicks_u32,
                                                 uint32* tiMicroseconds_pu32);
static Std_ReturnType rba_IoExtNull_IcuUsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 uint32 tiMicroseconds_u32,
                                                 uint32* tiTicks_pu32);
static Std_ReturnType rba_IoExtNull_IcuGetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 Icu_FullResult_t *xResult_ps);
static Std_ReturnType rba_IoExtNull_IcuGetFullSignalTimingsNew(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 Icu_FullResult_t *xResult_pst);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ICU_API == STD_ON)
//! \brief Structure contains the set of function pointers for the ICU API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigIcu).
const rba_IoSigIcu_DeviceInterface_tst rba_IoExtNull_IcuInterface_cst =
{
    &rba_IoExtNull_IcuGetInPutState,
    &rba_IoExtNull_IcuGetTimeElapsed,
    &rba_IoExtNull_IcuGetDutyCycleValues,
    &rba_IoExtNull_IcuSetActivationCondition,
    &rba_IoExtNull_IcuEnableNotification,
    &rba_IoExtNull_IcuDisableNotification,
    &rba_IoExtNull_IcuStartTimestamp,
    &rba_IoExtNull_IcuStopTimestamp,
    &rba_IoExtNull_IcuGetTimestampIndex,
    &rba_IoExtNull_IcuGetChannelLevel,
    &rba_IoExtNull_IcuTicksToUs,
    &rba_IoExtNull_IcuUsToTicks,
    &rba_IoExtNull_IcuGetFullSignalTimings,
    &rba_IoExtNull_IcuGetFullSignalTimingsNew
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ICU_API == STD_ON)
/*!
 * \brief This function emulates the GetInPutState function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal.
 * \param [out] *stSignal_pu8 Pointer to the variable which receives the signal state (always STD_LOW)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetInPutState(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigIcu_stSignal_tu8 *stSignal_pu8)
{
    if ( stSignal_pu8 == NULL_PTR )
    {
         // Do not access NULL_PTR's
    }
    else
    {
        *stSignal_pu8 = STD_LOW;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetTimeElapsed function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16   Identifies the ICU signal.
 * \param [out] *tiElapsed_u32 Pointer to the variable which receives the elapsed time (always zero)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetTimeElapsed(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                      rba_IoSigIcu_tiValue_tu32 *tiElapsed_u32)
{
    if ( tiElapsed_u32 == NULL_PTR )
    {
         // Do not access NULL_PTR's
    }
    else
    {
        *tiElapsed_u32 = 0;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetDutyCycleValues function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal.
 * \param [out] *DutyCycle_uo Pointer to the structure which receives the duty cycle values (always zero)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetDutyCycleValues(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                          Icu_DutyCycleType         *DutyCycle_uo)
{
    if ( DutyCycle_uo == NULL_PTR )
    {
         // Do not access NULL_PTR's
    }
    else
    {
        DutyCycle_uo->ActiveTime = 0;
        DutyCycle_uo->PeriodTime = 0;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the SetActivationCondition function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16         Identifies the ICU signal
 * \param [in]  stActivationType_en  Desired activation type
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuSetActivationCondition(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                              Icu_ActivationType         stActivationType_en)
{
    (void) idSignal_u16;        // Parameter unused
    (void) stActivationType_en; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the EnableNotification function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuEnableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the DisableNotification function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuDisableNotification(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the StartTimestamp function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the ICU signal
 * \param [out] *Buffer_pu32        Pointer to buffer for timestamp values (always zero)
 * \param [in]  BufferSize_u16      Size of the buffer
 * \param [in]  NotifyInterval_u16  Desired notification interval
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuStartTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                      uint32 *Buffer_pu32,
                                                      uint16  BufferSize_u16,
                                                      uint16  NotifyInterval_u16)
{
    if ( Buffer_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's
    }
    else
    {
        *Buffer_pu32 = 0;          // Send a timestamp of zero back to the caller
    }
    (void) idSignal_u16;       // Parameter unused
    (void) BufferSize_u16;     // Parameter unused
    (void) NotifyInterval_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the StopTimestamp function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the ICU signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuStopTimestamp(rba_IoSigIcu_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the StartTimestamp function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16      Identifies the ICU signal
 * \param [out] *idTimestamp_pu16 Pointer to variable which receives the timestamp index (always zero)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetTimestampIndex(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                         uint16 *idTimestamp_pu16)
{
    if ( idTimestamp_pu16 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *idTimestamp_pu16 = 0; // Tell the caller that there is just one timestamp
    }
    (void) idSignal_u16;   // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetChannelLevel function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal
 * \param [out] *stLevel_pu8  Pointer to variable which receives the signal level (always zero)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetChannelLevel(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                       uint8 *stLevel_pu8)
{
    if ( stLevel_pu8 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *stLevel_pu8 = 0;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the TicksToUs function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16          Identifies the ICU signal
 * \param [in]  tiTicks_u32           given number of processor ticks
 * \param [out] *tiMicroseconds_pu32  Pointer to variable which receives the microsecond value (always 1)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuTicksToUs(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 uint32  tiTicks_u32,
                                                 uint32 *tiMicroseconds_pu32)
{
    if ( tiMicroseconds_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *tiMicroseconds_pu32 = 1; // Tell the caller that his given ticks are equal to one microsecond
    }
    (void) idSignal_u16;      // Parameter unused
    (void) tiTicks_u32;       // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the UsToTicks function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the ICU signal
 * \param [in]  tiMicroseconds_u32  given number of microseconds
 * \param [out] *tiTicks_pu32       Pointer to variable which receives the processor ticks value (always 1)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuUsToTicks(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                 uint32  tiMicroseconds_u32,
                                                 uint32 *tiTicks_pu32 )
{
    if ( tiTicks_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *tiTicks_pu32 = 1;         // Tell the caller that his given microseconds are equal to one tick
    }
    (void) idSignal_u16;       // Parameter unused
    (void) tiMicroseconds_u32; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetFullSignalTimings function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal
 * \param [out] *xResult_ps   Pointer to structure which receives the signal timings (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetFullSignalTimings(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                            Icu_FullResult_t *xResult_ps)
{
    if ( xResult_ps == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        (*xResult_ps).Icu_rDutycycle = 0;// Safe Value
        (*xResult_ps).Icu_tiPulse = 0;// Safe Value
        (*xResult_ps).Icu_tiPeriod = 0;// Safe Value
        (*xResult_ps).Icu_tiTrandur = 0;// Safe Value
        (*xResult_ps).Icu_ctPeriod = 0;// Safe Value
        (*xResult_ps).Icu_stSignal = 0;// Safe Value
    }
    (void) idSignal_u16;       // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the IcuGetFullSignalTimingsNew function of the ICU API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ICU signal
 * \param [out] *xResult_pst  Pointer to structure which receives the signal timings (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IcuGetFullSignalTimingsNew(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                            Icu_FullResult_t *xResult_pst)
{
    if ( NULL_PTR == xResult_pst )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        (*xResult_pst).Icu_rDutycycle = 0;// Safe Value
        (*xResult_pst).Icu_tiPulse = 0;// Safe Value
        (*xResult_pst).Icu_tiPeriod = 0;// Safe Value
        (*xResult_pst).Icu_tiTrandur = 0;// Safe Value
        (*xResult_pst).Icu_ctPeriod = 0;// Safe Value
        (*xResult_pst).Icu_stSignal = 0;// Safe Value
    }
    (void) idSignal_u16;       // Parameter unused
    return E_OK;
}

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
