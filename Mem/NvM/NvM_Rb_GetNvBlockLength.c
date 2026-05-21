/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:C$
 * $Name______:NvM_Rb_GetNvBlockLength$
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

Std_ReturnType NvM_Rb_GetNvBlockLength(NvM_BlockIdType BlockId, uint16 *NvBlockLengthPtr)
{
    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2791] Service for getting the configured NV block length in bytes of an NvM block
    Std_ReturnType stReturn_u8 = E_NOT_OK;

    if ((BlockId < NVM_PRV_FIRST_USED_BLOCK) || (BlockId >= NVM_PRV_NR_BLOCKS))
    {
        // TRACE[NVM311] Also allow applications to send requests for block ID 1
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM023] Report DET errors when NvM is called with wrong parameters
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_RB_GET_NV_BLOCK_LENGTH, NVM_E_PARAM_BLOCK_ID);
#endif
    }

    else if(NvBlockLengthPtr == NULL_PTR)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_RB_GET_NV_BLOCK_LENGTH, NVM_E_PARAM_DATA);
#endif
    }

    else
    {
        *NvBlockLengthPtr = NvM_Prv_BlockDescriptors_acst[BlockId].nrBlockBytes_u16;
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
