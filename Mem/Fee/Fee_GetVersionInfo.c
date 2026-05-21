/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Fee$
* $Class_____:C$
* $Name______:Fee_GetVersionInfo$
* $Variant___:AR40.0.4.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/


/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fee.h"
#include "Fee_Prv.h"

#if(FEE_DEV_ERROR_DETECT == TRUE)
#include "Det.h"
/* Version check deactivated due to incompatabality with CC-AS (AR3.1)
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif


#if (FEE_VERSION_INFO_API == TRUE)
/**
 *********************************************************************
 * Fee_GetVersionInfo(): Return version information
 *
 * This function returns general and SW version information
 *
 * \param   VersioninfoPtr: Pointer to return the version
 *                          information of this module.
 * \return  None
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(void, FEE_CODE) Fee_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, FEE_APPL_DATA) VersionInfoPtr)
{
    #if(FEE_DEV_ERROR_DETECT == TRUE)
    if(VersionInfoPtr == NULL_PTR)
    {
        /* Report error to DET */
        Det_ReportError(FEE_MODULE_ID, FEE_INSTANCE_ID, FEE_SID_GETVERSIONINFO, FEE_E_INVALID_DATA_PTR);

        /* Return to prevent the system from traps */
        return;
    }
    /* FEE_DEV_ERROR_DETECT */
    #endif

    VersionInfoPtr->vendorID            = FEE_VENDOR_ID;
    VersionInfoPtr->moduleID            = FEE_MODULE_ID;
    VersionInfoPtr->sw_major_version    = FEE_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version    = FEE_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version    = FEE_SW_PATCH_VERSION;
}

/* FEE_VERSION_INFO_API == TRUE */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
