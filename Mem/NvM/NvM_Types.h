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
 * $Class_____:H$
 * $Name______:NvM_Types$
 * $Variant___:AR40.5.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

// TRACE[NVM550] Header file specifying all public NvM types

#ifndef NVM_TYPES_H
#define NVM_TYPES_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "MemIf.h"
// TRACE[NVM089] Check version compatibility of included header files
#if (!defined(MEMIF_AR_RELEASE_MAJOR_VERSION) || (MEMIF_AR_RELEASE_MAJOR_VERSION != NVM_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MEMIF_AR_RELEASE_MINOR_VERSION) || (MEMIF_AR_RELEASE_MINOR_VERSION != NVM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2751] Enumeration for general NvM status information
typedef enum
{
    NVM_RB_STATUS_UNINIT = 0,   // NvM is not initialized yet
    NVM_RB_STATUS_IDLE = 1,     // NvM is currently idle
    NVM_RB_STATUS_BUSY = 2      // NvM is currently busy
} NvM_Rb_StatusType;

// TRACE[NVM137] Enumeration of block management types (public because the enum literal names are defined by AUTOSAR)
typedef enum
{
    NVM_BLOCK_NATIVE,     // TRACE[NVM557] Block is a standard block (no redundant storage, no dataset features)
    NVM_BLOCK_REDUNDANT,  // TRACE[NVM558] Like a native block, but with redundant storage on the memory media
    NVM_BLOCK_DATASET     // TRACE[NVM559] Allows several NV blocks and ROM blocks for one RAM block
} NvM_BlockManagementType;

// Enumeration of NvM activities
// TRACE[NVM507] Private type added to public NvM_Types.h to allow AUTOSAR debugging
typedef enum
{
    NVM_PRV_ACTIVITY_NOT_INIT = 0,  // NvM not initialized, job processing prohibited
    NVM_PRV_ACTIVITY_IDLE,          // Arbitrate incoming requests (last arbitration did not find any request)
    NVM_PRV_ACTIVITY_ARBITRATE,     // Arbitrate incoming requests (coming from a busy state)
    NVM_PRV_ACTIVITY_JOB_START,     // The job identified by NvM_Prv_Main_st.idActiveJob_rMwM_en shall be started
    NVM_PRV_ACTIVITY_POLL_RESULT,   // Wait for the termination of a MemIf job
    NVM_PRV_ACTIVITY_RESULT_EVAL    // Evaluate the result of an asynchronous operation
} NvM_Prv_Activities_ten;

// Enumeration of NvM-internal job IDs
// TRACE[NVM507] Private type added to public NvM_Types.h to allow AUTOSAR debugging
typedef enum
{
    NVM_PRV_JOB_ID_IDLE = 0,
    NVM_PRV_JOB_ID_READ,
    NVM_PRV_JOB_ID_WRITE,
    NVM_PRV_JOB_ID_INVALIDATE,
    NVM_PRV_JOB_ID_ERASE,
    NVM_PRV_JOB_ID_RESTORE,
    NVM_PRV_JOB_ID_MAINTAIN
} NvM_Prv_JobIds_ten;

// Structure for holding all state information which is not block-specific
// (to have these variables gathered in one struct both optimizes resources and eases debugging)
// TRACE[NVM507] Private type added to public NvM_Types.h to allow AUTOSAR debugging
typedef struct
{
    // VARIABLES RELATED TO OVERALL STATE HANDLING:
    // CAUTION: These variables are not protected by SchM_Enter/Exit calls!
    // TRACE[NVM399] Flag indicating whether the NvM already has been initialized
    // TRACE[NVM510] This flag is available for debugging
    boolean                 isInitialized_rAM_b;
    // General NvM state
    NvM_Prv_Activities_ten  Activity_rAMwM_en;

    // VARIABLES RELATED TO BOTH SINGLE AND MULTI BLOCK OPERATIONS:
    // ID of the service which is currently ongoing (NVM_SERVICE_ID_INIT if no service is currently ongoing)
    uint8                   idActiveService_rAMwM_u8;

    // VARIABLES RELATED TO SINGLE BLOCK OPERATIONS (ALSO IF THEY ARE PART OF MULTI BLOCK OPERATIONS):
    // ID of the job which is currently ongoing (NVM_PRV_JOB_ID_IDLE if no job is currently ongoing)
    NvM_Prv_JobIds_ten      idActiveJob_rMwM_en;
    // ID of the block which is currently accessing the media (NvM ID, not MemIf ID; 0 if no access is currently ongoing)
    NvM_BlockIdType         idActiveBlock_rAMwM_u16;
    // Index of the currently active dataset
    uint8                   idxActiveDataset_rMwM_u8;
    // Pointer to the block data in RAM (destination for reads, source for writes)
    uint8 *                 adrActiveRamBlock_rMwM_pu8;
    // Variable that saves the result of the active job
    MemIf_JobResultType     stActiveJobResult_rMwM_en;

    // VARIABLES RELATED TO MULTI BLOCK OPERATIONS:
    // Flag indicating whether a multi block operation is currently active
    boolean                 isMultiBlockActive_rAMwM_b;

    // Flag indicating whether a multi block operation is currently suspended due to an immediate job
    boolean                 isMultiBlockServiceSuspended_rMwM_b;

    // ID of the block which is currently active as part of a multi block operation (0 if no multi block operation ongoing)
    NvM_BlockIdType         idActiveBlockMulti_rMwM_u16;

    // ID of the multiblock service which is currently suspended due to an immediate job (NVM_SERVICE_ID_INIT if no service is currently suspended)
    uint8                   idSuspendedService_rMwM_u8;

    // TRACE[NVM393] Separate variable for the final result of asynchronous multiblock requests
    NvM_RequestResultType   stFinalMultiBlockResult_rMwM_u8;

    // Variable used to check if WriteAll is cancelled
    boolean                 isWriteAllCanceled_rMwAM_b;

    // VARIABLES RELATED TO EXPLICIT SYNCHRONIZATION
    uint8                   cntrMirrorOperations_rMwM_u8;

} NvM_Prv_MainStates_tst;

// Structure for holding one single block queue entry
// TRACE[NVM507] Private type added to public NvM_Types.h to allow AUTOSAR debugging
typedef struct
{
    // Pointer to the buffer holding the block data
    // TRACE[NVM088] No assumptions can be made about alignment, hence a uint8 pointer
    uint8 *BlockData_pu8;

    // ID of the block for which an operation is requested
    NvM_BlockIdType idBlock_u16;

    // ID of the requested block service
    uint8 idService_u8;
} NvM_Prv_BlockQueueEntry_tst;

/* NVM_TYPES_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
