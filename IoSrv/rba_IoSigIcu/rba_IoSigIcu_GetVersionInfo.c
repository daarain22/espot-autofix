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

#include "rba_IoSigIcu_Prv.h"

#if (RBA_IOSIGICU_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

#if (RBA_IOSIGICU_CFG_VERSION_INFO_API == STD_ON)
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

    void rba_IoSigIcu_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
    {
        if (VersionInfo_pst == NULL_PTR)
        {
#if (RBA_IOSIGICU_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOSIGICU_MODULE_ID, RBA_IOSIGICU_INSTANCE_ID,
                                                RBA_IOSIGICU_SERVICE_ID_GET_VERSION_INFO,
                                                RBA_IOSIGICU_E_PARAM_GET_VERSION_INFO);
#endif
            }
        else
        {
        VersionInfo_pst->vendorID = RBA_IOSIGICU_VENDOR_ID;
        VersionInfo_pst->moduleID = RBA_IOSIGICU_MODULE_ID;
        VersionInfo_pst->sw_major_version = RBA_IOSIGICU_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = RBA_IOSIGICU_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = RBA_IOSIGICU_SW_PATCH_VERSION;
        }
    }
#endif

#define  RBA_IOSIGICU_STOP_SEC_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

#endif


