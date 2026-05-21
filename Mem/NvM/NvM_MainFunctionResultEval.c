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
 * $Name______:NvM_MainFunctionResultEval$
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

void NvM_Prv_MainFunctionResultEval(void)
{
    // Evaluate the result of the job identified by idActiveJob_rMwM_en

    // Input main state variables:
    // - isMultiBlockActive_rAMwM_b
    // Output main state variables:
    // - Activity_rAMwM_en
    // - isConfigIdChanged_b
    // Input/Output main state variables:
    // - idActiveService_rAMwM_u8
    // - idActiveJob_rMwM_en
    // - idActiveBlock_rAMwM_u16
    // - adrActiveRamBlock_rMwM_pu8
    // - stActiveJobResult_rMwM_en
    // - idxActiveDataset_rMwM_u8

    // Local variables
    boolean canFinishJob_b = TRUE; // Initialize finishing admittance (might be revised below)
    boolean isExplicitSyncReadSuccessful_b = TRUE; // Setting this Variable to FALSE further down means that explicit sync read callback is called but fails

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // Save global shared Vars (i.e. variables which are written by the APIs as well) in local Vars.
    // These local Vars are used to update global Vars together at one location under Schm lock.
    //
    // - NvM_Prv_stRequestResult_rAwAM_au8: SB APIs cannot write this var concurrently as the block is still active. MB APIs can write this var concurrently.
    // - NvM_Rb_stBlockErrors_au8: SB APIs can write this var concurrently.
    // - NvM_Prv_stBlock_rAwAM_au8: SB APIs cannot write this var concurrently as the block is still active. MB APIs do not write this var.

    NvM_RequestResultType stRequestResultActiveBlock_u8 = NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
    uint8 stBlockErrorsActiveBlock_u8                   = NvM_Rb_stBlockErrors_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
    uint8 stBlockErrorsMulti_u8                         = NvM_Rb_stBlockErrors_au8[NVM_PRV_MULTI_BLOCK];

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    //*****************************************************************************************************************
    // Implicit recovery from ROM in case of a failed read job
    //*****************************************************************************************************************
    // Check whether a read job for an NvM block having a ROM block did not finish successfully
    // -> if so, turn the read job into a restore job and start it ("implicit recovery")
    // TODO Add TRACE: No implicit recovery for blocks of type DATASET
    // Note: Implicit recovery from init callback is performed further down
    if ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ) &&
        (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRomBlock_pcv) &&
        (NvM_Prv_Main_st.stActiveJobResult_rMwM_en != MEMIF_JOB_OK) &&
        (NvM_Prv_Main_st.stActiveJobResult_rMwM_en != MEMIF_BLOCK_INVALID) &&
        (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en != NVM_BLOCK_DATASET))
    {
        // TRACE[NVM389] Recover an unsuccessful read operation by performing a Restore operation for all NvM block types
        // TRACE[NVM390] Same as NVM389 but for redundant NvM blocks
        // TRACE[NVM171] Provide implicit recovery to restore data from ROM to RAM if read data is found inconsistent
        // TRACE[NVM388] Same as NVM171 in case of NvM_ReadAll
        // TRACE[NVM172] The NV block is not modified during implicit recovery
        // TRACE[NVM657] Load default data if the read request fails in the underlying layers by doing the same actions as a restore operation
        // TRACE[NVM679] Same as NVM657 applied to NvM_ReadAll
        canFinishJob_b = FALSE;
        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_RESTORE;
        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;
    }
    //*****************************************************************************************************************

    //*****************************************************************************************************************
    // Invalidation of all NV blocks of an NvM block of type DATASET during FirstInitAll / Removal of non-resistant blocks
    //*****************************************************************************************************************
    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2850] Invalidate all the NV blocks of an NvM block of type DATASET which is selected for FirstInitAll
    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2852] Remove all the NV blocks of a non-resistant NvM block of type DATASET during the removal phase
    if (canFinishJob_b &&
        ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_FIRST_INIT_ALL) || (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT)) &&
        (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en) &&
        // (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_INVALIDATE) && // This test condition is currently not needed: if the service is FirstInitAll or removal-of-non-resistant-blocks and the block is of type DATASET, then the active job is necessarily an invalidate job.
        (NvM_Prv_Main_st.stActiveJobResult_rMwM_en == MEMIF_JOB_OK) && // The invalidation of the current NV block was successfully done by MemIf
        (NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 < (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].nrNvBlocks_u8 - 1))) // There are still NV blocks to invalidate for the current block of type DATASET
    {
        // The next NV block of this block of type DATASET needs to be invalidated during FirstInitAll or removal phase
        canFinishJob_b = FALSE;
        NvM_Prv_Main_st.idxActiveDataset_rMwM_u8++;
        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;
    }
    //*****************************************************************************************************************

    //*****************************************************************************************************************
    // Explicit sync copy from mirror to RAM block in the case of a Read or a Restore job
    //*****************************************************************************************************************
    // If explicit synchronization is enabled for this block, the currently active RAM block is the RAM mirror,
    // and a read or restore operation succeeded, then trigger the read callback first.
    // Note: Calling NvM_ReadBlock/RestoreBlockDefaults with RAM address parameter != NULL_PTR does not trigger the explicit read callback.
    //       A usual Read/Restore operation is performed in this case even if the block is configured to use explicit sync.
