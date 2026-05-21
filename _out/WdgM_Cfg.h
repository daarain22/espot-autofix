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


#ifndef WDGM_CFG_H
#define WDGM_CFG_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

/*[WDGMFCK] The module shall include Rte_WdgM_Type.h*/
#include "SchM_WdgM_Type.h"
#include "Os.h"
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif




#include "WdgIf.h"
#if (!defined(WDGIF_AR_RELEASE_MAJOR_VERSION) || (WDGIF_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_AR_RELEASE_MINOR_VERSION) || (WDGIF_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif

/*
 *********************************************************************************************************
 * Defines/Macros
 *********************************************************************************************************
*/

#define WDGM_VARIANT_POST_BUILD                                      (2)
#define WDGM_DEADLINE_TIMEOUT_DETECT                                 (STD_ON)
#define WDGM_DEV_ERROR_DETECT                                        (STD_ON)
#define WDGM_RTE_DISABLED                                            (STD_OFF)
#define WDGM_RB_DEBUG_OPTION_ENABLED                                 (STD_ON)
#define WDGM_DEFENSIVE_BEHAVIOR                                      (STD_ON)
#define WDGM_DEM_ALIVE_SUPERVISION_REPORT                            (STD_OFF)
#define WDGM_IMMEDIATE_RESET                                         (STD_OFF)
#define WDGM_OFF_MODE_ENABLED                                        (STD_OFF)
#define WDGM_VERSION_INFO_API                                        (STD_ON)
#define WDGM_PRV_C_ZERO                                              (0)
#define WDGM_PRV_C_ONE                                               (1)
#define WDGM_PRV_C_TWO                                               (2)
#define WDGM_INVALID_WDGIF_DEVICE_INDEX                              (4)
#define WDGM_INVALID_DEM_EVENT_ID                                    (0)
#define WDGM_INVALID_TIMER_ID                                        ((CounterType)(0))

#define WDGM_NO_OF_WATCHDOGS                                         (4)
#define WDGM_NO_OF_EXTERNAL_CALLER_IDENTIFIERS                       (3)
#define WDGM_NO_OF_SUPERVISED_ENTITIES                               ((WdgM_SupervisedEntityIdType)(1))
#define WDGM_NO_OF_CHECKPOINTS                                       ((WdgM_CheckpointIdType)(4))
#define WDGM_NO_OF_DISTINCT_CHECKPOINTS                              ((WdgM_CheckpointIdType)(4))
#define WDGM_MAX_DEADLINE_SUPERVISIONS                               (4)


#define WDGM_RB_MAX_SUPERVISEDENTITYID                               ((WdgM_SupervisedEntityIdType)(255))
#define WDGM_RB_MAX_CHECKPOINTID                                     ((WdgM_CheckpointIdType)(255))
#define WDGM_RB_DEFAULT_EXPIREDLOCATION                              ((uint8)0)


/*Enable this to STD_ON if your use case does not involve WdgM_MainFunction being pre-empted by WdgM_SetMode vice versa.*/
#define WDGM_LOCK_DISABLE_FOR_DGS                                    (STD_ON)


/* Symbolic names for Supervised Entities */
#define WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw       ((WdgM_SupervisedEntityIdType)(0))

/* Symbolic names for CheckPoint Identifiers */
#define WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_Bg                 ((WdgM_CheckpointIdType)(0))
#define WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_1ms                ((WdgM_CheckpointIdType)(1))
#define WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_10ms               ((WdgM_CheckpointIdType)(2))
#define WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_2Bg                ((WdgM_CheckpointIdType)(3))

/* Symbolic names for Watchdog instances */
#define WdgMConf_WdgMWatchdog_WdgMWatchdog_Cpu0                      (WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu0)
#define WdgMConf_WdgMWatchdog_WdgMWatchdog_Cpu1                      (WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu1)
#define WdgMConf_WdgMWatchdog_WdgMWatchdog_Cpu2                      (WdgIfConf_WdgIfDevice_WdgIfDevice_Cpu2)
#define WdgMConf_WdgMWatchdog_WdgMWatchdog_Safety                    (WdgIfConf_WdgIfDevice_WdgIfDevice_Safety)

/* WdgMSupervisionCycle Definitions [ms] */
#define WDGM_INVALID_SUPERVISION_CYCLE                               ((uint32)(0))
#define WDGM_SUPERVISION_CYCLE_0                                     ((uint32)(10))


/*PBVC method of configuration is not used. Thus noo macros are defined for EcuM*/

/* Timer interface selection for Deadline supervision */
#define     WDGM_RB_DEADLINE_TIMER_SELECTION_NONE     (0)
#define     WDGM_RB_DEADLINE_TIMER_SELECTION_MCU      (1)
#define     WDGM_RB_DEADLINE_TIMER_SELECTION_OS       (2)


