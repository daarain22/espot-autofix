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


#ifndef RBA_IOSIGICU_CFG_H
#define RBA_IOSIGICU_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGICU_CFG_MEMMAP_H "rba_IoSigIcu_Cfg_MemMap.h"

// Enables/disables the component
#define RBA_IOSIGICU_CFG_MODULE_ACTIVE                          STD_ON

// Software versions
#define RBA_IOSIGICU_SW_MAJOR_VERSION                           6
#define RBA_IOSIGICU_SW_MINOR_VERSION                           17
#define RBA_IOSIGICU_SW_PATCH_VERSION                           0

// Enables/disables the development error detection functionality
#define RBA_IOSIGICU_CFG_DEV_ERROR_DETECT                       STD_ON

// Enables/disables the MEDC17 legacy API
//</RBA_IOSIGICU_CFG_MEDC17_API/>

// Enables/disables the version info API
#define RBA_IOSIGICU_CFG_VERSION_INFO_API                       STD_OFF

// Enables/disables the support of calibration variables
#define RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT                    STD_OFF

// Number of Device types
#define RBA_IOSIGICU_CFG_NUM_DEVICES                            2

// Device types
#define RBA_IOSIGICU_CFG_DEVICE_TYPE_ICU                        0 // Device driver name: rba_IoMcuIcu
#define RBA_IOSIGICU_CFG_DEVICE_TYPE_NULL                       1 // Device driver name: rba_IoExtNull


// Number of Signals
#define RBA_IOSIGICU_CFG_NUM_SIGNALS                            6

// Signal names
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_AirCClnt_I_P       0 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_AltIO_I_P          1 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_E_F_FETH           2 // Customer-specific name: Pin_A79
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_E_F_HFM1           3 // Customer-specific name: Pin_K17
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_E_T_TAB1           4 // Customer-specific name: DUMMY_SIGNAL
#define rba_IoSigIcuConf_rba_IoSigIcu_Signal_GbxNPos_I_P        5 // Customer-specific name: Pin_K33

#endif


