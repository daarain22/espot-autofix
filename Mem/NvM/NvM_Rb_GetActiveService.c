/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:C$
 * $Name______:NvM_Rb_GetActiveService$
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

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

Std_ReturnType NvM_Rb_GetActiveService(uint8 *ServiceIdPtr)
{
    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2827] Service to read the ID of the currently active service of the NVRAM manager
    Std_ReturnType stReturn_u8 = E_NOT_OK;

    if (ServiceIdPtr == NULL_PTR)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_RB_GET_ACTIVE_SERVICE, NVM_E_PARAM_DATA);
#endif
    }

    else
    {
        // Use the local var idActiveService_u8 so that even if NvM_Prv_Main_st.idActiveService_rAMwM_u8 is changed by the main function to
        // NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK after the "if" but before the "else", NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK is not returned.
        uint8 idActiveService_u8 = NvM_Prv_Main_st.idActiveService_rAMwM_u8;

#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
        // The maintenance phase shall not be visible for an NvM user.
        // CAUTION: The following assignment has to be changed in the future if it is decided to make the maintenance operation visible for an NvM user.
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2865] NvM_Rb_GetActiveService indicates that the active service is WRITE_ALL if the maintenance operation is currently being executed.
        if (idActiveService_u8 == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK)
        {
            *ServiceIdPtr = NVM_SERVICE_ID_WRITE_ALL;
        }
        else
#endif
        {
            *ServiceIdPtr = idActiveService_u8 ;
        }

        stReturn_u8 = E_OK;
    }

    return stReturn_u8;
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
