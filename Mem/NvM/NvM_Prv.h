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
 * $Name______:NvM_Prv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef NVM_PRV_H
#define NVM_PRV_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// Bit masks for block flags in the block descriptors
// TRACE[NVM117_Conf] Flag defining whether the block shall be processed during NvM_ReadAll
#define NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL                 (0x01u)
// TRACE[NVM549_Conf] Flag defining whether the block shall be processed during NvM_WriteAll
#define NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL                (0x02u)
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2828] Flag defining whether the block shall be processed during NvM_Rb_FirstInitAll
#define NVM_PRV_BLOCK_FLAG_SELECT_FOR_FIRST_INIT_ALL           (0x04u)
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2881] Flag defining whether the block shall be initialized when a layout change is detected
#define NVM_PRV_BLOCK_FLAG_SELECT_FOR_INIT_AT_LAYOUT_CHANGE    (0x08u)
// TRACE[NVM033_Conf] Flag defining whether the block is initially write protected
#define NVM_PRV_BLOCK_FLAG_WRITE_PROTECTED                     (0x10u)
// TRACE[NVM072_Conf] Flag defining whether the block shall be written only once
#define NVM_PRV_BLOCK_FLAG_WRITE_ONCE                          (0x20u)
// TRACE[NVM483_Conf] Flag defining whether the block shall be resistant to block layout changes
#define NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW             (0x40u)
// TRACE[NVM519_Conf] Flag defining whether the block shall use explicit synchronization mechanism
#define NVM_PRV_BLOCK_FLAG_USE_SYNC_MECHANISM                  (0x80u)

// Bit masks for request flags in the administrative blocks
#define NVM_PRV_BLOCK_REQ_READ_ALL               (0x0001uL) // Multi-block read operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_REMOVE_NON_RESISTANT   (0x0002uL) // Multi-block removal operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_WRITE_ALL              (0x0004uL) // Multi-block write operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_FIRST_INIT_ALL         (0x0008uL) // Multi-block first init operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_MAINTAIN               (0x0010uL) // Multi-block maintenance operation requested but did not start yet (for redundant blocks)
#define NVM_PRV_BLOCK_REQ_INIT_AT_LAYOUT_CHANGE  (0x0020uL) // Multi-block init operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_READ                   (0x0100uL) // Single-block read operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_WRITE                  (0x0200uL) // Single-block write operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_RESTORE                (0x0400uL) // Single-block restore operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_INVALIDATE             (0x0800uL) // Single-block invalidate operation requested but did not start yet
#define NVM_PRV_BLOCK_REQ_ERASE                  (0x1000uL) // Single-block erase operation requested but did not start yet

// Private sevice IDs
#define NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK   (249u) // Redundant block maintenance service ID

// Definitions for giving special block IDs some semantics
#define NVM_PRV_MULTI_BLOCK                 (0u)   // Block ID used for multi block operations
#define NVM_PRV_CONFIG_ID_BLOCK             (1u)   // Block ID used for the configuration ID

// Definitions for job priorities
#define NVM_PRV_JOB_PRIORITY_IMMEDIATE      (0u)   // Job priority value used for immediate priority

// Definitions for queues handling
#define NVM_PRV_IMMEDIATE_QUEUE             (0u)
#define NVM_PRV_STANDARD_QUEUE              (1u)

// DET related macro
#define NVM_PRV_NO_DET_ERROR                (0u) // Macro used to initialize the local DET error ID variable used in APIs

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

// Structure for holding common configuration information
// TRACE[NVM507] This struct is only used for constant data, not for variables -> needs not to go to NvM_Types.h
typedef struct
{
    // TRACE[NVM468] Pointer to a callback function which is called upon termination of asynchronous multi block requests
    // TRACE[NVM331] The actual callback function is referenced via a function pointer
    // TRACE[NVM500_Conf] This parameter is filled from the NvM: NvMCommon: NvMMultiBlockCallback ECUC parameter
    void (*MultiBlockCallback_pfct)(uint8 ServiceId, NvM_RequestResultType JobResult);

    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2842] Pointer to a callback function which is called upon termination of the job operated on a block within an asynchronous block request
    // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2843] This parameter is filled from the NvM: NvMCommon: NvMRbObserverCallback ECUC parameter
    Std_ReturnType (*ObserverCallback_pfct)(NvM_BlockIdType BlockId, uint8 ServiceId, NvM_RequestResultType JobResult);
} NvM_Prv_Common_tst;

