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

#ifndef RBA_IOSIGADC_CFG_H
#define RBA_IOSIGADC_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Software versions
#define RBA_IOSIGADC_SW_MAJOR_VERSION                           6
#define RBA_IOSIGADC_SW_MINOR_VERSION                           17
#define RBA_IOSIGADC_SW_PATCH_VERSION                           0

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGADC_CFG_MEMMAP_H "rba_IoSigAdc_Cfg_MemMap.h"

// Enables/disables module level activation
#define RBA_IOSIGADC_CFG_MODULE_ACTIVE                          STD_ON


// Enables/disables the development error detection functionality
#define RBA_IOSIGADC_CFG_DEV_ERROR_DETECT                       STD_OFF


// Enables/disables the version info API
#define RBA_IOSIGADC_CFG_VERSION_INFO_API                       STD_OFF


// Status of Request Compatibility Tag
// RBA_IOSIGADC_OLD - Selected Mcal version is lesser than BC : Mcal / 1.12.0; 0
// RBA_IOSIGADC_NEW - Selected Mcal version is greater than or equal to BC : Mcal / 1.12.0; 0
// Do not modify the Value here. Settings should be changed in the Configuration only
#define RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY                  RBA_IOSIGADC_NEW


// Enables/disables the support of calibration variables
#define RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT                    STD_OFF

// Device types
#define RBA_IOSIGADC_CFG_DEVICE_TYPE_ADC                        0 // Device driver name: rba_IoMcuAdc
#define RBA_IOSIGADC_CFG_DEVICE_TYPE_NULL                       1 // Device driver name: rba_IoExtNull


// Number of Signals
#define RBA_IOSIGADC_CFG_NR_SIGNALS                             16


// rba_IoSigAdc Signal identifier
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_APP1_I_A                       0 // Customer-specific name: PIN_K67
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_APP2_I_A                       1 // Customer-specific name: PIN_K84
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_BattURaw_I_A                   2 // Customer-specific name: UBR
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_BrkMn_I_A                      3 // Customer-specific name: PIN_K24
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_E_A_DSBKV                      4 // Customer-specific name: PIN_K44
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_E_A_KND                        5 // Customer-specific name: PIN_A34
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_E_A_LBK                        6 // Customer-specific name: PIN_A32
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_E_A_LDF                        7 // Customer-specific name: PIN_K81
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_E_A_WG                         8 // Customer-specific name: PIN_A13
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_HEGO_adS2B1ADCSens             9 // Customer-specific name: PIN_K28
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_I_A_CTS                        10 // Customer-specific name: PIN_A96
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_I_A_IATS1                      11 // Customer-specific name: PIN_K49
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_I_A_IP1                        12 // Customer-specific name: PIN_A31
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_I_A_IP2                        13 // Customer-specific name: PIN_A10
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_I_A_RAILPS                     14 // Customer-specific name: PIN_A33
#define rba_IoSigAdcConf_rba_IoSigAdc_Signal_PIntkVUs_I_A                   15 // Customer-specific name: DUMMY_SIGNAL


#endif