#define WDGM_RB_DEADLINE_TIMER_SELECTION WDGM_RB_DEADLINE_TIMER_SELECTION_MCU




/*
***************************************************************************************************
* Type definitions
***************************************************************************************************
*/

typedef uint8 WdgM_ModeType;
typedef uint8 WdgM_LocalStatusType;
typedef uint8 WdgM_GlobalStatusType;


typedef struct
{
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)  NoOfDeadlineSupervision;
    P2VAR(uint16,WDGM_VAR_FAST_CLEARED_16,WDGM_APPL_DATA)PtrToDeadlineIndices;
}WdgM_CheckpointDynType;

typedef struct
{
	CONSTP2VAR(WdgM_CheckpointDynType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED, WDGM_APPL_DATA)PtrToCheckpointDyn;
}WdgM_CheckpointType;

typedef struct
{
    VAR(uint8,WDGM_VAR_FAST_CLEARED_8)					FailedAliveSupervisionRefCycleCtr; 				/* To track the failed reference cycles of SE*/
    VAR(uint8,WDGM_VAR_FAST_CLEARED_8)					FailedAliveSupervisionRefCycleTol;   /* Configuration Value to be copied at Mode change of WdgM from WdgM_LocalStatusParams. */
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)			        IndividualSupervisionCycleCtr;        /* To track the supervision cycles of SE*/
    VAR(uint32,WDGM_VAR_FAST_CLEARED_32)				IndividualAliveUpdateCtr;    /* To track the alivecounter of SE*/
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)				AliveSupervisionIdx;
    VAR(WdgM_LocalStatusType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)  	NewLocalStatus;
    VAR(WdgM_LocalStatusType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)  	OldLocalStatus;			 /* Only to be updated in WdgM_MainFunction after current Monitoring Status is reported to RTE */
}WdgM_SupervisedEntityDynType;

typedef struct
{
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                      NoOfCheckpoint;
    VAR(boolean,WDGM_VAR_FAST_CLEARED_BOOLEAN)   	      PartionEnabled;
    VAR(CounterType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)	      TimerId;
    VAR(ApplicationType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)    OsApplicationId;
    P2CONST( WdgM_CheckpointType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED,WDGM_APPL_DATA)PtrToCheckpoint;
    CONSTP2VAR(WdgM_SupervisedEntityDynType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED, WDGM_APPL_DATA)PtrToSupervisedEntityDyn;
}WdgM_SupervisedEntityType;

/*TRACE[WDGM085] All the resources required for Alive Monitoring */
typedef struct
{
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                                   MinMargin;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                                   MaxMargin;
    VAR(WdgM_CheckpointIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)           AliveSupervisionCheckpointId;
    VAR(WdgM_SupervisedEntityIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)     SupervisedEntityId;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                                   ExpectedAliveIndications;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                                   SupervisionReferenceCycle;
}WdgM_AliveSupervisionType;

/*TRACE[WDGM293] All the resources required for Deadline Monitoring */
typedef struct
{
    VAR(WdgM_CheckpointIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)       StartCheckpointId;
    VAR(WdgM_CheckpointIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)       StopCheckpointId;
    VAR(WdgM_SupervisedEntityIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED) SupervisedEntityId;
    VAR(TickType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)                    DeadlineMin;
    VAR(TickType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)                    DeadlineMax;
}WdgM_DeadlineSupervisionType;

typedef struct
{
    VAR(uint8,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)                       FailedAliveSupervisionRefCycleTol;
    VAR(WdgM_SupervisedEntityIdType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED) SupervisedEntityId;
}WdgM_LocalStatusParamsType;

typedef struct
{
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)                   TriggerConditionValue;
    VAR(uint8,WDGM_VAR_FAST_CLEARED_8)                     DeviceIdx;
    VAR(WdgIf_ModeType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED)  WdgMode;
}WdgM_TriggerType;

typedef struct
{
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)  ExpiredSupervisionCycleTol;
    VAR(Rte_ModeType_WdgMSupervisionCycle,WDGM_VAR_FAST_CLEARED_UNSPECIFIED) SchMWdgMSupervisionCycle;
    VAR(uint32,WDGM_VAR_FAST_CLEARED_32) SupervisionCycle;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)  NoOfAliveSupervision;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)  NoOfDeadlineSupervision;
    VAR(uint16,WDGM_VAR_FAST_CLEARED_16)  NoOfLocalStatusParams;
    VAR(uint8,WDGM_VAR_FAST_CLEARED_8)    NoOfTrigger;
    P2CONST(WdgM_AliveSupervisionType,WDGM_VAR_FAST_UNSPECIFIED,WDGM_APPL_CONST)PtrToAliveSupervision;
    P2CONST(WdgM_DeadlineSupervisionType,WDGM_VAR_FAST_UNSPECIFIED,WDGM_APPL_CONST)PtrToDeadlineSupervision;
    P2CONST(WdgM_LocalStatusParamsType,WDGM_VAR_FAST_UNSPECIFIED,WDGM_APPL_CONST)PtrToLocalStatusParams;
    P2CONST(WdgM_TriggerType,WDGM_VAR_FAST_UNSPECIFIED,WDGM_APPL_CONST)PtrToTrigger;
}WdgM_PrvModeType;

