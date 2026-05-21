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

#ifndef RBA_IOSIGHBR_H
#define RBA_IOSIGHBR_H

// Module IDs
#define RBA_IOSIGHBR_VENDOR_ID   (6)
#define RBA_IOSIGHBR_MODULE_ID   (254)
#define RBA_IOSIGHBR_INSTANCE_ID (7)

// Autosar versions
#define RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGHBR_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGHBR_SW_MAJOR_VERSION (6)
#define RBA_IOSIGHBR_SW_MINOR_VERSION (0)
#define RBA_IOSIGHBR_SW_PATCH_VERSION (0)

// Include definition
#define RBA_IOSIGHBR_MEMMAP_H "rba_IoSigHbr_Cfg_MemMap.h"

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigHbr_Cfg.h"

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) ||                                        \
             (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigHbr_Types.h"

#if (RBA_IOSIGHBR_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigHbr_PBcfg.h"

#if (RBA_IOSIGHBR_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
/* macro used in the module to report to the development error tracer */
# define RBA_IOSIGHBR_DET_REPORTERROR(rba_IoSigHbr_ServiceId, rba_IoSigHbr_ErrorId)                         \
             (void) Det_ReportError( (uint16) (RBA_IOSIGHBR_MODULE_ID), (uint8) (RBA_IOSIGHBR_INSTANCE_ID), \
                                     (uint8)  (rba_IoSigHbr_ServiceId), (uint8) (rba_IoSigHbr_ErrorId) );
#else
# define RBA_IOSIGHBR_DET_REPORTERROR(rba_IoSigHbr_ServiceId, rba_IoSigHbr_ErrorId)
#endif

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------


// Service IDs
# define RBA_IOSIGHBR_SERVICE_ID_INIT                    0x00 // Service ID of the rba_IoSigHbr_Init
# define RBA_IOSIGHBR_SERVICE_ID_GET_VERSION_INFO        0x01 // Service ID of the rba_IoSigHbr_GetVersionInfo
# define RBA_IOSIGHBR_SERVICE_ID_SWITCH_ON               0x02 // Service ID of the rba_IoSigHbr_SwitchOn
# define RBA_IOSIGHBR_SERVICE_ID_SWITCH_OFF              0x03 // Service ID of the rba_IoSigHbr_SwitchOff
# define RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_ON           0x04 // Service ID of the rba_IoSigHbr_SwitchOn
# define RBA_IOSIGHBR_SERVICE_ID_MON_SWITCH_OFF          0x05 // Service ID of the rba_IoSigHbr_SwitchOff
# define RBA_IOSIGHBR_SERVICE_ID_SET_DUTY_CYCLE          0x06 // Service ID of the rba_IoSigHbr_SetDutyCycle
# define RBA_IOSIGHBR_SERVICE_ID_SET_PERIOD              0x07 // Service ID of the rba_IoSigHbr_SetPeriod
# define RBA_IOSIGHBR_SERVICE_ID_GET_STATUS              0x08 // Service ID of the rba_IoSigHbr_GetStatus

# if (RBA_IOSIGHBR_CFG_DEV_ERROR_DETECT == STD_ON)
    // Error codes
# define RBA_IOSIGHBR_E_PARAM_CONFIG         0x01    // Parameter error: invalid pointer to configuration data
# define RBA_IOSIGHBR_E_PARAM_SIGNAL         0x02    // Parameter error: invalid signal index
# define RBA_IOSIGHBR_E_PARAM_PERIOD         0x03    // Parameter error: invalid period
# define RBA_IOSIGHBR_E_PARAM_RESULTPOINTER  0x04    // Parameter error: invalid result pointer
# define RBA_IOSIGHBR_E_NO_INIT              0x10    // Ini error: module not initialized yet
# define RBA_IOSIGHBR_E_SEQ_REINIT           0x11    // Ini error: module already initialized
# endif

// GetStatus definitions
# define RBA_IOSIGHBR_GETSTATE_OFF STD_OFF
# define RBA_IOSIGHBR_GETSTATE_ON  STD_ON
# define RBA_IOSIGHBR_GETSTATE_ERR 0xFF

/* Powerstage errors */
# define RBA_IOSIGHBR_SCB1_MSK        (RBA_IODIAGHBR_RB_ERR_SCB1_MSK)
# define RBA_IOSIGHBR_SCG1_MSK        (RBA_IODIAGHBR_RB_ERR_SCG1_MSK)
# define RBA_IOSIGHBR_SCB2_MSK        (RBA_IODIAGHBR_RB_ERR_SCB2_MSK)
# define RBA_IOSIGHBR_SCG2_MSK        (RBA_IODIAGHBR_RB_ERR_SCG2_MSK)
# define RBA_IOSIGHBR_SCOL_MSK        (RBA_IODIAGHBR_RB_ERR_SCOL_MSK)
# define RBA_IOSIGHBR_OL_MSK          (RBA_IODIAGHBR_RB_ERR_OL_MSK  )
# define RBA_IOSIGHBR_OT_MSK          (RBA_IODIAGHBR_RB_ERR_OT_MSK  )
# define RBA_IOSIGHBR_UV_MSK          (RBA_IODIAGHBR_RB_ERR_UV_MSK  )
# define RBA_IOSIGHBR_CL_MSK          (RBA_IODIAGHBR_RB_INFO_CL_MSK )
# define RBA_IOSIGHBR_CR_MSK          (RBA_IODIAGHBR_RB_INFO_CR_MSK )
# define RBA_IOSIGHBR_COM_MSK         (RBA_IODIAGHBR_RB_ERR_COM_MSK )

# define RBA_IOSIGHBR_ERR_MSK        (RBA_IOSIGHBR_SCB1_MSK |  \
                                      RBA_IOSIGHBR_SCG1_MSK |  \
                                      RBA_IOSIGHBR_SCB2_MSK |  \
                                      RBA_IOSIGHBR_SCG2_MSK |  \
                                      RBA_IOSIGHBR_OL_MSK   |  \
                                      RBA_IOSIGHBR_SCOL_MSK |  \
                                      RBA_IOSIGHBR_OT_MSK   |  \
                                      RBA_IOSIGHBR_UV_MSK   |  \
                                      RBA_IOSIGHBR_CL_MSK   |  \
                                      RBA_IOSIGHBR_CR_MSK   |  \
                                      RBA_IOSIGHBR_COM_MSK)

