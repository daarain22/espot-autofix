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
 * $Name______:NvM_MainFunctionArbitrate$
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

#if (NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
# include "BswM_NvM.h"
// TRACE[NVM089] Check version compatibility of included header files
# if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != NVM_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != NVM_AR_RELEASE_MINOR_VERSION))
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

void NvM_Prv_MainFunctionArbitrate(void)
{
    // Perform request arbitration

    // Input main state variables:
	// - isWriteAllCanceled_rMwAM_b
    // Output main state variables:
    // - idActiveService_rAMwM_u8
    // - idActiveJob_rMwM_en
    // - idActiveBlock_rAMwM_u16
    // - adrActiveRamBlock_rMwM_pu8
    // - Activity_rAMwM_en
    // - idxActiveDataset_rMwM_u8
    // Input/Output main state variables:
    // - isMultiBlockActive_rAMwM_b
    // - idActiveBlockMulti_rMwM_u16
    // - stFinalMultiBlockResult_rMwM_u8

    // Local variables
#if (NVM_JOB_PRIORITIZATION)
    uint8 idCurrentService_u8; // Variable used only for immediate write jobs
    NvM_Prv_QueueOpResult_ten  stImmUnqueueResult; // Variable used to save the unqueuing result
#endif

    //*****************************************************************************************************************
    // Immediate requests handling
    //*****************************************************************************************************************
    // TRACE[NVM032] NvM supports priority based job processing
    // TRACE[NVM564] NvMJobPrioritization enables/disables immediate job processing
#if (NVM_JOB_PRIORITIZATION)
    // Save the service Id before unqueuing the immediate request
    idCurrentService_u8 = NvM_Prv_Main_st.idActiveService_rAMwM_u8;

    // TRACE[NVM259] NvM_MainFunction supervises the immediate priority queue and unqueues immediate requests first.
    SchM_Enter_NvM_Main();
    stImmUnqueueResult = NvM_Prv_UnqueueBlockRequest(NVM_PRV_IMMEDIATE_QUEUE);
    SchM_Exit_NvM_Main();

    if (NVM_PRV_QUEUE_EMPTY != stImmUnqueueResult)
    {
        // NvM_Prv_UnqueueBlockRequest sets NvM_Prv_Main_st.idActiveService_rAMwM_u8 when the immediate queue is not empty
        if (NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b && (!NvM_Prv_Main_st.isMultiBlockServiceSuspended_rMwM_b))
        {
            // Signal that a multiblock operation is to be suspended
            NvM_Prv_Main_st.isMultiBlockServiceSuspended_rMwM_b = TRUE;

            // If a multiblock operation is running save the service Id before starting the immediate job
            NvM_Prv_Main_st.idSuspendedService_rMwM_u8 = idCurrentService_u8;
        }

        // Start the requested immediate single block operation
        if (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_WRITE_BLOCK)
        {
            // Signal that the write request has been unqueued
            NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_WRITE); // At this level, the block has already become active -> NvM_Prv_stRequests_rAMwAM_au16[blockId] cannot be written by the APIs -> it dos not need to be protected by the Schm lock.
            // Set the data index (needed in case of DATASET blocks)
            if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
            {
                NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = NvM_Prv_idxDataSet_rAMwA_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
            }

            // Set the job to be started
            NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
            // Start the requested immediate single block write
            NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;
        }
        else
        {
            // Unknown/invalid immediate single block service ID
            // (we should actually never get here; it's just there for robustness)
            // -> clear current request, stay in arbitration
            NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_INIT;
            NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = 0;
            NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = 0;
            NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;
# if (NVM_DEV_ERROR_DETECT == STD_ON)
            // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
            (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_MAIN_FUNCTION, NVM_E_SINGLE_BLOCK_SERVICE_ID);
# endif
        }
    }
    else
