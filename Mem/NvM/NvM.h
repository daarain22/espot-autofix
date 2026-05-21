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
 * $Name______:NvM$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

// TRACE[NVM077] Header file specifying all public NvM APIs

#ifndef NVM_H
#define NVM_H

// TRACE[NVM001_PI] Publish module IDs
#define NVM_VENDOR_ID                   (6)
#define NVM_MODULE_ID                   (20)
#define NVM_INSTANCE_ID                 (0)

// TRACE[NVM001_PI] Publish Autosar versions
#define NVM_AR_RELEASE_MAJOR_VERSION    (4)
#define NVM_AR_RELEASE_MINOR_VERSION    (0)
#define NVM_AR_RELEASE_REVISION_VERSION (2)

// TRACE[NVM001_PI] Publish software versions
#define NVM_SW_MAJOR_VERSION            (6)
#define NVM_SW_MINOR_VERSION            (0)
#define NVM_SW_PATCH_VERSION            (0)

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "Rte_NvM_Type.h"

#include "NvM_Types.h"

// TRACE[NVM553] Make pre-compile time configuration accessible via public header
#include "NvM_Cfg.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// Service IDs
#define NVM_SERVICE_ID_INIT                             (0u) // TRACE[NVM447]
#define NVM_SERVICE_ID_SET_DATA_INDEX                   (1u) // TRACE[NVM448]
#define NVM_SERVICE_ID_GET_DATA_INDEX                   (2u) // TRACE[NVM449]
#define NVM_SERVICE_ID_SET_BLOCK_PROTECTION             (3u) // TRACE[NVM450]
#define NVM_SERVICE_ID_GET_ERROR_STATUS                 (4u) // TRACE[NVM451]
#define NVM_SERVICE_ID_SET_RAM_BLOCK_STATUS             (5u) // TRACE[NVM453]
#define NVM_SERVICE_ID_READ_BLOCK                       (6u) // TRACE[NVM454]
#define NVM_SERVICE_ID_WRITE_BLOCK                      (7u) // TRACE[NVM455]
#define NVM_SERVICE_ID_RESTORE_BLOCK_DEFAULTS           (8u) // TRACE[NVM456]
#define NVM_SERVICE_ID_ERASE_NV_BLOCK                   (9u) // TRACE[NVM457]
#define NVM_SERVICE_ID_CANCEL_WRITE_ALL                (10u) // TRACE[NVM458]
#define NVM_SERVICE_ID_INVALIDATE_NV_BLOCK             (11u) // TRACE[NVM459]
#define NVM_SERVICE_ID_READ_ALL                        (12u) // TRACE[NVM460]
#define NVM_SERVICE_ID_WRITE_ALL                       (13u) // TRACE[NVM461]
#define NVM_SERVICE_ID_MAIN_FUNCTION                   (14u) // TRACE[NVM464]
#define NVM_SERVICE_ID_GET_VERSION_INFO                (15u) // TRACE[NVM452]
#define NVM_SERVICE_ID_CANCEL_JOBS                     (16u) // TRACE[NVM535]
#define NVM_SERVICE_ID_JOB_END_NOTIFICATION            (17u) // TRACE[NVM462]
#define NVM_SERVICE_ID_JOB_ERROR_NOTIFICATION          (18u) // TRACE[NVM463]
#define NVM_SERVICE_ID_SET_BLOCK_LOCK_STATUS           (19u) // TRACE[NVM548]
// #define NVM_PRV_SERVICE_ID_MAINTAIN_BLOCK          (249u) // Redundant block maintenance service ID (currently defined in NvM_Prv.h)
#define NVM_RB_GET_BLOCK_ID                           (250u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2840]
#define NVM_SERVICE_ID_RB_FIRST_INIT_ALL              (251u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2826]
#define NVM_SERVICE_ID_RB_GET_ACTIVE_SERVICE          (252u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2827]
#define NVM_SERVICE_ID_RB_GET_NV_BLOCK_LENGTH         (253u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2791]
#define NVM_SERVICE_ID_RB_INIT_AFTER_READ_ALL         (254u) // INIT_AFTER_READ_ALL and REMOVE_NON_RESISTANT have the same service ID as they are perfomed together.  Note: REMOVE_NON_RESISTANT service ID is deprecated. INIT_AFTER_READ_ALL service ID should be used instead.
#define NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT        (254u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787]  Note: REMOVE_NON_RESISTANT service ID is deprecated. INIT_AFTER_READ_ALL service ID should be used instead.
#define NVM_SERVICE_ID_RB_GET_STATUS                  (255u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2750]

