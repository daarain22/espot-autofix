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
//! \rba_comp rba_IoExtNull_IoDiagHbr
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of IoDiagHbr API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_IoDiagHbr.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGHBR_API == STD_ON)
static Std_ReturnType rba_IoExtNull_IoDiagHbrGetDiagInfo(rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                                         rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
                                                         uint32 *stDiagInfo_pu32);
static Std_ReturnType rba_IoExtNull_IoDiagHbrReqTstPls(rba_IoDiagHbr_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagHbrReqSwtOffMode_Diag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagHbrStSwtOffModeDiag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                                              uint8 *stModeSwOffTest_pu8);
#endif


#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGHBR_API == STD_ON)
//! \brief Structure contains the set of function pointers for the IoDiagHbr API.
//! These function pointers must be used by foreign modules (e.g. rba_IoDiagHbr).
const rba_IoDiagHbr_DeviceInterface_tst rba_IoExtNull_IoDiagHbrInterface_cst =
{
    &rba_IoExtNull_IoDiagHbrGetDiagInfo,
    &rba_IoExtNull_IoDiagHbrReqTstPls,
    &rba_IoExtNull_IoDiagHbrReqSwtOffMode_Diag,
    &rba_IoExtNull_IoDiagHbrStSwtOffModeDiag
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGHBR_API == STD_ON)

/*!
 * \brief This function emulates the GetDiagInfo function of the IoDiagHbr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the HBR signal
 * \param [in]  stDiagMode_en       Desired diagnostic mode of the device
 * \param [out] *stDiagInfo_pu32    Pointer to variable which receives the error information (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHbrGetDiagInfo(rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
                                                         rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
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
 * \brief This function emulates the ReqTstPls function of the IoDiagHbr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HBR signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHbrReqTstPls(rba_IoDiagHbr_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the ReqSwtOffModeDiag function of the IoDiagHbr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HBR signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHbrReqSwtOffMode_Diag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;     // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the StSwtOffModeDiagReq function of the IoDiagHbr API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HBR signal
 * \param [out] *stModeSwOffTest_pu8 Pointer to variable which receives the required switch-off mode (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagHbrStSwtOffModeDiag(rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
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

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