#endif
        //*************************************************************************************************************
    {
        // TRACE[NVM381] Don't let single block operations interrupt NvM_ReadAll operations
        // TRACE[NVM567] Same as NVM381, applied to NvM_WriteAll
        // NOTE: If a single block request is queued for a redundant block after it was signalled to be maintained and the maintenance operation has not been started yet,
        //       then the single block request is processed before starting the maintenance operation.
        if (!NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b)
        {
            // No multi block operation currently running

            NvM_Prv_QueueOpResult_ten  stStdUnqueueResult; // Variable used to save the unqueuing result

            // TRACE[NVM162] Fetch the next request from the single block request queue
            SchM_Enter_NvM_Main();
            stStdUnqueueResult = NvM_Prv_UnqueueBlockRequest(NVM_PRV_STANDARD_QUEUE);
            SchM_Exit_NvM_Main();

            if (NVM_PRV_QUEUE_EMPTY != stStdUnqueueResult)
            {
                // Determine the job ID corresponding to the requested service and acknowledge the corresponding request
                switch (NvM_Prv_Main_st.idActiveService_rAMwM_u8)
                {
                    case NVM_SERVICE_ID_READ_BLOCK:
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_READ); // At this level, the block has already become active -> NvM_Prv_stRequests_rAMwAM_au16[blockId] cannot be written by the APIs -> it dos not need to be protected by the Schm lock.
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_READ;
                        break;
                    case NVM_SERVICE_ID_WRITE_BLOCK:
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_WRITE);
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
                        break;
                    case NVM_SERVICE_ID_INVALIDATE_NV_BLOCK:
                        // TRACE[NVM665] Write protection has already been checked in NvM_InvalidateNvBlock, it's not repeated here
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_INVALIDATE);
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_INVALIDATE;
                        break;
                    case NVM_SERVICE_ID_ERASE_NV_BLOCK:
                        // TRACE[NVM662] Write protection has already been checked in NvM_EraseNvBlock, it's not repeated here
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_ERASE);
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_ERASE;
                        break;
                    case NVM_SERVICE_ID_RESTORE_BLOCK_DEFAULTS:
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_RESTORE);
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_RESTORE;
                        break;
                    default:
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_IDLE;
                        break;
                }

                // Determine the next activity based on the job ID
                if (NvM_Prv_Main_st.idActiveJob_rMwM_en != NVM_PRV_JOB_ID_IDLE)
                {
                    // Service ID is valid for single block operations
                    // -> Set the data index (needed in case of DATASET blocks)
                    if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
                    {
                        NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = NvM_Prv_idxDataSet_rAMwA_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
                    }

                    // -> Start the requested single block operation
                    NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;
                }
                else
                {
                    // Unknown/invalid single block service ID
                    // (we should actually never get here; it's just there for robustness)
                    // -> clear current request, stay in arbitration
                    NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_INIT;
                    NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = 0;
                    NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = 0;
                    NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;
#if (NVM_DEV_ERROR_DETECT == STD_ON)
                    // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
                    (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_MAIN_FUNCTION, NVM_E_SINGLE_BLOCK_SERVICE_ID);
#endif
                }
            }
            else
            {
                // No single block requests pending
                // TRACE[NVM243] Now (and only now) check whether a multiblock read operation has been queued
                // TRACE[NVM254] Same as NVM243, but for NvM_WriteAll instead of NvM_ReadAll
                // TRACE[NVM380] The "queue" for multi block requests has only one entry
                // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Requests for the removal of non-resistant blocks are not
                //   started here. Instead, they are directly appended to the ReadAll service execution (isMultiBlockActive_rAMwM_b
                //   is always TRUE during this service change to lock out any intermediate single block processing)
				// Note:
				//   - NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] and NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b are checked in MB APIS before queuing a MB request.
				//   - NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] is written in multiblock APIs and here.
				// -> Acknowledging the mutiblock request and setting NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b together are done under lock so that no multiblock operation is queued after the acknowledgment and before setting NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b.
                SchM_Enter_NvM_Main();
                if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_READ_ALL) != 0u)
                {
                    // Multiblock read request pending
                    // Acknowledge the request after setting NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b to TRUE, so that no multiblock operation is queued after the acknowledgment.
                    // -> With this change, using the lock in this part to avoid the queuing of a multiblock request and to protect NvM_Prv_stRequests_rAMwAM_au16 against parallel modification from the APIs is probably not needed anymore.
                    NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b = TRUE;
                    NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_READ_ALL);
                    NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_READ_ALL;
                    NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = (NvM_BlockIdType) NVM_PRV_FIRST_USED_BLOCK - 1u; // Exception to NVM244: Start with block 1 (more efficient impl.)
                    // TRACE[NVM395] Maintain overall result of the multiblock operation
                    NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_OK;
                }
                else if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_WRITE_ALL) != 0u)
                {
                    // Multiblock write request pending
                    // Acknowledge the request after setting NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b to TRUE so that no multiblock operation is queued after the acknowledgment.
					// Acknowledge the request after setting NvM_Prv_Main_st.idActiveService_rAMwM_u8, otherwise CancelWriteAll does not take effect if called at the moment when WriteAll is akcnowledged and the service is still not activated.
					// -> With this change, using the lock in this part to avoid the queuing of a multiblock request and to protect NvM_Prv_stRequests_rAMwAM_au16 against parallel modification from the APIs is probably not needed anymore.
                    NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_WRITE_ALL;
                    NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b = TRUE;
                    NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_WRITE_ALL);
                    NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = (NvM_BlockIdType) NVM_RB_FIRST_USER_BLOCK - 1u; // TRACE[NVM733] Start with block 2
                    // TRACE[NVM395] Maintain overall result of the multiblock operation
                    NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_OK;
                }
                else if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_FIRST_INIT_ALL) != 0u)
                {
                    // Multiblock initialization request pending
                    // Acknowledge the request after setting NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b to TRUE, so that no multiblock operation is queued after the acknowledgment.
                    // -> With this change, using the lock in this part to avoid the queuing of a multiblock request and to protect NvM_Prv_stRequests_rAMwAM_au16 against parallel modification from the APIs is probably not needed anymore.
                    NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b = TRUE;
                    NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_FIRST_INIT_ALL);
                    NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_RB_FIRST_INIT_ALL;
                    NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = (NvM_BlockIdType) NVM_PRV_FIRST_USED_BLOCK - 1u; // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2830] Start with block 1
                    // TRACE[NVM395] Maintain overall result of the multiblock operation
                    NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_OK;
                }
                else
                {
                    // No multiblock request pending either
                    // -> NvM is completely idle
                    NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_IDLE;
                }
                SchM_Exit_NvM_Main();
            }
        }

        // The arbitration for new requests is finished (which also could have just acknowledged a multi block operation)
        // -> now look for the next block to be processed if a multi block operation is currently ongoing
        if (NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b)
        {
            boolean flgFindNextBlock_b = TRUE;

            //*********************************************************************************************************
            // Immediate requests handling : reactivating the multiblock suspended service
            //*********************************************************************************************************
#if (NVM_JOB_PRIORITIZATION)
            if(NvM_Prv_Main_st.isMultiBlockServiceSuspended_rMwM_b)
            {
                // Update service Id
                NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NvM_Prv_Main_st.idSuspendedService_rMwM_u8;
                // Reset multiblock op. suspending variables for next time
                NvM_Prv_Main_st.isMultiBlockServiceSuspended_rMwM_b = FALSE;
                NvM_Prv_Main_st.idSuspendedService_rMwM_u8 = NVM_SERVICE_ID_INIT;
            }
#endif
            //*********************************************************************************************************

            while (flgFindNextBlock_b)
            {
                // TRACE[NVM244] Search for next block which has a read request (ascending)
                // Of course, we also do the same thing for write requests (although this is not explicitly requested)
                // and for requests to remove non-resistant blocks
                // ____________________________________________________________________________________________________
                // - ReadAll    starts seaching from block     #1     if dynamic config is enabled
                // - ReadAll    starts seaching from block     #2     if dynamic config is disabled
                // - Removal    starts seaching from block     #2
                // - WriteAll   starts seaching from block     #2
                // ____________________________________________________________________________________________________

                NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16++;
                if (NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 < NVM_PRV_NR_BLOCKS)
                {
                    // NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 is a possible multiblock operation candidate
                    // -> check block-specific request flag whether it has been selected for multiblock operation
                    if ((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_READ_ALL) != 0u)
                    {
                        // Note: NvM_Prv_stRequests_rAMwAM_au16[BlockId] and NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 are checked in SB APIS before queuing a SB request.
						// -> The
                        //      i - acknowledgment of the multiblock request for a block and
                        //      ii- setting of the active block
                        //    need to be done under Schm lock so that no single block request is queued between i- and ii- for a block which is already queued for a multiblock operation.

                        SchM_Enter_NvM_Main();

                        // Acknowledge the read request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_READ_ALL); // NvM_Prv_stRequests_rAMwAM_au16 is under Schm lock here and in the APIs -> It cannot be written concurrently.

#if (NVM_DYNAMIC_CONFIGURATION)
                        // If dynamic config is enabled NvM_Prv_isConfigIdChanged_rMwM_b is set after reading block #1 in ReadAll
                        // -> This part is skipped when reading block #1 (the first step of ReadAll)
                        // In case the configuration ID changed, check whether the current block is configured to be robust against this
                        if (NvM_Prv_isConfigIdChanged_rMwM_b &&
                                ((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW) == 0u))
                        {
                            // The current block is not resistant to changed SW
# if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
                            // The block-specific request result should not be set to NVM_REQ_BLOCK_SKIPPED in this case
                            // because this scenario triggers a removal of this block if this feature has been enabled
                            // (which will almost immediately set the request result back to NVM_REQ_PENDING again)
# else
                            // TRACE[NVM287] Set job result to NVM_REQ_BLOCK_SKIPPED if not read
                                NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] = NVM_REQ_BLOCK_SKIPPED; // Here NvM_Prv_stRequestResult_rAwAM_au8 is under Schm lock as well as in the APIs-> It cannot accessed concurrently by the APIs
# endif

                            // Don't break here, immediately search for next block to be read instead
                        }
                        else
#endif

                        //*********************************************************************************************
                        // Starting the READING of this block in ReadAll, leaving the search for the next block
                        //*********************************************************************************************
                        {
                            // For consistency with NVM198, we set the status of the permanent RAM block to INVALID also here
                            NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint8) ~(NVM_BLOCK_STATE_RAM_VALID);

                            // Start a read job
                            // Note: In case of explicit synchronization, the permanent RAM references the NvM mirror
                            NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_READ;
                            NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16;

                            // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                            // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                            NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                            // NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 is not set here as DATASET blocks do not participate in ReadAll
                            /* MR12 RULE 11.5 VIOLATION: The actual type of the RAM block varies from block to block (not under control of NvM) */
                            NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = (uint8*) NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].adrRamBlock_pv; // Setting the RAM status is under Schm lock as well as in the APIs-> It cannot accessed concurrently by the APIs
                            NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                            // Leave the search for the next block to be read
                            flgFindNextBlock_b = FALSE;
                        }
                        //*********************************************************************************************

                        SchM_Exit_NvM_Main();
                    }

                    //*************************************************************************************************
                    // Starting the REMOVAL of this block, leaving the search for the next block
                    //*************************************************************************************************