// Structure holding a (persistent Id, block Id) couple of an NvM block
typedef struct
{
    uint16          PersistentId_u16;   // Persistent Id
    NvM_BlockIdType BlockId_u16;        // Block Id
} NvM_Prv_PersId_BlockId_tst;

// TRACE[NVM138] Structure for holding block-specific configuration information
// TRACE[NVM507] This struct is only used for constant data, not for variables -> needs not to go to NvM_Types.h
typedef struct
{
    // ID of this block to be supplied to the MemIf interfaces
    uint16 idBlockMemIf_u16;

    // TRACE[NVM479_Conf] Block length
    uint16 nrBlockBytes_u16;

    // TRACE[NVM035_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMNvramDeviceId ECUC parameter
    uint8 idxDevice_u8;

    // TRACE[NVM480_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMNvBlockNum ECUC parameter
    uint8 nrNvBlocks_u8;

    // TRACE[NVM485_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMRomBlockNum ECUC parameter
    uint8 nrRomBlocks_u8;

    // TRACE[NVM126] Pointer to RAM block data
    // TRACE[NVM482_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMRamBlockDataAddress ECUC parameter
    void *adrRamBlock_pv;

    // TRACE[NVM020] Pointer to ROM block data
    // TRACE[NVM484_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMRomBlockDataAddress ECUC parameter
    const void *adrRomBlock_pcv;

    // TRACE[NVM113] Optionally, a single block callback routine can be configured per block
    // TRACE[NVM467] Pointer to a callback function which is called upon termination of asynchronous single block requests
    // TRACE[NVM330] The actual callback function is referenced via a function pointer
    // TRACE[NVM506_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMSingleBlockCallback ECUC parameter
    Std_ReturnType (*SingleBlockCallback_pfct)(uint8 ServiceId, NvM_RequestResultType JobResult);

    // TRACE[NVM469] Pointer to an initialization callback function which is called whenever default data is required
    // TRACE[NVM352] The actual callback function is referenced via a function pointer
    // TRACE[NVM116_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMInitBlockCallback ECUC parameter
    Std_ReturnType (*InitBlockCallback_pfct)(void);

    // TRACE[NVM540] Pointer to a callback function which is called to let the application copy data from NvM RAM mirror to RAM block
    // TRACE[NVM542] The actual callback function is referenced via a function pointer
    // TRACE[NVM521_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMReadRamBlockFromNvCallback ECUC parameter
    Std_ReturnType (*ReadRamBlockFromNvm_pfct)(void* NvMBuffer);

    // TRACE[NVM539] Pointer to a callback function which is called to let the application copy data from RAM block to NvM RAM mirror
    // TRACE[NVM541] The actual callback function is referenced via a function pointer
    // TRACE[NVM520_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMWriteRamBlockToNvCallback ECUC parameter
    Std_ReturnType (*WriteRamBlockToNvm_pfct)(void* NvMBuffer);

    // TRACE[NVM062_Conf] This corresponds to the NvMBlockManagementType ECUC parameter
    NvM_BlockManagementType BlockManagementType_en;

    // TRACE[NVM477_Conf] This parameter is filled from the NvM: NvMBlockDescriptor: NvMBlockJobPriority ECUC parameter
    uint8 JobPriority_u8;

    // Flags defining special properties of this block (see also NVM_PRV_BLOCK_FLAG_*)
    uint8 stFlags_u8;

} NvM_Prv_BlockDescriptor_tst;

// Enumeration of queue operation results
// TRACE[NVM507] This struct is only used for function-local data -> needs not to go to NvM_Types.h
typedef enum
{
    NVM_PRV_QUEUE_OP_OK = 0,    // Queue operation successfull
    NVM_PRV_QUEUE_FULL,         // Queue operation failed because queue is full
    NVM_PRV_QUEUE_EMPTY         // Queue operation failed because queue is empty
} NvM_Prv_QueueOpResult_ten;

// Enumeration used for signalling the writing of the Config ID block
typedef enum
{
    NVM_PRV_DO_NOT_WRITE_CONFIG_ID,
    NVM_PRV_WRITE_CONFIG_ID_BLOCK_AFTER_READ_ALL,
    NVM_PRV_WRITE_CONFIG_ID_BLOCK_IN_WRITE_ALL
} NvM_Prv_ConfigIdBlockWriteTime_ten;

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

