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
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \file
//! \defgroup rba_IoSigPwr I/O Signals: Power supply
//! \ingroup grp_IoSrv
//! \rba_comp rba_IoSigPwr
//! \brief rba_IoSigPwr top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGPWR_H
#define RBA_IOSIGPWR_H

// Module IDs
#define RBA_IOSIGPWR_VENDOR_ID   (6)
#define RBA_IOSIGPWR_MODULE_ID   (254)
#define RBA_IOSIGPWR_INSTANCE_ID (9)

// Autosar versions
#define RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGPWR_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGPWR_SW_MAJOR_VERSION (6)
#define RBA_IOSIGPWR_SW_MINOR_VERSION (16)
#define RBA_IOSIGPWR_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigPwr_Cfg.h"
#include "rba_IoSigPwr_Types.h"
#include "rba_IoSigPwr_PBcfg.h"
#include "rba_IoSigPwr_Cfg_Pwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGPWR_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOSIGPWR_CFG_DEV_ERROR_DETECT == STD_ON)
// Service IDs
# define RBA_IOSIGPWR_SERVICE_ID_GET_VERSION_INFO    0x01 // Service ID of the rba_IoSigPwr_GetVersionInfo API
# define RBA_IOSIGPWR_SERVICE_ID_INIT                0x02 // Service ID of the rba_IoSigPwr_Init API
# define RBA_IOSIGPWR_SERVICE_ID_READ_WAKEUP_SOURCES 0x10 // Service ID of the rba_IoSigPwr_ReadWakeUpSources function
# define RBA_IOSIGPWR_SERVICE_ID_READ_PWR_FAIL       0x11 // Service ID of the rba_IoSigPwr_ReadPwrFailStatus function
# define RBA_IOSIGPWR_SERVICE_ID_START_MON_MODE      0x20 // Service ID of the rba_IoSigPwr_StartMonMode function
# define RBA_IOSIGPWR_SERVICE_ID_STOP_MON_MODE       0x21 // Service ID of the rba_IoSigPwr_StopMonMode function
# define RBA_IOSIGPWR_SERVICE_ID_REQ_UPDATE          0x22 // Service ID of the rba_IoSigPwr_ReqUpdate function
# define RBA_IOSIGPWR_SERVICE_ID_GET_PVMT            0x23 // Service ID of the rba_IoSigPwr_GetPvmtStatus function
# define RBA_IOSIGPWR_SERVICE_ID_CLEAR_PVMT          0x24 // Service ID of the rba_IoSigPwr_ClearPvmtStatus function
# define RBA_IOSIGPWR_SERVICE_ID_GET_PVMT_OPER_MODE  0x25 // Service ID of the rba_IoSigPwr_GetPvmtOperMode function
# define RBA_IOSIGPWR_SERVICE_ID_SET_PVMT_OPER_MODE  0x26 // Service ID of the rba_IoSigPwr_SetPvmtOperMode function
# define RBA_IOSIGPWR_SERVICE_ID_GET_ABE             0x27 // Service ID of the rba_IoSigPwr_GetAbe function
# define RBA_IOSIGPWR_SERVICE_ID_SET_ABEIMPACT       0x28 // Service ID of the rba_IoSigPwr_SetAbeImpact function
# define RBA_IOSIGPWR_SERVICE_ID_SET_SENS_SPLY       0x30 // Service ID of the rba_IoSigPwr_SetSensSply function
# define RBA_IOSIGPWR_SERVICE_ID_GET_SENS_SPLY       0x31 // Service ID of the rba_IoSigPwr_GetSensSply function

// Error codes
# define RBA_IOSIGPWR_E_PARAM_CONFIG    0x01 // Parameter error: invalid pointer to configuration data
# define RBA_IOSIGPWR_E_PARAM_NULL      0x02 // Parameter error: null pointer
# define RBA_IOSIGPWR_E_PARAM_RANGE     0x03 // Parameter error: out of range
# define RBA_IOSIGPWR_E_SEQ_NO_INIT     0x20 // Sequence error: module not initialized yet
# define RBA_IOSIGPWR_E_SEQ_REINIT      0x21 // Sequence error: init API invoked more than once

