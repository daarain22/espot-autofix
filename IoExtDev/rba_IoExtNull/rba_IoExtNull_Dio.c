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
//! \rba_comp rba_IoExtNull_Dio
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of DIO API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Dio.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_DIO_API == STD_ON)
static Std_ReturnType rba_IoExtNull_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                           rba_IoSigDio_stSignal_ten *stSignal_pen);
static Std_ReturnType rba_IoExtNull_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                           rba_IoSigDio_stSignal_ten  stSignal_en);
static Std_ReturnType rba_IoExtNull_DioSetDir(rba_IoSigDio_idSignal_tu16   idSignal_u16,
                                              rba_IoSigDio_stDirection_ten stDirection_en);
static Std_ReturnType rba_IoExtNull_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_DIO_API == STD_ON)
//! \brief Structure contains the set of function pointers for the DIO API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigDio).
const rba_IoSigDio_DeviceInterface_tst rba_IoExtNull_DioInterface_cst =
{
    &rba_IoExtNull_DioGet,
    &rba_IoExtNull_DioSet,
    &rba_IoExtNull_DioSwitchOff,
    &rba_IoExtNull_DioSetDir
};
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_DIO_API == STD_ON)

/*!
 * \brief This function emulates the Get function of the DIO API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16  Identifies the ECU input pin whose state shall be read
 * \param [out] *stSignal_pen Pointer to the variable which receives the ECU pin's state (always rba_IoSigDio_stIdle_e)
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                           rba_IoSigDio_stSignal_ten *stSignal_pen)
{
    if ( stSignal_pen == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stSignal_pen = rba_IoSigDio_stIdle_e;
    }
    (void) idSignal_u16; // Parameter unused
    return E_OK;
}

/*!
 * \brief This function emulates the Set function of the DIO API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin whose state shall be set
 * \param [in] stSignal_en  New desired state of the ECU pin
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                           rba_IoSigDio_stSignal_ten  stSignal_en)
{
    (void) idSignal_u16; // Parameter unused
    (void) stSignal_en;  // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SwitchOff function of the DIO API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in] idSignal_u16 Identifies the ECU output pin which shall be switched off
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16; // Parameter unused
    // Do exactly nothing
    return E_OK;
}

/*!
 * \brief This function emulates the SetDir function of the DIO API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in] idSignal_u16    Identifies the ECU pin whose direction shall be set
 * \param [in] stDirection_en  New desired direction of the ECU pin
 *
 * \retval Std_ReturnType Returns always E_OK
 */
static Std_ReturnType rba_IoExtNull_DioSetDir(rba_IoSigDio_idSignal_tu16   idSignal_u16,
                                              rba_IoSigDio_stDirection_ten stDirection_en)
{
    (void) idSignal_u16;   // Parameter unused
    (void) stDirection_en; // Parameter unused
    // Do exactly nothing
    return E_OK;
}
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