// Bit masks for state information in the administrative blocks
// - TRACE[NVM128] State of the permanent RAM block
#define NVM_BLOCK_STATE_RAM_VALID           (0x01u) // TRACE[NVM132] RAM block is valid
                                                    // TRACE[NVM133] (invalid = !valid)
#define NVM_BLOCK_STATE_RAM_CHANGED         (0x02u) // RAM block is changed
#define NVM_BLOCK_STATE_RAM_MASK            (0x03u) // RAM block attribute mask
#define NVM_BLOCK_STATE_RAM_VALID_CHANGED   (0x03u) // RAM block is valid and changed
// - TRACE[NVM054] Write protection
#define NVM_BLOCK_STATE_WRITE_PROT          (0x08u) // Block is write protected

// Bit masks for errors helpful during debugging
#define NVM_E_WRITE_PROTECTED               (0x10u) // A modify operation requested for a write protected block
#define NVM_E_INTEGRITY_FAILED              (0x20u) // MemIf reports block-inconsistent for a read request
#define NVM_E_REQ_FAILED                    (0x40u) // The requested NvM service failed for this block
#define NVM_E_QUEUE_OVERFLOW                (0x80u) // A service is requested but NvM queue is full

// DET Error IDs
#define NVM_E_PARAM_BLOCK_ID            (0x0Au) // TRACE[NVM023]
#define NVM_E_PARAM_BLOCK_TYPE          (0x0Bu) // TRACE[NVM023]
#define NVM_E_PARAM_BLOCK_DATA_IDX      (0x0Cu) // TRACE[NVM023]
#define NVM_E_PARAM_ADDRESS             (0x0Du) // TRACE[NVM023]
#define NVM_E_PARAM_DATA                (0x0Eu) // TRACE[NVM023]
#define NVM_E_PARAM_POINTER             (0x0Fu) // TRACE[NVM023]
#define NVM_E_NOT_INITIALIZED           (0x14u) // TRACE[NVM586]
#define NVM_E_BLOCK_PENDING             (0x15u) // TRACE[NVM587]
#define NVM_E_BLOCK_CONFIG              (0x18u) // TRACE[NVM590]
// TRACE[NVM024] Additional DET errors that are detected because of specific implementation
#define NVM_E_SINGLE_BLOCK_SERVICE_ID   (0xFBu) // Unknown/invalid single block service ID
#define NVM_E_PRV_JOB_ID                (0xFCu) // Unknown/unexpected NvM-internal job ID (NvM_Prv_Main_st.idActiveJob_rMwM_en)
#define NVM_E_MEMIF_JOB_RESULT          (0xFDu) // Invalid MemIf job result
#define NVM_E_JOB_RESULT                (0xFEu) // Unexpected job result

// Definitions for giving special block IDs some semantics
#define NVM_RB_FIRST_USER_BLOCK    (2u) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2848] ID of the first NvM user block

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2801] Function-like macro for retrieving the configured Nv-block length of an NvM block
#define NVM_RB_GET_NV_BLOCK_LENGTH(NvMBlockName) NVM_CFG_NV_BLOCK_LENGTH_##NvMBlockName  // NvMBlockName is the configured NvM block name

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

/* Variable definitions:*
 * ---------------------*/

// Queues variables
#define NVM_START_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
extern uint8 NvM_Rb_minNrFreeStdQueueEntries_u8;
# if (NVM_JOB_PRIORITIZATION)
extern uint8 NvM_Rb_minNrFreeImmQueueEntries_u8;
# endif
#define NVM_STOP_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"

// Variable saving blocks' errors (useful for debugging)
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2811] public block specific production error array
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2812] public summary production errors' variable (index # 0)
#define NVM_START_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"
extern uint8 NvM_Rb_stBlockErrors_au8[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"

/* Function definitions: synchronous requests *
 * ------------------------------------------ */

#define NVM_START_SEC_CODE
#include "NvM_Cfg_MemMap.h"

// TRACE[NVM447] Service for resetting all internal variables
extern void NvM_Init(void);

// TRACE[NVM448] Service for setting the DataIndex of a dataset NVRAM block
extern Std_ReturnType NvM_SetDataIndex(NvM_BlockIdType BlockId, uint8 DataIndex);

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2840] Service to get the NvM block ID using the persistent ID input parameter
extern Std_ReturnType NvM_Rb_GetBlockId(uint16 PersistentId, NvM_BlockIdType *BlockIdPtr);