// Configuration-dependent data structures (defined in NvM_Cfg.c)
// ---------------------------------------
#define NVM_START_SEC_CONST_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"
extern const NvM_Prv_PersId_BlockId_tst     NvM_Prv_PersId_BlockId_acst[NVM_PRV_NR_PERSISTENT_IDS];
extern const NvM_Prv_Common_tst             NvM_Prv_Common_cst;
extern const NvM_Prv_BlockDescriptor_tst    NvM_Prv_BlockDescriptors_acst[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_CONST_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

// Main function sub-tasks (defined in NvM_MainFunction+.c)
extern void NvM_Prv_MainFunctionArbitrate(void);
extern void NvM_Prv_MainFunctionJobStart(void);
extern void NvM_Prv_MainFunctionPollResult(void);
extern void NvM_Prv_MainFunctionResultEval(void);

// Queue-related functions (defined in NvM_Queue.c)
extern NvM_Prv_QueueOpResult_ten NvM_Prv_QueueBlockRequest(uint8 idService_u8, NvM_BlockIdType idBlock_u16, uint8 *BlockData_pu8);
extern NvM_Prv_QueueOpResult_ten NvM_Prv_UnqueueBlockRequest(uint8 idQueue_u8);

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

// TRACE[NVM506] Hint: All of the following variables are global and hence accessible via debugger
// TRACE[NVM508] The size of all the following variables can be determined via the standard C sizeof operator

// Common (i.e. not block-specific) states (defined in NvM.c)
#define NVM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"
extern NvM_Prv_MainStates_tst   NvM_Prv_Main_st;
#define NVM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"


// TRACE[NVM135] Administrative block is private (defined in NvM.c)
// ----------------------------------
#define NVM_START_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
extern uint8                    NvM_Prv_stBlock_rAwAM_au8[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"

#define NVM_START_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"
extern uint16                   NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"

#define NVM_START_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"
extern NvM_RequestResultType    NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_NR_BLOCKS]; // TRACE[NVM136] Error/status of last req.
extern uint8                    NvM_Prv_idxDataSet_rAMwA_au8[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"


// Dynamic configuration / Init at layout change variables
// -------------------------------------------------------
#if (NVM_DYNAMIC_CONFIGURATION)
# define NVM_START_SEC_VAR_SAVED_ZONE_8
# include "NvM_Cfg_MemMap.h"
extern boolean                          NvM_Prv_isConfigIdChanged_rMwM_b;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_8
# include "NvM_Cfg_MemMap.h"
#endif

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)

# define NVM_START_SEC_VAR_SAVED_ZONE_16
# include "NvM_Cfg_MemMap.h"
extern uint16                   NvM_Prv_idConfigStored_rMwM_u16;   // RAM block of NvM Config-Id (block #1)
# define NVM_STOP_SEC_VAR_SAVED_ZONE_16
# include "NvM_Cfg_MemMap.h"

# define NVM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
# include "NvM_Cfg_MemMap.h"
extern NvM_Prv_ConfigIdBlockWriteTime_ten   NvM_Prv_ConfigIdBlockWriteTime_en;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
# include "NvM_Cfg_MemMap.h"

#endif

// Explicit synchronization variables
// ----------------------------------
#if (NVM_PRV_HAS_RAM_MIRROR == STD_ON)
# define NVM_START_SEC_VAR_CLEARED_8
# include "NvM_Cfg_MemMap.h"
extern uint8                    NvM_Prv_RamMirror_au8[NVM_PRV_SIZE_RAM_MIRROR];
# define NVM_STOP_SEC_VAR_CLEARED_8
# include "NvM_Cfg_MemMap.h"
#endif

// Queue-related variables
// -----------------------
#define NVM_START_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"
extern uint16                   NvM_Prv_idxBlockStdQueueHead_rAwA_u16;
extern uint16                   NvM_Prv_idxBlockStdQueueTail_rAMwM_u16;
extern uint16                   NvM_Prv_idxBlockImmQueueHead_rAwA_u16;
extern uint16                   NvM_Prv_idxBlockImmQueueTail_rAMwM_u16;
#define NVM_STOP_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"

#define NVM_START_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
extern uint8                    NvM_Prv_nrFreeStdQueueEntries_wAwM_u8;
# if (NVM_JOB_PRIORITIZATION)
extern uint8                    NvM_Prv_nrFreeImmQueueEntries_wAwM_u8;
# endif
#define NVM_STOP_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"

// Saved zone variables
// --------------------
// Variable used to check if saved zone is not lost after a reset
#if (NVM_RB_RAM_INIT_CHECK == NVM_RB_RAM_INIT_CHECK_QUICK)
# define NVM_START_SEC_VAR_SAVED_ZONE_32
# include "NvM_Cfg_MemMap.h"
extern uint32                   NvM_Prv_SavedZoneMarker_u32;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_32
# include "NvM_Cfg_MemMap.h"
#endif

/* NVM_PRV_H */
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