#if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
                    else if ((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT) != 0u)
                    {
                        SchM_Enter_NvM_Main();

                        // Acknowledge the removal request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT);

                        // Block removal on the memory media has no effect on the RAM block -> RAM validity is not changed

                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Start an invalidation job
                        // Note: Actually, a true removal of this block from the memory media would be desired but is
                        //       not supported by the lower mem stack layers yet
                        // Caution: Once this is changed to something other than NVM_PRV_JOB_ID_INVALIDATE, the special
                        //       request result created in this case (in result evaluation) probably also has to be changed
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_INVALIDATE;
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16;

                        // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                        // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                        SchM_Exit_NvM_Main();

                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;

                        // If the block is of type DATASET, set the current dataset index to 0 in order to prepare for the invalidation of all NV blocks
                        if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
                        {
                            NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = 0;
                        }

                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be removed
                        flgFindNextBlock_b = FALSE;
                    }
#endif
                    //*************************************************************************************************

                    //*************************************************************************************************
                    // Starting the INIT-AT-LAYOUT-CHANGE of this block, leaving the search for the next block
                    //*************************************************************************************************
#if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                    else if ((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE) != 0u)
                    {
                        SchM_Enter_NvM_Main();

                        // Acknowledge the write request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE);

                        // For consistency with NVM303, we set the status of the permanent RAM block to VALID also here
                        NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] |= NVM_BLOCK_STATE_RAM_VALID;

                        // Start a write job
                        // Note: In case of explicit synchronization, the permanent RAM block address references the NvM mirror
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16;

                        // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                        // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                        SchM_Exit_NvM_Main();

                        // Note: A block of type DATASET cannot be selected for initialization at a layout change

                        /* MR12 RULE 11.5 VIOLATION: The actual type of the RAM block varies from block to block (not under control of NvM) */
                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = (uint8*) NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].adrRamBlock_pv;
                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be written
                        flgFindNextBlock_b = FALSE;
                    }
