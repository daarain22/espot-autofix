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

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigAdc.h"

#if (RBA_IOSIGADC_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoSigAdc_Prv.h"
#include "Rte_rba_IoSigAdc.h"
#include "Efx.h" // 64 bit Multiplication and division


#if (!defined(EFX_AR_RELEASE_MAJOR_VERSION) || \
        (EFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(EFX_AR_RELEASE_MINOR_VERSION) || \
        (EFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//-------------------------------------------------------------------------------------------------------------------
// Variables
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

const rba_IoSigAdc_PbConfig_tst *rba_IoSigAdc_Prv_PbConfig_pcst;

#define  RBA_IOSIGADC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

//-------------------------------------------------------------------------------------------------------------------
// Public functions - for BSW and Complex Drivers usage - not for ASW
//-------------------------------------------------------------------------------------------------------------------

/*!
 *  This function converts the given Raw Adc Values(convertExtValue_u16) to Digital Value.
 *  selected by the idSignal_u16 argument.
 *
 *  The functionality implemented by rba_IoSigAdc_ConvertExt() consists of the following parts:
 *
 *  - Routing: This maps a signal name (which usually describes the physical meaning of the
 *    respective analog signal) to a specific device/channel combination which defines where
 *    this signal is converted to its digital representation in the ECU hardware.
 *  - Conversion from normalized signal values measured at the corresponding ADC pin (as
 *    delivered by the device driver that controls the conversion of this analog signal to
 *    its digital representation) to a voltage which could be measured at the ECU pin where
 *    the actual signal source is connected to. This conversion takes the electrical properties
 *    of the entire signal path between the ECU pin and the ADC pin into account. It also
 *    hides device-specific properties such as ADC reference voltage.
 *
 * \param [in]  idSignal_u16          Identifies the ECU input pin whose analog value is to be read.
 * \param [in]  convertExtValue_u16   Input analog value(Raw values)
 * \param [out] strVal_ps16           Pointer to the variable which contains the result of recent analog conversion.
 *
 * \retval Std_ReturnType  E_OK     - If the conversion process is successful and the pointer is pointing to the
 *                                    resultant variable (No DET is reported).
 *                         E_NOT_OK - Signal Index out of range or Module not initialized or Null pointer is provided
 */
Std_ReturnType rba_IoSigAdc_ConvertExt(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        uint16 convertExtValue_u16, rba_IoSigAdc_stSignal_ts16 *strVal_ps16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;
#endif

    Efx_sint64 uAdc_s64; // Efx type used for 64bit multiplication, so this component stays uC & compiler independent
    sint32 uAdc_s32;
    rba_IoSigAdc_stSignal_tu32 uAdc_u32 = RBA_IOSIGADC_DEFAULT_VALUE;
    Std_ReturnType stRetVal = E_OK;

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS) ||  (NULL_PTR == strVal_ps16))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_CONVERTEXT,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_CONVERTEXT,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if (stRetVal == E_OK )
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);

        // get the SFR value/ Rambuffer value from Ext buffer
        uAdc_u32= (uint32)convertExtValue_u16;

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
        // pass the SFR value and Resolution to rba_IosigAdc_Reg2Ratio for Normalization
        uAdc_s64 = (Efx_sint64)( rba_IoSigAdc_Prv_Reg2Ratio(uAdc_u32, SignalConfig_pcst->resolution_u8));
#else
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        stRetVal = (*DeviceInterface_pcst->Reg2Ratio_pfct)(uAdc_u32, SignalConfig_pcst->resolution_u8, strVal_ps16);
        uAdc_s64 = (Efx_sint64)(*strVal_ps16);
