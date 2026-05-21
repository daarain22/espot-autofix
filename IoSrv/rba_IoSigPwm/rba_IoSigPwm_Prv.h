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

#ifndef RBA_IOSIGPWM_PRV_H
#define RBA_IOSIGPWM_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigPwm.h"

#if (RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
            (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
            (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Service IDs
# define RBA_IOSIGPWM_SERVICE_ID_GET_VERSION_INFO            0x01 // Service ID of the rba_IoSigPwm_GetVersionInfo API
# define RBA_IOSIGPWM_SERVICE_ID_INIT                        0x02 // Service ID of the rba_IoSigPwm_Init API
# define RBA_IOSIGPWM_SERVICE_ID_GETOUTPUTSTATE              0x03 // Service ID of the rba_IoSigPwm_GetOutPutState API
# define RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTY            0x04 /* Service ID of the
                                                                     rba_IoSigPwm_SetPeriodAndDuty API */
# define RBA_IOSIGPWM_SERVICE_ID_SETPERIODANDDUTYIMMEDIATE   0x05 /* Service ID of the
                                                                     rba_IoSigPwm_SetPeriodAndDutyCycleImmediate API */
# define RBA_IOSIGPWM_SERVICE_ID_SETDUTY                     0x06 // Service ID of the rba_IoSigPwm_SetDutyCycle API
# define RBA_IOSIGPWM_SERVICE_ID_SETDUTYCYCLEIMMEDIATE       0x07 /* Service ID of the
                                                                     rba_IoSigPwm_SetDutyCycleImmediate API */
# define RBA_IOSIGPWM_SERVICE_ID_SWITCHOFF                   0x08 // Service ID of the rba_IoSigPwm_SwitchOff API
# define RBA_IOSIGPWM_SERVICE_ID_ENABLENOTIFICATION          0x09 /* Service ID of the rba_IoSigPwm_EnableNotification
                                                                     API */
# define RBA_IOSIGPWM_SERVICE_ID_DISABLENOTIFICATION         0x0A /* Service ID of the rba_IoSigPwm_DisableNotification
                                                                     API */

// Error codes
# define RBA_IOSIGPWM_E_PARAM_CONFIG                          0x01 /* Parameter error: invalid pointer to configuration
                                                                      data */
# define RBA_IOSIGPWM_E_PARAM_SIGNAL                          0x02 // Parameter error: invalid signal index
# define RBA_IOSIGPWM_E_PARAM_DUTY                            0x03 // Parameter error: invalid duty cycle
# define RBA_IOSIGPWM_E_STATUS_SIGNAL                         0x04 /* Parameter error: invalid pointer to state of
                                                                      pwm output signals */
# define RBA_IOSIGPWM_E_PARAM_GET_VERSION_INFO                0x05 /* Parameter error: invalid pointer to
                                                                      GetVersionInfo API */
# define RBA_IOSIGPWM_E_PARAM_NOTIFICATION                    0x06 // Parameter error: Incorrect notification type
# define RBA_IOSIGPWM_E_PARAM_OUT_OF_RANGE                    0x07 // Parameter error: out of range
# define RBA_IOSIGPWM_E_SEQ_NO_INIT                           0x20 // Sequence error: module not initialized yet
# define RBA_IOSIGPWM_E_SEQ_REINIT                            0x21 // Sequence error: init API invoked more than once
#endif //(RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

// Array of pointers to the interfaces of all device types
extern const rba_IoSigPwm_DeviceInterface_tst * const rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[];

#define  RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigPwm_PbConfig_tst *rba_IoSigPwm_Prv_PbConfig_pcst;

#define  RBA_IOSIGPWM_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H


#define  RBA_IOSIGPWM_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
extern rba_IoSigPwm_ConfigType rba_IoSigPwm_Prv_idxPbConfig_u8;

#define  RBA_IOSIGPWM_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#if (RBA_IOSIGPWM_CFG_CALIBRATION_SUPPORT == STD_ON)
// include friends header for rba_IoDiagPs for self-usage of calibration function
#include "rba_IoSigPwm_rba_IoDiagPs.h"
#endif

#endif //(RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)

#endif

