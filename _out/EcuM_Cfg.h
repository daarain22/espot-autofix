
/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#ifndef ECUM_CFG_H
#define ECUM_CFG_H

/*****************************************************************************************************
* 									Includes
*****************************************************************************************************/
#include "EcuM_Generated_Types.h"
#include "EcuM_Types.h"

#include "Mcu.h" /* specified in SWS. required for Mcu_ResetType */
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

/*****************************************************************************************************
 *                                   CONFIGURATION PARAMETERS
 ****************************************************************************************************/

#define	ECUM_VERSION_INFO_API	(STD_ON)


#define ECUM_DEV_ERROR_DETECT 	(STD_ON) 


#define ECUM_INCLUDE_DET (STD_ON)


#define ECUM_DEF_BEHAVIOUR_ENABLED (STD_ON)


#define ECUM_CFG_MULTICORE_ENABLED	(STD_ON)








/* todo: configuration parameters for Alarm Clock */
#define ECUM_ALARM_CLOCK_PRESENT    STD_OFF

/*If ECUM_SLEEP_SUPPORT_ENABLE is true all the api's related to sleep will be active else disabled */
#define ECUM_SLEEP_SUPPORT_ENABLE  FALSE 



/* Number of Sleep modes */

#define ECUM_CFG_NUM_SLEEP_MODES  ((uint8)0)


#if ECUM_SLEEP_SUPPORT_ENABLE
#define ECUM_NORMAL_MCU_MODE ((Mcu_ModeType))

typedef	struct
{
	boolean	IsCPUSuspend;      			 	 /*Tells whether CPU is halted in this sleepMode*/
	Mcu_ModeType  EquivalentMcuMode;				/*uint16 should be replaced with McuModeType once it is available*/
	EcuM_WakeupSourceType	WakeupSourceMask;	/*Store the OR-ed value of all the Wkup Soure masks Selected*/
}EcuM_Cfg_dataSleepModeStruct_tst;

#endif

/* Number of OS cores */
#define ECUM_CFG_NUM_OS_CORES	((uint16)3)
    

/* Number of Reset modes */
#define ECUM_CFG_NUM_RESET_MODES	(5U)

/* Number of configured go down caller */
#define ECUM_CFG_GODOWN_CALLER_ARR_LEN	(4U)

/* Number of configured wakeup sources */
#define ECUM_NUM_OF_WKP_SOURCES (5U)

/* Size of the Shutdown Info stack */
#define ECUM_CFG_SHUTDOWN_STACK_SIZE  (8U)
/*
If EcuMRbShutdownInfoStackSize parameter is configured and it is not zero then it will set the ECUM_CFG_NVM_BLOCK_CONFIGURED to TRUE
 and NvM block identifier should be displayed other wise it set the flag to FALSE
*/
#define ECUM_CFG_NVM_BLOCK_CONFIGURED TRUE


#define ECUM_CFG_SLAVE_CORE_TIMEOUT ((uint8)10)

/* The total number of shutdown causes configured */
#define ECUM_CFG_NUM_SHUTDOWN_CAUSE 4
/* As per current implementation this is a fixed value and does not depend upon configuration */
#define ECUM_CFG_LENGTH_OF_HASH		(16)

typedef struct
{
    boolean IsComChannelPresent	;			 /*For checking whether the com channel referance is given or not*/
    uint8 ComChannelReferance;				 /* For Mapping Comm channel as Wakeupsource*/
    Mcu_ResetType   ResetReason;             /*For Mapping the actual reset reason from Mcu Driver to the Wakeup Source*/
    uint16  ValidationTimeout;               /*in multiples of no of mainfunction cycles*/
    boolean IsWakeupSourcePolling;           /*Boolean variable holds whether wakeup source needs polling or not */
    EcuM_WakeupSourceType   WakeupSourceId;  /*uint32 each bit defines a wkp source */
}EcuM_Cfg_dataWkupSrcStruct_tst;

#define ECUM_START_SEC_CONFIG_DATA_8
#include "EcuM_Cfg_MemMap.h"
extern CONST( uint8, ECUM_CONST ) EcuM_Cfg_dataPreCompileHash_au8[ECUM_CFG_LENGTH_OF_HASH];
#define ECUM_STOP_SEC_CONFIG_DATA_8
#include "EcuM_Cfg_MemMap.h"

#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
extern CONST( EcuM_Cfg_dataWkupSrcStruct_tst,  ECUM_CONST)  EcuM_Cfg_idxWakeupSourcesPC_au32[ECUM_NUM_OF_WKP_SOURCES];
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

