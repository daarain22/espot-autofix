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

#ifndef RBA_IOSIGIFADAPT_ADC_H
#define RBA_IOSIGIFADAPT_ADC_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Adc.h"

#if (RBA_IOSIGIFADAPT_CFG_ADC_ACTIVE == STD_ON)

#include "rba_IoSigAdc.h"

#if (!defined(RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


#define Adc_GetFId(idSignal_u16) (FId_InhibitNever)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

LOCAL_INLINE sint16 Adc_Get(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE sint16 Adc_GetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE sint16 Adc_GetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE sint16 Adc_GetReference(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE void Adc_ForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE void Adc_Release(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
LOCAL_INLINE sint32 Adc_GetRatioFac (void);
LOCAL_INLINE boolean Adc_Trigger(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

/*
 *  MEDC17 legacy API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 *  \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 *  \return     The return value represents the voltage at the ECU pin where the selected signal
 *              is connected to. One count of the integer return value corresponds to a change
 *              of the voltage at the ECU pin which can be configured by the QUANTIZATION tag.
 *
 */
LOCAL_INLINE sint16 Adc_Get(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    rba_IoSigAdc_stSignal_ts16  result_s16 = 0;
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_Get(idSignal_u16, &result_s16);
    return result_s16;
}

/*
 * \brief MEDC17 legacy API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 * \retval sint16  The return value represents the normalized signal voltage, i.e. the ADC input
 *                 voltage divided by the corresponding ADC reference voltage.
 */
LOCAL_INLINE sint16 Adc_GetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    rba_IoSigAdc_stSignal_ts16 result_s16 = 0;
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_GetRatio(idSignal_u16,&result_s16);
    return result_s16;
}

/*
 * \brief MEDC17 legacy API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 * \retval sint16  The return value represents the normalized signal voltage, i.e. the ADC input
 *                 voltage divided by the corresponding ADC reference voltage.
 */
LOCAL_INLINE sint16 Adc_GetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    rba_IoSigAdc_stSignal_ts16 result_s16 = 0;
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_GetRawRatio(idSignal_u16,&result_s16);
    return result_s16;
}

/*
 * MEDC17 legacy API for reading the reference voltage of an analog input.
 *  This function reads the reference voltage which is currently used for converting the analog
 *  input signal selected by the idSignal_u16 argument. In most cases, this is a constant voltage, e.g.
 *  3.3V or 5.0V.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 *
 * \retval sint16  The return value represents the reference voltage used for converting the ADC
 *                 signal specified by the xSignal argument.
 */
LOCAL_INLINE sint16 Adc_GetReference(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    rba_IoSigAdc_stSignal_ts16 result_s16 = 0;
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_GetReference(idSignal_u16,&result_s16);
    return result_s16;
}

/*
 *  MEDC17 legacy API that forces an analog input line to low voltage.
 *  This function activates a test mode for the input signal selected by the idSignal_u16 argument.
 *  Whenever this test mode is active, the analog input line corresponding to the selected
 *  signal is pulled low and the actual signal input is temporarily disconnected. The test mode
 *  is usually available only for a small subset of analog input lines and is only used for
 *  ADC monitoring, not for regular ADC functionality.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 */
LOCAL_INLINE void Adc_ForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_ForceLow(idSignal_u16);
}

/*
 *  MEDC17 legacy API that releases an analog input line (counterpart to Adc_ForceLow()).
 *  This function deactivates any test mode activated by a call to Adc_ForceLow() for the input
 *  signal selected by the idSignal_u16 argument.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin.
 */
LOCAL_INLINE void Adc_Release(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    /*  Function return value not considered in MX17 */
    (void) rba_IoSigAdc_Release(idSignal_u16);
}

/*
 * MEDC17 legacy API that returns the ratiometric factor.
 *
 * \param [in]  void
 */
LOCAL_INLINE sint32 Adc_GetRatioFac(void)
{
    /* MDG1 does not support ratiometric functionality. Return 0x10000 to keep the compatibility wih  MX17
       when the ratiometric functionality is disabled. */
       return 0x10000;
}

/*
 *  MEDC17 legacy API that starts the conversion of an analog input signal by software.
 *  This function starts the conversion of the analog input signal once selected by the idSignal_u16
 *  argument.
 *
 *  \param [in] idSignal_u16  Name of the analog input signal to convert.
 *  \return     TRUE if the request is accepted, otherwise FALSE
 */
LOCAL_INLINE boolean Adc_Trigger(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retVal = E_OK;
#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
    retVal = rba_IoSigAdc_StartConversion(idSignal_u16);
#else
    (void) idSignal_u16;    // Parameter Unused
#endif
    return ((retVal == E_OK) ? TRUE : FALSE);
}

#endif /* (RBA_IOSIGIFADAPT_CFG_ADC_ACTIVE == STD_ON) */

#endif
