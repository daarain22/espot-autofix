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


#ifndef RBA_IOSIGPWM_CFG_H
#define RBA_IOSIGPWM_CFG_H

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Software versions
#define RBA_IOSIGPWM_SW_MAJOR_VERSION                           6
#define RBA_IOSIGPWM_SW_MINOR_VERSION                           18
#define RBA_IOSIGPWM_SW_PATCH_VERSION                           0

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGPWM_CFG_MEMMAP_H "rba_IoSigPwm_Cfg_MemMap.h"

// Enables/disables the component
#define RBA_IOSIGPWM_CFG_MODULE_ACTIVE                          STD_ON

// Enables/disables the development error detection functionality
#define RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT                       STD_ON

// Enables/disables the version info API
#define RBA_IOSIGPWM_CFG_VERSION_INFO_API                       STD_OFF

// Enables/disables the support of calibration variables
#define RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT                    STD_OFF

// Number of Device types
#define RBA_IOSIGPWM_CFG_NUM_DEVICES                            3

// Device types
#define RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950                      0 // Device driver name: rba_IoExtCj950
#define RBA_IOSIGPWM_CFG_DEVICE_TYPE_NULL                       1 // Device driver name: rba_IoExtNull
#define RBA_IOSIGPWM_CFG_DEVICE_TYPE_PWM                        2 // Device driver name: rba_IoMcuPwm

// Number of Signals
#define RBA_IOSIGPWM_CFG_NUM_SIGNALS                            6

// Signal names
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_EngSpd_O_P         0 // Customer-specific name: Pin_A102
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_Fan0_O_P           1 // Customer-specific name: Pin_K71
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_KPE_O_P            2 // Customer-specific name: Pin_K19
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_P_TEV              3 // Customer-specific name: Pin_A63
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_PortPhaIntkB1      4 // Customer-specific name: Pin_A87
#define rba_IoSigPwmConf_rba_IoSigPwm_Signal_PortPhaOutlB1      5 // Customer-specific name: DUMMY

#endif

