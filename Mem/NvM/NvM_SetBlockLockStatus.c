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
 * $Name______:NvM_SetBlockLockStatus$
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

#include "NvM_Cfg_SchM.h"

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

void NvM_SetBlockLockStatus(NvM_BlockIdType BlockId, boolean BlockLocked)
{
    // TRACE[NVM548] Service for setting the lock status of a permanent RAM block of an NVRAM block

    if (NvM_Prv_Main_st.isInitialized_rAM_b != TRUE)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM728] Report the DET error NVM_E_NOT_INITIALIZED when the NVM is not yet initialized
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_SET_BLOCK_LOCK_STATUS, NVM_E_NOT_INITIALIZED);
#endif
    }

    else if ((BlockId < NVM_PRV_FIRST_USED_BLOCK) || (BlockId >= NVM_PRV_NR_BLOCKS))
    {
        // TRACE[NVM311] Also allow applications to send requests for block ID 1
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
        // TRACE[NVM731] Report the DET error NVM_E_PARAM_BLOCK_ID when the passed BlockID is out of range
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_SET_BLOCK_LOCK_STATUS, NVM_E_PARAM_BLOCK_ID);
#endif
    }

    else if ((NvM_Prv_stRequests_rAMwAM_au16[BlockId] != 0) || (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == BlockId))
    {
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2866] NvM_SetBlockLockStatus can be called for a block whose the only pending operation is a a maintenance operation.
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
        if (!((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == NVM_PRV_BLOCK_REQ_MAINTAIN) ||
              ((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == 0) && (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == BlockId) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK))))
#endif
        {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
            // TRACE[NVM729] Report the DET error NVM_E_BLOCK_PENDING when NVRAM block identifier is already queued or currently in progress
            // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
            (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_SET_BLOCK_LOCK_STATUS, NVM_E_BLOCK_PENDING);
#endif
        }
    }

    else if ((NvM_Prv_BlockDescriptors_acst[BlockId].stFlags_u8 & NVM_PRV_BLOCK_FLAG_WRITE_ONCE) != 0u)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM730] Report the DET error NVM_E_BLOCK_CONFIG when the NVRAM block is configured with NvMWriteBlockOnce = TRUE
        // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_SET_BLOCK_LOCK_STATUS, NVM_E_BLOCK_CONFIG);
#endif
    }

    else
    {
        // TODO This is currently a stub only, it does nothing yet
        if (BlockLocked) { } // Avoid "unused parameter" warning
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
