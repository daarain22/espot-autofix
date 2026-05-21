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
 * $Name______:NvM_MainFunctionJobStart$
 * $Variant___:AR40.6.0.0$
 * $Revision__:1$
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

void NvM_Prv_MainFunctionJobStart(void)
{
    // Start the job identified by idActiveJob_rMwM_en

    // Input main state variables:
    // - idActiveJob_rMwM_en
    // - idActiveBlock_rAMwM_u16
    // - adrActiveRamBlock_rMwM_pu8
    // - idxActiveDataset_rMwM_u8
    // Output main state variables:
    // - stActiveJobResult_rMwM_en
    // - Activity_rAMwM_en

    // Local variables
    boolean canStartJob_b = TRUE; // Initialize start admittance (might be revised below)

    // Initialize result of the active job (might be revised below)
    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_PENDING;

    // If explicit synchronization is enabled for this block, the currently active RAM block is the RAM mirror
    // and a write operation shall be started, then trigger the write callback first.
    // Note: Calling NvM_WriteBlock() with RAM address parameter != NULL_PTR does not trigger the write callback.
    //       A usual write operation is performed in this case even if the block is configured to use explicit sync.
#if (NVM_PRV_HAS_RAM_MIRROR == STD_ON)
    if (((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_USE_SYNC_MECHANISM) != 0u) &&
        (NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 == NvM_Prv_RamMirror_au8) &&
        (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_WRITE))
    {
        // TRACE[NVM514] The NvM mirror is used only by the blocks configured to use explicit synchronization
        // TRACE[NVM515] Call NvMWriteRamBlockToNvM to copy the data from the RAM block to the NvM mirror
        if ((*NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].WriteRamBlockToNvm_pfct)(NvM_Prv_RamMirror_au8) == E_OK)
        {
            NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 = 0; // Reset counter for the next explicit sync operation
        }
        else
        {
            // Explicit synchronization failed
            canStartJob_b = FALSE;
            NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8++; // Increment mirror operations counter
            // TRACE[NVM579] The maximal number of mirror operation retries is NVM_REPEAT_MIRROR_OPERATIONS
            if(NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 > NVM_REPEAT_MIRROR_OPERATIONS)
            {
                NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 = 0; // Reset counter for the next explicit sync operation
            }
        }
    }
