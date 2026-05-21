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
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigAdc.h"
#include "Rte_rba_IoSigAdc.h"

#include "rba_IoMcuAdc.h"
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Adc.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Index of data set "rba_IoSigAdc_ConfigSet_4Cyl"
const rba_IoSigAdc_ConfigType rba_IoSigAdc_ConfigSet_4Cyl = 0;

#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGADC_CFG_MEMMAP_H


#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H


// Array of descriptors of all signals used in data set "rba_IoSigAdc_ConfigSet_4Cyl"
static const rba_IoSigAdc_SignalConfig_tst rba_IoSigAdc_ConfigSet_4CylSignalDescs_acst[RBA_IOSIGADC_CFG_NR_SIGNALS] =
{
    {
        // Signal "APP1_I_A"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_APP1_I_A,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        10                                        // Resolution 
    },
    {
        // Signal "APP2_I_A"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_APP2_I_A,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "BattURaw_I_A"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_BattURaw_I_A,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        3094,                                     // Multiplication Factor 
        364089,                                   // Routing Factor 
        557,                                      // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        10                                        // Resolution 
    },
    {
        // Signal "BrkMn_I_A"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_BrkMn_I_A,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        10                                        // Resolution 
    },
    {
        // Signal "E_A_DSBKV"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_DSBKV,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        2684,                                     // Multiplication Factor 
        65536,                                    // Routing Factor 
        2684,                                     // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "E_A_KND"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_KND,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        2684,                                     // Multiplication Factor 
        65536,                                    // Routing Factor 
        2684,                                     // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "E_A_LBK"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_LBK,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        2684,                                     // Multiplication Factor 
        65536,                                    // Routing Factor 
        2684,                                     // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "E_A_LDF"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_LDF,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        2684,                                     // Multiplication Factor 
        65536,                                    // Routing Factor 
        2684,                                     // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "E_A_WG"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_E_A_WG,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        10735,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        10735,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "HEGO_adS2B1ADCSens"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_HEGO_adS2B1ADCSens,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        10735,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        10735,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        10                                        // Resolution 
    },
    {
        // Signal "I_A_CTS"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_CTS,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "I_A_IATS1"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IATS1,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "I_A_IP1"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IP1,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        10735,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        10735,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "I_A_IP2"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_IP2,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        10735,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        10735,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "I_A_RAILPS"
        rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_I_A_RAILPS,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC,
        25000,                                    // Reference Voltage 
        10735,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        10735,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    },
    {
        // Signal "PIntkVUs_I_A"
        rba_IoExtNullConf_rba_IoExtNull_SignalAdc_PIntkVUs_I_A,
        RBA_IOSIGADC_CFG_DEVICE_TYPE_NULL,
        25000,                                    // Reference Voltage 
        65536,                                    // Multiplication Factor 
        65536,                                    // Routing Factor 
        65536,                                    // Quantisation 
        0,                                        // Offset Value 
        0,                                        // Flags 
        12                                        // Resolution 
    }
};

// Array with all configured postbuild datasets
const rba_IoSigAdc_PbConfig_tst rba_IoSigAdc_PbConfigTable_ast[RBA_IOSIGADC_NUM_CONFIGSETS] =
{
    {
        rba_IoSigAdc_ConfigSet_4CylSignalDescs_acst
    }
};


#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H


#define  RBA_IOSIGADC_START_SEC_CALLOUT_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

// There are no Callback function or R-Port assigned for a Signal
#define  RBA_IOSIGADC_STOP_SEC_CALLOUT_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H