#if (NVM_PRV_HAS_RAM_MIRROR == STD_ON)
    if (canFinishJob_b &&
        ((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_USE_SYNC_MECHANISM) != 0u) &&
        (NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 == NvM_Prv_RamMirror_au8) && (NvM_Prv_Main_st.stActiveJobResult_rMwM_en == MEMIF_JOB_OK))
    {
        if ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ) ||
            ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_RESTORE) && (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRomBlock_pcv)))
        {
            // TRACE[NVM514] The NvM mirror is used only by the blocks configured to use explicit synchronization
            // TRACE[NVM516] Call NvMReadRamBlockFromNvM to copy the data from the NvM mirror to the RAM block
            if ((*NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].ReadRamBlockFromNvm_pfct)(NvM_Prv_RamMirror_au8) == E_OK)
            {
                NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 = 0; // Reset counter for the next explicit sync operation
            }
            else
            {
                // Explicit synchronization failed
                NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8++; // Increment mirror operations counter
                // TRACE[NVM517] The maximal number of mirror operation retries is NVM_REPEAT_MIRROR_OPERATIONS
                if (NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 > NVM_REPEAT_MIRROR_OPERATIONS)
                {
                    NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_FAILED;
                    NvM_Prv_Main_st.cntrMirrorOperations_rMwM_u8 = 0; // Reset counter for the next explicit sync operation
                    isExplicitSyncReadSuccessful_b = FALSE;
                }
                else
                {
                    canFinishJob_b = FALSE;
                    // TRACE[NVM517] Explicit sync read Callback was not successful -> Retry mirror operation
                    // -> stay in result eval
                }
            }
        }
    }
