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
//! \rba_comp rba_IoExtNull
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtNull.h"

#if (RBA_IOEXTNULL_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTNULL_START_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#if (RBA_IOEXTNULL_CFG_VERSION_INFO_API == STD_ON)
/*!
 * \brief Returns the version information of this module.
 *
 * This function returns
 * - vendor ID
 * - module ID and
 * - SW version numbers (major, minor, and patch versions)
 * of this module.
 *
 * \rba_service_id NONE
 * \rba_reentrant
 * \rba_sync
 *
 * \param [out] VersionInfoPtr Pointer to the structure which receives the version info
 */
void rba_IoExtNull_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    VersionInfoPtr->vendorID = RBA_IOEXTNULL_VENDOR_ID;
    VersionInfoPtr->moduleID = RBA_IOEXTNULL_MODULE_ID;
    VersionInfoPtr->sw_major_version = RBA_IOEXTNULL_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = RBA_IOEXTNULL_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = RBA_IOEXTNULL_SW_PATCH_VERSION;
}
#endif

#define  RBA_IOEXTNULL_STOP_SEC_CODE
#include RBA_IOEXTNULL_MEMMAP_H

#endif

//! @}