#endif
                    //*************************************************************************************************

                    //*************************************************************************************************
                    // Starting the WRITING of this block in WriteAll, leaving the search for the next block
                    //*************************************************************************************************
                    else if ((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_WRITE_ALL) != 0u)
                    {
                        SchM_Enter_NvM_Main();

                        // Acknowledge the write request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_WRITE_ALL);

                        // For consistency with NVM303, we set the status of the permanent RAM block to VALID also here
                        NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] |= NVM_BLOCK_STATE_RAM_VALID;

                        // Start a write job
                        // Note: In case of explicit synchronization, the permanent RAM block address references the NvM mirror
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16;

                        // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                        // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                        SchM_Exit_NvM_Main();

                        // Set the data index (needed in case of DATASET blocks)
                        if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16].BlockManagementType_en)
                        {
                            NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = NvM_Prv_idxDataSet_rAMwA_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16];
                        }

                        /* MR12 RULE 11.5 VIOLATION: The actual type of the RAM block varies from block to block (not under control of NvM) */
                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = (uint8*) NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].adrRamBlock_pv;
                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be written
                        flgFindNextBlock_b = FALSE;
                    }
                    //*************************************************************************************************

                    //*************************************************************************************************
                    // Starting the MAINTENANCE of this redundant block, leaving the search for the next block
                    //*************************************************************************************************
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                    else if (((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_MAINTAIN) != 0u) &&
                             (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK)) // As the maintenance flag is set in NvM_WriteAll, the additional idActiveService_rAMwM_u8  check is done here
                                                                                                              // in order to ensure that this case is not entered if the maintenance has not been started yet by the main function.
                    {
                        SchM_Enter_NvM_Main(); // In case of maintenance, a SB request can be queued when the block is waiting to be maintained or it is currently being maintained.

                        // Acknowledge the write request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_MAINTAIN); // Protect NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] by Schm lock against concurrent write by the APIS.

                        SchM_Exit_NvM_Main();

                        // Start a maintenance job
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_MAINTAIN;
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16; // A SB request can be queued for a block if it's waiting to be maintained or if it's currently being maintained -> No need to protect the acknowlegment and the setting of the active block so that no SB is queued in between as for the other multiblock operations when starting the processing of a block.
                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;
                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be written
                        flgFindNextBlock_b = FALSE;
                    }