#endif
        // Convert the normalized signal voltage to a real signal voltage at the ADC pin by
        // multiplying the ratio with the reference voltage
        uAdc_s64 = Efx_Mul_s64s32_s64(uAdc_s64, (SignalConfig_pcst->refVoltage_s32));

        // Include the correction factor introduced by additional circuitry in the signal path
        uAdc_s64 = Efx_Mul_s64s32_s64(uAdc_s64, (SignalConfig_pcst->qfMultiplication_s32));

        // Requantize to the final resolution
        uAdc_s32 = Efx_Div_s64u32_s32(uAdc_s64, RBA_IOSIGADC_DIVISION_FACTOR);

        // Result should be available in 16bit. To measure higher voltages without saturation, increase the quantisation
        *strVal_ps16 = (rba_IoSigAdc_stSignal_ts16) uAdc_s32;
    }
    return stRetVal;
}

//-------------------------------------------------------------------------------------------------------------------
// API functions - for usage by ASW and other components
//-------------------------------------------------------------------------------------------------------------------

/*!
 * \brief API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 *  The functionality implemented by rba_IoSigAdc_Get() consists of the following parts:
 *
 *  - Routing: This maps a signal name (which usually describes the physical meaning of the
 *    respective analog signal) to a specific device/channel combination which defines where
 *    this signal is converted to its digital representation in the ECU hardware.
 *  - Conversion from normalized signal values measured at the corresponding ADC pin (as
 *    delivered by the device driver that controls the conversion of this analog signal to
 *    its digital representation) to a voltage which could be measured at the ECU pin where
 *    the actual signal source is connected to. This conversion takes the electrical properties
 *    of the entire signal path between the ECU pin and the ADC pin into account. It also
 *    hides device-specific properties such as ADC reference voltage.
 *  - Ratiometric correction: This technique is used to gain maximum accuracy for signals that
 *    depend on a supply voltage different from the supply voltage used as the ADC reference.
 *    Here a dummy function Adc_GetRatioFac( ) is used in IoSigIfAdapt_Adc.h to support the
 *    ratiometric concept. On future request, code will be developed.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read
 * \param [out] strVal_ps16  Pointer to the variable which contains the result of recent ADC conversion
 *
 * \retval Std_ReturnType  E_OK     - If the conversion process is successful and the pointer is pointing to the
 *                                    resultant variable (No DET is reported).
 *                         E_NOT_OK - Signal Index out of range or Module not initialized or Null pointer is provided
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_Get(rba_IoSigAdc_idSignal_tu16 idSignal_u16, rba_IoSigAdc_stSignal_ts16 *strVal_ps16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Efx_sint64 uAdc_s64; // Efx type used for 64bit multiplication, so this component stays uC & compiler independent
    sint32 uAdc_s32;
    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
    rba_IoSigAdc_stSignal_tu32 uAdc_u32 = RBA_IOSIGADC_DEFAULT_VALUE;
#endif

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS) ||  (NULL_PTR == strVal_ps16))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GET,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GET,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if (stRetVal == E_OK )
    {
       SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
       DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
       stRetVal = (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16, strVal_ps16);
       if(stRetVal == E_OK)
       {
           uAdc_s64 = (Efx_sint64)(*strVal_ps16);
#else
       // get the SFR value/rambuffer value from the MCU Layer
       uAdc_u32 = (rba_IoSigAdc_stSignal_tu32)(
                 (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16) );

       // For DMA Access Mode, SFR value will be set as 0xFFFF in rba_IoMcuAdc to avoid misread of buffer
       // Hence Conversion is skipped for 0xFFFF and Error is initiated
       if(uAdc_u32 != RBA_IOSIGADC_DMA_RESULT_BUFFER_VALUE)
       {
           // pass the SFR value and Resolution to rba_IoSigAdc_Prv_Reg2Ratio for Normalization
           uAdc_s64 = (Efx_sint64)( rba_IoSigAdc_Prv_Reg2Ratio(uAdc_u32, SignalConfig_pcst->resolution_u8));
#endif
           // Convert the normalized signal voltage to a real signal voltage at the ADC pin by
           // multiplying the ratio with the reference voltage
           uAdc_s64 = Efx_Mul_s64s32_s64(uAdc_s64, (SignalConfig_pcst->refVoltage_s32));

           // Include the correction factor introduced by additional circuitry in the signal path
           uAdc_s64 = Efx_Mul_s64s32_s64(uAdc_s64, (SignalConfig_pcst->qfMultiplication_s32));

           // Requantize to the final resolution (division by 2^31)
           uAdc_s32 = Efx_Div_s64u32_s32(uAdc_s64, RBA_IOSIGADC_DIVISION_FACTOR);

           // Result should be available in 16bit.
           // To measure higher voltages without saturation, increase the quantisation value
           *strVal_ps16 = (rba_IoSigAdc_stSignal_ts16) uAdc_s32;
       }
#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
       else
       {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
           (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GET,
                    RBA_IOSIGADC_E_PARAM_CONFIG);
#endif
         stRetVal = E_NOT_OK;
       }
#endif
    }
    return stRetVal;
}

/*!
 * \brief API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 *  The functionality implemented by rba_IoSigAdc_GetRatio() consists of the following parts:
 *
 *  - Routing: This maps a signal name (which usually describes the physical meaning of the
 *    respective analog signal) to a specific device/channel combination which defines where
 *    this signal is converted to its digital representation in the ECU hardware.
 *  - Ratiometric correction: This technique is used to gain maximum accuracy for signals that
 *    depend on a supply voltage different from the supply voltage used as the ADC reference.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read.
 * \param [out] strVal_ps16  Pointer to the variable which contains the result of recent ADC conversion
 *
 * \retval Std_ReturnType  E_OK     - If the normalisation process is successful and the pointer is pointing to the
 *                                    resultant variable. i.e. the ADC input voltage divided by the corresponding
 *                                    ADC reference voltage (No DET is reported).
 *                         E_NOT_OK - Signal Index out of range or Module not initialized or Null pointer is provided
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_GetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16, rba_IoSigAdc_stSignal_ts16 *strVal_ps16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
    rba_IoSigAdc_stSignal_tu32 uAdc_u32 = RBA_IOSIGADC_DEFAULT_VALUE;
#endif

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS) ||  (NULL_PTR == strVal_ps16))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRATIO,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRATIO,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if (stRetVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
        // get the SFR value/rambuffer value from the MCU Layer
        stRetVal = (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16, strVal_ps16);
#else
        uAdc_u32 = (rba_IoSigAdc_stSignal_tu32)(
                 (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16) );

        // For DMA Access Mode, SFR value will be set as 0xFFFF in rba_IoMcuAdc to avoid misread of buffer
        // Hence Conversion is skipped for 0xFFFF and Error is initiated
        if(uAdc_u32 != RBA_IOSIGADC_DMA_RESULT_BUFFER_VALUE)
        {
            // pass the SFR value and Resolution to rba_IoSigAdc_Prv_Reg2Ratio for Normalization
            *strVal_ps16 = ( (rba_IoSigAdc_stSignal_ts16)
                rba_IoSigAdc_Prv_Reg2Ratio(uAdc_u32, SignalConfig_pcst->resolution_u8));
        }
        else
        {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRATIO,
                    RBA_IOSIGADC_E_PARAM_CONFIG);
#endif
            stRetVal = E_NOT_OK;
        }
#endif
    }
    return stRetVal;
}

/*!
 * \brief API for reading an analog input signal.
 *  This function reads the result of the most recent conversion of the analog input signal
 *  selected by the idSignal_u16 argument.
 *
 *  The functionality implemented by rba_IoSigAdc_GetRawRatio() consists of the routing only. This maps a
 *  signal name (which usually describes the physical meaning of the respective analog signal) to
 *  a specific device/channel combination which defines where this signal is converted to its
 *  digital representation in the ECU hardware. Different to Adc_GetRatio(), ratiometric
 *  correction is not performed here under all circumstances.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read.
 * \param [out] strVal_ps16  Pointer to the variable which contains the result of recent ADC conversion
 *
 * \retval Std_ReturnType  E_OK     - If the normalisation process is successful and the pointer is pointing to the
 *                                    resultant variable. i.e. the ADC input voltage divided by the corresponding
 *                                    ADC reference voltage (No DET is reported).
 *                         E_NOT_OK - Signal Index out of range or Module not initialized or Null pointer is provided
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_GetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                        rba_IoSigAdc_stSignal_ts16 *strVal_ps16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
    rba_IoSigAdc_stSignal_tu32 uAdc_u32 = RBA_IOSIGADC_DEFAULT_VALUE;
#endif

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS) ||  (NULL_PTR == strVal_ps16))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRAWRATIO,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRAWRATIO,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if(stRetVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
        // get the SFR value/rambuffer value from the MCU Layer
        stRetVal = (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16, strVal_ps16);
#else
        uAdc_u32 = (rba_IoSigAdc_stSignal_tu32)(
                 (*DeviceInterface_pcst->GetRatio_pfct)(SignalConfig_pcst->idSignal_u16) );

        // For DMA Access Mode, SFR value will be set as 0xFFFF in rba_IoMcuAdc to avoid misread of buffer
        // Hence Conversion is skipped for 0xFFFF and Error is initiated
        if(uAdc_u32 != RBA_IOSIGADC_DMA_RESULT_BUFFER_VALUE)
        {
            // pass the SFR value and Resolution to rba_IoSigAdc_Prv_Reg2Ratio for Normalization
            *strVal_ps16 = ( (rba_IoSigAdc_stSignal_ts16)
                rba_IoSigAdc_Prv_Reg2Ratio(uAdc_u32, SignalConfig_pcst->resolution_u8));
        }
        else
        {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETRAWRATIO,
                    RBA_IOSIGADC_E_PARAM_CONFIG);
#endif
            stRetVal = E_NOT_OK;
        }
#endif
    }
    return stRetVal;
}

/*!
 * \brief API for reading the reference voltage of an analog input.
 *  This function reads the reference voltage which is currently used for converting the analog
 *  input signal selected by the idSignal_u16 argument. In most cases, this is a constant voltage, e.g.
 *  3.3V or 5.0V.
 *
 *  The functionality implemented by rba_IoSigAdc_GetReference() consists of the following parts:
 *
 *  The functionality implemented by rba_IoSigAdc_GetReference() consists of the routing only. This maps a
 *  signal name (which usually describes the physical meaning of the respective analog signal) to
 *  a specific device/channel combination which defines where this signal is converted to its
 *  digital representation in the ECU hardware. Different to Adc_GetRatio(), ratiometric
 *  correction is not performed here under all circumstances.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read
 * \param [out] strVal_ps16  Pointer to the variable which contains the Reference Voltage Value
 *
 * \retval Std_ReturnType  E_OK     - If the pointer points to the reference voltage used for converting the ADC
 *                                    signal specified by the idSignal_u16 argument (No DET is reported).
 *                         E_NOT_OK - Signal Index out of range or Module not initialized or Null pointer is provided
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_GetReference(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                         rba_IoSigAdc_stSignal_ts16 *strVal_ps16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;

    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS) ||  (NULL_PTR == strVal_ps16))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETREFERENCE,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_GETREFERENCE,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if( stRetVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        *strVal_ps16 = (rba_IoSigAdc_stSignal_ts16)(SignalConfig_pcst->refVoltage_s32);
    }
    return stRetVal;
}

/*!
 * \brief API that forces an analog input line to low voltage.
 *  This function activates a test mode for the input signal selected by the idSignal_u16 argument.
 *  Whenever this test mode is active, the analog input line corresponding to the selected
 *  signal is pulled low and the actual signal input is temporarily disconnected. The test mode
 *  is usually available only for a small subset of analog input lines and is only used for
 *  ADC monitoring, not for regular ADC functionality.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose value is to be forced low.
 *
 * \retval Std_ReturnType  E_OK     - If the Signal is forced to low condition (No DET is reported)
 *                         E_NOT_OK - Signal index out of range or module not initialized yet.
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_ForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_FORCELOW,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_FORCELOW,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if(stRetVal == E_OK)
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
        (*DeviceInterface_pcst->ForceLow_pfct)(SignalConfig_pcst->idSignal_u16);
#else
        stRetVal = (*DeviceInterface_pcst->ForceLow_pfct)(SignalConfig_pcst->idSignal_u16);
#endif
    }
    return stRetVal;
}

/*!
 * \brief  API that releases an analog input line (counterpart to Adc_ForceLow()).
 *  This function deactivates any test mode activated by a call to Adc_ForceLow() for the input
 *  signal selected by the idSignal_u16 argument.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin which is to be released from Adc_ForceLow().
 *
 * \retval Std_ReturnType  E_OK     - If the Signal is released from force low condition (No DET is reported)
 *                         E_NOT_OK - Signal index out of range or module not initialized yet.
 */
