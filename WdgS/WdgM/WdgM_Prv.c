/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\WdgM$
 * $Class_____:C$
 * $Name______:WdgM_Prv$
 * $Variant___:AR40.5.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "WdgM_Prv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define WDGM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

P2CONST(WdgM_ConfigType,WDGM_VAR_FAST_CLEARED_UNSPECIFIED,WDGM_APPL_CONST) WdgM_ConfigSetPtr;

#define WDGM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
#include "WdgM_Cfg_MemMap.h"

VAR(boolean, WDGM_VAR_FAST_CLEARED_BOOLEAN) WdgM_AliveSupervisionActive;

#define WDGM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_VAR_FAST_CLEARED_8
#include "WdgM_Cfg_MemMap.h"

VAR(uint8, WDGM_VAR_FAST_CLEARED_8) WdgM_Mode;

#define WDGM_STOP_SEC_VAR_FAST_CLEARED_8
#include "WdgM_Cfg_MemMap.h"

#define WDGM_START_SEC_VAR_CLEARED_16
#include "WdgM_Cfg_MemMap.h"

VAR(uint16, WDGM_VAR_CLEARED_16) WdgM_ExpiredSupervisionCycleCtr;

#define WDGM_STOP_SEC_VAR_CLEARED_16
#include "WdgM_Cfg_MemMap.h"

#if((WDGM_DEV_ERROR_DETECT) == (STD_ON))
#define WDGM_START_SEC_VAR_CLEARED_32
#include "WdgM_Cfg_MemMap.h"

VAR(uint32, WDGM_VAR_CLEARED_32) WdgM_MainFunction_Cnt_u32;  /* This variable is used only for debug purpose. */

#define WDGM_STOP_SEC_VAR_CLEARED_32
#include "WdgM_Cfg_MemMap.h"
#endif /*((WDGM_DEV_ERROR_DETECT) == (STD_ON))*/

#define WDGM_START_SEC_VAR_SLOW_INIT_BOOLEAN
#include "WdgM_Cfg_MemMap.h"

VAR(boolean, WDGM_VAR_SLOW_INIT_BOOLEAN) WdgM_Prv_FirstDeactivation_b = TRUE;

#define WDGM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
#include "WdgM_Cfg_MemMap.h"

#if((WDGM_RB_DEBUG_OPTION_ENABLED) == (STD_ON))
#define WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

VAR(WdgM_Rb_FirstExpiredEntityInfo_tst, WDGM_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED) WdgM_Rb_FirstExpiredEntityInfo_st;

#define WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"
#endif  /*(WDGM_RB_DEBUG_OPTION_ENABLED == STD_ON)*/

#define WDGM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

/* TRACE[WDGM349] Implementation of non-initialized RAM location, stored as a double-inverse value */
VAR(WdgM_SupervisedEntityIdType, WDGM_VAR_POWER_ON_CLEARED_UNSPECIFIED) WdgM_FirstExpiredSupervisedEntityId;
VAR(WdgM_SupervisedEntityIdType, WDGM_VAR_POWER_ON_CLEARED_UNSPECIFIED) WdgM_FirstExpiredSupervisedEntityId_Comp;

#define WDGM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "WdgM_Cfg_MemMap.h"

#if((WDGM_RB_DEBUG_OPTION_ENABLED) == (STD_ON))
#define WDGM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
#include "WdgM_Cfg_MemMap.h"

VAR(uint8, WDGM_VAR_FAST_POWER_ON_CLEARED_8) WdgM_Rb_FirstExpiredEntity_Cnt_u8;

#define WDGM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
#include "WdgM_Cfg_MemMap.h"
#endif  /*(WDGM_RB_DEBUG_OPTION_ENABLED == STD_ON)*/


#define WDGM_START_SEC_CODE
#include "WdgM_Cfg_MemMap.h"

/* Local Functions */

/************************************************************************************************************************
 * Name              :   WdgM_Prv_SetTriggerCondition
 * Description       :   Based on global supervsion status trigger the watchdog with configured TriggerConditionValue.
 * Parameters[in]    :   globalStatus_tu8
 * Limitations       :   None
 * Return Value      :   void
 ************************************************************************************************************************/
