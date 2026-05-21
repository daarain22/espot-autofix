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
//! \rba_comp rba_IoSigPwr
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#if (RBA_IOSIGPWR_CFG_VERSION_INFO_API == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the version information of this module.
//
//! This function returns
//! - vendor ID
//! - module ID and
//! - SW version numbers (major, minor, and patch versions)
//! of this module.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [out] VersionInfo_pst Pointer to the structure which receives the version info
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigPwr_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    VersionInfo_pst->vendorID = RBA_IOSIGPWR_VENDOR_ID;
    VersionInfo_pst->moduleID = RBA_IOSIGPWR_MODULE_ID;
    VersionInfo_pst->sw_major_version = RBA_IOSIGPWR_SW_MAJOR_VERSION;
    VersionInfo_pst->sw_minor_version = RBA_IOSIGPWR_SW_MINOR_VERSION;
    VersionInfo_pst->sw_patch_version = RBA_IOSIGPWR_SW_PATCH_VERSION;
}
#endif

#define  RBA_IOSIGPWR_STOP_SEC_CODE
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#endif

//! @}
