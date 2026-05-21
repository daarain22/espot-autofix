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
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigHbr.h"

#if (RBA_IOSIGHBR_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
# if (RBA_IOSIGHBR_CFG_VERSION_INFO_API == STD_ON)

# define  RBA_IOSIGHBR_START_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H
/*****************************************************************************************
 * \brief Returns the version information of this module.
 *
 * This function returns
 * - vendor ID
 * - module ID and
 * - SW version numbers (major, minor, and patch versions)
 * of this module.
 *
 * \param [out] VersionInfo_pst Pointer to the structure which receives the version info
 *****************************************************************************************/

void rba_IoSigHbr_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    VersionInfo_pst->vendorID         = RBA_IOSIGHBR_VENDOR_ID;
    VersionInfo_pst->moduleID         = RBA_IOSIGHBR_MODULE_ID;
    VersionInfo_pst->sw_major_version = RBA_IOSIGHBR_SW_MAJOR_VERSION;
    VersionInfo_pst->sw_minor_version = RBA_IOSIGHBR_SW_MINOR_VERSION;
    VersionInfo_pst->sw_patch_version = RBA_IOSIGHBR_SW_PATCH_VERSION;
}
# define  RBA_IOSIGHBR_STOP_SEC_CODE
# include RBA_IOSIGHBR_MEMMAP_H

# endif

#endif