#if ECUM_SLEEP_SUPPORT_ENABLE
#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
extern CONST( EcuM_Cfg_dataSleepModeStruct_tst  ,  ECUM_CONST)  EcuM_Cfg_idxSleepModes_au32[ECUM_CFG_NUM_SLEEP_MODES];
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
#endif

#define ECUM_START_SEC_CONST_16
#include "EcuM_Cfg_MemMap.h"
#if(ECUM_DEF_BEHAVIOUR_ENABLED == STD_ON)
	extern CONST( uint16, ECUM_CONST) EcuM_Cfg_idxGoDownValidCallerArr_au16[ECUM_CFG_GODOWN_CALLER_ARR_LEN];
#endif
#define ECUM_STOP_SEC_CONST_16
#include "EcuM_Cfg_MemMap.h"

/* All Configured Sleep Modes */
/*  Macros for EcuM Wakeup source type */
#define  ECUM_NO_WKUP_SRC               ((uint32)0)

#define  ECUM_WKUP_SRC_START_BIT_MASK   ((uint32)0x00000001)


/* Unconfigured Wakeup Sources*/
#define  ECUM_UNCONFIGURED_WKP_SOURCES  (~ECUM_KNOWN_WAKEUP_SOURCES)

/* Basic wakeup sources */
#define  ECUM_UNINTENDED_RESET_MSK      (uint32) (  EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET | \
                                                    EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG | \
                                                    EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG | \
                                                    EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER | \
                                                    EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET \
                                         )

/* All configured wakeup sources */
#define  ECUM_KNOWN_WAKEUP_SOURCES      (uint32) (EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER | \
		EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET | \
		EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET | \
		EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG | \
		EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG \
		)

/* All configured wakeup sources with validation timeout */

#define  ECUM_WAKEUP_SOURCES_WITH_VALIDATION     (uint32)(0x00u)


/* All configured wakeup sources without validation timeout */

#define  ECUM_WAKEUP_SOURCES_WITHOUT_VALIDATION     (uint32)(EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER| \
               EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET| \
               EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET| \
               EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG| \
               EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG \
               )


/*Wakeup Source id in Hex*/
#define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_POWER ((EcuM_WakeupSourceType) 0x1u)
#define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_RESET ((EcuM_WakeupSourceType) 0x2u)
#define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_RESET ((EcuM_WakeupSourceType) 0x4u)
#define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_INTERNAL_WDG ((EcuM_WakeupSourceType) 0x8u)
#define EcuMConf_EcuMWakeupSource_ECUM_WKSOURCE_EXTERNAL_WDG ((EcuM_WakeupSourceType) 0x10u)

/*Among the known configured Wakeup mask filtering out the basic five unintended wakeups --> Used in StartupTwo*/
#define  ECUM_NON_BASIC_WKUPS_MSK       ((ECUM_KNOWN_WAKEUP_SOURCES^ECUM_UNINTENDED_RESET_MSK))


/* All configured EcuMFlexUser--> Symbolic name is generated for EcuMFlexUser*/
#define	EcuMConf_EcuMFlexUserConfig_EcuMFlexUserConfig_rba_SyC	((uint16)32770)
#define	EcuMConf_EcuMFlexUserConfig_EcuMFlexUserConfig_0	((uint16)0)
#define	EcuMConf_EcuMFlexUserConfig_EcuMFlexUserConfig_1	((uint16)1)
#define	EcuMConf_EcuMFlexUserConfig_EcuMFlexUserConfig_2	((uint16)2)
#define	EcuMConf_EcuMFlexUserConfig_EcuMFlexUserConfig_3	((uint16)3)


/* All configured Reset Modes--> Symbolic name is generated for EcuMResetModeId*/
#define	EcuMConf_EcuMResetMode_ECUM_RESET_MCU	((EcuM_ResetType)0)
#define	EcuMConf_EcuMResetMode_ECUM_RESET_WDGM	((EcuM_ResetType)1)
#define	EcuMConf_EcuMResetMode_ECUM_RESET_IO	((EcuM_ResetType)2)
#define	EcuMConf_EcuMResetMode_ECUM_RESET_DCM	((EcuM_ResetType)3)
#define	EcuMConf_EcuMResetMode_ECUM_RESET_RBA_RESET	((EcuM_ResetType)4)


/* All configured EcuMShutdownCauses--> Symbolic name is generated for EcuMShutdownCauseId*/
#define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_UNKNOWN    ((EcuM_ShutdownCauseType)0)
#define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_ECU_STATE    ((EcuM_ShutdownCauseType)1)
#define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_WDGM    ((EcuM_ShutdownCauseType)2)
#define EcuMConf_EcuMShutdownCause_ECUM_CAUSE_DCM    ((EcuM_ShutdownCauseType)3)

#endif /*ECUM_CFG_H*/
