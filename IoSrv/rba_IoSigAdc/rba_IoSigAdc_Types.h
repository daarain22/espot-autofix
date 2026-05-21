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

#ifndef RBA_IOSIGADC_TYPES_H
#define RBA_IOSIGADC_TYPES_H

typedef uint16 rba_IoSigAdc_stSignal_tu16;        // Type for Adc return value on input signals.
typedef uint8  rba_IoSigAdc_GroupType_tu8;        // Type for group selection
typedef uint8  rba_IoSigAdc_ConfigType;           // Type for defining ID of post build data set
typedef uint32 rba_IoSigAdc_stSignal_tu32;        // Type for the return value on internal functional call
typedef uint16 rba_IoSigAdc_ValueGroupType_tu16;  // Type for the Rambuffer or Databuffer pointers

// Type for configuring the streaming access mode buffer type.
typedef enum
{
    rba_IoSigAdc_stBufferTypeLinear_e   = 0,
    rba_IoSigAdc_stBufferTypeCircular_e = 1
} rba_IoSigAdc_stBufferType_ten;

// Type for collecting all relevant interface functions of a device driver
typedef struct
{
    // For compatibility with Mcal version lesser than BC : Mcal / 1.12.0; 0
#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)
    // Pointer to the device-specific function for getting the return value of Adc_GetRatio function
    rba_IoSigAdc_stSignal_tu16 (*GetRatio_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function for getting the return value of Adc_GetRawRatio function
    rba_IoSigAdc_stSignal_tu16 (*GetRawRatio_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function to realise the Adc_ForceLow function
    void (*ForceLow_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function to realise the Adc_Release function
    void (*Release_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
#else
    // Pointer to the device-specific function for getting the return value of Adc_GetRatio function
    Std_ReturnType (*GetRatio_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                    rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);

    // Pointer to the device-specific function for getting the return value of Adc_GetRawRatio function
    Std_ReturnType (*GetRawRatio_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
                                       rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);

    // Pointer to the device-specific function to realise the Adc_ForceLow function
    Std_ReturnType (*ForceLow_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function to realise the Adc_Release function
    Std_ReturnType (*Release_pfct)(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function to realise the Adc_Trigger function
    Std_ReturnType (*StartConversion_pfct) (rba_IoSigAdc_idSignal_tu16 idSignal_u16);

    // Pointer to the Normalisation function rba_IoSigAdc_Prv_Reg2Ratio. Applicable for rba_IoSigAdc_ConvertExt only
    Std_ReturnType (*Reg2Ratio_pfct)(uint32 regResult_u32, uint8 xResolution_u8,
                                     rba_IoSigAdc_stSignal_ts16 *stRetVal_ps16);
#endif

    // Adc_Select function is kept on hold
} rba_IoSigAdc_DeviceInterface_tst;

// Type for describing a signal's configuration (only the parts which are relevant for I/O signal interface
// functionality)
typedef struct
{
    rba_IoSigAdc_idSignal_tu16  idSignal_u16; // Index for the signal in IoMcuAdc and IoExtDev layers
    uint8    idxDeviceType_u8;                // Index of the device type
    sint32   refVoltage_s32;                  // Reference voltage
    sint32   qfMultiplication_s32;            // qfMultiplication
    sint32   rFactor_s32;                     // Routing Factor (neutral = 0x10000)
    sint32   rQuant_s32;                      // Quantization for converting voltage at ADC pin to voltage at ECU pin
    sint16   uOffset_s16;                     // Offset for converting voltage at ADC pin to voltage at ECU pin
    uint8    xFlags_u8;                       // Flags for special signal properties (e.g. ratiometric conversion)
    uint8    resolution_u8;                   // To hold the resolution value of a signal
} rba_IoSigAdc_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigAdc_SignalConfig_tst *SignalConfig_acst;        // Array of signal descriptors
} rba_IoSigAdc_PbConfig_tst;

#endif
