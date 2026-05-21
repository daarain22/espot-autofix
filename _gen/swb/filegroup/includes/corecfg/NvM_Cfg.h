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
 * $Class_____:HT$
 * $Name______:NvM_Cfg$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

// TRACE[NVM552] Header file specifying NvM pre-compile time configuration parameters

#ifndef NVM_CFG_H
#define NVM_CFG_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

// TRACE[NVM491_Conf] Enables/disables some APIs which are related to NvM API configuration classes
#define NVM_API_CONFIG_CLASS (NVM_API_CONFIG_CLASS_3)

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2803] Enables/disables the notification of BswM about the current status of the multiblock job
#define NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION (0u)

// TRACE[NVM492_Conf] ID representing the currently configured block layout
#define NVM_COMPILED_CONFIG_ID (1u)

// TRACE[NVM497_Conf] Enables/disables the dynamic configuration management handling by the NvM_ReadAll request
#define NVM_DYNAMIC_CONFIGURATION (1u)

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2787] Enables/disables enhanced configuration
#define NVM_RB_REMOVE_NON_RESISTANT_BLOCKS (0u)

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2893] Enables/disables the initialization of blocks
#define NVM_RB_INIT_AT_LAYOUT_CHANGE (0u)

// TRACE[NVM493_Conf] Maximum number of bytes which shall be processed within one cycle of job processing
#define NVM_CRC_NUM_OF_BYTES (2u)

// TRACE[NVM495_Conf] Enables/disables development error detection
#define NVM_DEV_ERROR_DETECT (1u)

// TRACE[NVM496_Conf] Enables/disables switching memory drivers to fast mode during performing NvM_ReadAll/NvM_WriteAll
#define NVM_DRV_MODE_SWITCH (0u)

// TRACE[NVM498_Conf] Enables/disables job prioritization handling
#define NVM_JOB_PRIORITIZATION (0u)

// TRACE[NVM540_Conf] Defines the cycle time in seconds of the periodic calling of NvM main function
#define NVM_MAIN_FUNCTION_CYCLE_TIME (0.01u)

// TRACE[NVM500_Conf] Callback routine indicating termination of each asynchronous multi block requests
#define NVM_MULTI_BLOCK_CALLBACK (intNvmMultiBlockOperationCallback)

// TRACE[NVM501_Conf] Enables/disables polling mode in NvM (disables/enables callback functions for lower layers)
#define NVM_POLLING_MODE (1u)

// TRACE[NVM518_Conf] Number of retries for mirror operations before postponing the current job
#define NVM_REPEAT_MIRROR_OPERATIONS (0u)

// TRACE[NVM502_Conf] Enables/disables the NvM_SetRamBlockStatus API
#define NVM_SET_RAM_BLOCK_STATUS_API (1u)

// TRACE[NVM503_Conf] Number of queue entries for the immediate priority job queue
#define NVM_SIZE_IMMEDIATE_JOB_QUEUE (2u)

// TRACE[NVM504_Conf] Number of queue entries for the standard job queue
#define NVM_SIZE_STANDARD_JOB_QUEUE (5u)

// TRACE[NVM505_Conf] Enables/disables the NvM_GetVersionInfo API
#define NVM_VERSION_INFO_API (0u)

// RAM Mirror definitions
#define NVM_PRV_HAS_RAM_MIRROR  STD_OFF
#define NVM_PRV_SIZE_RAM_MIRROR (0u)


// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2870] The implementation of the maintenance operation is done as if this feature were configurable.
#define NVM_PRV_MAINTAIN_REDUNDANT_BLOCKS (STD_ON) // Enables/disables the maintenance of redundant blocks (internal definition)

// RAM (re-)intialization definitions
#define NVM_RB_RAM_INIT_CHECK   (NVM_RB_RAM_INIT_CHECK_NONE) // TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2786] Defines the behavior of NvM module when saved RAM zone is lost
#define NVM_RB_RAM_INIT_CHECK_NONE  (0u) // NvM blocks RAM status bits are initialized with default values. Saved RAM zone is considered lost.
#define NVM_RB_RAM_INIT_CHECK_QUICK (1u) // NvM blocks RAM status bits are not initialized. Only blocks with INVLAID RAM bit have their RAM blocks filled in with Nv data during NvM_ReadAll.

// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2849] ID of the last NvM user block
#define NVM_CFG_LAST_USER_BLOCK (36u)

// Additional internal helper definitions
#define NVM_PRV_FIRST_USED_BLOCK (1u)
#define NVM_PRV_NR_BLOCKS (37u)
#define NVM_PRV_NR_PERSISTENT_IDS (36u)

