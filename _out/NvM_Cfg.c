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
 * $Class_____:CT$
 * $Name______:NvM_Cfg$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

// TRACE[NVM321] NvM file containing all configuration parameters which are to be implemented as constants

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "NvM.h"

#include "Rte_NvM.h"

#include "MemIf.h"
// TRACE[NVM089] Check version compatibility of included header files
#if (!defined(MEMIF_AR_RELEASE_MAJOR_VERSION) || (MEMIF_AR_RELEASE_MAJOR_VERSION != NVM_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MEMIF_AR_RELEASE_MINOR_VERSION) || (MEMIF_AR_RELEASE_MINOR_VERSION != NVM_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

// Multi block callback
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern void intNvmMultiBlockOperationCallback(uint8 ServiceId, NvM_RequestResultType JobResult);

// RAM block of NVRAM block DCM_CALIBID
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 DcmDspUds_DID_CALIBID_a[16];

// RAM block of NVRAM block DCM_PD
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 DcmDspUds_DID_PD_a[8];

// ROM block start address of NVRAM block DCM_PD
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 DcmDspUds_DID_PD_ca[8];

// RAM block of NVRAM block DCM_RSCOTSN
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 DcmDspUds_DID_RSCOTSN_a[10];

// ROM block start address of NVRAM block DCM_RSCOTSN
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 DcmDspUds_DID_RSCOTSN_ca[10];

// RAM block of NVRAM block DCM_VIN
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 DcmDspUds_DID_VIN_a[17];

// ROM block start address of NVRAM block DCM_VIN
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 DcmDspUds_DID_VIN_ca[17];

// RAM block of NVRAM block ECUM_CFG_NVM_BLOCK
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 EcuM_Rb_dataShutdownInfo_ast[64];

// RAM block of NVRAM block EpmErr_stErrCntrlNvMBlk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 EpmErr_ErrCntrlFldNvMRamBlk_st[2];

// RAM block of NVRAM block EpmErr_stErrInfoNvMBlk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 EpmErr_stErrInfoFldNvMRamBlk_au32[400];

// ROM block start address of NVRAM block EpmErr_stErrInfoNvMBlk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 EpmErr_stErrInfoFldNvMRomBlk_cst[400];

// RAM block of NVRAM block rba_IoExtCy327_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_IoExtCy327_StcMode_Nvm_Prv_u16[4];

// RAM block of NVRAM block rba_IoSigRtc_StopCounter_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_IoSigRtc_StopCounter_NvM_RAM_Blk_u8[1];

// ROM block start address of NVRAM block rba_IoSigRtc_StopCounter_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 rba_IoSigRtc_NvM_ROM_Blk_cu8[1];

// RAM block of NVRAM block rba_MRly_Diag_StkNvMBlk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MRly_Diag_StkNvMRamBlk_st[8];