FUNC(void, WDGM_CODE) WdgM_Prv_SetTriggerCondition(VAR(WdgM_GlobalStatusType, AUTOMATIC) globalStatus_tu8)
{
    VAR(uint8, AUTOMATIC) triggerIdx_u8;

    for(triggerIdx_u8 = WDGM_PRV_C_ZERO; triggerIdx_u8 < WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].NoOfTrigger; triggerIdx_u8++)
    {
        if(WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].PtrToTrigger[triggerIdx_u8].WdgMode != WDGIF_OFF_MODE)
        {
            if(globalStatus_tu8 == WDGM_GLOBAL_STATUS_STOPPED) /* WDGM122 */
            {
                WdgIf_SetTriggerCondition(WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].PtrToTrigger[triggerIdx_u8].DeviceIdx,
                WDGM_PRV_C_ZERO);
            }
            else if(globalStatus_tu8 == WDGM_GLOBAL_STATUS_DEACTIVATED) /* WDGM292 and (WDGM223: 2)*/
            {
                if(WdgM_Prv_FirstDeactivation_b == TRUE)
                {
                    WdgIf_SetTriggerCondition(WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].PtrToTrigger[triggerIdx_u8].DeviceIdx,
                    WDGM_PRV_C_ZERO);
                }
            }
            else /* WDGM292 */
            {
                WdgIf_SetTriggerCondition(WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].PtrToTrigger[triggerIdx_u8].DeviceIdx,
                WdgM_ConfigSetPtr->PtrToMode[WdgM_Mode].PtrToTrigger[triggerIdx_u8].TriggerConditionValue);
            }
        }
    }
    /*To avoid multiple deactivation*/
    if(globalStatus_tu8 == WDGM_GLOBAL_STATUS_DEACTIVATED)
    {
        WdgM_Prv_FirstDeactivation_b = FALSE;
    }
}

/************************************************************************************************************************
 * Name              :   WdgM_Prv_LocalStatusMainFunction
 * Description       :   Update the Local State Machine in WdgM_MainFunction
 * Parameters[in]    :   None
 * Limitations       :   None
 * Return Value      :   None
 ************************************************************************************************************************/
FUNC(void,WDGM_CODE) WdgM_Prv_LocalStatusMainFunction(void)
{
    VAR(WdgM_SupervisedEntityIdType, AUTOMATIC) SEID = WDGM_PRV_C_ZERO;
#if((WDGM_RTE_DISABLED) == (STD_OFF))
    VAR(Rte_PortHandle_WdgM_IndividualMode_P,AUTOMATIC) PortHandle = Rte_Ports_WdgM_IndividualMode_P();
#endif /*(WDGM_RTE_DISABLED == STD_OFF)*/
    VAR(WdgM_LocalStatusType,AUTOMATIC) NewLocalStatusCache = WDGM_PRV_C_ZERO;
    VAR(WdgM_LocalStatusType,AUTOMATIC) OldLocalStatusCache = WDGM_PRV_C_ZERO;
    for(SEID = (WdgM_SupervisedEntityIdType)(WDGM_PRV_C_ZERO); SEID < WDGM_NO_OF_SUPERVISED_ENTITIES; SEID++)
    {
#if((WDGM_LOCK_DISABLE_FOR_DGS) == (STD_ON))
         SchM_Enter_WdgM(WDGM_SCHM_EXCLSV_AREA);
#endif/*((WDGM_LOCK_DISABLE_FOR_DGS) == (STD_ON))*/
        /* TRACE[WDGM206] : Transition 2, 6 */
        if((WdgM_SupervisedEntityDyn[SEID].NewLocalStatus & WDGM_LOCAL_STATUS_EXPIRED) == WDGM_LOCAL_STATUS_EXPIRED)
        {
            /*No lock: Here the Local status is changed to worst case ie expired*/
            WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = WDGM_LOCAL_STATUS_EXPIRED;

            if(WdgM_FirstExpiredSupervisedEntityId == WdgM_FirstExpiredSupervisedEntityId_Comp) /* First Expiry */
            {
                WdgM_FirstExpiredSupervisedEntityId = SEID; /* WDGM351 */
                WdgM_FirstExpiredSupervisedEntityId_Comp = WdgM_Prv_ComplementSeId_to_Inl(SEID); /* WDGM351 */
            }
        }
        NewLocalStatusCache =   WdgM_SupervisedEntityDyn[SEID].NewLocalStatus;
        OldLocalStatusCache =   WdgM_SupervisedEntityDyn[SEID].OldLocalStatus;
#if((WDGM_LOCK_DISABLE_FOR_DGS) == (STD_ON))
        SchM_Exit_WdgM(WDGM_SCHM_EXCLSV_AREA);
#endif/*((WDGM_LOCK_DISABLE_FOR_DGS) == (STD_ON))*/
        /* TRACE[WDGM201] Transition: 1 : If supervision status is correct and local status is OK leave in OK State */
        if (NewLocalStatusCache != OldLocalStatusCache)
        {
            /*No Lock required since we cache and work on calculated status*/
            WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = NewLocalStatusCache;
#if((WDGM_RTE_DISABLED) == (STD_OFF))
            /* TRACE[WDGM197] */
            switch (NewLocalStatusCache)
            {
                case WDGM_LOCAL_STATUS_OK:
                    PortHandle[SEID].Switch_currentMode(RTE_MODE_WdgMMode_SUPERVISION_OK);
                    break;
                    /* TRACE[WDGM225] */
                case WDGM_LOCAL_STATUS_FAILED:
                    PortHandle[SEID].Switch_currentMode(RTE_MODE_WdgMMode_SUPERVISION_FAILED);
                    if(WdgM_SupervisedEntity[SEID].PartionEnabled == TRUE)
                    {
                        BswM_WdgM_RequestPartitionReset(WdgM_SupervisedEntity[SEID].OsApplicationId);
                    }
                    break;
                case WDGM_LOCAL_STATUS_EXPIRED:
                    PortHandle[SEID].Switch_currentMode(RTE_MODE_WdgMMode_SUPERVISION_EXPIRED);
                    break;
                case WDGM_LOCAL_STATUS_DEACTIVATED:
                    PortHandle[SEID].Switch_currentMode(RTE_MODE_WdgMMode_SUPERVISION_DEACTIVATED);
                    break;
                default:
                    break;
            }
#else
            if((NewLocalStatusCache == WDGM_LOCAL_STATUS_FAILED)&&(WdgM_SupervisedEntity[SEID].PartionEnabled == TRUE))
            {
                BswM_WdgM_RequestPartitionReset(WdgM_SupervisedEntity[SEID].OsApplicationId);
            }
#endif
        }/* if (WdgM_SupervisedEntityDyn[SEID].NewLocalStatus != WdgM_SupervisedEntityDyn[SEID].OldLocalStatus) */
    }
}

