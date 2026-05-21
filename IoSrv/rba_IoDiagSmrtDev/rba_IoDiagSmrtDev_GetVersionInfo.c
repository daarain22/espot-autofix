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

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagSmrtDev.h"

#if (RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagSmrtDev_Det.h"

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#if (RBA_IODIAGSMRTDEV_VERSION_INFO_API == STD_ON )

# define RBA_IODIAGSMRTDEV_START_SEC_CODE_SLOW
# include RBA_IODIAGSMRTDEV_MEMMAP_H
/*!
 * \brief Returns the version information of this module.
 *
 * This function returns
 * - vendor ID
 * - module ID and
 * - SW version numbers (major, minor, and patch versions)
 * of this module.
 *
 * \param [out] VersionInfo_pst Pointer to the structure which receives the version info
 */
FUNC(void, RBA_IODIAGSMRTDEV_CODE_SLOW) rba_IoDiagSmrtDev_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_DATA) VersionInfo_cpst
    )
{
    if ( NULL_PTR == VersionInfo_cpst )
    {
        RBA_IODIAGSMRTDEV_DET_REPORTERROR( RBA_IODIAGSMRTDEV_SERVICE_ID_GET_VERSION_INFO,
                                           RBA_IODIAGSMRTDEV_E_PARAM_INVLD_PARAM )
    }
    else
    {
        VersionInfo_cpst->vendorID = RBA_IODIAGSMRTDEV_VENDOR_ID;
        VersionInfo_cpst->moduleID = RBA_IODIAGSMRTDEV_MODULE_ID;
        VersionInfo_cpst->sw_major_version = RBA_IODIAGSMRTDEV_SW_MAJOR_VERSION;
        VersionInfo_cpst->sw_minor_version = RBA_IODIAGSMRTDEV_SW_MINOR_VERSION;
        VersionInfo_cpst->sw_patch_version = RBA_IODIAGSMRTDEV_SW_PATCH_VERSION;
    }
}
# define RBA_IODIAGSMRTDEV_STOP_SEC_CODE_SLOW
# include RBA_IODIAGSMRTDEV_MEMMAP_H

#endif /* RBA_IODIAGSMRTDEV_VERSION_INFO_API */
#endif /* RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE */
