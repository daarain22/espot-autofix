/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fee$
 * $Class_____:HT$
 * $Name______:Fee_Cfg$
 * $Variant___:AR40.6.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef FEE_CFG_H
#define FEE_CFG_H

#include "Fls.h"

#define FEE_PRESENT   1

/* For Fee test purposes only */
#define FEE_PRV_DEBUGGING FALSE
#define FEE_SIMULATION_ACTIVE FALSE
/* *********************************************************************************************************************
 *
 * Description: This configuration is to enable and disable the availability of the variable which gives hint on how much bytes
 * free bytes available in D-flash. The veriable can be used  only for seeing the status of the free bytes using INCA tool
 * Application should not use this veriable for taking any decision.
 * TRUE : The veriable is available for INCA measurement
 * FALSE : The veriable won't be available INCA for measurement
 ******************************************************************************************************************** */
#define FEE_PRV_FREEBYTES_INDFLASH  FALSE


/* *********************************************************************************************************************
 * SWS Item:        FEE039_Conf
 * Container Name:  FeeGeneral
 * Description:     Container for general parameters. These parameters are not specific to a block.
 ******************************************************************************************************************** */
#define FEE_VENDOR_ID                   6 /* BOSCH */
#define FEE_MODULE_ID                   21 /* Module ID of Fee */
#define FEE_INSTANCE_ID                 0 /* Instance ID */

/* Fee Software Version in BASD is Fee / AR40.6.0.1 */
#define FEE_SW_MAJOR_VERSION            6
#define FEE_SW_MINOR_VERSION            0
#define FEE_SW_PATCH_VERSION            1

/* Fee is compatible with Autosar 4.0Rev2 */
#define FEE_AR_RELEASE_MAJOR_VERSION    4
#define FEE_AR_RELEASE_MINOR_VERSION    0
#define FEE_AR_RELEASE_REVISION_VERSION 2

/* *********************************************************************************************************************
 * SWS Item:        FEE111_Conf
 * Name:            FeeDevErrorDetect
 * Description:     Pre-processor switch to enable and disable development error detection.
 *                  true: Development error detection enabled.
 *                  false: Development error detection disabled.
 * Multiplicity:    1
 * Type:            EcucBooleanParamDef
 ********************************* ********************************************************************************** */
#define FEE_DEV_ERROR_DETECT        TRUE

/* *********************************************************************************************************************
 * SWS Item:        FEE152_Conf
 * Name:            FeeIndex
 * Description:     Specifies the InstanceId of this module instance. If only one instance is present it shall have
 *                  the Id 0.
 * Multiplicity:    1
 * Type:            EcucIntegerParamDef
 * Range:           0 .. 254
  ******************************************************************************************************************* */
#define FEE_FEEINDEX      1

/* *********************************************************************************************************************
 * SWS Item:        FEE112_Conf
 * Name:            FeeNvmJobEndNotification
 * Description:     Mapped to the job end notification routine provided by the upper layer module
 *                  (NvM_JobEndNotification).
 *                  This tag has no effect. Job end and job error notifications must be configured block wise
 *                  if necessary via FeeRbCallbackEnd and FeeRbCallbackError.
 * Multiplicity:    0 .. 1
 * Type:            EcucFunctionNameDef
  ******************************************************************************************************************* */
#define FEE_NVM_JOB_END_NOTIFICATION    NULL_PTR

/* *********************************************************************************************************************
 * SWS Item:        FEE113_Conf
 * Name:            FeeNvmJobErrorNotification
 * Description:     Mapped to the job error notification routine provided by the upper layer module
 *                  (NvM_JobErrorNotification).
 *                  This tag has no effect. Job end and job error notifications must be configured block wise
 *                  if necessary via FeeRbCallbackEnd and FeeRbCallbackError.
 * Multiplicity:    0 .. 1
 * Type:            EcucFunctionNameDef
  ******************************************************************************************************************* */
#define FEE_NVM_JOB_ERROR_NOTIFICATION  NULL_PTR

/* *********************************************************************************************************************
 * SWS Item:        FEE114_Conf
 * Name:            FeePollingMode
 * Description:     Pre-processor switch to enable and disable the polling mode for this module.
 *                  true:  Polling mode enabled, callback functions (provided to FLS module) disabled.
 *                  false: Polling mode disabled, callback functions (provided to FLS module) enabled.
 * Multiplicity:    1
 * Type:            EcucBooleanParamDef
  ******************************************************************************************************************* */
#define FEE_POLLING_MODE  TRUE

/* *********************************************************************************************************************
 * SWS Item:        FEE119_Conf
 * Name:            FeeSetModeSupported
 * Description:     Compiler switch to enable/disable the 'SetMode' functionality of the FEE module.
 *                  TRUE: SetMode functionality supported / code present,
 *                  FALSE: SetMode functionality not supported / code not present. Note: This configuration setting has
 *                  to be consistent with that of all underlying flash device drivers (configuration parameter
 *                  FlsSetModeApi).
 * Multiplicity:    1
 * Type:            EcucBooleanParamDef
  ******************************************************************************************************************* */
#define FEE_SET_MODE_SUPPORTED  FALSE

/* *********************************************************************************************************************
 * SWS Item:        FEE115_Conf
 * Name:            FeeVersionInfoApi
 * Description:     Pre-processor switch to enable / disable the API to read out the modules version information.
 *                  true:  Version info API enabled.
 *                  false: Version info API disabled.
 * Multiplicity:    1
 * Type:            EcucBooleanParamDef
  ******************************************************************************************************************* */
#define FEE_VERSION_INFO_API    FALSE

/* *********************************************************************************************************************
 * SWS Item:        FEE116_Conf
 * Name:            FeeVirtualPageSize
 * Description:     The size in bytes to which logical blocks shall be aligned.
 * Multiplicity:    1
 * Type:            EcucIntegerParamDef
 * Range:           0 .. 65535
  ******************************************************************************************************************* */
#define FEE_VIRTUAL_PAGE_SIZE   8

/* *********************************************************************************************************************
 * Additional defines, needed by Fee, not specified by Autosar but Bosch specific!
 *
 *                                                       **     **
 *                                                      * *     * *
 *                                                     *  *******  *
 *                                                     *  *     *  *
 *                                                     *  *******  *
 *                                                      * *     * *
 *                                                       **     **
 *
 ******************************************************************************************************************* */

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbMaintainRedundantBlocks
 * Description:     Pre-processor switch to enable / disable the API to maintain the redundant blocks.
 *                  true:  Maintain function enabled.
 *                  false: Maintain function disabled.
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_MAINTAIN        TRUE

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbReadForce
 * Description:     Pre-processor switch to enable and disable read force function.
 *                  true:  Read force function enabled.
 *                  false: Read force function disabled.
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_READ_FORCE        FALSE

/* *********************************************************************************************************************
 * SWS Item:        RB add-on
 * Name:            FeeRbAddonsCCAS
 * Description:     Pre-processor switch to enable and disable addons for CCAS which are realised is an adapter:
 *                  - rba_FeeAddOnAS_EnterStopMode
 *                  - rba_FeeAddOnAS_WriteAdr
 *                  - rba_FeeAddOnAS_ForcedRead
 *                  Hint: for the usage of the rba_FeeAddOnAS_ForcedRead functionality, the Fee configuration tag
 *                        "FeeRbReadForce" needs to be activated as well.
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_ADDONS_CCAS        FALSE

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbActSurvivalEval
 * Description:     Pre-processor switch to enable or disable an additional block specific reorganization for unknown
 *                  blocks with an active survival setting ("FeeRbSurvival") in the medium.
 *                  true:  Feature enabled  ("block specific afterburner" on for blocks with active survival setting).
 *                  false: Feature disabled ("block specific afterburner" off for blocks with active survival setting).
 *                  Hint:  If activated, this block will be overtaken independent from the "FeeRbActUnknownBlockReorg"
 *                         setting ("general afterburner").
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_ACT_SURVIVAL_EVAL  TRUE

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbActUnknownBlockReorg
 * Description:     Pre-processor switch to enable or disable an additional reorganization for any unknown block in
 *                  the medium.
 *                  true:  Feature enabled  ("general afterburner" on for all unknown blocks).
 *                  false: Feature disabled ("general afterburner" off for all unknown blocks).
 *                  Hints: If activated, all unknown blocks will be overtaken independent from the "FeeRbActSurvivalEval"
 *                         setting ("block specific afterburner").
 *                         If deactivated and with active survival evaluation ("FeeRbActSurvivalEval" == TRUE),
 *                         only blocks with an active survival setting ("FeeRbSurvival" == TRUE) will be overtaken.
 *                         Only the CB (Customer Block) is allowed to enable this feature, because this is affecting the
 *                         thresholds of the sector reorganization to a special safety level. It must be deactivated
 *                         for the ASW!
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_ACT_UNKNOWN_BLOCK_REORG   FALSE

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbActUnknownBlockReorgCacheSize
 * Description:     Pre-processor switch to enable or disable an additional optimisation in sector reorganization
 *                  for any unknown block in the medium.
 *                  This feature fastens the sector reorganisation for unknown blocks (Global after burner feature) by
 *                  scanning the sector and building up a cache for unknown block. Each unknown block requires 6 bytes
 *                  information in the cache, 4 bytes for address and 2 bytes for FEE index.
 *                  For best performance project must allocate enough cache size to store information of all unknown blocks.
 *                  For example, if a project has 250 unknown blocks in CB then at least 250*6 = 1500bytes to be allocated.
 *                  Default value is for 300 unknown blocks, which is 300*6=1800bytes.
 *                  Using the configured size the size of the array is generated.
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_ACT_UNKNOWN_BLOCK_CACHE_SIZE   0

/* *********************************************************************************************************************
 * SWS Item:        Conf
 * Name:            FeeRbActEraseSuspension
 * Description:     Pre-processor switch to enable or disable erase suspension feature of Ti devices.
 *                  true:  Erase suspension enabled.
 *                  false: Erase suspension disabled.
 * Multiplicity:    0
 * Type:            EcucBooleanParamDef
 ******************************************************************************************************************** */
#define FEE_RB_ACT_ERASE_SUSPENSION      FALSE

/* ******************************************************************************************************************
   ******************************************** FeePublishedInformation *********************************************
   ****************************************************************************************************************** */

/* FEE117_Conf: FeeBlockOverhead {FEE_BLOCK_OVERHEAD}
 * Management overhead per logical block in bytes.
 * Note:
 * If the management overhead depends on the block size or block location a formula has to be provided that allows the
 * configurator to calculate the management overhead correctly.
 * Type:    EcucIntegerParamDef
 * Range:   0 .. 65535 */
#define FEE_BLOCK_OVERHEAD          14

/* FEE070_Conf: FeeMaximumBlockingTime {FEE_MAXIMUM_BLOCKING_TIME}
 * The maximum time the FEE module's API routines shall be blocked (delayed) by internal operations.
 * Note:
 * Internal operations in that case means operations that are not explicitly invoked from the upper layer module but
 * need to be handled for proper operation of this module or the underlying memory driver.
 * Type:    EcucFloatParamDef
 * Range:   0.0 .. Inf */
#define FEE_MAXIMUM_BLOCKING_TIME   5

/* FEE118_Conf: FeePageOverhead {FEE_PAGE_OVERHEAD}
 * Management overhead per page in bytes.
 * Note:
 * If the management overhead depends on the block size or block location a formula has to be provided that allows the
 * configurator to calculate the management overhead correctly.
 * Type:    EcucIntegerParamDef
 * Range:   0 .. 65535 */
#define FEE_PAGE_OVERHEAD           0

/* *********************************************************************************************************************
 * Additional defines, needed by Fee, not specified by Autosar but Bosch specific!
 *
 *                                                       **     **
 *                                                      * *     * *
 *                                                     *  *******  *
 *                                                     *  *     *  *
 *                                                     *  *******  *
 *                                                      * *     * *
 *                                                       **     **
 *
  ******************************************************************************************************************* */

/* ******************************************************************************************************************
   *************************************** Fee internally used configuration ****************************************
   ****************************************************************************************************************** */

#define FEE_ROB_FEATURE_ACTIVE       TRUE  /* Fee Robustness Feature active for any of the configured blocks */
#define FEE_NO_FALLBACK_ACTIVE       FALSE  /* Fee NoFallback feature active for any of the configured blocks */
#define FEE_FAST_CACHE_INIT_ACTIVE   TRUE  /* Fast cache initialization */
#define FEE_HEADER_RECHECK_ACTIVE    FALSE   /* Header Recheck for flash types with undefined erase patterns */
#define FEE_ROBUST_PROG_ACTIVE       TRUE   /* Robust programming feature setting */

/* Threshold calculation*/
#define FEE_REQUIRED_FREE_SPACE_BEFORE_SOFT_SR    235939  /* FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = Min sector size + 1 = 131072 byte + 1) * 1,5 * 1,2 */
#define FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR    157296  /* FEE_REQUIRED_FREE_SPACE_BEFORE_HARD_SR = Min sector size + 1 = 131072 byte + 1 * 1,2 */

#define FEE_PAGES_USED_BY_BLK_HEADER        		2 			/* Number of pages which are used to store the blockheader */
#define FEE_FREE_BYTES_AFTER_HEADER         		2  			/* Number of data bytes behind the blockheader */
#define FEE_SEC_HEADER_SIZE                 		96          			/* Size of the sector header */

#define FEE_NUM_BLOCKS                      		68  						/* Number of FeeBlocks */
#define FEE_RB_ACT_UNKNOWN_BLK_CACHE_ARRAY_SIZE     0 /* Number of unknown blocks that can be transfered/checked in one iteration of unknown block sector reorganisation (Global After burner feature) */
#define FEE_MAX_RD_WR_COMP_RETRIES          		3  			/* Number of retries in case of an error (Compare / Read / Write) */
#define FEE_LL_PAGEBUFFSIZE                 		1024  					/* Size of the internal page buffer  */
#define FEE_CPU_TYPE_TI_DEVICE              		FALSE

#define FEE_CACHE_INIT_VALUE                		0xCAFEAFFE          			/* Init value for the cache */
#define FEE_CACHE_TMP_INVALID_VALUE         		0xAFFECAFE          	/* Update start value for the cache (:= there might be an entry available
                                                                   in the flash which can be found via "manual search") */

/* ******************************************************************************************************************
   ******************************************* Generate FLASH configuration *****************************************
   ****************************************************************************************************************** */
#define FEE_PAGE_LEN                        8 /* Configured virtual page size or phys. page */
#define FEE_FASTMODE_ALIGNMENT              8 /* Necessary address alignment to write in FastMode */
#define FEE_ERASE_PATTERN                   0

/* DFLASH configuration for uC MCU_RB_IFX_UC1_DEV4_B */
/* ******************************************* Configuration of sector 0 ******************************************** */
#define FEE_PHYS_SEC_START0  0xAF000000
#define FEE_PHYS_SEC_END0    0xaf01ffff
#define FEE_LOG_SEC_START0   (FEE_PHYS_SEC_START0+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END0     FEE_PHYS_SEC_END0

/* ******************************************* Configuration of sector 1 ******************************************** */
#define FEE_PHYS_SEC_START1  0xAF020000
#define FEE_PHYS_SEC_END1    0xaf03ffff
#define FEE_LOG_SEC_START1   (FEE_PHYS_SEC_START1+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END1     FEE_PHYS_SEC_END1

/* ******************************************* Configuration of sector 2 ******************************************** */
#define FEE_PHYS_SEC_START2  0xAF040000
#define FEE_PHYS_SEC_END2    0xaf05ffff
#define FEE_LOG_SEC_START2   (FEE_PHYS_SEC_START2+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END2     FEE_PHYS_SEC_END2

/* ******************************************* Configuration of sector 3 ******************************************** */
#define FEE_PHYS_SEC_START3  0xAF060000
#define FEE_PHYS_SEC_END3    0xaf07ffff
#define FEE_LOG_SEC_START3   (FEE_PHYS_SEC_START3+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END3     FEE_PHYS_SEC_END3

/* ******************************************* Configuration of sector 4 ******************************************** */
#define FEE_PHYS_SEC_START4  0xAF080000
#define FEE_PHYS_SEC_END4    0xaf09ffff
#define FEE_LOG_SEC_START4   (FEE_PHYS_SEC_START4+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END4     FEE_PHYS_SEC_END4

/* ******************************************* Configuration of sector 5 ******************************************** */
#define FEE_PHYS_SEC_START5  0xAF0A0000
#define FEE_PHYS_SEC_END5    0xaf0bffff
#define FEE_LOG_SEC_START5   (FEE_PHYS_SEC_START5+FEE_SEC_HEADER_SIZE)
#define FEE_LOG_SEC_END5     FEE_PHYS_SEC_END5

#define FEE_NUM_FLASH_BANKS_AVAILABLE  6      /* Number of sectors which are available by the HW */


/* ******************************************************************************************************************
   ******************************************* Defines for accessing blocks *****************************************
   ****************************************************************************************************************** */