#endif
    //*****************************************************************************************************************

    //*****************************************************************************************************************
    // Start a write job after a restore job in case of FirstInitAll
    //*****************************************************************************************************************
    if (canFinishJob_b)
    {
        if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_FIRST_INIT_ALL) && (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_RESTORE))
        {
            // Note: If explicit sync read failed, no initialization is performed
            if (NvM_Prv_Main_st.stActiveJobResult_rMwM_en == MEMIF_JOB_OK) // MEMIF_JOB_OK i.e. (Copy from ROM to RAM successful) or (the block has no ROM and the init callback is to be called)
            {
                if (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].InitBlockCallback_pfct != NULL_PTR)
                {
                    (*NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].InitBlockCallback_pfct)();
                }

                // Trigger a write job after the restore job when processing a block during FirstInitAll
                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2834] If this restore job was part of a first initialization, trigger a write job
                canFinishJob_b = FALSE;
                NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
                NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;
            }

            // Note: In Case where the explicit sync read callback did not succeed and the block has no init callback, no initialization is possible
        }
    }
    //*****************************************************************************************************************

    //*****************************************************************************************************************
    // Explicit restore or implicit recovery from init callback
    //*****************************************************************************************************************
    if (canFinishJob_b)
    {
        // Note: If explicit sync read failed, no restore from init callback is performed
        if ((isExplicitSyncReadSuccessful_b != FALSE) && (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].InitBlockCallback_pfct != NULL_PTR))
        {
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2757] Invoke the InitBlockCallback in case
            //      - an explicit restore with RestoreBlockDefaults was requested or
            //      - an implicit recovery from ROM has just been performed.
            if ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_RESTORE) ||
                ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ) &&
                 (NvM_Prv_Main_st.stActiveJobResult_rMwM_en != MEMIF_JOB_OK) &&
                 (NvM_Prv_Main_st.stActiveJobResult_rMwM_en != MEMIF_BLOCK_INVALID) &&
                 (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en != NVM_BLOCK_DATASET)))
            {
                // Note: We get here if
                //  - an explicit restore/implicit recovery from ROM has just been performed but the block has an init callback which is still to be called
                //  - the block has no ROM block and is configured with explicit sync [In this case, the explicit read callback is not called and a restore from the init callback is performed.]
                //  - the block has no ROM block and the reading of the block from the medium failed
                //
                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2896] An implicit recovey fom the init callback is performed if the block has no ROM block

                (*NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].InitBlockCallback_pfct)();

                // Set the active job to NVM_PRV_JOB_ID_RESTORE and the the job result to MEMIF_JOB_OK
                // This is needed below to set the request result to NVM_REQ_RESTORED_FROM_ROM and the RAM block state to VALID/CHANGED
                NvM_Prv_Main_st.stActiveJobResult_rMwM_en = MEMIF_JOB_OK; // Note: If explicit sync read callback was  not successfull, stActiveJobResult_rMwM_en was set to MEMIF_JOB_FAILED
                NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_RESTORE;
            }
        }
    }
    //*****************************************************************************************************************

    if (canFinishJob_b)
    {
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2863] The request result is not evaluated nor set in case of a maintenance job
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2871] The single block callback of a redundant block is not invoked when its maintenance job finishes.
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2872] The observer callback of a redundant block is not invoked when its maintenance job finishes.
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2874] The multiblock callback provides the WriteAll operation result, not the maintenance operation result.
        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2876] The BswM notification provides the WriteAll operation result, not the maintenance operation result.
        //                                               -> Do not update NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 when the maintenane operation is being executed.
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
        if (NvM_Prv_Main_st.idActiveJob_rMwM_en != NVM_PRV_JOB_ID_MAINTAIN)