#endif
                    //*************************************************************************************************

                    //*************************************************************************************************
                    // Starting the FIRST-INIT of this block, leaving the search for the next block
                    //*************************************************************************************************
                    else if ((NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] & NVM_PRV_BLOCK_REQ_FIRST_INIT_ALL) != 0u)
                    {
                        SchM_Enter_NvM_Main();

                        // Acknowledge the initialization request
                        NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint16) ~(NVM_PRV_BLOCK_REQ_FIRST_INIT_ALL);

                        // Check whether the current block has a ROM block or InitBlockCallback
                        // Check whether the current block is of type DATASET
                        if ((NVM_BLOCK_DATASET != NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].BlockManagementType_en) &&
                            (NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].adrRomBlock_pcv ||
                             NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].InitBlockCallback_pfct))
                        {
                            // The current block is not of type DATASET
                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2833] ROM block or InitBlockCallback present -> start a restore job
                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2831] Only blocks with permanent RAM block/explicit sync are selected for FirstInit
                            // -> we don't have to check for this condition again as this is already done Perl script

                            // For consistency with NVM227, we set the status of the permanent RAM block to INVALID also here
                            NvM_Prv_stBlock_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] &= (uint8) ~(NVM_BLOCK_STATE_RAM_VALID);

                            // Set the restore-specific job parameters
                            // Note: In case of explicit synchronization, the permanent RAM references the NvM mirror
                            NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_RESTORE;
                            /* MR12 RULE 11.5 VIOLATION: The actual type of the RAM block varies from block to block (not under control of NvM) */
                            NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = (uint8*) NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].adrRamBlock_pv;
                        }
                        else
                        {
                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2835] No ROM block and no InitBlockCallback -> start an invalidation job
                            NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_INVALIDATE;
                            NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = NULL_PTR;

                            // If the block is of type DATASET, set the current dataset index to 0 in order to prepare for the invalidation of all NV blocks
                            if (NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].BlockManagementType_en)
                            {
                                NvM_Prv_Main_st.idxActiveDataset_rMwM_u8 = 0;
                            }
                        }

                        // Start the job
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16;

                        // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                        // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                        SchM_Exit_NvM_Main();

                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be written
                        flgFindNextBlock_b = FALSE;
                    }
                    //*************************************************************************************************

                    else
                    {
                        // The block was not selected to participate in a multi-block operation
                    }

                    //*************************************************************************************************
                    // Signal the removal of this block when applicable - Signalling to block #0 indicates that a removal phase is to be carried out
                    //*************************************************************************************************
                    // Now we've covered any pending request for this block
                    // -> check whether we have to trigger removal of this block after the current ReadAll operation has finished