// ---------------------------------------------------------------------------------------------------------------------
// TRACE[NVM481_Conf] IDs for all configured blocks
// ---------------------------------------------------------------------------------------------------------------------

#define NvMConf_NvMBlockDescriptor_NvM_MultiBlock (0u)
#define NvMConf_NvMBlockDescriptor_NvM_ConfigId (1u)
#define NvMConf_NvMBlockDescriptor_DCM_CALIBID (2u)
#define NvMConf_NvMBlockDescriptor_DCM_PD (3u)
#define NvMConf_NvMBlockDescriptor_DCM_RSCOTSN (4u)
#define NvMConf_NvMBlockDescriptor_DCM_VIN (5u)
#define NvMConf_NvMBlockDescriptor_ECUM_CFG_NVM_BLOCK (6u)
#define NvMConf_NvMBlockDescriptor_EpmErr_stErrCntrlNvMBlk (7u)
#define NvMConf_NvMBlockDescriptor_EpmErr_stErrInfoNvMBlk (8u)
#define NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk (9u)
#define NvMConf_NvMBlockDescriptor_rba_IoExtLib_DrvBlk (10u)
#define NvMConf_NvMBlockDescriptor_rba_IoExtLib_IniBlk (11u)
#define NvMConf_NvMBlockDescriptor_rba_IoSigRtc_StopCounter_Blk (12u)
#define NvMConf_NvMBlockDescriptor_rba_MRly_Diag_StkNvMBlk (13u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0 (14u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1 (15u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2 (16u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0 (17u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1 (18u)
#define NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2 (19u)
#define NvMConf_NvMBlockDescriptor_rba_OsShell_LifeTimeRespTimeNvMTable (20u)
#define NvMConf_NvMBlockDescriptor_rba_Reset_ExtHistBuf_Blk (21u)
#define NvMConf_NvMBlockDescriptor_rba_Reset_HistBuf_Blk (22u)
#define NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core0 (23u)
#define NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core1 (24u)
#define NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core2 (25u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOffTrigEngRun_Blk (26u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_IrrSwOff_Blk (27u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownCounter_Blk (28u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_ShutdownTime_Blk (29u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk (30u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_States_PrepareShutdown_Prolongers_Blk (31u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk (32u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk (33u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_User_GlobalScope_Prolongers_Blk (34u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_User_PostDriveScope_Prolongers_Blk (35u)
#define NvMConf_NvMBlockDescriptor_rba_SyC_User_WaitScope_Prolongers_Blk (36u)


// ---------------------------------------------------------------------------------------------------------------------
// Nv-Blocks' lengths for all configured blocks
// ---------------------------------------------------------------------------------------------------------------------

#define NVM_CFG_NV_BLOCK_LENGTH_NvM_MultiBlock (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_NvM_ConfigId (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_DCM_CALIBID (16u)
#define NVM_CFG_NV_BLOCK_LENGTH_DCM_PD (8u)
#define NVM_CFG_NV_BLOCK_LENGTH_DCM_RSCOTSN (10u)
#define NVM_CFG_NV_BLOCK_LENGTH_DCM_VIN (17u)
#define NVM_CFG_NV_BLOCK_LENGTH_ECUM_CFG_NVM_BLOCK (64u)
#define NVM_CFG_NV_BLOCK_LENGTH_EpmErr_stErrCntrlNvMBlk (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_EpmErr_stErrInfoNvMBlk (400u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_IoExtCy327_Blk (4u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_IoExtLib_DrvBlk (4u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_IoExtLib_IniBlk (4u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_IoSigRtc_StopCounter_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MRly_Diag_StkNvMBlk (8u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_OsShell_LifeTimeRespTimeNvMTable (44u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_Reset_ExtHistBuf_Blk (80u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_Reset_HistBuf_Blk (16u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_Runtime_LifeTimeMax_Eep_Core0 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_Runtime_LifeTimeMax_Eep_Core1 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_Runtime_LifeTimeMax_Eep_Core2 (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_IrrSwOffTrigEngRun_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_IrrSwOff_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_ShutdownCounter_Blk (2u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_ShutdownTime_Blk (8u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_States_PostDrive_Prolongers_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_States_PrepareShutdown_Prolongers_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_States_TimeoutHistory_Blk (7u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_States_Wait_Prolongers_Blk (1u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_User_GlobalScope_Prolongers_Blk (8u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_User_PostDriveScope_Prolongers_Blk (8u)
#define NVM_CFG_NV_BLOCK_LENGTH_rba_SyC_User_WaitScope_Prolongers_Blk (8u)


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