// TRACE[NVM449] Service for getting the currently set DataIndex of a dataset NVRAM block
extern Std_ReturnType NvM_GetDataIndex(NvM_BlockIdType BlockId, uint8 *DataIndexPtr);

// TRACE[NVM450] Service for setting/resetting the write protection for a NV block
extern Std_ReturnType NvM_SetBlockProtection(NvM_BlockIdType BlockId, boolean ProtectionEnabled);

// TRACE[NVM451] Service to read the block dependent error/status information
extern Std_ReturnType NvM_GetErrorStatus(NvM_BlockIdType BlockId, NvM_RequestResultType *RequestResultPtr);

// TRACE[NVM453] Service for setting the RAM block status of an NVRAM block
extern Std_ReturnType NvM_SetRamBlockStatus(NvM_BlockIdType BlockId, boolean BlockChanged);

// TRACE[NVM548] Service for setting the lock status of a permanent RAM block of an NVRAM block
extern void NvM_SetBlockLockStatus(NvM_BlockIdType BlockId, boolean BlockLocked);

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2827] Service to read the ID of the currently active service of the NVRAM manager
extern Std_ReturnType NvM_Rb_GetActiveService(uint8 *ServiceIdPtr);

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2791] Service for getting the configured NV block length in bytes of an NvM block
extern Std_ReturnType NvM_Rb_GetNvBlockLength(NvM_BlockIdType BlockId, uint16 *NvBlockLengthPtr);

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2750] Service to read the overall status of the NVRAM manager
extern Std_ReturnType NvM_Rb_GetStatus(NvM_Rb_StatusType *StatusPtr);

#if (NVM_VERSION_INFO_API == STD_ON)
// TRACE[NVM286] The function NvM_GetVersionInfo shall be pre compile time configurable by the configuration parameter NvMVersionInfoApi.
// TRACE[NVM650] The function NvM_GetVersionInfo shall be configurable On/Off by the configuration parameter NvMVersionInfoApi.
// TRACE[NVM452] Service to get the version information of the NvM module.
extern void NvM_GetVersionInfo(Std_VersionInfoType* VersionInfoPtr);
#endif

/* Function definitions: asynchronous single block requests *
 * -------------------------------------------------------- */

// TRACE[NVM454] Service to copy the data of the NV block to its corresponding RAM block
extern Std_ReturnType NvM_ReadBlock(NvM_BlockIdType BlockId, void *NvM_DstPtr);

// TRACE[NVM455] Service to copy the data of the RAM block to its corresponding NV block
extern Std_ReturnType NvM_WriteBlock(NvM_BlockIdType BlockId, const void *NvM_SrcPtr);

// TRACE[NVM456] Service to restore the default data to its corresponding RAM block
extern Std_ReturnType NvM_RestoreBlockDefaults(NvM_BlockIdType BlockId, void *NvM_DstPtr);

// TRACE[NVM457] Service to erase a NV block
extern Std_ReturnType NvM_EraseNvBlock(NvM_BlockIdType BlockId);

// TRACE[NVM459] Service to invalidate a NV block
extern Std_ReturnType NvM_InvalidateNvBlock(NvM_BlockIdType BlockId);

/* Function definitions: asynchronous multi block requests *
 * ------------------------------------------------------- */

// TRACE[NVM460] Initiates a multi block read request
extern void NvM_ReadAll(void);

// TRACE[NVM461] Initiates a multi block write request
extern void NvM_WriteAll(void);

// TRACE[NVM458] Service to cancel a running NvM_WriteAll request
extern void NvM_CancelWriteAll(void);

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2826] Service to trigger a multi block (re-) initialization operation
extern void NvM_Rb_FirstInitAll(void);

/* Scheduled functions *
 * ------------------- */

// TRACE[NVM464] Service for performing the processing of the NvM jobs
extern void NvM_MainFunction(void);

#define NVM_STOP_SEC_CODE
#include "NvM_Cfg_MemMap.h"

/* NVM_H */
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