#endif
        {
            MemIf_JobResultType JobResult_en = NvM_Prv_Main_st.stActiveJobResult_rMwM_en;
            uint8 stBlock_u8 = NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
#if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
            boolean initBlocksAtLayoutChange_b = FALSE;
#endif

            // TRACE[NVM175] Indicate the request result to the user
            // Also do production error reporting here because the conditions are very similar to error status maintenance
            // TRACE[NVM305] Error reporting to production error also applies to the block holding the config ID
            // TRACE[NVM302] Error reporting to production error always applies in this case regardless of CRC configuration
            // TRACE[NVM396] Result handling is identically for multiblock and single block operations
            // Note: This is achieved by only taking the active job ID as the basis for all decisions related
            //       to single blocks, not the active service ID
#if (NVM_DEV_ERROR_DETECT == STD_ON)
            // We rely heavily on the fact that we know really all possible job results
            // -> check this assumption if development error detection is enabled
            if ((JobResult_en != MEMIF_JOB_OK) &&
                (JobResult_en != MEMIF_JOB_FAILED) &&
                (JobResult_en != MEMIF_JOB_CANCELED) &&
                (JobResult_en != MEMIF_BLOCK_INVALID) &&
                (JobResult_en != MEMIF_BLOCK_INCONSISTENT))
            {
                stRequestResultActiveBlock_u8 = NVM_REQ_NOT_OK;
                // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
                (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_MAIN_FUNCTION, NVM_E_MEMIF_JOB_RESULT);
            }
            else
#endif
            {
                if (JobResult_en == MEMIF_JOB_OK)
                {
#if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT) &&
                        (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 >= NVM_RB_FIRST_USER_BLOCK) &&
                        (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_INVALIDATE))
                    {
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2789] Set request result to the same value
                        // as if a successful read would have been performed
                        stRequestResultActiveBlock_u8 = NVM_REQ_NV_INVALIDATED;
                    }
                    else
#endif
                    {
                        // TRACE[NVM270] Set request result to NVM_REQ_OK
                        // TRACE[NVM290] Same as NVM270, applied to NvM_ReadAll
                        // TRACE[NVM206] Same as NVM270, applied to NvM_ReadBlock
                        // TRACE[NVM670] The request result of config ID block is set to REQ_OK by ReadAll in case of config ID match
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2836] NVM_REQ_OK is one of the two possible request results of first init
                        stRequestResultActiveBlock_u8 = NVM_REQ_OK;

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                        if (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK)
                        {
                            if (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ)
                            {
                                // Config ID block successfully read
                                // TRACE[NVM246] Check whether the stored config ID differs from the current layout's config ID
                                // TRACE[NVM073] Comparing stored config ID and compiled config ID is the first step in ReadAll
                                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2886] Same as NVM073 applied to "init at layout change" feature
                                if (NvM_Prv_idConfigStored_rMwM_u16 == NVM_COMPILED_CONFIG_ID)
                                {
                                    // Indicate that the config ID did not change
# if (NVM_DYNAMIC_CONFIGURATION)
                                    NvM_Prv_isConfigIdChanged_rMwM_b = FALSE;
# endif
                                    // Indicate that the blocks do not need to be initialized
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                    initBlocksAtLayoutChange_b = FALSE;
# endif
                                    // Indicate that the Config ID block is not to be written
                                    NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_DO_NOT_WRITE_CONFIG_ID;

                                    // TRACE[NVM313] Don't write the config ID back to the NV block in case of an ID match
                                }
                                else
                                {
                                    // Indicate that the config ID changed
# if (NVM_DYNAMIC_CONFIGURATION)
                                    NvM_Prv_isConfigIdChanged_rMwM_b = TRUE;
# endif

                                    // TRACE[NVM307] ReadAll sets the request result of config ID block to REQ_NOT_OK in case of config ID mismatch
                                    if (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL)
                                    {
                                        // TRACE[NVM307] ReadAll sets the request result of config ID block to REQ_NOT_OK in case of config ID mismatch
                                        stRequestResultActiveBlock_u8 = NVM_REQ_NOT_OK;

                                        // Indicate that the blocks need to be initialized
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                        initBlocksAtLayoutChange_b = TRUE;
# endif

# if (NVM_DYNAMIC_CONFIGURATION && (!NVM_RB_REMOVE_NON_RESISTANT_BLOCKS))
                                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2901] Signal the writing of the Config ID block in WriteAll when dynamic conf is active and extended dynamic conf is inactive
                                        NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_IN_WRITE_ALL;
# else
                                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2890] Signal the writing of the Config ID block in the init phase when dynamic conf is inactive or extended dynamic conf is active
                                        NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_AFTER_READ_ALL;
# endif
                                    }

                                    // TRACE[NVM547] Update the RAM block to the current layout's config ID so that a subsequent write stores it on the memory media
                                    NvM_Prv_idConfigStored_rMwM_u16 = NVM_COMPILED_CONFIG_ID;

                                    // TRACE[NVM312] Don't invalidate the config ID in the NV block unless the user explicitly requests it
                                }
                            }
                            else if (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_WRITE)
                            {
                                // Config ID block successfully written
                                // -> Indicate that the config ID stored on the media is identical to the current ID
# if (NVM_DYNAMIC_CONFIGURATION)
                                NvM_Prv_isConfigIdChanged_rMwM_b = FALSE;
# endif
                                // Reset initialization variables after writing the Config ID block
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                initBlocksAtLayoutChange_b = FALSE;
# endif
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_DO_NOT_WRITE_CONFIG_ID;
                            }
                            else
                            {
                                // No actions for other jobs
                            }
                        }