//---------------------------------------------------------------------------------------------------------------------
// Macro for the generation of DET
//---------------------------------------------------------------------------------------------------------------------
//! @name Macro for the generation of DET.
//! \private
//! @{
#define RBA_IOSIGPWR_DET_REPORTERROR( rba_IoSigPwr_AppId, rba_IoSigPwr_ErrorId)\
              (void) Det_ReportError( (uint16) (RBA_IOSIGPWR_MODULE_ID),\
                                      (uint8)  (RBA_IOSIGPWR_INSTANCE_ID),\
                                      (uint8)  (rba_IoSigPwr_AppId),\
                                      (uint8)  (rba_IoSigPwr_ErrorId) );
#  else
#define RBA_IOSIGPWR_DET_REPORTERROR( rba_IoSigPwr_AppId, rba_IoIoSigPwr_ErrorId )
#  endif



// Mapping of deprecated shutdown functions to existing functions
#define rba_IoSigPwr_ReadWakeUpSourcesShDwn(x)  rba_IoSigPwr_ReadWakeUpSources(x)

//-------------------------------------------------------------------------------------------------
// Bit masks for wake-up sources
//
//        Wakeup via Timer (e.g. stop counter)
//        |     Wakeup via Pin 3
//        |     |  Wakeup via Pin 2
//        |     |  |  Wakeup via Pin 1
//        |     |  |  |  Wakeup via CAN
//        |     |  |  |  |
//        V     V  V  V  V
// #--+--+--+--+--+--+--+--#
// |07|06|05|04|03|02|01|00|
// #--+--+--+--+--+--+--+--#
//-------------------------------------------------------------------------------------------------

#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_NONE     0x00 // No wakup
#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_CAN      0x01
#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN1     0x02
#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2     0x04
#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN3     0x08
#define RBA_IOSIGPWR_MSK_WAKEUPSOURCE_TIMER    0x20

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigPwr_ConfigType *rba_IoSigPwr_Prv_PbConfig_pcst;

#define  RBA_IOSIGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------
#if (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON)

#define  RBA_IOSIGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Array of pointers to the sensor supply device interfaces
extern const rba_IoSigPwr_SensSplyInterface_tst
                            * const rba_IoSigPwr_Cfg_SensSplyInterfaces_acpcst[RBA_IOSIGPWR_CFG_MAX_SENSSPLY_DEVICES];

#define  RBA_IOSIGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif // (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#if (RBA_IOSIGPWR_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigPwr_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigPwr_Init(const rba_IoSigPwr_ConfigType *PbConfig_pcst);
extern void rba_IoSigPwr_ShDwn(void);

extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_OpenMrly          ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_CloseMrly         ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_SwitchOnPwrSply   ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_SwitchOffPwrSply  ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_EnableWakeUp      ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_FinishWakeUp      ( void );
extern rba_IoSigPwr_ReturnType_ten rba_IoSigPwr_ReadPwrFailStatus ( boolean *hasFailed_pb );
extern Std_ReturnType              rba_IoSigPwr_ReadWakeUpSources ( rba_IoSigPwr_stWakeUpSources_tu8 *stSources_pu8 );
extern Std_ReturnType              rba_IoSigPwr_SetCanWakCond     ( rba_IoSigPwr_CanWakeCond_ten stSignal_en );
extern Std_ReturnType              rba_IoSigPwr_WakNotify         ( uint8 stWakSources_u8 );

#if (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON)
extern Std_ReturnType              rba_IoSigPwr_SetSensSply       ( rba_IoSigPwr_idSignal_tu16   idSignal_u16,
                                                                    rba_IoSigPwr_SensSplyState_ten stSensSplyState_en);
extern Std_ReturnType              rba_IoSigPwr_GetSensSply       ( rba_IoSigPwr_idSignal_tu16 idSignal_u16,
                                                                  rba_IoSigPwr_SensSplyState_ten * stSensSplyState_pen);
#endif

#include "rba_IoSigPwr_Pvmt.h"

#define  RBA_IOSIGPWR_STOP_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif

#endif

//! @}
