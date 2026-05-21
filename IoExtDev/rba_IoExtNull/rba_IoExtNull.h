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
//! \defgroup rba_IoExtNull I/O External Device: NULL
//! \ingroup grp_IoExtDev
//! \rba_comp rba_IoExtNull
//! \brief rba_IoExtNull top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTNULL_H
#define RBA_IOEXTNULL_H

// Module IDs
#define RBA_IOEXTNULL_VENDOR_ID   (6)
#define RBA_IOEXTNULL_MODULE_ID   (254)
#define RBA_IOEXTNULL_INSTANCE_ID (128)

// Autosar versions
#define RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTNULL_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTNULL_SW_MAJOR_VERSION (5)
#define RBA_IOEXTNULL_SW_MINOR_VERSION (17)
#define RBA_IOEXTNULL_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if ((!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION)) ||                                                                \
              (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION)) ||                                                                \
              (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtNull_Cfg.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_VERSION_INFO_API == STD_ON)
// Returns the version information of this module
extern void rba_IoExtNull_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

#endif

//! @}
