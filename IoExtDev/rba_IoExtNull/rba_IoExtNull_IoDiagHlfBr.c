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
//! \rba_comp rba_IoExtNull_IoDiagHlfBr
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of IoDiagHlfBr API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_IoDiagHlfBr.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOEXTNULL_CFG_IODIAGHLFBR_API == STD_ON)

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

static Std_ReturnType rba_IoExtNull_IoDiagHlfBrGetDiagInfo        (rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
                                                                   rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
                                                                   uint32 *stDiagInfo_pu32);
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrReqTstPls          (rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrReqSwtOffMode_Diag (rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrStSwtOffModeDiag   (rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
                                                                   uint8 *stModeSwOffTest_pu8);

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOEXTNULL_CFG_IODIAGHLFBR_API == STD_ON)

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//! \brief Structure contains the set of function pointers for the IoDiagHlfBr API.
//! These function pointers must be used by foreign modules (e.g. rba_IoDiagHlfBr).
const rba_IoDiagHlfBr_DeviceInterface_tst rba_IoExtNull_IoDiagHlfBrInterface_cst =
{
    &rba_IoExtNull_IoDiagHlfBrGetDiagInfo,
    &rba_IoExtNull_IoDiagHlfBrReqTstPls,
    &rba_IoExtNull_IoDiagHlfBrReqSwtOffMode_Diag,
    &rba_IoExtNull_IoDiagHlfBrStSwtOffModeDiag
};

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOEXTNULL_CFG_IODIAGHLFBR_API == STD_ON)

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

/*!
 * \brief This function emulates the GetDiagInfo function of the IoDiagHlfBr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the HLFBR signal
 * \param [in]  stDiagMode_en       Desired diagnostic mode of the device
 * \param [out] *stDiagInfo_pu32    Pointer to variable which receives the error information (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrGetDiagInfo(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
                                                           rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
                                                           uint32 *stDiagInfo_pu32)
{
    if ( stDiagInfo_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *stDiagInfo_pu32 = 0;
    }
    (void) idSignal_u16;     // Parameter unused
    (void) stDiagMode_en;    // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the ReqTstPls function of the IoDiagHlfBr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HLFBR signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrReqTstPls(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the ReqSwtOffModeDiag function of the IoDiagHlfBr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HLFBR signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrReqSwtOffMode_Diag(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the StSwtOffModeDiagReq function of the IoDiagHlfBr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HLFBR signal
 * \param [out] *stModeSwOffTest_pu8 Pointer to variable which receives the required switch-off mode (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHlfBrStSwtOffModeDiag(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
                                                                uint8 *stModeSwOffTest_pu8)
{
    if ( stModeSwOffTest_pu8 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *stModeSwOffTest_pu8 = 0;
    }
    (void) idSignal_u16;      // Parameter unused
    return E_OK;
}

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

#endif // (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//! @}