#endif

                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2878] Set the request result to NVM_REQ_RESTORED_FROM_ROM if an implicit recovery occured during the execution of a Read operation.
                        // Note: In contrast to an implicit restore (which can occur in case of read operations), explicit restore shall set the request result to NVM_REQ_OK when the restore operation is successful.
                        if ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_RESTORE) &&
                            ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_BLOCK) ||
                             (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL)))
                        {
                            stRequestResultActiveBlock_u8 = NVM_REQ_RESTORED_FROM_ROM;
                        }
                    }
                }
                else
                {
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2836] In case of first init, only NVM_REQ_OK/NVM_REQ_NOT_OK is allowed
                    if (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ)
                    {
                        if (JobResult_en == MEMIF_BLOCK_INVALID)
                        {
                            // TRACE[NVM342] Set request result to NVM_REQ_NV_INVALIDATED (applies to NvM_ReadAll)
                            // TRACE[NVM341] Same as NVM342, applied to NvM_ReadBlock
                            // TRACE[NVM651] The job of NvM_ReadBlock does not load the RAM block of an NvM block of type DATASET with data from the media if the selected NV block is found invalidated.
                            // TRACE[NVM672] The Config ID request result is set to REQ_NV_INVALIDATED by ReadAll if this block is found invalidated on the medium
                            stRequestResultActiveBlock_u8 = NVM_REQ_NV_INVALIDATED;

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                            if ((NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL))
                            {
                                // Config ID block has been invalidated
                                // TRACE[NVM673] Behave as if the config ID matched and update the RAM block to the current layout's config ID
# if (NVM_DYNAMIC_CONFIGURATION)
                                NvM_Prv_isConfigIdChanged_rMwM_b = FALSE;
# endif
                                // Indicate that the blocks need to be initialized
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                initBlocksAtLayoutChange_b = TRUE;
# endif
                                // Indicate that the Config ID block is not to be written when found invalidated
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_DO_NOT_WRITE_CONFIG_ID;
                                // Assign the compiled ID to the RAM block of block #1
                                NvM_Prv_idConfigStored_rMwM_u16 = NVM_COMPILED_CONFIG_ID;

                                // TRACE[NVM306] ReadAll does not report a production error if the configuration Id block was invalidated
                            }
#endif

                            // TRACE[NVM676] Don't report a production error if MemIf reports MEMIF_BLOCK_INVALID (applies to NvM_ReadAll)
                            // TRACE[NVM652] Same as NVM676, applied to NvM_ReadBlock
                        }
                        else if (JobResult_en == MEMIF_BLOCK_INCONSISTENT)
                        {
                            // TRACE[NVM360] Set request result to NVM_REQ_INTEGRITY_FAILED (applies to NvM_ReadAll)
                            // TRACE[NVM358] Same as NVM360, applied to NvM_ReadBlock
                            // TRACE[NVM651] The job of NvM_ReadBlock does not load the RAM block of an NvM block of type DATASET with inconsistent data from the selected NV block.
                            stRequestResultActiveBlock_u8 = NVM_REQ_INTEGRITY_FAILED;

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                            if ((NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL))
                            {
                                // Config ID block is empty or corrupted
                                // TRACE[NVM672] ReadAll sets the Config ID request result to REQ_NV_INVALIDATED if this block is empty or corrupted
                                stRequestResultActiveBlock_u8 = NVM_REQ_NV_INVALIDATED;

                                // TRACE[NVM673] Behave as if the config ID matched and update the RAM block to the current layout's config ID
# if (NVM_DYNAMIC_CONFIGURATION)
                                NvM_Prv_isConfigIdChanged_rMwM_b = FALSE;
# endif
                                // Indicate that the blocks need to be initialized
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                initBlocksAtLayoutChange_b = TRUE;
# endif

# if (NVM_DYNAMIC_CONFIGURATION && (!NVM_RB_REMOVE_NON_RESISTANT_BLOCKS))
                                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2901] Signal the writing of the Config ID block in WriteAll when dynamic conf is active and extended dynamic conf is inactive
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_IN_WRITE_ALL;
# else
                                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2890] Signal the writing of the Config ID block in the init phase when dynamic conf is inactive or extended dynamic conf is active
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_AFTER_READ_ALL;
# endif

                                // Assign the compiled ID to the RAM block of block #1
                                NvM_Prv_idConfigStored_rMwM_u16 = NVM_COMPILED_CONFIG_ID;

                                // TRACE[NVM306] ReadAll does not report a production error if the configuration Id block is empty
                            }
