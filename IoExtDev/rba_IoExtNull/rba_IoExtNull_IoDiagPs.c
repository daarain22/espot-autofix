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
//! \rba_comp rba_IoExtNull_IoDiagPs
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of IoDiagPs API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_IoDiagPs.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGPS_API == STD_ON)
static Std_ReturnType rba_IoExtNull_IoDiagPsDioGetErrorInfo(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                            uint32* stDiagInfo_pu32);
static Std_ReturnType rba_IoExtNull_IoDiagPsDioTstImp(rba_IoSigDio_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagPsDioCfgDiagCrnt(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                           uint8 stDiagCrnt_u8);

static Std_ReturnType rba_IoExtNull_IoDiagPsPwmGetErrorInfo(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            uint32* stDiagInfo_pu32);
static Std_ReturnType rba_IoExtNull_IoDiagPsPwmTstImp(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_IoDiagPsPwmCfgDiagCrnt(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                           uint8 stDiagCrnt_u8);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGPS_API == STD_ON)
//! \brief Structure contains the set of function pointers for the DIO related part of the IoDiagPs API.
//! These function pointers must be used by foreign modules (e.g. rba_IoDiagPs).
const rba_IoDiagPs_DeviceInterfaceDio_tst rba_IoExtNull_IoDiagPsInterfaceDio_cst =
{
    &rba_IoExtNull_IoDiagPsDioGetErrorInfo,
    &rba_IoExtNull_IoDiagPsDioTstImp,
    &rba_IoExtNull_IoDiagPsDioCfgDiagCrnt
};
//! \brief Structure contains the set of function pointers for the PWM related part of IoDiagPs API.
//! These function pointers must be used by foreign modules (e.g. rba_IoDiagPs).
const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtNull_IoDiagPsInterfacePwm_cst =
{
    &rba_IoExtNull_IoDiagPsPwmGetErrorInfo,
    &rba_IoExtNull_IoDiagPsPwmTstImp,
    &rba_IoExtNull_IoDiagPsPwmCfgDiagCrnt
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_IODIAGPS_API == STD_ON)
/*!
 * \brief This function emulates the DioGetErrorInfo function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the DIO signal
 * \param [out] *stDiagInfo_pu32    Pointer to variable which receives the error information (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsDioGetErrorInfo(rba_IoSigDio_idSignal_tu16 idSignal_u16,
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
    (void) idSignal_u16;        // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the DioTstImp function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the DIO signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsDioTstImp(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;        // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the DioCfgDiagCrnt function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the DIO signal
 * \param [in]  stDiagCrnt_u8 Desired diagnosis current state (activated/ deactivated)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsDioCfgDiagCrnt(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                           uint8 stDiagCrnt_u8 )
{
    (void) stDiagCrnt_u8;  /* Parameter unused */
    (void) idSignal_u16; /* Parameter unused */

    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the PwmGetErrorInfo function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the PWM signal
 * \param [out] *stDiagInfo_pu32    Pointer to variable which receives the error information (always 0)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsPwmGetErrorInfo(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                            uint32* stDiagInfo_pu32)
{
    if ( stDiagInfo_pu32 == NULL_PTR )
    {
         // Do not access NULL_PTR's. By definition rba_IoExtNull still returns E_OK.
    }
    else
    {
        *stDiagInfo_pu32 = 0;
    }
    (void) idSignal_u16;        // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the PwmTstImp function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the PWM signal
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsPwmTstImp(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;        // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the PwmCfgDiagCrnt function of the IoDiagPs API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the PWM signal
 * \param [in]  stDiagCrnt_u8 Desired diagnosis current state (activated/ deactivated)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_IoDiagPsPwmCfgDiagCrnt(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                           uint8 stDiagCrnt_u8 )
{
    (void) stDiagCrnt_u8;  /* Parameter unused */
    (void) idSignal_u16; /* Parameter unused */

    // Do exactly nothing
    return E_OK;
}

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
