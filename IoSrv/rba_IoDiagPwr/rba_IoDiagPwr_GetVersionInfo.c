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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#if ( RBA_IODIAGPWR_VERSION_INFO_API == STD_ON )

#include "rba_IoDiagPwr_Prv.h"

# define RBA_IODIAGPWR_START_SEC_CODE_SLOW
# include RBA_IODIAGPWR_MEMMAP_H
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
FUNC( void, RBA_IODIAGPWR_CODE_SLOW ) rba_IoDiagPwr_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA ) VersionInfo_cpst
    )
{
    if ( NULL_PTR != VersionInfo_cpst )
    {
        VersionInfo_cpst->vendorID = RBA_IODIAGPWR_VENDOR_ID;
        VersionInfo_cpst->moduleID = RBA_IODIAGPWR_MODULE_ID;
        VersionInfo_cpst->sw_major_version = RBA_IODIAGPWR_SW_MAJOR_VERSION;
        VersionInfo_cpst->sw_minor_version = RBA_IODIAGPWR_SW_MINOR_VERSION;
        VersionInfo_cpst->sw_patch_version = RBA_IODIAGPWR_SW_PATCH_VERSION;
    }
    else
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_GET_VERSION_INFO, RBA_IODIAGPWR_E_PARAM_NULL_PTR )
    }
}
# define RBA_IODIAGPWR_STOP_SEC_CODE_SLOW
# include RBA_IODIAGPWR_MEMMAP_H

#endif

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */


/*
*! @}
*/
