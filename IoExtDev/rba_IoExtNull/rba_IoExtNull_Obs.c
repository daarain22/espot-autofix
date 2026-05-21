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
//! \rba_comp rba_IoExtNull_Obs
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of OBS API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Obs.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_OBS_API == STD_ON)
static Std_ReturnType rba_IoExtNull_ObsGet(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                           rba_IoSigObs_xPhysResult_ts32 *result_ps32);
static Std_ReturnType rba_IoExtNull_ObsGetRaw(rba_IoSigObs_idSignal_tu8     idSignal_u8,
                                              rba_IoSigObs_xRawResult_tu32 *result_pu32);
static Std_ReturnType rba_IoExtNull_ObsGetErrorInfo(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                                    rba_IoSigObs_stErrResult_tu32 *result_pu32);
static Std_ReturnType rba_IoExtNull_ObsReset(rba_IoSigObs_idSignal_tu8 idSignal_u8);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_OBS_API == STD_ON)
//! \brief Structure contains the set of function pointers for the OBS API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigObs).
const rba_IoSigObs_DeviceInterface_tst rba_IoExtNull_ObsInterface_cst =
{
    &rba_IoExtNull_ObsGet,
    &rba_IoExtNull_ObsGetRaw,
    &rba_IoExtNull_ObsGetErrorInfo,
    &rba_IoExtNull_ObsReset
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_OBS_API == STD_ON)

/*!
 * \brief This function emulates the Get function of the OBS API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8  Identifies the OBS signal
 * \param [out] *result_ps32 Pointer to the variable which receives the onboard sensor value (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_ObsGet(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                           rba_IoSigObs_xPhysResult_ts32 *result_ps32)
{
    if ( result_ps32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *result_ps32 = 0;
    }
    (void) idSignal_u8; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetRaw function of the OBS API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8  Identifies the OBS signal
 * \param [out] *result_pu32 Pointer to the variable which receives the raw onboard sensor value (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_ObsGetRaw(rba_IoSigObs_idSignal_tu8     idSignal_u8,
                                              rba_IoSigObs_xRawResult_tu32 *result_pu32)
{
    if ( result_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *result_pu32 = 0;
    }
    (void) idSignal_u8; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the GetErrorInfo function of the OBS API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8  Identifies the OBS signal
 * \param [out] *result_pu32 Pointer to the variable which receives the error information (always RBA_IOSIGOBS_DIAG_E_ALL_OK)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_ObsGetErrorInfo(rba_IoSigObs_idSignal_tu8      idSignal_u8,
                                                    rba_IoSigObs_stErrResult_tu32 *result_pu32)
{
    if ( result_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *result_pu32 = RBA_IOSIGOBS_DIAG_E_ALL_OK; // No errors
    }
    (void) idSignal_u8; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the Reset function of the OBS API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u8  Identifies the OBS signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_ObsReset(rba_IoSigObs_idSignal_tu8 idSignal_u8)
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
