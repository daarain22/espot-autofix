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


#ifndef RBA_IOSIGICU_PRV_H
#define RBA_IOSIGICU_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoSigIcu.h"

#if (RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT == STD_ON)
extern uint16 rba_IoSigIcu_Cal(uint16 idAswSignal_u16);
#endif

#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
        (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
        (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Service IDs
#define RBA_IOSIGICU_SERVICE_ID_GET_VERSION_INFO        0x01 // Service ID of the rba_IoSigIcu_GetVersionInfo API
#define RBA_IOSIGICU_SERVICE_ID_INIT                    0x02 // Service ID of the rba_IoSigIcu_Init API
#define RBA_IOSIGICU_SERVICE_ID_GETINPUTSTATE           0x03 // Service ID of the rba_IoSigIcu_Get API
#define RBA_IOSIGICU_SERVICE_ID_GETTIMEELAPSED          0x04 // Service ID of the rba_IoSigIcu_Set API
#define RBA_IOSIGICU_SERVICE_ID_GETDUTYCYCLE            0x05 // Service ID of the rba_IoSigIcu_GetDutyCycleValues API
#define RBA_IOSIGICU_SERVICE_ID_SETACTIVATION           0x06 /* Service ID of the rba_IoSigIcu_SetActivationCondition
                                                                API*/
#define RBA_IOSIGICU_SERVICE_ID_ENABLENOTIFICATION      0x07 // Service ID of the rba_IoSigIcu_EnableNotification API
#define RBA_IOSIGICU_SERVICE_ID_DISABLENOTIFICATION     0x08 // Service ID of the rba_IoSigIcu_DisableNotification API
#define RBA_IOSIGICU_SERVICE_ID_STARTTIMESTAMP          0x09 // Service ID of the rba_IoSigIcu_StartTimestamp API
#define RBA_IOSIGICU_SERVICE_ID_STOPTIMESTAMP           0x0A // Service ID of the rba_IoSigIcu_StopTimestamp API
#define RBA_IOSIGICU_SERVICE_ID_GETTIMESTAMP            0x0B // Service ID of the rba_IoSigIcu_GetTimestampIndex API
#define RBA_IOSIGICU_SERVICE_ID_TICKSTOUS               0x0C // Service ID of the rba_IoSigIcu_TicksToUs API
#define RBA_IOSIGICU_SERVICE_ID_USTOTICKS               0x0D // Service ID of the rba_IoSigIcu_UsToTicks API
#define RBA_IOSIGICU_SERVICE_ID_GETCHANNELLEVEL         0x0E // Service ID of the rba_IoSigIcu_GetChannelLevel API
#define RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGS    0x0F // Service ID of the Rb_GetFullSignalTimings API
#define RBA_IOSIGICU_SERVICE_ID_GETFULLSIGNALTIMINGSNEW 0x10 // Service ID of the GetFullSignalTimings API


#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
    // Error codes
#define RBA_IOSIGICU_E_PARAM_CONFIG            0x01 // Parameter error: invalid pointer to configuration data
#define RBA_IOSIGICU_E_PARAM_SIGNAL            0x02 // Parameter error: invalid signal index
#define RBA_IOSIGICU_E_PARAM_DIRECTION         0x03 // Parameter error: invalid direction
#define RBA_IOSIGICU_E_STATUS_SIGNAL           0x04 // Parameter error: Null pointer for Status Signal
#define RBA_IOSIGICU_E_TIMER_ELAPSED           0x05 // Parameter error: Null pointer for Timer Elapsed
#define RBA_IOSIGICU_E_TIMER_STAMP             0x06 // Parameter error: Null pointer for Timer Stamp
#define RBA_IOSIGICU_E_DUTY_CYCLE              0x07 // Parameter error: Null pointer for Duty Cycle
#define RBA_IOSIGICU_E_STATUS_LEVEL            0x08 // Parameter error: Null pointer for Status Level
#define RBA_IOSIGICU_E_MICRO_SECONDS           0x09 // Parameter error: Null pointer for Micro Second result
#define RBA_IOSIGICU_E_TICKS                   0x0A // Parameter error: Null pointer for Ticks result
#define RBA_IOSIGICU_E_PARAM_GET_VERSION_INFO  0x0B // Parameter error: invalid pointer to GetVersionInfo API
#define RBA_IOSIGICU_E_PARAM_ACTIVATION        0x0C /* Parameter error: invalid Activation type for
                                                     rba_IoSigIcu_SetActivationCondition */
#define RBA_IOSIGICU_E_PARAM_OUT_OF_RANGE      0x0D // Parameter error: out of range
#define RBA_IOSIGICU_E_SEQ_NO_INIT             0x20 // Sequence error: module not initialized yet
#define RBA_IOSIGICU_E_SEQ_REINIT              0x21 // Sequence error: init API invoked more than once
#endif

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

// Array of pointers to the interfaces of all device types
extern const rba_IoSigIcu_DeviceInterface_tst * const rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[];

#define  RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigIcu_PbConfig_tst *rba_IoSigIcu_Prv_PbConfig_pcst;

#define  RBA_IOSIGICU_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H



#define  RBA_IOSIGICU_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGICU_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
extern rba_IoSigIcu_ConfigType rba_IoSigIcu_Prv_idxPbConfig_u8;

#define  RBA_IOSIGICU_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGICU_CFG_MEMMAP_H


#endif //(RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)

#endif


