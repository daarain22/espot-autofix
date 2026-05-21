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

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
# include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#if ( RBA_IOEXTCJ950_CFG_VERSION_INFO_API == STD_ON )

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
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
void rba_IoExtCj950_GetVersionInfo(Std_VersionInfoType *versionInfo_pst)
{
    if(NULL_PTR != versionInfo_pst )
    {
        versionInfo_pst->vendorID = RBA_IOEXTCJ950_VENDOR_ID;
        versionInfo_pst->moduleID = RBA_IOEXTCJ950_MODULE_ID;
        versionInfo_pst->sw_major_version = RBA_IOEXTCJ950_SW_MAJOR_VERSION;
        versionInfo_pst->sw_minor_version = RBA_IOEXTCJ950_SW_MINOR_VERSION;
        versionInfo_pst->sw_patch_version = RBA_IOEXTCJ950_SW_PATCH_VERSION;
    }
    else
    {
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                               RBA_IOEXTCJ950_INSTANCE_ID,
                               RBA_IOEXTCJ950_SERVICE_ID_GET_VERSION_INFO,
                               RBA_IOEXTCJ950_E_PARAM_NULL );
#endif

    }
}
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif
#endif

