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

#ifndef RBA_IOSIGHLFBR_H
#define RBA_IOSIGHLFBR_H

// Module IDs
#define RBA_IOSIGHLFBR_VENDOR_ID   (6)
#define RBA_IOSIGHLFBR_MODULE_ID   (254)
#define RBA_IOSIGHLFBR_INSTANCE_ID (12)

// AUTOSAR versions
#define RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGHLFBR_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGHLFBR_SW_MAJOR_VERSION (1)
#define RBA_IOSIGHLFBR_SW_MINOR_VERSION (3)
#define RBA_IOSIGHLFBR_SW_PATCH_VERSION (0)

// Include definition
#define RBA_IOSIGHLFBR_MEMMAP_H "rba_IoSigHlfBr_Cfg_MemMap.h"

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigHlfBr_Cfg.h"
#include "rba_IoSigHlfBr_PBcfg.h"

#if (RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGHLFBR_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------


# if (RBA_IOSIGHLFBR_CFG_DEV_ERROR_DETECT == STD_ON)
// Service IDs
# define RBA_IOSIGHLFBR_SERVICE_ID_INIT                    0x00 // Service ID of the rba_IoSigHlfBr_Init
# define RBA_IOSIGHLFBR_SERVICE_ID_SETSTATE                0x01 // Service ID of the rba_IoSigHlfBr_SetState
# define RBA_IOSIGHLFBR_SERVICE_ID_GETSTATE                0x02 // Service ID of the rba_IoSigHlfBr_GetState
# define RBA_IOSIGHLFBR_SERVICE_ID_SETDUTYCYCLE            0x03 // Service ID of the rba_IoSigHlfBr_SetDutyCycle
# define RBA_IOSIGHLFBR_SERVICE_ID_SETPERIODANDDUTY        0x04 // Service ID of the rba_IoSigHlfBr_SetPeriodAndDuty
# define RBA_IOSIGHLFBR_SERVICE_ID_SETSLEWRATE             0x05 // Service ID of the rba_IoSigHlfBr_SetSlewRate

// Error codes
# define RBA_IOSIGHLFBR_E_PARAM_CONFIG         0x01    // Parameter error: invalid pointer to configuration data
# define RBA_IOSIGHLFBR_E_PARAM_SIGNAL         0x02    // Parameter error: invalid signal index
# define RBA_IOSIGHLFBR_E_NO_INIT              0x10    // Ini error: module not initialized yet
# define RBA_IOSIGHLFBR_E_SEQ_REINIT           0x11    // Ini error: module already initialized
/* macro used in the module to report to the development error tracer */
# define RBA_IOSIGHLFBR_DET_REPORTERROR(rba_IoSigHlfBr_ServiceId, rba_IoSigHlfBr_ErrorId)                         \
             (void) Det_ReportError( (uint16) (RBA_IOSIGHLFBR_MODULE_ID), (uint8) (RBA_IOSIGHLFBR_INSTANCE_ID), \
                                     (uint8)  (rba_IoSigHlfBr_ServiceId), (uint8) (rba_IoSigHlfBr_ErrorId) );
# else
# define RBA_IOSIGHLFBR_DET_REPORTERROR(rba_IoSigHlfBr_ServiceId, rba_IoSigHlfBr_ErrorId)
# endif

//---------------------------------------------------------------------------------------------------------------------
// typedefs
//---------------------------------------------------------------------------------------------------------------------
typedef uint8 rba_IoSigHlfBr_ConfigType;
typedef uint16 rba_IoSigHlfBr_idSignal_tu16; // Type for HLFBR Signal Id ( HLFBR signals on ASW Level)

typedef enum
{
    rba_IoSigHlfBr_SlowestSlew_e,
    rba_IoSigHlfBr_FastestSlew_e
} rba_IoSigHlfBr_SlewRate_ten;

// Type of device driver API list (functions which must be provided by each device)
typedef struct
{
    //control interfaces
    Std_ReturnType(*SwtOff_pfct)      (rba_IoSigHlfBr_idSignal_tu16  idSignal_u16);
    Std_ReturnType(*GetSt_pfct)       (rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                              uint8 *stSignal_pu8);
    Std_ReturnType(*SetDty_pfct)      (rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                const uint16 * const ratDuty_cpcau16,
                                                const uint16 * const ratDHDuty_cpcau16,
                                                             boolean isImmediate_b);
    Std_ReturnType(*SetPerAndDty_pfct)(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                             uint32  tiPeriod_u32,
                                                const uint16 * const ratDuty_cpcau16,
                                                const uint16 * const ratDHDuty_cpcau16,
                                                            boolean  isImmediate_b);
    Std_ReturnType(*SetSlew_pfct)     (rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                        rba_IoSigHlfBr_SlewRate_ten  stSlewRate_en);
} rba_IoSigHlfBr_DeviceInterface_tst;

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

# define  RBA_IOSIGHLFBR_START_SEC_CONFIG_DATA_UNSPECIFIED
# include RBA_IOSIGHLFBR_MEMMAP_H

// API pointer list containing all device APIs
extern const rba_IoSigHlfBr_DeviceInterface_tst * const rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[];

# define  RBA_IOSIGHLFBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
# include RBA_IOSIGHLFBR_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# define  RBA_IOSIGHLFBR_START_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

# if (RBA_IOSIGHLFBR_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigHlfBr_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
# endif
extern void rba_IoSigHlfBr_Init(const rba_IoSigHlfBr_ConfigType *idxPbConfig_pcst);

//control interfaces
extern Std_ReturnType rba_IoSigHlfBr_SwitchOff(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigHlfBr_GetState(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                                     uint8 *stSignal_pu8);

extern Std_ReturnType rba_IoSigHlfBr_SetDutyCycle(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                          const uint16 * const ratDuty_cpcau16,
                                                          const uint16 * const ratDis_cpcau16,
                                                                       boolean isImmediate_b);

extern Std_ReturnType rba_IoSigHlfBr_SetPeriodAndDuty(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16,
                                                                            uint32  tiPeriod_u32,
                                                               const uint16 * const ratDuty_cpcau16,
                                                               const uint16 * const ratDis_cpcau16,
                                                                            boolean isImmediate_b);

extern Std_ReturnType rba_IoSigHlfBr_SetSlewRate(rba_IoSigHlfBr_idSignal_tu16 idSignal_u16,
                                                  rba_IoSigHlfBr_SlewRate_ten stSlewRate_en);

# define  RBA_IOSIGHLFBR_STOP_SEC_CODE
# include RBA_IOSIGHLFBR_MEMMAP_H

# endif

#endif

