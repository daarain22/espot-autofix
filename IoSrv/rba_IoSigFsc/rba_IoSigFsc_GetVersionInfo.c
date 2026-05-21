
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
//! \rba_comp rba_IoSigFsc
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigFsc_Prv.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOSIGFSC_CFG_VERSION_INFO_API == STD_ON)
#define  RBA_IOSIGFSC_START_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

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

void rba_IoSigFsc_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst)
{
    Std_ReturnType retVal_en = E_OK;
    rba_IoSigFsc_Prv_CheckNullPtr(RBA_IOSIGFSC_SERVICE_ID_GET_VERSION_INFO, &retVal_en, (const void * const)VersionInfo_pst);

    if(E_OK == retVal_en)
    {
        VersionInfo_pst->vendorID         = RBA_IOSIGFSC_VENDOR_ID;
        VersionInfo_pst->moduleID         = RBA_IOSIGFSC_MODULE_ID;
        VersionInfo_pst->sw_major_version = RBA_IOSIGFSC_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = RBA_IOSIGFSC_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = RBA_IOSIGFSC_SW_PATCH_VERSION;
    }
}

#define  RBA_IOSIGFSC_STOP_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

#endif

#endif

//! @}