/* MR12 RULE 8.3 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
   port-defined argument value */
Std_ReturnType rba_IoSigAdc_Release(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType stRetVal = E_OK;

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
    // Evaluate the calibration variables before performing the parameter checking in this function
    idSignal_u16 = rba_IoSigAdc_Cal(idSignal_u16);
#endif

    if (idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_RELEASE,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_RELEASE,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if (stRetVal == E_OK )
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
        (*DeviceInterface_pcst->Release_pfct)(SignalConfig_pcst->idSignal_u16);
#else
        stRetVal = (*DeviceInterface_pcst->Release_pfct)(SignalConfig_pcst->idSignal_u16);
#endif
    }
    return stRetVal;
}

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
/*!
 * \brief API to start the conversion of an analog input signal by software.
 *
 *  This function starts the conversion of the analog input signal once selected by the xSignal
 *  argument. This function internally calls the rba_IoMcuAdc function via a function pointer.
 *
 *  \param [in]  idSignal_u16  Signal Id of the input Signal.
 *
 *  \retval Std_ReturnType  E_OK     - If the input Signal is having a Software Trigger type(No DET is reported)
 *                          E_NOT_OK - If the input Signal is not Software Triggered or Signal Index out of range or
 *                                     Module not initialized yet
 *
 */
