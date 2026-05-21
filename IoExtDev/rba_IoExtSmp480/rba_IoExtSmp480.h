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
//! \defgroup rba_IoExtSmp480 I/O External Device: SMP480
//! \ingroup grp_IoExtDev
//! \rba_comp rba_IoExtSmp480
//! \brief rba_IoExtSmp480 top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTSMP480_H
#define RBA_IOEXTSMP480_H

// Module IDs
#define RBA_IOEXTSMP480_VENDOR_ID   (6)
#define RBA_IOEXTSMP480_MODULE_ID   (254)
#define RBA_IOEXTSMP480_INSTANCE_ID (136)

// Autosar versions
#define RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTSMP480_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTSMP480_SW_MAJOR_VERSION (5)
#define RBA_IOEXTSMP480_SW_MINOR_VERSION (12)
#define RBA_IOEXTSMP480_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if ((!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION)) ||                                                                \
              (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION)) ||                                                                \
              (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigObs.h"
#if ((!defined(RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION)) ||                                                             \
              (RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION)) ||                                                             \
              (RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION != RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtSmp480_Types.h"
#include "rba_IoExtSmp480_Cfg.h"
#include "rba_IoExtSmp480_PBcfg.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//! @name public API elements
//! @{

extern const rba_IoSigObs_DeviceInterface_tst rba_IoExtSmp480_Interface_cst;

//! @}

#define  RBA_IOEXTSMP480_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

//! @name public API elements
//! @{

#if (RBA_IOEXTSMP480_CFG_VERSION_INFO_API == STD_ON)
// Returns the version information of this module
extern void rba_IoExtSmp480_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

extern void rba_IoExtSmp480_Init(const rba_IoExtSmp480_ConfigType *PbConfig_pcst);
extern void rba_IoExtSmp480_Ini(void);
extern void rba_IoExtSmp480_Proc(void);

extern Std_ReturnType rba_IoExtSmp480_MoInitCheck(const rba_IoExtSmp480_ConfigType *PbConfig_pcst);

// Keep alive API declaration
extern Std_ReturnType rba_IoExtSmp480_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb);
extern Std_ReturnType rba_IoExtSmp480_KeepAliveErrorRun(uint32 idxDev_u32, boolean* isAliveErr_pb);

//! @}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

#endif

//! @}
