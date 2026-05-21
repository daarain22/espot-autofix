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
 * $Name______:NvM_SetRamBlockStatus$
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

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/* MR12 RULE 8.3 VIOLATION: The parameter identifiers in Rte's generated declaration of this depend on Rte vendor */
Std_ReturnType NvM_SetRamBlockStatus(NvM_BlockIdType BlockId, boolean BlockChanged)
{
    // TRACE[NVM453] Service for setting the RAM block status of an NVRAM block
    Std_ReturnType stReturn_u8 = E_NOT_OK;

#if (NVM_DEV_ERROR_DETECT == STD_ON)
    // Variables used to report DET errors
    boolean flgDetError_b = FALSE;
    uint8 idDetError_u8 = NVM_PRV_NO_DET_ERROR;
#endif

    if (NvM_Prv_Main_st.isInitialized_rAM_b != TRUE)
    {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM643] Report the DET error NVM_E_NOT_INITIALIZED when the NVM is not yet initialized
        flgDetError_b = TRUE;
        idDetError_u8 = NVM_E_NOT_INITIALIZED;
#endif
    }

    else if ((BlockId < NVM_PRV_FIRST_USED_BLOCK) || (BlockId >= NVM_PRV_NR_BLOCKS))
    {
        // TRACE[NVM311] Also allow applications to send requests for block ID 1
#if (NVM_DEV_ERROR_DETECT == STD_ON)
        // TRACE[NVM645] Report the DET error NVM_E_PARAM_BLOCK_ID when the passed BlockID is out of range
        flgDetError_b = TRUE;
        idDetError_u8 = NVM_E_PARAM_BLOCK_ID;
#endif
    }

    else
    {
        // -> check whether the selected block has an associated RAM block
        if (NvM_Prv_BlockDescriptors_acst[BlockId].adrRamBlock_pv != NULL_PTR)
        {
            // TRACE[NVM704] Prohibit administrative data block modifications while a single-block operation is pending or in progress
            // Note: The condition below also intentionally locks out those modifications if a multi-block operation
            //       is currently busy with the selected block (just for safety reasons)
            // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2866] NvM_SetRamBlockStatus can be called for a block whose the only pending operation is a a maintenance operation.
            SchM_Enter_NvM_Main();
            if (((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == 0) && (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 != BlockId))
#if (NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS)
                || (NvM_Prv_stRequests_rAMwAM_au16[BlockId] == NVM_PRV_BLOCK_REQ_MAINTAIN)
                || ((NvM_Prv_stRequests_rAMwAM_au16[BlockId] == 0) && (NvM_Prv_Main_st.idActiveBlock_rAMwM_u16 == BlockId) && (NvM_Prv_Main_st.idActiveService_rAMwM_u8 == NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK))
#endif
               )
            {
                if (BlockChanged)
                {
                    // TRACE[NVM406] BlockChanged TRUE -> set RAM block status to VALID-CHANGED
                    // TRACE[NVM453] Validate the RAM block and mark block as changed
                    NvM_Prv_stBlock_rAwAM_au8[BlockId] |= NVM_BLOCK_STATE_RAM_VALID_CHANGED;
                }
                else
                {
                    // TRACE[NVM405] BlockChanged FALSE -> set RAM block status to INVALID-UNCHANGED
                    // TRACE[NVM453] Invalidate the RAM block and mark block as unchanged
                    NvM_Prv_stBlock_rAwAM_au8[BlockId] &= (uint8) ~NVM_BLOCK_STATE_RAM_VALID_CHANGED;
                }
                stReturn_u8 = E_OK;
            }
            else
            {
#if (NVM_DEV_ERROR_DETECT == STD_ON)
                // TRACE[NVM644] Report the DET error NVM_E_BLOCK_PENDING when NVRAM block identifier is already queued or currently in progress
                flgDetError_b = TRUE;
                idDetError_u8 = NVM_E_BLOCK_PENDING;
#endif
            }
            SchM_Exit_NvM_Main();
        }
        else
        {
            // TRACE[NVM240] If no permanent RAM block has been configured for the block, this function has no effect
        }
    }

#if (NVM_DEV_ERROR_DETECT == STD_ON)
    // TRACE[NVM191] Development errors shall be reported to the Det_ReportError service
    // TRACE[NVM188] If the NvMDevErrorDetect switch is enabled API parameter checking is enabled
    // Calling foreign DET function is done out of the Schm lock
    if (flgDetError_b != FALSE)
    {
        (void) Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, NVM_SERVICE_ID_SET_RAM_BLOCK_STATUS, idDetError_u8);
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
