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
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPs_Det.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#if (RBA_IODIAGPS_VERSION_INFO_API == STD_ON)
# define RBA_IODIAGPS_START_SEC_CODE_SLOW
# include RBA_IODIAGPS_MEMMAP_H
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
FUNC(void, RBA_IODIAGPS_CODE_SLOW) rba_IoDiagPs_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) VersionInfo_cpst
    )
{
    if ( NULL_PTR == VersionInfo_cpst )
    {
        RBA_IODIAGPS_DET_REPORTERROR( RBA_IODIAGPS_SERVICE_ID_GET_VERSION_INFO, RBA_IODIAGPS_E_PARAM_INVLD_PARAM )
    }
    else
    {
        VersionInfo_cpst->vendorID = RBA_IODIAGPS_VENDOR_ID;
        VersionInfo_cpst->moduleID = RBA_IODIAGPS_MODULE_ID;
        VersionInfo_cpst->sw_major_version = RBA_IODIAGPS_SW_MAJOR_VERSION;
        VersionInfo_cpst->sw_minor_version = RBA_IODIAGPS_SW_MINOR_VERSION;
        VersionInfo_cpst->sw_patch_version = RBA_IODIAGPS_SW_PATCH_VERSION;
    }
}
# define RBA_IODIAGPS_STOP_SEC_CODE_SLOW
# include RBA_IODIAGPS_MEMMAP_H
#endif


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