/* WDGM029 */
typedef struct
{
    VAR(WdgM_ModeType,WDGM_VAR_FAST_UNSPECIFIED)               InitialMode;
    VAR(WdgM_ModeType,WDGM_VAR_FAST_UNSPECIFIED)               SleepMode;
    VAR(uint8,WDGM_VAR_FAST_8)                                 NoOfMode;
#if((WDGM_DEM_ALIVE_SUPERVISION_REPORT) == (STD_ON))
    VAR(Dem_EventIdType,WDGM_VAR_FAST_UNSPECIFIED)             ErrorImproperCaller;
    VAR(Dem_EventIdType,WDGM_VAR_FAST_UNSPECIFIED)             ErrorMonitoring;
    VAR(Dem_EventIdType,WDGM_VAR_FAST_UNSPECIFIED)             ErrorSetMode;
#else /*WDGM_DEM_ALIVE_SUPERVISION_REPORT*/
    VAR(uint16,WDGM_VAR_FAST_16)				    ErrorImproperCaller;
    VAR(uint16,WDGM_VAR_FAST_16)			            ErrorMonitoring;
    VAR(uint16,WDGM_VAR_FAST_16)			            ErrorSetMode;
#endif /*WDGM_DEM_ALIVE_SUPERVISION_REPORT*/
	CONSTP2VAR(TickType, WDGM_VAR_FAST_UNSPECIFIED, WDGM_APPL_DATA)PtrToRunningCounterValue;
	CONSTP2VAR(uint16, WDGM_VAR_FAST_UNSPECIFIED, WDGM_APPL_DATA)PtrToDeadlineIndices;
    P2CONST(WdgM_PrvModeType,WDGM_VAR_FAST_UNSPECIFIED,WDGM_APPL_CONST)PtrToMode;
}WdgM_ConfigType;

/*
***************************************************************************************************
* External declaration
***************************************************************************************************
*/

#define WDGM_START_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