#endif

                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2820] Set the block error flag indicating an integrity-failed error
                            stBlockErrorsActiveBlock_u8 |= NVM_E_INTEGRITY_FAILED;
                            // Set integrity-failed error flag
                            stBlockErrorsMulti_u8 |= NVM_E_INTEGRITY_FAILED;
                        }
                        else if (JobResult_en == MEMIF_JOB_FAILED)
                        {
                            // TRACE[NVM361] Set request result to NVM_REQ_NOT_OK (applies to NvM_ReadAll)
                            // TRACE[NVM359] Same as NVM361, applied to NvM_ReadBlock
                            stRequestResultActiveBlock_u8 = NVM_REQ_NOT_OK;

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                            if ((NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL))
                            {
                                // Config ID block could not be read due to an error detected by one of the lower SW layers
                                // TRACE[NVM671] ReadAll sets the Config ID request result to REQ_INTEGRITY_FAILED if an error occured in the lower layers when reading this block
                                stRequestResultActiveBlock_u8 = NVM_REQ_INTEGRITY_FAILED;

                                // TRACE[NVM671] Behave as if the config ID has changed
                                // TRACE[NVM547] Update the RAM block to the current layout's config ID so that a subsequent write stores it on the memory media
# if (NVM_DYNAMIC_CONFIGURATION)
                                NvM_Prv_isConfigIdChanged_rMwM_b = TRUE;
# endif
                                // Indicate that the blocks need to be initialized
# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                                initBlocksAtLayoutChange_b = TRUE;
# endif

# if (NVM_DYNAMIC_CONFIGURATION && (!NVM_RB_REMOVE_NON_RESISTANT_BLOCKS))
                                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2901] Signal the writing of the Config ID block in WriteAll when dynamic conf is active and extended dynamic conf is inactive
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_IN_WRITE_ALL;
# else
                                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2890] Signal the writing of the Config ID block in the init phase when dynamic conf is inactive or extended dynamic conf is active
                                NvM_Prv_ConfigIdBlockWriteTime_en = NVM_PRV_WRITE_CONFIG_ID_BLOCK_AFTER_READ_ALL;
# endif

                                // Assign the compiled ID to the RAM block of block #1
                                NvM_Prv_idConfigStored_rMwM_u16 = NVM_COMPILED_CONFIG_ID;
                            }
