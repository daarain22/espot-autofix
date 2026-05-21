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

#ifndef RBA_IOSIGADC_PRV_H
#define RBA_IOSIGADC_PRV_H

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigAdc.h"
#include "rba_IoSigAdc_Prv_Inl.h"

#if (RBA_IOSIGADC_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT == STD_ON)
extern uint16 rba_IoSigAdc_Cal(uint16 idAswSignal_u16);
#endif

//-------------------------------------------------------------------------------------------------------------------
// Macros
//-------------------------------------------------------------------------------------------------------------------

// Service IDs
// TODO delete here service Id's which are not available as functions
#define RBA_IOSIGADC_SERVICE_ID_GET_VERSION_INFO         0x01 //Service ID of rba_IoSigAdc_GetVersionInfo API
#define RBA_IOSIGADC_SERVICE_ID_INIT                     0x02 //Service ID of rba_IoSigAdc_Init API
#define RBA_IOSIGADC_SERVICE_ID_SETUPRESULTBUFFER        0x03 //Service ID of rba_IoSigAdc_SetResultBuffer API
#define RBA_IOSIGADC_SERVICE_ID_STARTGROUPCONVERSION     0x04 //Service ID of rba_IoSigAdc_StartGroupConversion API
#define RBA_IOSIGADC_SERVICE_ID_STOPGROUPCONVERSION      0x05 //Service ID of rba_IoSigAdc_StopGroupConversion API
#define RBA_IOSIGADC_SERVICE_ID_READGROUP                0x06 //Service ID of rba_IoSigAdc_ReadGroup API
#define RBA_IOSIGADC_SERVICE_ID_ENABLEHARDWARETRIGGER    0x07 //Service ID of rba_IoSigAdc_EnableHardwareTrigger API
#define RBA_IOSIGADC_SERVICE_ID_DISENABLEHARDWARETRIGGER 0x08 //Service ID of rba_IoSigAdc_DisableHardwareTrigger API
#define RBA_IOSIGADC_SERVICE_ID_ENABLEGROUPNOTIFICATION  0x09 //Service ID of rba_IoSigAdc_EnableGroupNotification API
#define RBA_IOSIGADC_SERVICE_ID_DISABLEGROUPNOTIFICATION 0x10 //Service ID of rba_IoSigAdc_DisableGroupNotification API
#define RBA_IOSIGADC_SERVICE_ID_GETGROUPSTATUS           0x11 //Service ID of rba_IoSigAdc_GetGroupStatus API
#define RBA_IOSIGADC_SERVICE_ID_GETSTREAMLASTPOINTER     0x12 //Service ID of rba_IoSigAdc_GetStreamLastPointer API

#define RBA_IOSIGADC_SERVICE_ID_GET                      0x21 //Service ID of rba_IoSigAdc_Get API
#define RBA_IOSIGADC_SERVICE_ID_GETRATIO                 0x22 //Service ID of rba_IoSigAdc_GetRatio API
#define RBA_IOSIGADC_SERVICE_ID_GETRAWRATIO              0x23 //Service ID of rba_IoSigAdc_GetRawRatio API
#define RBA_IOSIGADC_SERVICE_ID_GETREFERENCE             0x24 //Service ID of rba_IoSigAdc_GetReference API
#define RBA_IOSIGADC_SERVICE_ID_FORCELOW                 0x25 //Service ID of rba_IoSigAdc_GetForceLow API
#define RBA_IOSIGADC_SERVICE_ID_RELEASE                  0x26 //Service ID of rba_IoSigAdc_GetRelease API
#define RBA_IOSIGADC_SERVICE_ID_GETFID                   0x27 //Service ID of rba_IoSigAdc_GetFId API
#define RBA_IOSIGADC_SERVICE_ID_CONVERTEXT               0x28 //Service ID of rba_IoSigAdc_ConvertExt API
#define RBA_IOSIGADC_SERVICE_ID_STARTCONVERSION          0x29 //Service ID of rba_IoSigadc_StartConversion API


#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
// Error codes
# define RBA_IOSIGADC_E_PARAM_CONFIG                     0x01 //Parameter error: invalid pointer to configuration data
# define RBA_IOSIGADC_E_PARAM_SIGNAL                     0x02 //Parameter error: invalid signal index
# define RBA_IOSIGADC_E_PARAM_GET_VERSION_INFO           0x05 //Parameter error: invalid pointer to GetVersionInfo API
# define RBA_IOSIGADC_E_PARAM_OUT_OF_RANGE               0x06 //Parameter error: input is out of range
# define RBA_IOSIGADC_E_SEQ_NO_INIT                      0x20 //Sequence error: module not initialized yet
# define RBA_IOSIGADC_E_SEQ_REINIT                       0x21 //Sequence error: init API invoked more than once
#endif

//-------------------------------------------------------------------------------------------------------------------
// Configuration data
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Array of pointers to the interfaces of all device types
extern const rba_IoSigAdc_DeviceInterface_tst * const rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[];

#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

//-------------------------------------------------------------------------------------------------------------------
// Variables
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigAdc_PbConfig_tst *rba_IoSigAdc_Prv_PbConfig_pcst;

#define  RBA_IOSIGADC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H


#define  RBA_IOSIGADC_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
extern rba_IoSigAdc_ConfigType rba_IoSigAdc_Prv_idxPbConfig_u8;

#define  RBA_IOSIGADC_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGADC_CFG_MEMMAP_H

#endif //(RBA_IOSIGADC_CFG_MODULE_ACTIVE == STD_ON)

#endif // #ifndef RBA_IOSIGADC_PRV_H