#if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_READ_ALL) && NvM_Prv_isConfigIdChanged_rMwM_b)
                    {
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] We need multiblock removal directly after ReadAll
                        if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT) == 0u)
                        {
                            // This is the first block which has to be removed after ReadAll
                            // -> Put a request for multiblock removal to the (single-entry) multiblock queue
                            NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] |= (uint16) NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT; // NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] cannot be concurrently written by a multiblock API as NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is set.

                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Trigger the writing of the configuration ID
                            SchM_Enter_NvM_Main();
                            // Avoid that NvM_Prv_stRequestResult_rAwAM_au8 and NvM_Prv_stRequests_rAMwAM_au16 for the confi ID block are written concurrently by a SB API.
                            NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_CONFIG_ID_BLOCK] = NVM_REQ_PENDING;
                            NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] |= (uint16) NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT;
                            SchM_Exit_NvM_Main();
                        }

                        // Check whether the current block is configured to be non-resistant to changed software
                        if ((NvM_Prv_BlockDescriptors_acst[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16].stFlags_u8 & NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW) == 0u)
                        {
                            // The current block is not resistant to changed SW
                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Trigger the removal of this particular block
                            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2790] We do this even if write protection is enabled for this block
                            // Note: The current block's request flag for removal will not be evaluated in the ReadAll loop anymore
                            SchM_Enter_NvM_Main();
                            // Avoid that NvM_Prv_stRequestResult_rAwAM_au8 and NvM_Prv_stRequests_rAMwAM_au16 for this block are written concurrently by a SB API.
                            NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] = NVM_REQ_PENDING;
                            NvM_Prv_stRequests_rAMwAM_au16[NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16] |= (uint16) NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT;
                            SchM_Exit_NvM_Main();
                        }
                    }
#endif
                    //*************************************************************************************************
                }
                else if (NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 == NVM_PRV_NR_BLOCKS)
                {
                    // Last block of the multiblock operation has been processed
                    // -> check whether we need a final action for the current service

                    //*************************************************************************************************
                    // Start the writing of the config Id block - last block to be written in Init-phase / WriteAll
                    //*************************************************************************************************
#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                    boolean flgWriteConfigID_b = FALSE;

					// Acknowldging the Write request and setting the active block need to be under Schm lock to avoid that a SB request is queued in between.
                    SchM_Enter_NvM_Main();

                    // TRACE[NVM733] Write the configuration ID (as a final step in WriteAll) if it has been marked to be written
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2901] Same as NVM733 applied for "init at layout change" feature
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_WRITE_ALL) &&
                        ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] & NVM_PRV_BLOCK_REQ_WRITE_ALL) != 0u))
                    {
                        // Acknowledge the write request and locally indicate the need for writing
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_WRITE_ALL);
                        flgWriteConfigID_b = TRUE;
                    }

# if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS)
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Write the configuration ID as a final step in removal
                    // Note: The check for the active service is needed because otherwise, we would trigger the write
                    //       after the ReadAll already, not after the multiblock removal as requested
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_INIT_AFTER_READ_ALL) &&
                            ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] & NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT) != 0u))
                    {
                        // Acknowledge the write request and locally indicate the need for writing
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT);
                        flgWriteConfigID_b = TRUE;
                    }
