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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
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
#include "rba_IoDiagHbr.h"


#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHbr_Prv.h"

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#if (RBA_IODIAGHBR_VERSION_INFO_API == STD_ON)
# define RBA_IODIAGHBR_START_SEC_CODE_SLOW
# include RBA_IODIAGHBR_MEMMAP_H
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
FUNC(void, RBA_IODIAGHBR_CODE_SLOW) rba_IoDiagHbr_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) VersionInfo_cpst
    )
{
    /* check NULL output pointer */
    if( NULL_PTR != VersionInfo_cpst )
    {
        VersionInfo_cpst->vendorID = RBA_IODIAGHBR_VENDOR_ID;
        VersionInfo_cpst->moduleID = RBA_IODIAGHBR_MODULE_ID;
        VersionInfo_cpst->sw_major_version = RBA_IODIAGHBR_SW_MAJOR_VERSION;
        VersionInfo_cpst->sw_minor_version = RBA_IODIAGHBR_SW_MINOR_VERSION;
        VersionInfo_cpst->sw_patch_version = RBA_IODIAGHBR_SW_PATCH_VERSION;
    }
    else
    {
        /* output pointer is NULL */
        RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GET_VERSION_INFO, RBA_IODIAGHBR_E_PARAM_NULLPOINTER)
    }
}
# define RBA_IODIAGHBR_STOP_SEC_CODE_SLOW
# include RBA_IODIAGHBR_MEMMAP_H
#endif


#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */

