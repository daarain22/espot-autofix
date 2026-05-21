/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigStm_Prv.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#if (RBA_IOSIGSTM_CFG_VERSION_INFO_API == STD_ON)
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
 *
 * \retval E_OK      Successful operation.
 * \retval E_NOT_OK  Failure of operation.
 */
// ARREF: IoSigStm_RBA_2843
Std_ReturnType rba_IoSigStm_GetVersionInfo( Std_VersionInfoType *VersionInfo_pst )
{
    Std_ReturnType retVal = E_OK;
    if (VersionInfo_pst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        // ARREF: IoSigStm_RBA_2845
        // Raise the development error for NULL pointer.
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GET_VERSION_INFO,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    if (retVal == E_OK)
    {
        // ARREF: IoSigStm_RBA_2844
        // Version information update in variable pointed by VersionInfo_pst.
        VersionInfo_pst->vendorID = RBA_IOSIGSTM_VENDOR_ID;
        VersionInfo_pst->moduleID = RBA_IOSIGSTM_MODULE_ID;
        VersionInfo_pst->sw_major_version = RBA_IOSIGSTM_SW_MAJOR_VERSION;
        VersionInfo_pst->sw_minor_version = RBA_IOSIGSTM_SW_MINOR_VERSION;
        VersionInfo_pst->sw_patch_version = RBA_IOSIGSTM_SW_PATCH_VERSION;
    }
    return retVal;
}
#endif //(RBA_IOSIGSTM_CFG_VERSION_INFO_API == STD_ON)

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