Std_ReturnType rba_IoSigAdc_StartConversion(rba_IoSigAdc_idSignal_tu16 idSignal_u16)
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_pcst;
    const rba_IoSigAdc_DeviceInterface_tst *DeviceInterface_pcst;

    Std_ReturnType stRetVal = E_OK;

    if ((idSignal_u16 >= RBA_IOSIGADC_CFG_NR_SIGNALS))
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_STARTCONVERSION,
                RBA_IOSIGADC_E_PARAM_SIGNAL);
#endif
        stRetVal = E_NOT_OK;
    }

    if (NULL_PTR == rba_IoSigAdc_Prv_PbConfig_pcst)
    {
#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGADC_MODULE_ID, RBA_IOSIGADC_INSTANCE_ID, RBA_IOSIGADC_SERVICE_ID_STARTCONVERSION,
                RBA_IOSIGADC_E_SEQ_NO_INIT);
#endif
        stRetVal = E_NOT_OK;
    }

    if (stRetVal == E_OK )
    {
        SignalConfig_pcst = &(rba_IoSigAdc_Prv_PbConfig_pcst->SignalConfig_acst[idSignal_u16]);
        DeviceInterface_pcst = rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[SignalConfig_pcst->idxDeviceType_u8];
        stRetVal = ((*DeviceInterface_pcst->StartConversion_pfct)(SignalConfig_pcst->idSignal_u16));
    }
    return stRetVal;
}
#endif

#define  RBA_IOSIGADC_STOP_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

#endif
