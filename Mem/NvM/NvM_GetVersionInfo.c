/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:C$
 * $Name______:NvM_GetVersionInfo$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "NvM.h"

#include "Rte_NvM.h"

#if (NVM_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"    // TRACE[NVM556] NvM module shall include Det.h
// TRACE[NVM089] Check version compatibility of included header files
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != NVM_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != NVM_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

#include "NvM_Prv.h"


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#if (NVM_VERSION_INFO_API == STD_ON)

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

// TRACE[NVM286] The function NvM_GetVersionInfo shall be pre compile time configurable by the configuration parameter
// NvMVersionInfoApi.
// TRACE[NVM650] The function NvM_GetVersionInfo shall be configurable On/Off by the configuration parameter
// NvMVersionInfoApi.

void NvM_GetVersionInfo(Std_VersionInfoType* VersionInfoPtr)
{
    // TRACE[NVM452] Service to get the version information of the NvM module

    if (VersionInfoPtr == NULL_PTR)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM613] Report the DET error NVM_E_PARAM_POINTER when a NULL pointer is passed via the parameter VersionInfo
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_GET_VERSION_INFO, NVM_E_PARAM_POINTER);
#endif
    }

    else
    {
        // TRACE[NVM285] The function NvM_GetVersionInfo shall return the version information of this module.
        // The version information includes:
        //      - Module Id
        //      - Vendor Id
        //      - Software version
        VersionInfoPtr->vendorID            = NVM_VENDOR_ID;
        VersionInfoPtr->moduleID            = NVM_MODULE_ID;
        VersionInfoPtr->sw_major_version    = NVM_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version    = NVM_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version    = NVM_SW_PATCH_VERSION;
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