// ROM block start address of NVRAM block rba_MRly_Diag_StkNvMBlk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 rba_MRly_Diag_StkNvMRomBlk_cst[8];

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_CSA0[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern const uint8 rba_OsShell_NvmDefaultValue16[2];

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_CSA1[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_CSA2[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_User0[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_User1[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_MultiStackTrace_LifeTimeMaxUsage_User2[2];

// ROM block start address of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_OsShell_LifeTimeRespTimeNvMTable
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_OsShell_LifeTimeRespTimeTable[44];

// RAM block of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core0
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_Runtime_LifeTimeMax_Core0[2];

// ROM block start address of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core0
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core1
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_Runtime_LifeTimeMax_Core1[2];

// ROM block start address of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core1
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// RAM block of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core2
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_Runtime_LifeTimeMax_Core2[2];

// ROM block start address of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core2
// Same ROM block as used in NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0

// Single block callback of NVRAM block rba_SyC_IrrSwOffTrigEngRun_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern Std_ReturnType rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult);

// RAM block of NVRAM block rba_SyC_IrrSwOffTrigEngRun_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_RAM_Blk[1];

// Single block callback of NVRAM block rba_SyC_IrrSwOff_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern Std_ReturnType rba_SyC_ObservationCounters_IrrSwOff_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult);

// RAM block of NVRAM block rba_SyC_IrrSwOff_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_ObservationCounters_IrrSwOff_NvM_RAM_Blk[1];

// RAM block of NVRAM block rba_SyC_States_PostDrive_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_States_PostDrive_Prolongers[1];

// RAM block of NVRAM block rba_SyC_States_PrepareShutdown_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_States_PrepareShutdown_Prolongers[1];

// RAM block of NVRAM block rba_SyC_States_TimeoutHistory_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_States_TimeoutHistory_au8[7];

// RAM block of NVRAM block rba_SyC_States_Wait_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_States_Wait_Prolongers[1];

// RAM block of NVRAM block rba_SyC_User_GlobalScope_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_User_GlobalScope_Prolongers[8];

// RAM block of NVRAM block rba_SyC_User_PostDriveScope_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_User_PostDriveScope_Prolongers[8];

// RAM block of NVRAM block rba_SyC_User_WaitScope_Prolongers_Blk
/* MR12 RULE 8.5 VIOLATION: If we declared this in NvM_Cfg.h, we would effectively re-export this to all NvM users */
extern uint8 rba_SyC_User_WaitScope_Prolongers[8];

/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/

#define NVM_START_SEC_CONST_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"

// Array containing (persistent Id, block Id) couples sorted by ascendant persistent Ids
const NvM_Prv_PersId_BlockId_tst NvM_Prv_PersId_BlockId_acst[NVM_PRV_NR_PERSISTENT_IDS] =
{
    //{PersId, BlockId}
    {44, 10}, // NvMConf_NvMBlockDescriptor_rba_IoExtLib_DrvBlk
    {1800, 29}, // NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownTime_Blk
    {2618, 13}, // NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk
    {2781, 21}, // NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk
    {2965, 24}, // NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core1
    {4019, 7}, // NvMConf_NvMBlockDescriptor_EpmErr_stErrCntrlNvMBlk
    {6563, 4}, // NvMConf_NvMBlockDescriptor_DCM_RSCOTSN
    {6684, 23}, // NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core0
    {14606, 25}, // NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core2
    {18707, 5}, // NvMConf_NvMBlockDescriptor_DCM_VIN
    {19093, 18}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1
    {19220, 17}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0
    {19737, 30}, // NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk
    {20498, 22}, // NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk
    {21397, 2}, // NvMConf_NvMBlockDescriptor_DCM_CALIBID
    {22558, 19}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2
    {23609, 27}, // NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOff_Blk
    {25772, 33}, // NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk
    {27057, 3}, // NvMConf_NvMBlockDescriptor_DCM_PD
    {28036, 32}, // NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk
    {28966, 35}, // NvMConf_NvMBlockDescriptor_rba_SyC_User_PostDriveScope_Prolongers_Blk
    {30244, 1}, // NvMConf_NvMBlockDescriptor_NvM_ConfigId
    {33148, 28}, // NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownCounter_Blk
    {36837, 9}, // NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk
    {41940, 26}, // NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOffTrigEngRun_Blk
    {43120, 11}, // NvMConf_NvMBlockDescriptor_rba_IoExtLib_IniBlk
    {44384, 36}, // NvMConf_NvMBlockDescriptor_rba_SyC_User_WaitScope_Prolongers_Blk
    {45161, 31}, // NvMConf_NvMBlockDescriptor_rba_SyC_States_PrepareShutdown_Prolongers_Blk
    {49490, 20}, // NvMConf_NvMBlockDescriptor_rba_OsShell_LifeTimeRespTimeNvMTable
    {57184, 16}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2
    {60794, 15}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1
    {61670, 8}, // NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk
    {62131, 6}, // NvMConf_NvMBlockDescriptor_ECUM_CFG_NVM_BLOCK
    {62317, 12}, // NvMConf_NvMBlockDescriptor_rba_IoSigRtc_StopCounter_Blk
    {64755, 14}, // NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0
    {65356, 34}, // NvMConf_NvMBlockDescriptor_rba_SyC_User_GlobalScope_Prolongers_Blk
};

// TRACE[NVM028_Conf] Structure containing common configuration options
const NvM_Prv_Common_tst NvM_Prv_Common_cst = {&intNvmMultiBlockOperationCallback, NULL_PTR};

// TRACE[NVM061_Conf] Array containing block descriptors
// TRACE[NVM140] The block descriptor contents are completely determined by configuration
const NvM_Prv_BlockDescriptor_tst NvM_Prv_BlockDescriptors_acst[NVM_PRV_NR_BLOCKS] =
{
    {
        // Block descriptor of NVRAM block NvM_MultiBlock (NvM block ID: 0):
        0, // MemIf block ID (this block is not stored on any memory device)
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        0 // Block flags
    },
    {
        // Block descriptor of NVRAM block NvM_ConfigId (NvM block ID: 1, persistent ID: 30244):
        FeeConf_FeeBlockConfiguration_NvM_ConfigId, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        2, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(NvM_Prv_idConfigStored_rMwM_u16), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_REDUNDANT, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block DCM_CALIBID (NvM block ID: 2, persistent ID: 21397):
        FeeConf_FeeBlockConfiguration_DCM_CALIBID, // MemIf block ID
        16, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(DcmDspUds_DID_CALIBID_a), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block DCM_PD (NvM block ID: 3, persistent ID: 27057):
        FeeConf_FeeBlockConfiguration_DCM_PD, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(DcmDspUds_DID_PD_a), // RAM block data address
        (const void *) &(DcmDspUds_DID_PD_ca), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block DCM_RSCOTSN (NvM block ID: 4, persistent ID: 6563):
        FeeConf_FeeBlockConfiguration_DCM_RSCOTSN, // MemIf block ID
        10, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(DcmDspUds_DID_RSCOTSN_a), // RAM block data address
        (const void *) &(DcmDspUds_DID_RSCOTSN_ca), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block DCM_VIN (NvM block ID: 5, persistent ID: 18707):
        FeeConf_FeeBlockConfiguration_DCM_VIN, // MemIf block ID
        17, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(DcmDspUds_DID_VIN_a), // RAM block data address
        (const void *) &(DcmDspUds_DID_VIN_ca), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block ECUM_CFG_NVM_BLOCK (NvM block ID: 6, persistent ID: 62131):
        FeeConf_FeeBlockConfiguration_ECUM_CFG_NVM_BLOCK, // MemIf block ID
        64, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(EcuM_Rb_dataShutdownInfo_ast), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block EpmErr_stErrCntrlNvMBlk (NvM block ID: 7, persistent ID: 4019):
        FeeConf_FeeBlockConfiguration_EpmErr_stErrCntrlNvMBlk, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(EpmErr_ErrCntrlFldNvMRamBlk_st), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block EpmErr_stErrInfoNvMBlk (NvM block ID: 8, persistent ID: 61670):
        FeeConf_FeeBlockConfiguration_EpmErr_stErrInfoNvMBlk, // MemIf block ID
        400, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(EpmErr_stErrInfoFldNvMRamBlk_au32), // RAM block data address
        (const void *) &(EpmErr_stErrInfoFldNvMRomBlk_cst), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_IoExtCy327_Blk (NvM block ID: 9, persistent ID: 36837):
        FeeConf_FeeBlockConfiguration_rba_IoExtCy327_Blk, // MemIf block ID
        4, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_IoExtCy327_StcMode_Nvm_Prv_u16), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_IoExtLib_DrvBlk (NvM block ID: 10, persistent ID: 44):
        FeeConf_FeeBlockConfiguration_rba_IoExtLib_DrvBlk, // MemIf block ID
        4, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        0 // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_IoExtLib_IniBlk (NvM block ID: 11, persistent ID: 43120):
        FeeConf_FeeBlockConfiguration_rba_IoExtLib_IniBlk, // MemIf block ID
        4, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        0 // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_IoSigRtc_StopCounter_Blk (NvM block ID: 12, persistent ID: 62317):
        FeeConf_FeeBlockConfiguration_rba_IoSigRtc_StopCounter_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        2, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_IoSigRtc_StopCounter_NvM_RAM_Blk_u8), // RAM block data address
        (const void *) &(rba_IoSigRtc_NvM_ROM_Blk_cu8), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_REDUNDANT, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_FIRST_INIT_ALL | NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MRly_Diag_StkNvMBlk (NvM block ID: 13, persistent ID: 2618):
        FeeConf_FeeBlockConfiguration_rba_MRly_Diag_StkNvMBlk, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MRly_Diag_StkNvMRamBlk_st), // RAM block data address
        (const void *) &(rba_MRly_Diag_StkNvMRomBlk_cst), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0 (NvM block ID: 14, persistent ID: 64755):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_CSA0), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1 (NvM block ID: 15, persistent ID: 60794):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_CSA1), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2 (NvM block ID: 16, persistent ID: 57184):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_CSA2), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0 (NvM block ID: 17, persistent ID: 19220):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_User0), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1 (NvM block ID: 18, persistent ID: 19093):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_User1), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2 (NvM block ID: 19, persistent ID: 22558):
        FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_MultiStackTrace_LifeTimeMaxUsage_User2), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_OsShell_LifeTimeRespTimeNvMTable (NvM block ID: 20, persistent ID: 49490):
        FeeConf_FeeBlockConfiguration_rba_OsShell_LifeTimeRespTimeNvMTable, // MemIf block ID
        44, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_OsShell_LifeTimeRespTimeTable), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_Reset_ExtHistBuf_Blk (NvM block ID: 21, persistent ID: 2781):
        FeeConf_FeeBlockConfiguration_rba_Reset_ExtHistBuf_Blk, // MemIf block ID
        80, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        0 // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_Reset_HistBuf_Blk (NvM block ID: 22, persistent ID: 20498):
        FeeConf_FeeBlockConfiguration_rba_Reset_HistBuf_Blk, // MemIf block ID
        16, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        0 // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core0 (NvM block ID: 23, persistent ID: 6684):
        FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core0, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_Runtime_LifeTimeMax_Core0), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core1 (NvM block ID: 24, persistent ID: 2965):
        FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core1, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_Runtime_LifeTimeMax_Core1), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_Runtime_LifeTimeMax_Eep_Core2 (NvM block ID: 25, persistent ID: 14606):
        FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core2, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        1, // Number of ROM blocks
        (void *) &(rba_Runtime_LifeTimeMax_Core2), // RAM block data address
        (const void *) &(rba_OsShell_NvmDefaultValue16), // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_IrrSwOffTrigEngRun_Blk (NvM block ID: 26, persistent ID: 41940):
        FeeConf_FeeBlockConfiguration_rba_SyC_IrrSwOffTrigEngRun_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_RAM_Blk), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        &rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_SB_Cbk, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_IrrSwOff_Blk (NvM block ID: 27, persistent ID: 23609):
        FeeConf_FeeBlockConfiguration_rba_SyC_IrrSwOff_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_ObservationCounters_IrrSwOff_NvM_RAM_Blk), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        &rba_SyC_ObservationCounters_IrrSwOff_NvM_SB_Cbk, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW | NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_ShutdownCounter_Blk (NvM block ID: 28, persistent ID: 33148):
        FeeConf_FeeBlockConfiguration_rba_SyC_ShutdownCounter_Blk, // MemIf block ID
        2, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_ShutdownTime_Blk (NvM block ID: 29, persistent ID: 1800):
        FeeConf_FeeBlockConfiguration_rba_SyC_ShutdownTime_Blk, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) NULL_PTR, // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_RESISTANT_TO_CHANGED_SW // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_States_PostDrive_Prolongers_Blk (NvM block ID: 30, persistent ID: 19737):
        FeeConf_FeeBlockConfiguration_rba_SyC_States_PostDrive_Prolongers_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_States_PostDrive_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_States_PrepareShutdown_Prolongers_Blk (NvM block ID: 31, persistent ID: 45161):
        FeeConf_FeeBlockConfiguration_rba_SyC_States_PrepareShutdown_Prolongers_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_States_PrepareShutdown_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_States_TimeoutHistory_Blk (NvM block ID: 32, persistent ID: 28036):
        FeeConf_FeeBlockConfiguration_rba_SyC_States_TimeoutHistory_Blk, // MemIf block ID
        7, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_States_TimeoutHistory_au8), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_States_Wait_Prolongers_Blk (NvM block ID: 33, persistent ID: 25772):
        FeeConf_FeeBlockConfiguration_rba_SyC_States_Wait_Prolongers_Blk, // MemIf block ID
        1, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_States_Wait_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_User_GlobalScope_Prolongers_Blk (NvM block ID: 34, persistent ID: 65356):
        FeeConf_FeeBlockConfiguration_rba_SyC_User_GlobalScope_Prolongers_Blk, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_User_GlobalScope_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_User_PostDriveScope_Prolongers_Blk (NvM block ID: 35, persistent ID: 28966):
        FeeConf_FeeBlockConfiguration_rba_SyC_User_PostDriveScope_Prolongers_Blk, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_User_PostDriveScope_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
    {
        // Block descriptor of NVRAM block rba_SyC_User_WaitScope_Prolongers_Blk (NvM block ID: 36, persistent ID: 44384):
        FeeConf_FeeBlockConfiguration_rba_SyC_User_WaitScope_Prolongers_Blk, // MemIf block ID
        8, // Block length
        0, // Device index (0: Fee, 1..254: Ea)
        1, // Number of NV blocks
        0, // Number of ROM blocks
        (void *) &(rba_SyC_User_WaitScope_Prolongers), // RAM block data address
        (const void *) NULL_PTR, // ROM block data address
        NULL_PTR, // Single block callback
        NULL_PTR, // Initialization callback
        NULL_PTR, // Explicit sync read callback
        NULL_PTR, // Explicit sync write callback
        NVM_BLOCK_NATIVE, // Block management type
        1, // Job priority (0: Immediate, 1: Standard)
        NVM_PRV_BLOCK_FLAG_SELECT_FOR_READ_ALL | NVM_PRV_BLOCK_FLAG_SELECT_FOR_WRITE_ALL // Block flags
    },
};

#define NVM_STOP_SEC_CONST_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
