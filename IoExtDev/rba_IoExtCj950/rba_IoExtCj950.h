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

#ifndef RBA_IOEXTCJ950_H
#define RBA_IOEXTCJ950_H

// Module IDs
#define RBA_IOEXTCJ950_VENDOR_ID   (6)
#define RBA_IOEXTCJ950_MODULE_ID   (254)
#define RBA_IOEXTCJ950_INSTANCE_ID (131)

// Autosar versions
#define RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTCJ950_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTCJ950_SW_MAJOR_VERSION (5)
#define RBA_IOEXTCJ950_SW_MINOR_VERSION (0)
#define RBA_IOEXTCJ950_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtCj950_Cfg.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) ||  \
        (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) ||  \
        (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Msc.h"
#if (!defined(RBA_MSC_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_MSC_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_MSC_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_MSC_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigPwm.h"
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoDiagPs.h"
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif



#include "rba_IoExtLib.h"
#if (!defined(RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION) || \
     (RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION) || \
     (RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "WdgIf.h"
#if (!defined(WDGIF_AR_RELEASE_MAJOR_VERSION) ||  \
        (WDGIF_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(WDGIF_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != WDGIF_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtCj950_Types.h"
#include "rba_IoExtCj950_PBcfg.h"


#define  RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#if (RBA_IOEXTCJ950_CFG_DIO_API == STD_ON)
// Structure containing DIO interface functions
extern const rba_IoSigDio_DeviceInterface_tst rba_IoExtCj950_DioInterface_cst;
#endif

#if (RBA_IOEXTCJ950_CFG_PWM_API == STD_ON)
// Structure containing PWM interface functions
extern const rba_IoSigPwm_DeviceInterface_tst rba_IoExtCj950_PwmInterface_cst;
#endif

#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
// Structure containing DIag interface functions
extern const rba_IoDiagPs_DeviceInterfaceDio_tst rba_IoExtCj950_DioDiagInterface_cst;
extern const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtCj950_PwmDiagInterface_cst;
#endif

#if (RBA_IOEXTCJ950_CFG_PVMT_API == STD_ON)
// Structure containing PVMT interface functions
extern const rba_IoSigPwr_PvmtInterface_tst rba_IoExtCj950_PvmtInterface_cst;
#endif

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------


#define RBA_IOEXTCJ950_START_SEC_CODE_SLOW
#include RBA_IOEXTCJ950_MEMMAP_H

#if (RBA_IOEXTCJ950_CFG_VERSION_INFO_API == STD_ON)
// Returns the version information of this module
extern void rba_IoExtCj950_GetVersionInfo(Std_VersionInfoType *versionInfo_pst);
#endif

#define RBA_IOEXTCJ950_STOP_SEC_CODE_SLOW
#include RBA_IOEXTCJ950_MEMMAP_H


#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

extern void rba_IoExtCj950_Ini(void);
extern void rba_IoExtCj950_Init(const rba_IoExtCj950_ConfigType* idxPbConfig_cpu32);
extern Std_ReturnType rba_IoExtCj950_MoInitCheck(const rba_IoExtCj950_ConfigType* idxPbConfig_cpu32);
/* ----------------------------------------------------------------------------------------------------------------- */
/* sheduled process                                                                                                  */
/* ----------------------------------------------------------------------------------------------------------------- */
extern void rba_IoExtCj950_Proc          (void);
extern Std_ReturnType rba_IoExtCj950_Dio_Switch_OvLd (rba_IoSigDio_idSignal_tu16 idSignal_u16, uint8 mode_u8);
extern Std_ReturnType rba_IoExtCj950_Pwm_Switch_OvLd (rba_IoSigPwm_idSignal_tu16 idSignal_u16, uint8 mode_u8);
extern Std_ReturnType rba_IoExtCj950_Cdrv_Switch_OvLd (uint16 idSignal_u16, uint8 mode_u8);

#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
extern Std_ReturnType rba_IoExtCj950_CdrvGetDiagInfo( uint16 idSignal_u16,
                                               uint32* diagInfo_pu32 );
extern Std_ReturnType rba_IoExtCj950_CdrvCfgDiagCrnt (uint16 idSignal_u16,
                                                         uint8   stDiagCrnt_u8);
#endif

extern Std_ReturnType rba_IoExtCj950_KeepAliveErrorIni(uint8 idxDev_u8, boolean* isAliveErr_pb);
extern Std_ReturnType rba_IoExtCj950_KeepAliveErrorDrv(uint8 idxDev_u8, boolean* isAliveErr_pb);

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif /* End of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */
#endif /* end of #ifndef RBA_IOEXTCJ950_H */