# endif

# if (NVM_RB_INIT_AT_LAYOUT_CHANGE)
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2890] Write the configuration ID as a final step in initialization phase (after ReadAll)
                    // Note: The check for the active service is needed because otherwise, we would trigger the write
                    //       after the ReadAll already, not after the multiblock init
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_RB_INIT_AFTER_READ_ALL) &&
                        ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] & NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE) != 0u))
                    {
                        // Acknowledge the write request and locally indicate the need for writing
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_CONFIG_ID_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE);
                        flgWriteConfigID_b = TRUE;
                    }
# endif

                    if (flgWriteConfigID_b)
                    {
                        // Start a write job
                        NvM_Prv_Main_st.idActiveJob_rMwM_en = NVM_PRV_JOB_ID_WRITE;
                        NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 = NVM_PRV_CONFIG_ID_BLOCK;

                        // If a SB request was queued for this block before marking the block to participate in the multiblock operation, once the SB operation is processed, the PENDING request result is cleared although this block is still to be processed by the multiblock operation.
                        // -> Set the PENDING request result again when starting the processing of this block in the multiblock operation.
                        NvM_Prv_stRequestResult_rAwAM_au8[NvM_Prv_Main_st.idActiveBlock_rAMwM_u16] = NVM_REQ_PENDING;

                        /* MR12 RULE 11.5 VIOLATION: The actual type of the RAM block varies from block to block (not under control of NvM) */
                        NvM_Prv_Main_st.adrActiveRamBlock_rMwM_pu8 = (uint8*) NvM_Prv_BlockDescriptors_acst[NVM_PRV_CONFIG_ID_BLOCK].adrRamBlock_pv;
                        NvM_Prv_Main_st.Activity_rAMwM_en = NVM_PRV_ACTIVITY_JOB_START;

                        // Leave the search for the next block to be activated
                        flgFindNextBlock_b = FALSE;
                    }

                    SchM_Exit_NvM_Main();
#endif
                    //*************************************************************************************************
                }
                else
                {
                    // Multiblock operation finished

                    //*************************************************************************************************
                    // Call MultiBlockCallback / notify BswM once the multiblock operation is done
                    //*************************************************************************************************
                    // TRACE[NVM395] Maintain overall result of the multiblock operation
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2857] The maintenance operation is performed as part of the execution of the NvM_WriteAll job.
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2867] WriteAll operation finishes when the writing of the suitable blocks and the maintenance of the redundant blocks are done.
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2873] In case of WriteAll, the multiblock callback is called after that the subsequent maintenance phase is finished.
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2875] In case of WriteAll, the BswM-notification is done after that the subsequent maintenance phase is finished.
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                    if ((NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_SERVICE_ID_WRITE_ALL) &&
                        ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_MAINTAIN) != 0u))
                    {
                        // The multiblock callback is called after that the overall WriteAll operation including the maintenane phase has been finished.
                        // The same applies to the BswM notification.
                    }
                    else
#endif
                    {
                        uint8 idActiveService = NvM_Prv_Main_st.idActiveService_rAMwM_u8;

#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                        if (idActiveService == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK)
                        {
                            idActiveService = NVM_SERVICE_ID_WRITE_ALL;
                        }
#endif

                        // TRACE[NVM237] In case CancelWriteAll was invoked while WriteAll had been pending, the request result of block #0 is set to CANCELED.
                        // TRACE[NVM235] The request result of CancelWriteAll is implicitly given by the request result of the canceled WriteAll.
                        if ((idActiveService == NVM_SERVICE_ID_WRITE_ALL) && (NvM_Prv_Main_st.isWriteAllCanceled_rMwAM_b != FALSE))
                        {
                            NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_CANCELED;

                            // Reset isWriteAllCanceled_rMwAM_b
                            NvM_Prv_Main_st.isWriteAllCanceled_rMwAM_b = FALSE;
                        }

                        NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_MULTI_BLOCK] = NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8; // NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is still active so NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_MULTI_BLOCK] cannot be written concurrently by a multiblock API.

                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2804] If BswMMultiBlockJobStatusInformation is enabled, provide the muliblock request result to BswM.
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2810] If BswMMultiBlockJobStatusInformation is enabled, the multiblock callback if configured is not invoked.
#if (NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
                        BswM_NvM_CurrentJobMode(idActiveService, NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8);