/* Defines for all configured blocks which should be used by the upperlaying modules (NvM, ...) to access their blocks via the Fee APIs */
#define FeeConf_FeeBlockConfiguration_rba_IoExtLib_DrvBlk                                         0
#define FeeConf_FeeBlockConfiguration_rba_SyC_ShutdownTime_Blk                                    1
#define FeeConf_FeeBlockConfiguration_rba_MRly_Diag_StkNvMBlk                                     2
#define FeeConf_FeeBlockConfiguration_rba_Reset_ExtHistBuf_Blk                                    3
#define FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core1                           4
#define FeeConf_FeeBlockConfiguration_EpmErr_stErrCntrlNvMBlk                                     5
#define FeeConf_FeeBlockConfiguration_SLmpCtl_Oil                                                 6
#define FeeConf_FeeBlockConfiguration_GlbDa_Block                                                 7
#define FeeConf_FeeBlockConfiguration_CrCData                                                     8
#define FeeConf_FeeBlockConfiguration_DCM_RSCOTSN                                                 9
#define FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core0                           10
#define FeeConf_FeeBlockConfiguration_DRVPRGSWT                                                   11
#define FeeConf_FeeBlockConfiguration_rba_Runtime_LifeTimeMax_Eep_Core2                           12
#define FeeConf_FeeBlockConfiguration_FactoryData                                                 13
#define FeeConf_FeeBlockConfiguration_APP                                                         14
#define FeeConf_FeeBlockConfiguration_I15031                                                      15
#define FeeConf_FeeBlockConfiguration_TrbCh_OffsLrn                                               16
#define FeeConf_FeeBlockConfiguration_Airbg                                                       17
#define FeeConf_FeeBlockConfiguration_DCM_VIN                                                     18
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1              19
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0              20
#define FeeConf_FeeBlockConfiguration_rba_SyC_States_PostDrive_Prolongers_Blk                     21
#define FeeConf_FeeBlockConfiguration_rba_Reset_HistBuf_Blk                                       22
#define FeeConf_FeeBlockConfiguration_DCM_CALIBID                                                 23
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2              24
#define FeeConf_FeeBlockConfiguration_CBData2                                                     25
#define FeeConf_FeeBlockConfiguration_rba_SyC_IrrSwOff_Blk                                        26
#define FeeConf_FeeBlockConfiguration_rba_SyC_States_Wait_Prolongers_Blk                          27
#define FeeConf_FeeBlockConfiguration_DynTst_Dia                                                  28
#define FeeConf_FeeBlockConfiguration_DCM_PD                                                      29
#define FeeConf_FeeBlockConfiguration_SLmpCtl_OilStatic                                           30
#define FeeConf_FeeBlockConfiguration_EnvramState                                                 31
#define FeeConf_FeeBlockConfiguration_rba_SyC_States_TimeoutHistory_Blk                           32
#define FeeConf_FeeBlockConfiguration_rba_SyC_User_PostDriveScope_Prolongers_Blk                  33
#define FeeConf_FeeBlockConfiguration_NvM_ConfigId                                                34
#define FeeConf_FeeBlockConfiguration_RunIn                                                       35
#define FeeConf_FeeBlockConfiguration_rba_SyC_ShutdownCounter_Blk                                 36
#define FeeConf_FeeBlockConfiguration_CLTHAUTOSTRT                                                37
#define FeeConf_FeeBlockConfiguration_rba_IoExtCy327_Blk                                          38
#define FeeConf_FeeBlockConfiguration_QSCACTREEP                                                  39
#define FeeConf_FeeBlockConfiguration_Veh_Swt                                                     40
#define FeeConf_FeeBlockConfiguration_EngECU                                                      41
#define FeeConf_FeeBlockConfiguration_rba_SyC_IrrSwOffTrigEngRun_Blk                              42
#define FeeConf_FeeBlockConfiguration_BRKDD                                                       43
#define FeeConf_FeeBlockConfiguration_rba_IoExtLib_IniBlk                                         44
#define FeeConf_FeeBlockConfiguration_Diag_Data                                                   45
#define FeeConf_FeeBlockConfiguration_FCACTKHEP                                                   46
#define FeeConf_FeeBlockConfiguration_rba_SyC_User_WaitScope_Prolongers_Blk                       47
#define FeeConf_FeeBlockConfiguration_rba_SyC_States_PrepareShutdown_Prolongers_Blk               48
#define FeeConf_FeeBlockConfiguration_BRKVD                                                       49
#define FeeConf_FeeBlockConfiguration_SSwtSDat                                                    50
#define FeeConf_FeeBlockConfiguration_rba_OsShell_LifeTimeRespTimeNvMTable                        51
#define FeeConf_FeeBlockConfiguration_UStbyDia                                                    52
#define FeeConf_FeeBlockConfiguration_SupplyMem                                                   53
#define FeeConf_FeeBlockConfiguration_Envram                                                      54
#define FeeConf_FeeBlockConfiguration_AvsNoPostDrive                                              55
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2               56
#define FeeConf_FeeBlockConfiguration_DFES_Clear                                                  57
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1               58
#define FeeConf_FeeBlockConfiguration_ThrVlv_OffsLrn                                              59
#define FeeConf_FeeBlockConfiguration_EpmErr_stErrInfoNvMBlk                                      60
#define FeeConf_FeeBlockConfiguration_ECUM_CFG_NVM_BLOCK                                          61
#define FeeConf_FeeBlockConfiguration_rba_IoSigRtc_StopCounter_Blk                                62
#define FeeConf_FeeBlockConfiguration_BGFETH_FLDEV                                                63
#define FeeConf_FeeBlockConfiguration_CoVeh                                                       64
#define FeeConf_FeeBlockConfiguration_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0               65
#define FeeConf_FeeBlockConfiguration_EEPData2                                                    66
#define FeeConf_FeeBlockConfiguration_rba_SyC_User_GlobalScope_Prolongers_Blk                     67


/* ******************************************************************************************************************
   ********************************** External declarations, provided by/to Fee *************************************
   ****************************************************************************************************************** */
extern void EepAdapt_JobFinished (void);	/* FEE098 */
extern void EepAdapt_JobError (void); /* FEE099 */


#endif /* FEE_CFG_H */
