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
//! \rba_comp rba_IoExtNull_Rtc
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of RTC API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Rtc.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_RTC_API == STD_ON)
static Std_ReturnType rba_IoExtNull_RtcGetCounter(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                                  rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                                  rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                                  rba_IoSigRtc_stCounter_tu32  *stCounter_pu32);
static Std_ReturnType rba_IoExtNull_RtcSetCounter(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                                  rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                                  rba_IoSigRtc_stCntrModes_ten stMode_en);
static Std_ReturnType rba_IoExtNull_RtcStartCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
static Std_ReturnType rba_IoExtNull_RtcStopCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_RTC_API == STD_ON)
//! \brief Structure contains the set of function pointers for the RTC API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigRtc).
const rba_IoSigRtc_DeviceInterfaceCounter_tst rba_IoExtNull_RtcInterface_cst =
{
    &rba_IoExtNull_RtcGetCounter,
    &rba_IoExtNull_RtcSetCounter,
    &rba_IoExtNull_RtcStartCounter,
    &rba_IoExtNull_RtcStopCounter
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_RTC_API == STD_ON)

/*!
 * \brief This function emulates the GetCounter function of the RTC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8        Identifies the RTC signal
 * \param [out] *tiRemaining_pu32  Remaining time value (always 0xFFFFFFFF)
 * \param [out] *stMode_pen        Counter mode (always rba_IoSigRtc_FreeRunngTimr_e)
 * \param [out] *stCounter_pu32    Counter state (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_RtcGetCounter(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                                  rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                                  rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                                  rba_IoSigRtc_stCounter_tu32  *stCounter_pu32)
{
    if ( (tiRemaining_pu32 == NULL_PTR) || (stMode_pen == NULL_PTR) || (stCounter_pu32 == NULL_PTR) )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *tiRemaining_pu32 = 0xFFFFFFFFU;             // Just report that the counter value is at max
        *stMode_pen = rba_IoSigRtc_FreeRunngTimr_e; // This is the simplest mode a counter can have
        *stCounter_pu32 = 0;                        // No bit set means: counter is stopped and no error is present
    }
    (void) idSignal_u8;                         // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the SetCounter function of the RTC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8      Identifies the RTC signal
 * \param [in]  tiRemaining_u32  Desired remaining time value
 * \param [in]  stMode_en        Desired counter mode
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_RtcSetCounter(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                                  rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                                  rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    (void) idSignal_u8;     // Parameter unused
    (void) tiRemaining_u32; // Parameter unused
    (void) stMode_en;       // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the StartCounter function of the RTC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8   Identifies the RTC signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_RtcStartCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    (void) idSignal_u8; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the StopCounter function of the RTC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8   Identifies the RTC signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_RtcStopCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    (void) idSignal_u8; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