extern CONST(uint16, WDGM_CONST_FAST_UNSPECIFIED) WdgM_CallerIds[3];
extern CONST(WdgM_CheckpointType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_Checkpoint[4];
extern CONST(WdgM_SupervisedEntityType, WDGM_CONST_FAST_UNSPECIFIED) WdgM_SupervisedEntity[1];

#define WDGM_STOP_SEC_CONFIG_DATA_FAST_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"


#define WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

/*TRACE[WDGM240] The Alive Counters of each Checkpoint shall be available for debugging */
/*TRACE[WDGM241] The Alive Counters of each Checkpoint shall be available for debugging */
/*TRACE[WDGM242] The Alive Counters of each Checkpoint shall be available for debugging */
/*TRACE[WDGM238] The local supervision status of each SE is available for debugging*/
extern VAR(WdgM_CheckpointDynType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED) WdgM_CheckpointDyn[4];
extern VAR(WdgM_SupervisedEntityDynType, WDGM_VAR_FAST_CLEARED_UNSPECIFIED) WdgM_SupervisedEntityDyn[1];

#define WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

LOCAL_INLINE WdgM_SupervisedEntityIdType WdgM_Prv_ComplementSeId_to_Inl(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID);

LOCAL_INLINE Std_ReturnType WdgM_Prv_PbCfgCheck_tu8_Inl(P2CONST(WdgM_ConfigType, AUTOMATIC, WDGM_APPL_CONST)configPtr_tcpst);


/************************************************************************************************************************
* Name              :   WdgM_Prv_ComplementSeId_to_Inl
* Description       :   returns 1's complement of the SEID passed as argument.
* Parameters[in]    :   SEID
* Limitations       :   None
* Return Value      :   WdgM_SupervisedEntityIdType
************************************************************************************************************************/
LOCAL_INLINE WdgM_SupervisedEntityIdType WdgM_Prv_ComplementSeId_to_Inl(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID)
{
    return (((WdgM_SupervisedEntityIdType)(0xFF)) - SEID);
}


/************************************************************************************************************************
* Name              :   WdgM_Prv_PbCfgCheck_tu8_Inl
* Description       :   Perfoms sanity checks for POSTBUILD configurations
* Parameters[in]    :   configPtr_tcpst
* Limitations       :   None
* Return Value      :   Std_ReturnType
************************************************************************************************************************/
LOCAL_INLINE Std_ReturnType WdgM_Prv_PbCfgCheck_tu8_Inl(P2CONST(WdgM_ConfigType, AUTOMATIC, WDGM_APPL_CONST)configPtr_tcpst)
{
    VAR(Std_ReturnType,AUTOMATIC) returnStatus_tu8 = E_OK;

    VAR(uint8,AUTOMATIC) idx_u8;
    VAR(uint16,AUTOMATIC) modeIdx_u16;
    VAR(uint16,AUTOMATIC) svIdx_u16;

    if(configPtr_tcpst->NoOfMode < WDGM_PRV_C_ONE)
        returnStatus_tu8 = E_NOT_OK;
    else if(configPtr_tcpst->InitialMode >= configPtr_tcpst->NoOfMode)
        returnStatus_tu8 = E_NOT_OK;
    else if(configPtr_tcpst->SleepMode >= configPtr_tcpst->NoOfMode)
        returnStatus_tu8 = E_NOT_OK;
    else
    {
        for(modeIdx_u16 = WDGM_PRV_C_ZERO; (returnStatus_tu8 != E_NOT_OK)&&(modeIdx_u16 < configPtr_tcpst->NoOfMode); modeIdx_u16++)
        {
            switch(configPtr_tcpst->PtrToMode[modeIdx_u16].SupervisionCycle)
            {				
				case  WDGM_SUPERVISION_CYCLE_0 :
				      break;
                default:
	                  returnStatus_tu8 = E_NOT_OK;
	                  break;
            }

            if(configPtr_tcpst->PtrToMode[modeIdx_u16].NoOfDeadlineSupervision > WDGM_MAX_DEADLINE_SUPERVISIONS)
            {
                 returnStatus_tu8 = E_NOT_OK;
            }

            for(svIdx_u16 = WDGM_PRV_C_ZERO; (returnStatus_tu8 != E_NOT_OK)&&(svIdx_u16 < configPtr_tcpst->PtrToMode[modeIdx_u16].NoOfAliveSupervision); svIdx_u16++)
            {
                if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToAliveSupervision[svIdx_u16].SupervisionReferenceCycle < WDGM_PRV_C_ONE)
                {
                    returnStatus_tu8 = E_NOT_OK;
                }
                else if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToAliveSupervision[svIdx_u16].AliveSupervisionCheckpointId >= WDGM_NO_OF_DISTINCT_CHECKPOINTS)
                {
                    returnStatus_tu8 = E_NOT_OK;
                }
                else if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToAliveSupervision[svIdx_u16].MinMargin >
                        configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToAliveSupervision[svIdx_u16].ExpectedAliveIndications)
                {
                    returnStatus_tu8 = E_NOT_OK;
                }
                else
                {
                	if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToAliveSupervision[svIdx_u16].SupervisedEntityId >= WDGM_NO_OF_SUPERVISED_ENTITIES)
                	{
                    	returnStatus_tu8 = E_NOT_OK;
                    }
                }
            }

            for(svIdx_u16 = WDGM_PRV_C_ZERO; (returnStatus_tu8 != E_NOT_OK)&&(svIdx_u16 < configPtr_tcpst->PtrToMode[modeIdx_u16].NoOfDeadlineSupervision); svIdx_u16++)
            {
                if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToDeadlineSupervision[svIdx_u16].DeadlineMin >=
                    configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToDeadlineSupervision[svIdx_u16].DeadlineMax)
                {
                    returnStatus_tu8 = E_NOT_OK;
                }
                else if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToDeadlineSupervision[svIdx_u16].StopCheckpointId >= WDGM_NO_OF_DISTINCT_CHECKPOINTS)
                {
                     returnStatus_tu8 = E_NOT_OK;
                }
                else if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToDeadlineSupervision[svIdx_u16].StartCheckpointId >= WDGM_NO_OF_DISTINCT_CHECKPOINTS)
                {
                     returnStatus_tu8 = E_NOT_OK;
                }
                else
                {
                	if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToDeadlineSupervision[svIdx_u16].SupervisedEntityId >= WDGM_NO_OF_SUPERVISED_ENTITIES)
                	{
                     	returnStatus_tu8 = E_NOT_OK;
                    }
                }
            }

            for(idx_u8 = WDGM_PRV_C_ZERO; (returnStatus_tu8 != E_NOT_OK)&&(idx_u8 < configPtr_tcpst->PtrToMode[modeIdx_u16].NoOfTrigger); idx_u8++)
            {
                if(configPtr_tcpst->PtrToMode[modeIdx_u16].PtrToTrigger[idx_u8].TriggerConditionValue < WDGM_PRV_C_ONE)
                {
                    returnStatus_tu8 = E_NOT_OK;
                }
            }
        }
    }

    return returnStatus_tu8;
}


#endif /* WDGM_CFG_H */

