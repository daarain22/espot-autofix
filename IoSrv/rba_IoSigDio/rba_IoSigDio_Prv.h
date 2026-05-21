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

#ifndef RBA_IOSIGDIO_PRV_H
#define RBA_IOSIGDIO_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigDio.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

// include friends header for rba_IoDiagPs for self-usage of calibration function
#include "rba_IoSigDio_rba_IoDiagPs.h"

#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
     (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
     (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// Service IDs
#define RBA_IOSIGDIO_SERVICE_ID_GET_VERSION_INFO 0x01 // Service ID of the rba_IoSigDio_GetVersionInfo API
#define RBA_IOSIGDIO_SERVICE_ID_INIT             0x02 // Service ID of the rba_IoSigDio_Init API
#define RBA_IOSIGDIO_SERVICE_ID_GET              0x03 // Service ID of the rba_IoSigDio_Get API
#define RBA_IOSIGDIO_SERVICE_ID_GET_ADC          0x04 // Service ID of the rba_IoSigDio_GetAdc API
#define RBA_IOSIGDIO_SERVICE_ID_SET              0x05 // Service ID of the rba_IoSigDio_Set API
#define RBA_IOSIGDIO_SERVICE_ID_SET_ADC          0x06 // Service ID of the rba_IoSigDio_SetAdc API
#define RBA_IOSIGDIO_SERVICE_ID_SWITCH_OFF       0x07 // Service ID of the rba_IoSigDio_SwitchOff API
#define RBA_IOSIGDIO_SERVICE_ID_SWITCH_OFF_ADC   0x08 // Service ID of the rba_IoSigDio_SwitchOffAdc API
#define RBA_IOSIGDIO_SERVICE_ID_SET_DIR          0x09 // Service ID of the rba_IoSigDio_SetDir API
#define RBA_IOSIGDIO_SERVICE_ID_SET_DIR_ADC      0x0A // Service ID of the rba_IoSigDio_SetDirAdc API
#define RBA_IOSIGDIO_SERVICE_ID_MO_INIT_CHECK    0x0F // Service ID of the rba_IoSigDio_MoInitCheck API

#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
// Error codes
#define RBA_IOSIGDIO_E_PARAM_CONFIG             0x01 // Parameter error: invalid pointer to configuration data
#define RBA_IOSIGDIO_E_PARAM_SIGNAL             0x02 // Parameter error: invalid signal index
#define RBA_IOSIGDIO_E_PARAM_DIRECTION          0x03 // Parameter error: invalid direction
#define RBA_IOSIGDIO_E_PARAM_STATE              0x04 // Parameter error: invalid signal state
#define RBA_IOSIGDIO_E_PARAM_OUT_OF_RANGE       0x05 // Parameter error: out of range
#define RBA_IOSIGDIO_E_SEQ_NO_INIT              0x20 // Sequence error: module not initialized yet
#define RBA_IOSIGDIO_E_SEQ_REINIT               0x21 // Sequence error: init API invoked more than once
#define RBA_IOSIGDIO_E_FUNC_INVALID_CALL        0x40 // Function error: invalid function call
                                                     // (this should never happen, because it is just a dummy)
#endif

// The following macro is created to get rid of annoying compiler warnings.
// In case no signal is configured the signal id will not be checked as it is always out of range
#if ( RBA_IOSIGDIO_CFG_NUM_SIGNALS == 0 )
# define RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( x ) ( TRUE )
#else
# define RBA_IOSIGDIO_SIG_ID_IS_OUT_OF_RANGE( x ) (( x ) >= RBA_IOSIGDIO_CFG_NUM_SIGNALS)
#endif

/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Array of pointers to the interfaces of all device types
extern const rba_IoSigDio_DeviceInterface_tst * const rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[];

// Array of signal IDs used for digital inputs read in by ADC
#if (RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS > 0)
extern const rba_IoSigDio_idSignal_tu16 rba_IoSigDio_DioOverAdc_ConfigSet_acst[];
#endif

#define  RBA_IOSIGDIO_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigDio_PbConfig_tst *rba_IoSigDio_Prv_PbConfig_pcst;

#define  RBA_IOSIGDIO_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H



#define  RBA_IOSIGDIO_START_SEC_VAR_CLEARED_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Stores the index of the selected post-build configuration data set
extern rba_IoSigDio_ConfigType rba_IoSigDio_Prv_idxPbConfig_u8;

#define  RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_8
#include RBA_IOSIGDIO_CFG_MEMMAP_H



#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#endif
