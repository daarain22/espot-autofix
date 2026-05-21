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
//! \rba_comp rba_IoExtNull_HlfBr
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of HLFBR API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_HlfBr.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_HLFBR_API == STD_ON)
static Std_ReturnType rba_IoExtNull_HlfBrSwitchOff    (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_HlfBrGetState     (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       uint8 *stSignal_pu8);
static Std_ReturnType rba_IoExtNull_HlfBrSetDutyCycle (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       const uint16 * const ratDuty_cpcau16,
                                                       const uint16 * const ratDHDuty_cpcau16,
                                                       boolean isImmediate_b);
static Std_ReturnType rba_IoExtNull_HlfBrSetPerAndDty (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       uint32  tiPeriod_u32,
                                                       const uint16 * const ratDuty_cpcau16,
                                                       const uint16 * const ratDHDuty_cpcau16,
                                                       boolean isImmediate_b);
static Std_ReturnType rba_IoExtNull_HlfBrSetSlew      (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigHlfBr_SlewRate_ten  stSlewRate_en);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_HLFBR_API == STD_ON)
//! \brief Structure contains the set of function pointers for the HLFBR API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigHlfBr).
const rba_IoSigHlfBr_DeviceInterface_tst rba_IoExtNull_HlfBrInterface_cst =
{
    &rba_IoExtNull_HlfBrSwitchOff,
    &rba_IoExtNull_HlfBrGetState,
    &rba_IoExtNull_HlfBrSetDutyCycle,
    &rba_IoExtNull_HlfBrSetPerAndDty,
    &rba_IoExtNull_HlfBrSetSlew
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOEXTNULL_CFG_HLFBR_API == STD_ON)

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

/*!
 * \brief This function emulates the SwitchOff function of the HLFBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HLFBR signal.
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HlfBrSwitchOff (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;  // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the GetState function of the HLFBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the HLFBR signal.
 * \param [out] stSignal_pcu8 Returns the current state of the HLFBR signal (allways STD_OFF).
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HlfBrGetState (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8)
{
    (void) idSignal_u16; // Parameter unused
    if ( stSignal_pu8 == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stSignal_pu8 = STD_OFF;
    }
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetDutyCycle function of the HLFBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16      Identifies the HLFBR signal.
 * \param [in]  ratDuty_cpcau16   Desired duty cycle in %
 * \param [in]  ratDHDuty_cpcau16 Desired enable/disable duty cycle of HlfBr in %
 * \param [in]  isImmediate_b     Immediately forces output port to new values
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HlfBrSetDutyCycle (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       const uint16 * const ratDuty_cpcau16,
                                                       const uint16 * const ratDHDuty_cpcau16,
                                                       boolean isImmediate_b)
{
    (void) idSignal_u16;          // Parameter unused
    (void) ratDuty_cpcau16[0];    // Parameter unused
    (void) ratDHDuty_cpcau16[0];  // Parameter unused
    (void) isImmediate_b;         // Parameter unused

    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetPerAndDty function of the HLFBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16       Identifies the HLFBR signal.
 * \param [in]  tiPeriod_u32       Desired period value
 * \param [in]  ratDuty_cpcau16    Desired duty cycle in %
 * \param [in]  ratDHDuty_cpcau16  Desired enable/disable duty cycle of HlfBr in %
 * \param [in]  isImmediate_b      Immediately forces output port to new values
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HlfBrSetPerAndDty (rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                       uint32  tiPeriod_u32,
                                                       const uint16 * const ratDuty_cpcau16,
                                                       const uint16 * const ratDHDuty_cpcau16,
                                                       boolean isImmediate_b)
{
    (void) idSignal_u16;          // Parameter unused
    (void) tiPeriod_u32;          // Parameter unused
    (void) ratDuty_cpcau16[0];    // Parameter unused
    (void) ratDHDuty_cpcau16[0];  // Parameter unused
    (void) isImmediate_b;         // Parameter unused

    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetSlew function of the HLFBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16   Identifies the HLFBR signal.
 * \param [in]  stSlewRate_en  Desired slew rate.
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HlfBrSetSlew (rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                  rba_IoSigHlfBr_SlewRate_ten   stSlewRate_en)
{
    (void) idSignal_u16;   // Parameter unused
    (void) stSlewRate_en;  // Parameter unused
    // Do exactly nothing
    return E_OK;
}

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

#endif

//! @}