#else
                        // TRACE[NVM347] Invoke multiblock callback if callback routine is configured
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2839] This also applies to the first init case
                        if (NvM_Prv_Common_cst.MultiBlockCallback_pfct != NULL_PTR)
                        {
                            // TRACE[NVM686] Supply the ID of the just finished multiblock operation to the callback owner
                            (*NvM_Prv_Common_cst.MultiBlockCallback_pfct)(idActiveService, NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8);
                        }
#endif
                    }
                    //*************************************************************************************************

                    //*************************************************************************************************
                    // Start the init phase immediately after ReadAll finishes - Removal starts with block 2
                    //*************************************************************************************************
#if (NVM_RB_REMOVE_NON_RESISTANT_BLOCKS || NVM_RB_INIT_AT_LAYOUT_CHANGE)
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] If at least one block has been found during the current
                    //   multiblock operation (this search is only done during ReadAll) which is not resistant to changed SW
                    //   and a SW change has been detected, then start the multiblock removal sequence here
                    // Start init phase after ReadAll
                    // Initialization and removal are done in the same phase after ReadAll
                    if (((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT) != 0u) ||
                        ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE) != 0u))
                    {
                        // Multiblock removal request pending
                        // -> acknowledge this request
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT); // NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is still set so NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] cannot be written concurrently by a multiblock API.
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE); // NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is still set so NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] cannot be written concurrently by a multiblock API.
                        NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_MULTI_BLOCK] = NVM_REQ_PENDING; // NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is still set so NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_MULTI_BLOCK] cannot be written concurrently by a multiblock API.
                        NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 = NVM_REQ_OK;
                        NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_RB_INIT_AFTER_READ_ALL;
                        // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2804] If BswMMultiBlockJobStatusInformation is enabled, notify BswM about the state change of the multiblock operation.
# if (NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
                        BswM_NvM_CurrentJobMode(NVM_SERVICE_ID_RB_INIT_AFTER_READ_ALL, NVM_REQ_PENDING);
# endif
                        NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = (NvM_BlockIdType) NVM_RB_FIRST_USER_BLOCK - 1u; // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Start with block 2

                        // Don't leave the search for the next block to be activated; but since we changed
                        // idActiveBlockMulti_rMwM_u16 above, the search will continue at the beginning of the layout again
                    }
                    else // CAUTION: This is an "else if" case separated by the NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS switch.
#endif

                    //*************************************************************************************************
                    // Start the maintenance of redundant blocks immediately after finishing the writing of the blocks in WriteAll
                    //*************************************************************************************************
                    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2858] The maintenance operation starts for all redundant blocks after that the writing of the blocks in WriteAll finishes.
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                    // CAUTION: This is an "else if" case separated by the NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS switch.
                    if ((NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] & NVM_PRV_BLOCK_REQ_MAINTAIN) != 0u)
                    {
                        // Multiblock maintenance request pending
                        // -> acknowledge this request
                        NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] &= (uint16) ~(NVM_PRV_BLOCK_REQ_MAINTAIN); // NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b is still set, so NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_MULTI_BLOCK] cannot be written concurrently by a multiblock API.
                        // The request result of block #0 is already set to PENDING when the maintenance operations starts
                        // NvM_Prv_Main_st.stFinalMultiBlockResult_rMwM_u8 is not used for the maintenance operation
                        NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK;
                        NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = (NvM_BlockIdType) NVM_PRV_FIRST_USED_BLOCK - 1u; // Start the maintenance with block #1/#2 if dynamic config is enabled/disabled
                    }
                    else
#endif
                    {
                        // Nothing more to be done for this multiblock operation
                        NvM_Prv_Main_st.idActiveService_rAMwM_u8 = NVM_SERVICE_ID_INIT;
                        NvM_Prv_Main_st.isMultiBlockActive_rAMwM_b = FALSE;
                        NvM_Prv_Main_st.idActiveBlockMulti_rMwM_u16 = 0;

                        // Leave the search for the next block to be activated
                        flgFindNextBlock_b = FALSE;
                    }
                }
            }
        }
    }
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
