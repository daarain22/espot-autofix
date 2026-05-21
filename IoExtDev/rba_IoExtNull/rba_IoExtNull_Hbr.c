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
//! \rba_comp rba_IoExtNull_Hbr
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of HBR API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Hbr.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_HBR_API == STD_ON)
static Std_ReturnType rba_IoExtNull_HbrSwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
static Std_ReturnType rba_IoExtNull_HbrSwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
static Std_ReturnType rba_IoExtNull_HbrSetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                        sint16 ratDuty_s16,
                                                                       boolean isImmediate_b);
static Std_ReturnType rba_IoExtNull_HbrSetPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                     uint32 tiPeriod_u32,
                                                                    boolean isImmediate_b);
static Std_ReturnType rba_IoExtNull_HbrGetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8);
static Std_ReturnType rba_IoExtNull_HbrGetDisDirStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigHbr_stHbrDisable_ten *stHbrDisable_pen,
                                                       rba_IoSigHbr_stHbrSigDir_ten  *stHbrDirection_pen);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_HBR_API == STD_ON)
//! \brief Structure contains the set of function pointers for the HBR API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigHbr).
const rba_IoSigHbr_DeviceInterface_tst rba_IoExtNull_HbrInterface_cst =
{
    &rba_IoExtNull_HbrSwitchOn,
    &rba_IoExtNull_HbrSwitchOff,
    &rba_IoExtNull_HbrSetDutyCycle,
    &rba_IoExtNull_HbrSetPeriod,
    &rba_IoExtNull_HbrGetStatus,
    &rba_IoExtNull_HbrGetDisDirStatus
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_HBR_API == STD_ON)
/*!
 * \brief This function emulates the SwitchOn function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HBR signal.
 * \param [in]  stMode_u8    Specifies the mode during switch-on.
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrSwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8)
{
    (void) idSignal_u16; // Parameter unused
    (void) stMode_u8;    // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SwitchOff function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the HBR signal.
 * \param [in]  stMode_u8    Specifies the mode during switch-off.
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrSwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8)
{
    (void) idSignal_u16; // Parameter unused
    (void) stMode_u8;    // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetDutyCycle function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16   Identifies the HBR signal.
 * \param [in]  ratDuty_s16    Desired duty cycle value
 * \param [in]  isImmediate_b  Caller reguests immediate execution
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrSetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                        sint16 ratDuty_s16,
                                                                       boolean isImmediate_b)
{
    (void) idSignal_u16;    // Parameter unused
    (void) ratDuty_s16;     // Parameter unused
    (void) isImmediate_b;   // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetPeriod function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16   Identifies the HBR signal.
 * \param [in]  tiPeriod_u32   Desired period value
 * \param [in]  isImmediate_b  Caller reguests immediate execution
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrSetPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                     uint32 tiPeriod_u32,
                                                                    boolean isImmediate_b)
{
    (void) idSignal_u16;    // Parameter unused
    (void) tiPeriod_u32;    // Parameter unused
    (void) isImmediate_b;   // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the GetStatus function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the HBR signal.
 * \param [out] stSignal_pu8  Pointer to the variable which receives the signal state (always RBA_IOSIGHBR_GETSTATE_OFF)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrGetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8)
{
    if ( stSignal_pu8 == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stSignal_pu8 = RBA_IOSIGHBR_GETSTATE_OFF;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}
/*!
 * \brief This function emulates the GetDisDirStatus function of the HBR API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16        Identifies the HBR signal.
 * \param [out] stHbrDisable_pen    Pointer to variable which receives the signal disable state
 *                                  (always rba_IoSigHbr_stHbrDisabled_e)
 * \param [out] stHbrDirection_pen  Pointer to variable which receives the signal direction state
 *                                  (always rba_IoSigHbr_stHbrSigDirForward_e)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_HbrGetDisDirStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigHbr_stHbrDisable_ten *stHbrDisable_pen,
                                                       rba_IoSigHbr_stHbrSigDir_ten  *stHbrDirection_pen)
{
    if ( (stHbrDisable_pen == NULL_PTR) || (stHbrDirection_pen == NULL_PTR) )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stHbrDisable_pen   = rba_IoSigHbr_stHbrDisabled_e;
        *stHbrDirection_pen = rba_IoSigHbr_stHbrSigDirForward_e;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
