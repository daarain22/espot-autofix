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
 * $Name______:NvM_InvalidateNvBlock$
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
#include "Det.h"    // TRACE[NVM556] NvM module shall include Det.h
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

/* MR12 RULE 8.3 VIOLATION: The parameter identifiers in Rte's generated declaration of this depend on Rte vendor */
Std_ReturnType NvM_InvalidateNvBlock(NvM_BlockIdType BlockId)
{
    // TRACE[NVM459] Service to invalidate a NV block
    Std_ReturnType stReturn_u8 = E_NOT_OK;

#if (NVM_DEV_ERROR_DETECT == STD_ON)
    // Variables used to report DET errors
    boolean flgDetError_b = FALSE;
    uint8 idDetError_u8 = NVM_PRV_NO_DET_ERROR;
#endif

    if (NvM_Prv_Main_st.isInitialized_rAM_b != TRUE)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM638] Report the DET error NVM_E_NOT_INITIALIZED when the NVM is not yet initialized
        flgDetError_b = TRUE;
        idDetError_u8 = NVM_E_NOT_INITIALIZED;
#endif
    }

    else if ((BlockId < NVM_PRV_FIRST_USED_BLOCK) || (BlockId >= NVM_PRV_NR_BLOCKS))
    {
        // TRACE[NVM311] Allow applications to send requests for block ID 1
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM642] Report the DET error NVM_E_PARAM_BLOCK_ID when the passed BlockID is out of range
        flgDetError_b = TRUE;
        idDetError_u8 = NVM_E_PARAM_BLOCK_ID;
#endif
    }

    else
    {
        // Parameters are valid
        // TRACE[NVM421] Trigger an invalidation of the block data in NV memory
        // TRACE[NVM239] The actual invalidation operation is not done here, just the request for doing it is queued

        SchM_Enter_NvM_Main();

        // TRACE[NVM424] Check write protection status of this block before enqueuing this request
        // Check that the dataset index does not point to a ROM block if the NvM block is of type DATASET
        if (((NvM_Prv_stBlock_rAwAM_au8[BlockId] & NVM_BLOCK_STATE_WRITE_PROT) == 0u) &&
            (!((NVM_BLOCK_DATASET == NvM_Prv_BlockDescriptors_acst[BlockId].BlockManagementType_en) &&
               (NvM_Prv_idxDataSet_rAMwA_au8[BlockId] >= NvM_Prv_BlockDescriptors_acst[BlockId].nrNvBlocks_u8))))
        {
            // TRACE[NVM385] Only queue this request if no operation on this block is requested or in progress
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2866] Exception to NVM385: NvM_InvalidateNvBlock can be queued for a block whose the only pending operation is a a maintenance operation.
            if (((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == 0) && (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 != BlockId))
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                || (NvM_Prv_stRequests_rAMwAM_au16[BlockId] == NVM_PRV_BLOCK_REQ_MAINTAIN)
                || ((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == 0) && (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == BlockId) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK))
#endif
               )
            {
                // TRACE[NVM181] Queue this request to allow multiple concurrent single block requests
                if (NvM_Prv_QueueBlockRequest(NVM_SERVICE_ID_INVALIDATE_NV_BLOCK, BlockId, NULL_PTR) == NVM_PRV_QUEUE_OP_OK)
                {
                    // TRACE[NVM185] Set single block request result to NVM_REQ_PENDING on successful enqueuing
                    NvM_Prv_stRequestResult_rAwAM_au8[BlockId] = NVM_REQ_PENDING;

                    // Internally signal that this block has been requested to be invalidated
                    NvM_Prv_stRequests_rAMwAM_au16[BlockId] |= (uint16) NVM_PRV_BLOCK_REQ_INVALIDATE;

                    stReturn_u8 = E_OK;
                }
                // TRACE[NVM184] In case of a queue overflow, the return value is E_NOT_OK
            }
            else
            {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
                // TRACE[NVM639] Report the DET error NVM_E_BLOCK_PENDING when NVRAM block identifier is already queued or currently in progress
                flgDetError_b = TRUE;
                idDetError_u8 = NVM_E_BLOCK_PENDING;
#endif
            }
        }
        else
        {
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2818] Report an error by setting a block error flag if an invalidation is attempted for a write protected block
            // To be compliant with NVM377, do the same if an invalidation of a ROM block of an NvM-block of type DATASET is attempted
            NvM_Rb_stBlockErrors_au8[BlockId] |= NVM_E_WRITE_PROTECTED;
            // Set write-protected error flag
            NvM_Rb_stBlockErrors_au8[NVM_PRV_MULTI_BLOCK] |= NVM_E_WRITE_PROTECTED;

            // TRACE[NVM272] If a write protected block is attempted to be invalidated, E_NOT_OK is returned
            // TRACE[NVM664] If the dataset-index points to a ROM-block (in case the NvM-block is of type DATASET) and an invalidation is attempted, E_NOT_OK is returned
        }

        SchM_Exit_NvM_Main();
    }

#if (NVM_DEV_ERROR_DETECT == STD_ON)
    // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
    // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
    // Calling foreign DET function is done out of the Schm lock
    if (flgDetError_b != FALSE)
    {
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_INVALIDATE_NV_BLOCK, idDetError_u8);
    }
#endif

    // Return whether this operation was successful
    return stReturn_u8;
}

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