#endif

    // Now actually start the job if the the explicit synchronization callback (if any) gave start admittance
    if (canStartJob_b)
    {
        // Set the MemIf block ID with which the MemIf service will be called
        uint16 idBlockMemIf_u16 = NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idBlockMemIf_u16;
        // TRACE[NVM338] The job of NvM_WriteBlock writes to the NV block which is selected by the data index when the block is of type DATASET
        // TRACE[NVM339] Same as NVM338, applied to NvM_WriteAll
        // TRACE[NVM340] The job of  NvM_ReadBlock reads only the NV block selected by the data index for a block of type DATASET.
        // (Fee/Ea block-ID for an NV-block of an NvM-block of type DATASET) = (Fee/Ea block-ID) + (NV-index)
        if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
        {
            idBlockMemIf_u16 += NvM_Prv_Main_st.idxActiveDataset_rMwM_u8;
        }

        // Start the MemIf job identified by NvM_Prv_Main_st.idActiveJob_rMwM_en
        switch (NvM_Prv_Main_st.idActiveJob_rMwM_en)
        {
            case NVM_PRV_JOB_ID_READ:
            {
                // Start a MemIf_Read job
                if (E_OK != MemIf_Read(NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idxDevice_u8,
                                       idBlockMemIf_u16,
                                       0,
                                       NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8,
                                       NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].nrBlockBytes_u16))
                {
                    // Starting the read job failed
                    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                }
                break;
            }

            case NVM_PRV_JOB_ID_WRITE:
            {
                // Start a MemIf_Write job
                if (E_OK != MemIf_Write(NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idxDevice_u8,
                                        idBlockMemIf_u16,
                                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8))
                {
                    // Starting the write job failed
                    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                }
                break;
            }

            case NVM_PRV_JOB_ID_INVALIDATE:
            case NVM_PRV_JOB_ID_ERASE:
            {
                // Start a MemIf_InvalidateBlock job
                if (E_OK != MemIf_InvalidateBlock(NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idxDevice_u8, idBlockMemIf_u16))
                {
                    // Starting the invalidate job failed
                    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                }
                break;
            }

            case NVM_PRV_JOB_ID_RESTORE:
            {
                // TRACE[NVM392] Restore job is done without any MemIf interaction
                // TRACE[NVM392] Leave the NV block untouched
                // Determine the source of the block defaults
                if (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRomBlock_pcv != NULL_PTR)
                {
                    // A ROM block is configured for this block
                    // TRACE[NVM267] Fill the block data buffer with ROM block data
                    uint8 *adrDest_pu8 = NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8;
                    /* MR12 RULE 11.5 VIOLATION: The actual type of the ROM block varies from block to block (not under control of NvM) */
                    const uint8 *adrSource_pcu8 = (const uint8 *) NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRomBlock_pcv;
                    uint16 nrRemainingBlockBytes_u16 = NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].nrBlockBytes_u16;

                    if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
                    {
                        // This DATASET block has its dataset-index pointing to a ROM block (otherwise it wouldn't have been queued by NvM_RestoreBlockDefaults or by NvM_ReadBlock)
                        // -> Move the source pointer to the start address of the indexed ROM block
                        adrSource_pcu8 += NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].nrBlockBytes_u16 *
                                          (NvM_Prv_idxDataSet_rAMwA_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] -
                                           NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].nrNvBlocks_u8);
                    }

                    // Perform the restore job by copying data from the ROM-block to the RAM-block
                    while (nrRemainingBlockBytes_u16 > 0)
                    {
                        *adrDest_pu8 = *adrSource_pcu8;
                        adrDest_pu8++;
                        adrSource_pcu8++;
                        nrRemainingBlockBytes_u16--;
                    }
                }

                // At this level,
                //  - the restore job from ROM finished successfully, or
                //  - a restore via the InitCallback is still to be performed
                NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_OK; // Setting the JobResult to MEMIF_JOB_OK is done to simplify implementation. MemIf is not required for a restore operation.
                                                                          // Infact, the restore is done in the NvM module (in case of a restore from ROM) or above it (in case of a restore via an InitBlockCallback).
                break;
            }

#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
            case NVM_PRV_JOB_ID_MAINTAIN:
            {
                // Start a MemIf_Rb_BlockMaintenance job
                if (E_OK != MemIf_Rb_BlockMaintenance(NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].idxDevice_u8,
                                                      idBlockMemIf_u16))
                {
                    // Starting the read job failed
                    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                }
                break;
            }
#endif

            default:
            {
                // This function may only be called with a known NvM_Prv_Main_st.idActiveJob_rMwM_en
                // (we should actually never get into this branch; it's just there for robustness)
                NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
#if (NVM_DEV_ERROR_DETECT == STD_ON)
                // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
                (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_MAIN_FUNCTION, NVM_E_PRV_JOB_ID);
#endif
                break;
            }
        }
    }

    // Determine the next activity based on job result and start admittance
    if (NvM_Prv_Main_st.stActiveJobResult_rMwM_en == MEMIF_JOB_PENDING)
    {
        // Check if we had start admittance
        if (canStartJob_b)
        {
            // MemIf job has been started
            // -> MemIf shall be polled for the job result
            NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_POLL_RESULT;
        }
#if (NVM_PRV_HAS_RAM_MIRROR == STD_ON)
        else
        {
            // TRACE[NVM579] Explicit sync write Callback was not successful -> Retry mirror operation
            // -> stay in job start
        }
#endif
    }
    else
    {
        // Start either finally not admitted (and no more retries possible) or start failed or "restore from ROM" job finished
        // -> skip polling and directly enter result evaluation
        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_RESULT_EVAL;
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
