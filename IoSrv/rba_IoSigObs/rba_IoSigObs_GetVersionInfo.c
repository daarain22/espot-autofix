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
//! \rba_comp rba_IoSigObs
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigObs.h"

#if (RBA_IOSIGOBS_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGOBS_START_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#if (RBA_IOSIGOBS_CFG_VERSION_INFO_API == STD_ON)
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
void rba_IoSigObs_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    if ( NULL_PTR == VersionInfo_pst )
    {
#if (RBA_IOSIGOBS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGOBS_MODULE_ID,
                               RBA_IOSIGOBS_INSTANCE_ID,
                               RBA_IOSIGOBS_SERVICE_ID_GET_VERSION_INFO,
                               RBA_IOSIGOBS_E_PARAM_NULL);
#endif
    }
    else
    {
        VersionInfo_pst->vendorID = RBA_IOSIGOBS_VENDOR_ID;
        VersionInfo_pst->moduleID = RBA_IOSIGOBS_MODULE_ID;
        VersionInfo_pst->sw_major_version = RBA_IOSIGOBS_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = RBA_IOSIGOBS_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = RBA_IOSIGOBS_SW_PATCH_VERSION;
    }
}
#endif

#define  RBA_IOSIGOBS_STOP_SEC_CODE
#include RBA_IOSIGOBS_CFG_MEMMAP_H

#endif

//! @}