#define WDGM_STOP_SEC_CODE
#include "WdgM_Cfg_MemMap.h"


#define WDGM_START_SEC_CODE_FAST
#include "WdgM_Cfg_MemMap.h"
#if((WDGM_RB_DEBUG_OPTION_ENABLED) == (STD_ON))

/************************************************************************************************************************
 * Name              :   WdgM_Rb_FirstExpiredEntity
 * Description       :   Stores the info of first expired entity in a structure.
 * Parameters[in]    :   SEID, CheckpointID, ElapsedCounterValue, ExpiredLocation
 * Limitations       :   None
 * Return Value      :   void
 ************************************************************************************************************************/
FUNC(void, WDGM_CODE_FAST) WdgM_Rb_FirstExpiredEntity(VAR(WdgM_SupervisedEntityIdType,AUTOMATIC) SEID,
        VAR(uint16,AUTOMATIC) CheckpointID, VAR(TickType,AUTOMATIC) ElapsedCounterValue, VAR(uint8,AUTOMATIC) ExpiredLocation)
{
    SchM_Enter_WdgM(WDGM_SCHM_EXCLSV_AREA);
    if(WdgM_Rb_FirstExpiredEntity_Cnt_u8 == WDGM_PRV_C_ONE)
    {
        WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t   = SEID;
        WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t         = CheckpointID;
        WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue           = ElapsedCounterValue;
        WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t             = ExpiredLocation;
        WdgM_Rb_FirstExpiredEntity_Cnt_u8 = WDGM_PRV_C_TWO;
    }
    SchM_Exit_WdgM(WDGM_SCHM_EXCLSV_AREA);
    return;

}
#endif /*(WDGM_RB_DEBUG_OPTION_ENABLED) == (STD_ON)*/
#define WDGM_STOP_SEC_CODE_FAST
#include "WdgM_Cfg_MemMap.h"

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 1     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.5.0.0; 0     10.06.2014 JGU4KOR
 *   CSCRM00634873 - Change the function name 
 *   WdgM_Prv_LocalStatusMainFunction_v_Inl() to 
 *   WdgM_Prv_LocalStatusMainFunction_v()
 * 
 * AR40.4.0.1; 0     19.02.2014 JGU4KOR
 *   CSCRM00629201: To fix the Errata 3897 - Compilation failure when debug is 
 *   OFF
 * 
 * AR40.4.0.0; 3     18.12.2013 JGU4KOR
 *   CSCRM00572711: Review changes for Compiler Abstraction
 *   included WdgM_Prv_LocalStatusMainFunction_v_Inl from WdgM_Prv.h
 * 
 * AR40.4.0.0; 2     03.12.2013 JGU4KOR
 *     CSCRM00572711: Review changes for Compiler Abstraction
 * 
 * AR40.4.0.0; 1     31.10.2013 JGU4KOR
 *   CSCRM00572711: Correction of Compiler Abstraction used in reference to BSW 
 *   coding guidelines
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   CSCRM00523731 : Provide MemMap header for each COMP
 * 
 * AR40.3.0.0; 3     17.07.2013 SKH8KOR
 *   QAC and Review findings
 * 
 * AR40.3.0.0; 2     15.07.2013 SKH8KOR
 *   CSCRM00527734 reduce locking time review changes.
 * 
 * AR40.3.0.0; 1     28.06.2013 SKH8KOR
 *   Update for CSCRM00527734 (reduce locking), CSCRM00528347 (script validation
 *    checks)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
