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

#ifndef RBA_IOSIGDIO_H
#define RBA_IOSIGDIO_H

// Module IDs
#define RBA_IOSIGDIO_VENDOR_ID   (6)
#define RBA_IOSIGDIO_MODULE_ID   (254)
#define RBA_IOSIGDIO_INSTANCE_ID (2)

// AUTOSAR versions
#define RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGDIO_AR_RELEASE_REVISION_VERSION (2)


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigDio_Cfg.h"

#include "Rte_rba_IoSigDio_Type.h"
#include "rba_IoSigDio_Types.h"

#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigDio_PBcfg.h"


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#if (RBA_IOSIGDIO_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigDio_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigDio_Init(const rba_IoSigDio_ConfigType *PbConfig_pcst);
extern Std_ReturnType rba_IoSigDio_MoInitCheck(const rba_IoSigDio_ConfigType *PbConfig_pcst);

extern Std_ReturnType rba_IoSigDio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                       rba_IoSigDio_stSignal_tu8 *stSignal_pu8);
extern Std_ReturnType rba_IoSigDio_Set(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                       rba_IoSigDio_stSignal_tu8 stSignal_u8);
extern Std_ReturnType rba_IoSigDio_SwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigDio_SetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                          rba_IoSigDio_stDirection_tu8 stDirection_u8);

#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)

#endif
