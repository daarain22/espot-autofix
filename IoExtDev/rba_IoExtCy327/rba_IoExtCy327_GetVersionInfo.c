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

/*--------------------------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------------------------
 */

#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"

#if (RBA_IOEXTCY327_CFG_VERSION_INFO_API == STD_ON)

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
/**
 ***************************************************************************************************
 *  \brief   rba_IoExtCy327_GetVersionInfo - return version info
 *
 *  \param   *VersionInfo_pst  - pointer to user buffer
 *                               buffer will be updated by the function with
 *                               vendor ID
 *                               module ID
 *                               SW version numbers (major, minor, and patch versions) of this module
 *  \return  void
 ***************************************************************************************************
 */
void rba_IoExtCy327_GetVersionInfo(Std_VersionInfoType *VersionInfo_ptr)
{
    VersionInfo_ptr->vendorID = RBA_IOEXTCY327_VENDOR_ID;
    VersionInfo_ptr->moduleID = RBA_IOEXTCY327_MODULE_ID;
    VersionInfo_ptr->sw_major_version = RBA_IOEXTCY327_SW_MAJOR_VERSION;
    VersionInfo_ptr->sw_minor_version = RBA_IOEXTCY327_SW_MINOR_VERSION;
    VersionInfo_ptr->sw_patch_version = RBA_IOEXTCY327_SW_PATCH_VERSION;
}
#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif

#endif /**end of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/


