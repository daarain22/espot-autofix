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
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480.h"
#include "rba_IoExtSmp480_Prv.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#if (RBA_IOEXTSMP480_CFG_VERSION_INFO_API == STD_ON)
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
//! \param [out] VersionInfoPtr Pointer to the structure which receives the version info
//---------------------------------------------------------------------------------------------------------------------
void rba_IoExtSmp480_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    if ( NULL_PTR == VersionInfoPtr )
    {
#if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               RBA_IOEXTSMP480_SERVICE_ID_GET_VERSION_INFO,
                               RBA_IOEXTSMP480_E_PARAM_NULL);
#endif
    }
    else
    {
        VersionInfoPtr->vendorID = RBA_IOEXTSMP480_VENDOR_ID;
        VersionInfoPtr->moduleID = RBA_IOEXTSMP480_MODULE_ID;
        VersionInfoPtr->sw_major_version = RBA_IOEXTSMP480_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = RBA_IOEXTSMP480_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = RBA_IOEXTSMP480_SW_PATCH_VERSION;
    }
}
#endif

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif

//! @}

