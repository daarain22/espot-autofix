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
//! \rba_comp rba_IoExtNull_Adc
//! \ingroup  rba_IoExtNull
//! \brief    Implementation of ADC API
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull_Adc.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ADC_API == STD_ON)
#if (RBA_IOEXTNULL_CFG_ADC_API_VERSION == RBA_IOEXTNULL_ADC_API_NEW)
static Std_ReturnType rba_IoExtNull_AdcGetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                                rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);
static Std_ReturnType rba_IoExtNull_AdcGetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                                   rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);
static Std_ReturnType rba_IoExtNull_AdcForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_AdcRelease(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_AdcStartConversion(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static Std_ReturnType rba_IoExtNull_AdcReg2Ratio(uint32 regResult_u32, uint8 xResolution_u8,
                                                            rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);
#else
static rba_IoSigAdc_stSignal_tu16 rba_IoExtNull_AdcGetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static rba_IoSigAdc_stSignal_tu16 rba_IoExtNull_AdcGetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static void rba_IoExtNull_AdcForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
static void rba_IoExtNull_AdcRelease(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
#endif
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ADC_API == STD_ON)
//! \brief Structure contains the set of function pointers for the ADC API.
//! These function pointers must be used by foreign modules (e.g. rba_IoSigAdc).
const rba_IoSigAdc_DeviceInterface_tst rba_IoExtNull_AdcInterface_cst =
{
#if (RBA_IOEXTNULL_CFG_ADC_API_VERSION == RBA_IOEXTNULL_ADC_API_NEW)
    &rba_IoExtNull_AdcGetRatio,
    &rba_IoExtNull_AdcGetRawRatio,
    &rba_IoExtNull_AdcForceLow,
    &rba_IoExtNull_AdcRelease,
    &rba_IoExtNull_AdcStartConversion,
    &rba_IoExtNull_AdcReg2Ratio
#else
    &rba_IoExtNull_AdcGetRatio,
    &rba_IoExtNull_AdcGetRawRatio,
    &rba_IoExtNull_AdcForceLow,
    &rba_IoExtNull_AdcRelease,
#endif
};

#endif

#define  RBA_IOEXTNULL_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTNULL_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_ADC_API == STD_ON)
#if (RBA_IOEXTNULL_CFG_ADC_API_VERSION == RBA_IOEXTNULL_ADC_API_NEW)
/*!
 * \brief This function emulates the GetRatio function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]   idSignal_u16      Identifies the ADC signal.
 * \param [out]  stRetVal_ps16     Pointer to the variable which contains the result of recent ADC conversion
 *
 * \retval       Std_ReturnType    Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcGetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                                rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    if ( stRetVal_ps16 == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stRetVal_ps16 = 0;        // Result value is pointing to 0 Volt
    }
    return E_OK;                   // Always Return E_OK
}

/*!
 * \brief This function emulates the GetRawRatio function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]   idSignal_u16      Identifies the ADC signal.
 * \param [out]  stRetVal_ps16     Pointer to the variable which contains the result of recent ADC conversion
 *
 * \retval       Std_ReturnType    Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcGetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                                   rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    if ( stRetVal_ps16 == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stRetVal_ps16 = 0;        // Result value is pointing to 0 Volt
    }

    return E_OK;                   // Always Return E_OK
}

/*!
 * \brief This function emulates the ForceLow function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16       Identifies the ADC signal.
 *
 * \retval      Std_ReturnType     Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    return E_OK;                   // Always Return E_OK
}

/*!
 * \brief This function emulates the Release function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16       Identifies the ADC signal.
 *
 * \retval      Std_ReturnType     Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcRelease(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    return E_OK;                   // Always Return E_OK
}

/*!
 * \brief This function emulates the StartConversion function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16    Identifies the ADC signal.
 *
 * \retval      Std_ReturnType  Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcStartConversion(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    return E_OK;                   // Always Return E_OK
}

/*!
 * \brief This function emulates the Normalisation function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  regResult_u32   Result register contents.
 * \param [in]  xResolution_u8  Resolution of the result.
 * \param [out] stRetVal_ps16   Pointer to the variable which contains the Normalised Voltage Value.
 *
 * \retval      Std_ReturnType  Always return E_OK
 */
static Std_ReturnType rba_IoExtNull_AdcReg2Ratio(uint32 regResult_u32, uint8 xResolution_u8,
                                                            rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16)
{
    (void) regResult_u32;          // Parameter unused
    (void) xResolution_u8;         // Parameter unused
    if ( stRetVal_ps16 == NULL_PTR )
    {
        // Do not write to NULL_PTR
    }
    else
    {
        *stRetVal_ps16 = 0;        // Normalised Voltage value is pointing to 0 Volt
    }
    return E_OK;                   // Always Return E_OK
}

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#else // else Old API of rba_IoSigAdc is used

/*!
 * \brief This function emulates the GetRatio function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the ADC signal.
 *
 * \retval rba_IoSigAdc_stSignal_tu16  Conversion ratio (always zero)
 */
static rba_IoSigAdc_stSignal_tu16 rba_IoExtNull_AdcGetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    return (0);                    // Return 0 Volt
}

/*!
 * \brief This function emulates the GetRawRatio function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the ADC signal.
 *
 * \retval rba_IoSigAdc_stSignal_tu16  Raw conversion ratio (always zero)
 */
static rba_IoSigAdc_stSignal_tu16 rba_IoExtNull_AdcGetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
    return (0);                    // Return 0 Volt
}

/*!
 * \brief This function emulates the ForceLow function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the ADC signal.
 */
static void rba_IoExtNull_AdcForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
}

/*!
 * \brief This function emulates the Release function of the ADC API.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [in]  idSignal_u16 Identifies the ADC signal.
 */
static void rba_IoExtNull_AdcRelease(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16;           // Parameter unused
    // Do exactly nothing
}

#endif
#endif

#endif

//! @}
