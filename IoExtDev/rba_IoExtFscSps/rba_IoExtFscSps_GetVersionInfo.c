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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps.h"

/* visible only of VersionInfo API enabled */
#ifdef RBA_IOEXTFSCSPS_GENERAL_VIA_STD_ON

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief       rba_IoExtFscSps_GetVersionInfo
 *
 *              return version info
 *
 *              buffer will be updated by the function with
 *              -vendor ID
 *              -module ID
 *              -SW version numbers (major, minor, and patch versions) of this module
 *
 * \param [in]  *VersionInfo_pst  - pointer to user buffer
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
void rba_IoExtFscSps_GetVersionInfo(Std_VersionInfoType * versionInfo_pst)
{
    versionInfo_pst->vendorID         = RBA_IOEXTFSCSPS_VENDOR_ID;
    versionInfo_pst->moduleID         = RBA_IOEXTFSCSPS_MODULE_ID;
    versionInfo_pst->sw_major_version = RBA_IOEXTFSCSPS_SW_MAJOR_VERSION;
    versionInfo_pst->sw_minor_version = RBA_IOEXTFSCSPS_SW_MINOR_VERSION;
    versionInfo_pst->sw_patch_version = RBA_IOEXTFSCSPS_SW_PATCH_VERSION;
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/* RBA_IOEXTFSCSPS_GENERAL_VIA_STD_ON */
#endif