/* Tested flags */
# define RBA_IOSIGHBR_GEI_TF_SCB1_MSK       (RBA_IODIAGHBR_RB_TF_SCB1_MSK)
# define RBA_IOSIGHBR_GEI_TF_SCG1_MSK       (RBA_IODIAGHBR_RB_TF_SCG1_MSK)
# define RBA_IOSIGHBR_GEI_TF_SCB2_MSK       (RBA_IODIAGHBR_RB_TF_SCB2_MSK)
# define RBA_IOSIGHBR_GEI_TF_SCG2_MSK       (RBA_IODIAGHBR_RB_TF_SCG2_MSK)
# define RBA_IOSIGHBR_GEI_TF_SCOL_MSK       (RBA_IODIAGHBR_RB_TF_SCOL_MSK)
# define RBA_IOSIGHBR_GEI_TF_OL_MSK         (RBA_IODIAGHBR_RB_TF_OL_MSK  )
# define RBA_IOSIGHBR_GEI_TF_OT_MSK         (RBA_IODIAGHBR_RB_TF_OT_MSK  )

# define RBA_IOSIGHBR_GEI_TF_MSK            (RBA_IODIAGHBR_RB_TF_MSK)

/* SwitchOff Diag bits */
# define RBA_IOSIGHBR_GEI_SWOFF_ABORT_MSK   (RBA_IODIAGHBR_RB_SWOFF_ABORT_MSK)
# define RBA_IOSIGHBR_GEI_SWOFF_REQ_MSK     (RBA_IODIAGHBR_RB_SWOFF_REQ_MSK  )

/* Testimpulse status */
# define RBA_IOSIGHBR_GEI_TST_ABORT_MSK     (RBA_IODIAGHBR_RB_TST_ABORT_MSK)
# define RBA_IOSIGHBR_GEI_TST_REQ_MSK       (RBA_IODIAGHBR_RB_TST_REQ_MSK  )
# define RBA_IOSIGHBR_GEI_TST_RUN_MSK       (RBA_IODIAGHBR_RB_TST_RUN_MSK  )
# define RBA_IOSIGHBR_GEI_TST_FI_MSK        (RBA_IODIAGHBR_RB_TST_FI_MSK   )

# define RBA_IOSIGHBR_GEI_TST_MSK           (RBA_IODIAGHBR_RB_TST_MSK)

# define RBA_IOSIGHBR_GEI_NEW_MSK           (RBA_IODIAGHBR_RB_NEW_MSK)

// Caller modes of device switching
# define RBA_IOSIGHBR_NORMMODE       0
# define RBA_IOSIGHBR_MONMODE        1

// States of open load switch off test
# define RBA_IOSIGHBR_NO_OLSWOFF     0
# define RBA_IOSIGHBR_OLSWOFF        1

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

# define  RBA_IOSIGHBR_START_SEC_CONFIG_DATA_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

// API pointer list containing all device APIs
extern const rba_IoSigHbr_DeviceInterface_tst * const rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[];

# define  RBA_IOSIGHBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

# define  RBA_IOSIGHBR_START_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigHbr_ConfigType *rba_IoSigHbr_Prv_PbConfig_pcst;

# define  RBA_IOSIGHBR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
# include RBA_IOSIGHBR_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

# define  RBA_IOSIGHBR_START_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

# if (RBA_IOSIGHBR_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigHbr_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
# endif
extern void rba_IoSigHbr_Init(const rba_IoSigHbr_ConfigType *PbConfig_pcst);
//control interfaces
extern Std_ReturnType rba_IoSigHbr_SwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigHbr_SwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigHbr_MonSwitchOn(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigHbr_MonSwitchOff(rba_IoSigHbr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigHbr_SetDutyCycle(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                          sint16 ratDuty_s16,
                                                                         boolean isImmediate_b);
extern Std_ReturnType rba_IoSigHbr_SetPeriod(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                                                       uint32 tiPeriod_u32,
                                                                      boolean isImmediate_b);
extern Std_ReturnType rba_IoSigHbr_GetStatus(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8);

# define  RBA_IOSIGHBR_STOP_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

# endif

#endif