#endif

                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2816] Set the block status flag indicating a request-failed error
                            stBlockErrorsActiveBlock_u8 |= NVM_E_REQ_FAILED;
                            // Set integrity-failed error flag
                            stBlockErrorsMulti_u8 |= NVM_E_REQ_FAILED;
                        }
                        else // MEMIF_JOB_CANCELED
                        {
                            // Set request result to NVM_REQ_NOT_OK
                            stRequestResultActiveBlock_u8 = NVM_REQ_NOT_OK;
#if (NVM_DYNAMIC_CONFIGURATION)
                            if (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK)
                            {
                                // Config ID block reading has been cancelled
                                // -> don't touch anything related to config IDs
                            }
#endif
                        }
                    }
                    else
                    {
                        // TRACE[NVM271] Set request result to NVM_REQ_NOT_OK (applies to NvM_EraseNvBlock)
                        // TRACE[NVM275] Same as NVM271, applied to NvM_InvalidateNvBlock
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2836] NVM_REQ_NOT_OK is one of the two possible request results of first init
                        // We apply these rules also to write and restore operations
                        stRequestResultActiveBlock_u8 = NVM_REQ_NOT_OK;

                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2816] Set the block status flag indicating a request-failed error
                        stBlockErrorsActiveBlock_u8 |= NVM_E_REQ_FAILED;
                        // Set integrity-failed error flag
                        stBlockErrorsMulti_u8 |= NVM_E_REQ_FAILED;
                    }

                    // TRACE[NVM395] Maintain overall result of the multiblock operation
                    if (NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b && ((JobResult_en == MEMIF_BLOCK_INCONSISTENT) || (JobResult_en == MEMIF_JOB_FAILED)))
                    {
                        // TRACE[NVM301] Set final multiblock result to NVM_REQ_NOT_OK (applies to NvM_ReadAll)
                        // TRACE[NVM318] Same as NVM301, applied to NvM_WriteAll
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2836] NVM_REQ_NOT_OK is one of the two possible request results of first init
                        NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_NOT_OK;
                    }
                }
            }

            // TRACE[NVM128] Maintain RAM block status (only if permanent RAM block is used)
            // Also do write once handling here because the conditions are very similar to RAM block status maintenance
            if (JobResult_en == MEMIF_JOB_OK)
            {
                if ((NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_READ) || (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_WRITE))
                {
                    // TRACE[NVM251] Set the RAM block state to VALID/UNCHANGED if reading succeeded (applies to NvM_ReadAll)
                    // TRACE[NVM472] Set the RAM block state to VALID/UNCHANGED if writing succeeded
                    // TRACE[NVM200] Same as NVM472, applied to NvM_ReadBlock
                    // TRACE[NVM416] NvM_EraseNvBlock leaves the contents of the RAM block untouched
                    // TRACE[NVM422] NvM_InvalidateNvBlock leaves the contents of the RAM block untouched
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2837] Set the RAM block state to VALID/UNCHANGED in case of first init if write job was involved
                    // Note: In case of explicit synchronization NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 points to the NvM mirror
                    if (NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRamBlock_pv)
                    {
                        stBlock_u8 &= (uint8) ~NVM_BLOCK_STATE_RAM_CHANGED;
                        stBlock_u8 |= NVM_BLOCK_STATE_RAM_VALID;
                    }
                    // TRACE[NVM680] Invalid RAM blocks remain invalid if no ROM replacement values exist (applies to NvM_ReadAll)
                    // TRACE[NVM658] Same as NVM680, applied to NvM_ReadBlock

                    // TRACE[NVM314] Enable write protection if the block is configured as write once (applies to NvM_ReadAll)
                    // TRACE[NVM316] Same as NVM314, applied to NvM_ReadBlock
                    // TRACE[NVM329] Same as NVM314, applied to NvM_WriteAll
                    // TRACE[NVM328] Same as NVM314, applied to NvM_WriteBlock
                    if ((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_WRITE_ONCE) != 0u)
                    {
                        stBlock_u8 |= NVM_BLOCK_STATE_WRITE_PROT;
                    }
                }
                else if (NvM_Prv_Main_st.idActiveJob_rMwM_en == NVM_PRV_JOB_ID_RESTORE)
                {
                    // TRACE[NVM228] Set the RAM block state to VALID/CHANGED if the block data is the permanent RAM block of this block
                    // TRACE[NVM366] Same as NVM228 applied in case of implicit recovery of data from ROM when read operation fails
                    // TRACE[NVM367] Same as NVM366 applied in case of NvM_ReadAll
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2837] In case of first init, we don't get here after the restore part (which is OK)
                    if (NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].adrRamBlock_pv)
                    {
                        stBlock_u8 |= NVM_BLOCK_STATE_RAM_VALID_CHANGED;
                    }
                }
                else
                {
                    // Setting the RAM block state does not apply for other jobs
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2838] This is particularly true for first init not involving write or restore
                }
            }

            //**********************************************************************************************************
            // Signal the writing of config ID block in WriteAll
            //**********************************************************************************************************
#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
# if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
            // Enhanced dynamic configuration: config ID is written during removal phase (after removing all non-resistant blocks)
# else
            // Standard AUTOSAR dynamic configuration: check if a config ID change has been detected during ReadAll
            if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL) &&
                (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK) &&
                (NvM_Prv_ConfigIdBlockWriteTime_en == NVM_PRV_WRITE_CONFIG_ID_BLOCK_IN_WRITE_ALL))
            {
                // TRACE[NVM310] Mark the Config-ID block as VALID_CHANGED to enable its writing during WriteAll
                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2901] Signal the writing of the Config ID block in WriteAll when dynamic conf is active and extended dynamic conf is inactive
                stBlock_u8 |= NVM_BLOCK_STATE_RAM_VALID_CHANGED;
            }
