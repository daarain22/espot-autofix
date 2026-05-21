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
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwm_Prv.h"

#if (RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#if (RBA_IOSIGPWM_CFG_VERSION_INFO_API == STD_ON)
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

void rba_IoSigPwm_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    if (VersionInfo_pst == NULL_PTR)
    {
#if (RBA_IOSIGPWM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGPWM_MODULE_ID, RBA_IOSIGPWM_INSTANCE_ID,
                                                RBA_IOSIGPWM_SERVICE_ID_GET_VERSION_INFO,
                                                RBA_IOSIGPWM_E_PARAM_GET_VERSION_INFO);
#endif
        }
    else
    {
        VersionInfo_pst->vendorID = RBA_IOSIGPWM_VENDOR_ID;
        VersionInfo_pst->moduleID = RBA_IOSIGPWM_MODULE_ID;
        VersionInfo_pst->sw_major_version = RBA_IOSIGPWM_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = RBA_IOSIGPWM_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = RBA_IOSIGPWM_SW_PATCH_VERSION;
    }
}
#endif //(RBA_IOSIGPWM_CFG_VERSION_INFO_API == STD_ON)

#define  RBA_IOSIGPWM_STOP_SEC_CODE
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#endif //(RBA_IOSIGPWM_CFG_MODULE_ACTIVE == STD_ON)

