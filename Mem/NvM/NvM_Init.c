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
 * $Name______:NvM_Init$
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

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/

#define NVM_PRV_SAVED_ZONE_MARKER   0xABCDEFABuL

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

void NvM_Init(void)
{
    // TRACE[NVM447] Service for resetting all internal variables
    NvM_BlockIdType idBlock_u16;

    // TRACE[NVM399] Reset all internal variables to their initial values
    NvM_Prv_idxBlockStdQueueHead_rAwA_u16 = 0;
    NvM_Prv_idxBlockStdQueueTail_rAMwM_u16 = 0;
#if (NVM_JOB_PRIORITIZATION)
    NvM_Prv_idxBlockImmQueueHead_rAwA_u16 = 0;
    NvM_Prv_idxBlockImmQueueTail_rAMwM_u16 = 0;
#endif
    NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_ARBITRATE; // We could get requests before first MainFunction call
    NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_INIT;
    NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_IDLE;
    NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = 0;
    NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = 0;
    NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;
    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_OK;
    NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b = FALSE;
    NvM_Prv_Main_st.isMultiBlockServiceSuspended_rMwM_b = FALSE;
    NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = 0;
    NvM_Prv_Main_st.idSuspendedService_rMwM_u8 = NVM_SERVICE_ID_INIT;
    NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_OK;
    NvM_Prv_Main_st.isWriteAllCanceled_rMwAM_b = FALSE;
    NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 = 0;

    for (idBlock_u16 = NVM_PRV_MULTI_BLOCK; idBlock_u16 < NVM_PRV_NR_BLOCKS; idBlock_u16++)
    {
        NvM_Prv_stRequests_rAMwAM_au16[idBlock_u16] = 0; // No request pending
        NvM_Prv_stRequestResult_rAwAM_au8[idBlock_u16] = NVM_REQ_OK; // TRACE[NVM470] The default value after reset is NVM_REQ_OK
        NvM_Prv_idxDataSet_rAMwA_au8[idBlock_u16] = 0; // TRACE[NVM192] The dataset index is initialized to zero during init
        NvM_Rb_stBlockErrors_au8[idBlock_u16] = 0; // No errors
    }

    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2785] Initialize saved-zone only if it is lost after a reset
#if (NVM_RB_RAM_INIT_CHECK == NVM_RB_RAM_INIT_CHECK_QUICK)
    if (NvM_Prv_SavedZoneMarker_u32 != NVM_PRV_SAVED_ZONE_MARKER)
#endif
    {
        // Initialize NvM_Prv_isConfigIdChanged_rMwM_b if saved zone is lost
#if (NVM_DYNAMIC_CONFIGURATION)
        NvM_Prv_isConfigIdChanged_rMwM_b = FALSE;
#endif

        // Initialize NvM_Prv_ConfigIdBlockWriteTime_en if saved zone is lost
#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
        NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_DO_NOT_WRITE_CONFIG_ID;
#endif

        for (idBlock_u16 = NVM_PRV_MULTI_BLOCK; idBlock_u16 < NVM_PRV_NR_BLOCKS; idBlock_u16++)
        {
            NvM_Prv_stBlock_rAwAM_au8[idBlock_u16] = 0; // RAM state = INVALID/UNCHANGED, not write protected
            if ((NvM_Prv_BlockDescriptors_acst[idBlock_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_WRITE_PROTECTED) != 0u)
            {
                // TRACE[NVM326] Enable write protection flag if configured accordingly
                NvM_Prv_stBlock_rAwAM_au8[idBlock_u16] |= NVM_BLOCK_STATE_WRITE_PROT;
            }
        }

        // Initialize the number of free queue entries
        NvM_Prv_nrFreeStdQueueEntries_wAwM_u8 = NVM_SIZE_STANDARD_JOB_QUEUE;
        NvM_Rb_minNrFreeStdQueueEntries_u8 = NVM_SIZE_STANDARD_JOB_QUEUE;
#if (NVM_JOB_PRIORITIZATION)
        NvM_Prv_nrFreeImmQueueEntries_wAwM_u8 = NVM_SIZE_IMMEDIATE_JOB_QUEUE;
        NvM_Rb_minNrFreeImmQueueEntries_u8 = NVM_SIZE_IMMEDIATE_JOB_QUEUE;
#endif
    }

    // TRACE[NVM157] Initialization of the underlying memory drivers is not done here
    // TRACE[NVM193] Also don't initialize any other modules here
    // TRACE[NVM091] We also don't do an automatic loading of permanent RAM blocks here
    // TRACE[NVM158] The loading of permanent RAM blocks has to be triggered by the user via NvM_ReadAll
    // TRACE[NVM400] The permanent RAM block contents are not modified here

    // Save a pattern to the saved zone marker (which will be checked after a reset)
#if (NVM_RB_RAM_INIT_CHECK == NVM_RB_RAM_INIT_CHECK_QUICK)
    NvM_Prv_SavedZoneMarker_u32 = NVM_PRV_SAVED_ZONE_MARKER;
#endif

    // TRACE[NVM399] Indicate finished initialization
    NvM_Prv_Main_st.isInitialized_rAM_b = TRUE;
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