# endif
#endif
            //**********************************************************************************************************

            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            // Set global Vars to update results/states for the user

            NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = stBlock_u8; // A SB APIs cannot write this var concurrently as the block is still active. MB APIs do not write this var -> This var does not have be protected by Schm here.

            SchM_Enter_NvM_Main();

            NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = stRequestResultActiveBlock_u8;
            NvM_Rb_stBlockErrors_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16]          = stBlockErrorsActiveBlock_u8;
            NvM_Rb_stBlockErrors_au8[NVM_PRV_MULTI_BLOCK]                              = stBlockErrorsMulti_u8;

            SchM_Exit_NvM_Main();

            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2842] Invoke the observer callback if this callback routine is configured
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2844] Invoke the observer callback before the single block callback
            if (NvM_Prv_Common_cst.ObserverCallback_pfct != NULL_PTR)
            {
                (*NvM_Prv_Common_cst.ObserverCallback_pfct)
                        (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16, NvM_Prv_Main_st.idActiveService_rAMwM_u8, stRequestResultActiveBlock_u8);
            }

            // TRACE[NVM347] Invoke single block callback if callback routine is configured
            // TRACE[NVM281] Processing of this block finished -> invoke callback function (applies to NvM_ReadAll)
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2839] Same as NVM281, but applied to first init
            // TRACE[NVM740] The callback is invoked upon termination of the block operation
            // TRACE[NVM742] The caller is only actively notified if a callback has been configured
            if (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].SingleBlockCallback_pfct != NULL_PTR)
            {
                // TRACE[NVM741] Supply the ID of the just finished block operation to the callback owner
                (*NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].SingleBlockCallback_pfct)
                        (NvM_Prv_Main_st.idActiveService_rAMwM_u8, stRequestResultActiveBlock_u8);
            }

            //**********************************************************************************************************
            // Signal the initialization of blocks at layout change - Signalling to block #0 indicates that an init phase is to be carried out
            //**********************************************************************************************************
            // Note: Unlike the removal, signalling the initialization of the block is done in ResultEval because this needs to be done while the block is still active and after failing to read it from the medium.
#if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
            if (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL)
            {
                if (initBlocksAtLayoutChange_b)
                {
                    // Multiblock initialization after ReadAll
                    if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE) == 0u)
                    {
                        // This is the first block which has to be initialized after ReadAll
                        // -> Put a request for multiblock initialization to the (single-entry) multiblock queue
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] |= (uint16) NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE; // NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] cannot be concurrently written by a multiblock API as NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is set.
                    }
                }

                if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE) != 0u)
                {
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2890] Signal the writing of the Config ID block in the init phase when dynamic conf is inactive or extended dynamic conf is active
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2887] After its implicit recovery, signal the writing after ReadAll of the active block
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2888] Initialize the active block if a layout change is detected or the reading of the config ID block failed.
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2892] Initialize the active block even if it is write protected
                    if (((NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == NVM_PRV_CONFIG_ID_BLOCK) && (NvM_Prv_ConfigIdBlockWriteTime_en == NVM_PRV_WRITE_CONFIG_ID_BLOCK_AFTER_READ_ALL)) ||
                        ((stRequestResultActiveBlock_u8 == NVM_REQ_RESTORED_FROM_ROM) && ((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_SELECT_FOR_INIT_AT_LAYOUT_CHANGE) != 0u)))
                    {
                        SchM_Enter_NvM_Main();
                        // Avoid that NvM_Prv_stRequestResult_rAwAM_au8 and NvM_Prv_stRequests_rAMwAM_au16 for the config ID block are written concurrently by a SB API.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;
                        SchM_Exit_NvM_Main();

                        // Here,
                        //  - NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 is set -> A SB request cannot be queued for this block
                        //  - NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is set -> A MB request cannot be queued for this block
                        // => NvM_Prv_stRequests_rAMwAM_au16 does not need to be protected by Schm
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] |= (uint16) NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE;
                    }
                }
            }
#endif
            //**********************************************************************************************************

            // Internally signal that this block has finished the operation, go back to arbitration
            if (!NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b)
            {
                // Single block operation finished
                // -> internally signal that the service has been finished
                NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_INIT;
            }
        }

        // Reset states
        NvM_Prv_Main_st.idActiveJob_rMwM_en        = NVM_PRV_JOB_ID_IDLE;
        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16    = 0;
        NvM_Prv_Main_st.idxActiveDataset_rMwM_u8   = 0;
        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;
        NvM_Prv_Main_st.stActiveJobResult_rMwM_en  = MEMIF_JOB_OK;
        NvM_Prv_Main_st.Activity_rAMwM_en          = NVM_PRV_ACTIVITY_ARBITRATE;
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
