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
//! \file
//! \defgroup rba_IoSigObs I/O Signals: On board sensors
//! \ingroup grp_IoSrv
//! \rba_comp rba_IoSigObs
//! \brief rba_IoSigObs top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGOBS_H
#define RBA_IOSIGOBS_H

// Module IDs
#define RBA_IOSIGOBS_VENDOR_ID   (6)
#define RBA_IOSIGOBS_MODULE_ID   (254)
#define RBA_IOSIGOBS_INSTANCE_ID (8)

// Autosar versions
#define RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGOBS_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGOBS_SW_MAJOR_VERSION (6)
#define RBA_IOSIGOBS_SW_MINOR_VERSION (12)
#define RBA_IOSIGOBS_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigObs_Types.h"
#include "rba_IoSigObs_Cfg.h"

#if (RBA_IOSIGOBS_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigObs_PBcfg.h"

#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
// Service IDs
# define RBA_IOSIGOBS_SERVICE_ID_GET_VERSION_INFO     0x01 // Service ID of the rba_IoSigObs_GetVersionInfo API
# define RBA_IOSIGOBS_SERVICE_ID_INIT                 0x02 // Service ID of the rba_IoSigObs_Init API
# define RBA_IOSIGOBS_SERVICE_ID_GET                  0x03 // Service ID of the rba_IoSigObs_Get API
# define RBA_IOSIGOBS_SERVICE_ID_GET_RAW              0x04 // Service ID of the rba_IoSigObs_GetRaw API
# define RBA_IOSIGOBS_SERVICE_ID_GET_ERROR_INFO       0x05 // Service ID of the rba_IoSigObs_GetErrorInfo API
# define RBA_IOSIGOBS_SERVICE_ID_RESET                0x06 // Service ID of the rba_IoSigObs_Reset API

// Error codes
# define RBA_IOSIGOBS_E_PARAM_CONFIG    0x01 // Parameter error: invalid pointer to configuration data
# define RBA_IOSIGOBS_E_PARAM_NULL      0x02 // Parameter error: null pointer
# define RBA_IOSIGOBS_E_PARAM_SIGNAL    0x03 // Parameter error: invalid signal index
# define RBA_IOSIGOBS_E_SEQ_NO_INIT     0x20 // Sequence error: module not initialized yet
# define RBA_IOSIGOBS_E_SEQ_REINIT      0x21 // Sequence error: init API invoked more than once
#endif

//-------------------------------------------------------------------------------------------------
// Bit masks for error diagnosis
//
//  updated since last call
//  |
//  |                                                              sensor not present
//  |                                                              |  queue full
//  |                                                              |  |  short to supply voltage
//  |                                                              |  |  |  short to ground
//  |                                                              |  |  |  |  crc error
//  |                                                              |  |  |  |  |  value too low
//  |                                                              |  |  |  |  |  |  value too high
//  |                                                              |  |  |  |  |  |  |  sensor defect
//  |                                                              |  |  |  |  |  |  |  |  value erroneous
//  |                                                              |  |  |  |  |  |  |  |  |  not implemented
//  |                                                              |  |  |  |  |  |  |  |  |  |  undefined signal
//  |                                                              |  |  |  |  |  |  |  |  |  |  |
//  V                                                              V  V  V  V  V  V  V  V  V  V  V
// #--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#
// |31|30|29|28|27|26|25|24|23|22|21|20|19|18|17|16|15|14|13|12|11|10|09|08|07|06|05|04|03|02|01|00|
// #--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#--+--+--+--+--+--+--+--#
//-------------------------------------------------------------------------------------------------

#define RBA_IOSIGOBS_DIAG_E_MASK_UPDATED              0x80000000u
#define RBA_IOSIGOBS_DIAG_E_ALL_OK                    0x00000000u
#define RBA_IOSIGOBS_DIAG_E_MASK_UNDEFINED_SIGNAL     0x00000001u
#define RBA_IOSIGOBS_DIAG_E_MASK_NOT_IMPLEMENTED      0x00000002u
#define RBA_IOSIGOBS_DIAG_E_MASK_VALUE_ERRONEOUS      0x00000004u
#define RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_DEFECT        0x00000008u
#define RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_HIGH       0x00000010u
#define RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_LOW        0x00000020u
#define RBA_IOSIGOBS_DIAG_E_MASK_SPI_CRC_ERROR        0x00000040u
#define RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_GROUND  0x00000080u
#define RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_SUPPLY  0x00000100u
#define RBA_IOSIGOBS_DIAG_E_MASK_SPI_QUEUE_FULL       0x00000200u
#define RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_NOT_PRESENT   0x00000400u

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGOBS_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigObs_ConfigType *rba_IoSigObs_Prv_PbConfig_pcst;

#define  RBA_IOSIGOBS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGOBS_START_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#if (RBA_IOSIGOBS_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigObs_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigObs_Init(const rba_IoSigObs_ConfigType *PbConfig_pcst);

LOCAL_INLINE Std_ReturnType rba_IoSigObs_Get          (rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                                       rba_IoSigObs_xPhysResult_ts32 *result_ps32);
LOCAL_INLINE Std_ReturnType rba_IoSigObs_GetRaw       (rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                                       rba_IoSigObs_xRawResult_tu32 *result_pu32);
LOCAL_INLINE Std_ReturnType rba_IoSigObs_GetErrorInfo (rba_IoSigObs_idSignal_tu8 idSignal_u8,
                                                       rba_IoSigObs_stErrResult_tu32 *result_pu32);
LOCAL_INLINE Std_ReturnType rba_IoSigObs_Reset        (rba_IoSigObs_idSignal_tu8 idSignal_u8);

#include "rba_IoSigObs_Inl.h"

#define  RBA_IOSIGOBS_STOP_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#endif

#endif

//! @}
