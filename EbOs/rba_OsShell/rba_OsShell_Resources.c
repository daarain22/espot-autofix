/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/


#include "rba_OsShell_Resources.h"
#include "rba_MultiStackTrace.h"
#include "rba_Runtime.h"
#include "rba_MemLay.h"
#include "Dem.h"
#include "Nvm.h"
#include "Mcu.h"
#include "rba_Reset.h"
#include "SchM_rba_OsShell.h"
#include "Os.h"
#include "rba_MultiStackTrace_Prv.h"
#include "rba_OsShell_Hooks_Cfg.h"
#include "rba_OsShell_Cfg.h"
#include "rba_OsShell_Cbk.h"
#include "rba_OsShell_Prv.h"
#include "rba_OsShell_TimeStamp.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h"
#include RBA_REG_STM_H

#define RBA_OSSHELL_TIMINGSWITCH_RUNTIME 1U
#define RBA_OSSHELL_TIMINGSWITCH_SWTRACE 2U

/*********************************************************************/
/**               Check if rba_SwTrace is configured                **/
/** If the RBA_OSSHELL_TIMINGSWITCH was configured, the configu-    **/
/** ration of RBA_SWTRACE reflects if Gliwa or rba_runtime is used. **/
/** Otherwise rba_runtime will be used.                             **/
/*********************************************************************/
#if (RBA_OSSHELL_SWTRACE == RBA_OSSHELL_SWTRACE_CONFIGURED)
#   include "rba_SwTrace.h"
#   if (RBA_SWTRACE == RBA_SWTRACE_OFF)
#       define RBA_OSSHELL_TIMINGSWITCH RBA_OSSHELL_TIMINGSWITCH_RUNTIME
#   elif (RBA_SWTRACE == RBA_SWTRACE_GLIWA_T1)
#       define RBA_OSSHELL_TIMINGSWITCH RBA_OSSHELL_TIMINGSWITCH_SWTRACE
#   endif
#elif  (RBA_OSSHELL_SWTRACE == RBA_OSSHELL_SWTRACE_NOTCONFIGURED)
#   define RBA_OSSHELL_TIMINGSWITCH RBA_OSSHELL_TIMINGSWITCH_RUNTIME
#endif


/*********************************************************************/
/** Check rba_MultiStackTrace configuration                         **/
/**  - the pattern initialization MUST be deactivated in MDG1 ctxt  **/
/**  - the pattern value MUST be equal to 0                         **/
/*********************************************************************/
#if (RBA_MULTISTACKTRACE_CFG_PATTERNINIT != STD_OFF)
#    error "rba_OsShell_Resources: error: RBA_MULTISTACKTRACE_CFG_PATTERNINIT value is not allowed (see rba_MultiStackTrace_Cfg.h)."
#endif

#if (RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE != 0x00000000UL)
#    error "rba_OsShell_Resources: error: RBA_MULTISTACKTRACE_CFG_DEFAULTFILLUPVALUE value is not allowed (see rba_MultiStackTrace_Cfg.h)."
#endif


/*********************************************************************/
/**                rba_OsShell_RuntimeCat1Corr                      **/
/** Variables definition                                            **/
/*********************************************************************/
#define RBA_OSSHELL_START_SEC_CLEARED_BOOLEAN
#include "rba_OsShell_MemMap.h"
volatile boolean rba_OsShell_RuntimeCat1CorrActivate_b;
#define RBA_OSSHELL_STOP_SEC_CLEARED_BOOLEAN
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_OsShell_MemMap.h"
uint16 rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[RBA_OSSHELL_NUMBEROFCORES];
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_OsShell_MemMap.h"


/*********************************************************************/
/**                   rba_OsShell_SwTraceTimerInit                  **/
/** Sets the STM_0 timer (Only for JDP) for rba_SwTrace             **/
/*********************************************************************/
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

static void rba_OsShell_SwTraceTimerInit(void)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  if (MCU_RB_MACHINE_TYPE != MCU_RB_JDP_UC1_DEV1)
    //CNT: initialize count register with 0
    rba_Reg_SetBitField(STM_0, CNT, CNT_CNT, 0x00000000);
    //TEN: enable timer counter
    rba_Reg_SetBitField(STM_0, CR, CR_TEN, 1);
    //FRZ: stop the timer counter during debug mode
    rba_Reg_SetBitField(STM_0, CR, CR_FRZ, 1);
    //CPS: counter prescaler divide clock by to get a frequency ~10Mhz (tick = 80ns --> 12,5 MHz).
    //Configuration for gliwa has to contain the correct value.
    rba_Reg_SetBitField(STM_0, CR, CR_CPS, 0x03);
#  endif
#endif
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

#endif

/*********************************************************************/
/**          Ressource monitoring for stack and runtime             **/
/** Depending on the switch RBA_OSSHELL_RESOURCESWITCH the          **/
/** monitoring of stack and runtime can be turned off               **/
/*********************************************************************/

#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)
#define RBA_MULTISTACKTRACE_OVERFLOW  0x10
#define RBA_MULTISTACKTRACE_UNDERFLOW 0x20

#define RBA_OSSHELL_START_SEC_CONST_16
#include "rba_OsShell_MemMap.h"
/*  MISRA RULE 8.8 VIOLATION: external linkage but is being defined without any previous declaration.  */
// default value for all configured NvM words
const uint16 rba_OsShell_NvmDefaultValue16 = 0;
#define RBA_OSSHELL_STOP_SEC_CONST_16
#include "rba_OsShell_MemMap.h"


#if (RBA_OSSHELL_STACKLIMITCONFIGURATION == STD_ON)
#define RBA_OSSHELL_START_SEC_VAR_INIT_16
#include "rba_OsShell_MemMap.h"
/* Stack Limit Monitoring Threshold Table */
/*  MISRA RULE 8.8 VIOLATION: external linkage but is being defined without any previous declaration.  */
uint16 rba_MultiStackTrace_ThresholdTable[6] = {
    RBA_MULTISTACTRACE_LIMIT2_PERCENTAGE,
    RBA_MULTISTACTRACE_LIMIT3_PERCENTAGE,
    RBA_MULTISTACTRACE_LIMIT4_PERCENTAGE,
    RBA_MULTISTACTRACE_LIMIT5_PERCENTAGE,
    RBA_MULTISTACTRACE_LIMIT6_PERCENTAGE,
    RBA_MULTISTACTRACE_LIMIT7_PERCENTAGE
};
#define RBA_OSSHELL_STOP_SEC_VAR_INIT_16
#include "rba_OsShell_MemMap.h"
#endif

// rba_MultiStackTrace_LifeTimeMaxUsage_User<x>     : max stack usage over life time for a given stack by User<0,1,...>
// rba_MultiStackTrace_CurrentCycleMaxUsage_User<x> : max stack usage over current cycle for a given stack by User<0,1,...>
// rba_Runtime_LifeTimeMax_Core<x>                  : max runtime over life time for a given core<0,1,...>
// rba_Runtime_CurrentCycleMax_Core<x>              : max runtime over current cycle for a given core<0,1,...>

#define RBA_OSSHELL_START_SEC_NVMVAR_16
#include "rba_OsShell_MemMap.h"
// Core0 data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User0;
uint16 rba_Runtime_LifeTimeMax_Core0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Core1 data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User1;
uint16 rba_Runtime_LifeTimeMax_Core1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Core2 data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_User2;
uint16 rba_Runtime_LifeTimeMax_Core2;
#endif
#endif

// if IFX is used, the CSA stack must be also monitored
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
// Csa0 stack data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Csa1 stack data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Csa2 stack data
uint16 rba_MultiStackTrace_LifeTimeMaxUsage_CSA2;
#endif
#endif
#endif
#define RBA_OSSHELL_STOP_SEC_NVMVAR_16
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
// Core0 data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User0;
uint16 rba_Runtime_CurrentCycleMax_Core0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Core1 data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User1;
uint16 rba_Runtime_CurrentCycleMax_Core1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Core2 data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_User2;
uint16 rba_Runtime_CurrentCycleMax_Core2;
#endif
#endif

// if IFX is used, the CSA stack must be also monitored
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
// Csa0 stack data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA0;

#if (RBA_OSSHELL_NUMBEROFCORES > 1)
// Csa1 stack data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA1;

#if (RBA_OSSHELL_NUMBEROFCORES > 2)
// Csa2 stack data
uint16 rba_MultiStackTrace_CurrentCycleMaxUsage_CSA2;
#endif
#endif
#endif

/*********************************************************************/
/**      Runtime labels to reset core load/ stack usage values      **/
/** Variables definition                                            **/
/*********************************************************************/
static boolean rba_Runtime_TrgResetCurrentCycleMaxValues;
static boolean rba_Runtime_TrgResetLifeTimeMaxValues;
static boolean rba_MultiStackTrace_TrgResetLifeTimeMaxValues;

#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"



#define RBA_OSSHELL_START_SEC_NVMVAR_UNSPECIFIED
#include "rba_OsShell_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: external linkage but is being defined without any previous declaration. */
rba_OsShell_Time_t rba_OsShell_LifeTimeRespTimeTable[RBA_OSSHELL_TASKRESPTIME_ID_COUNT];
#define RBA_OSSHELL_STOP_SEC_NVMVAR_UNSPECIFIED
#include "rba_OsShell_MemMap.h"


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*********************************************************************/
/**                   rba_OsShell_SkipAddressScan                   **/
/** Only for IFX                                                    **/
/** Hide the addresses which are multiple of 64 (CSA stack)         **/
/*********************************************************************/
boolean rba_OsShell_SkipAddressScan(const uint32* addr)
{
    /* MISRA RULE 11.3 VIOLATION: cast needed for masking the address */
    return (boolean)(0u == (((uint32)addr) & 0x0000003FuL));
}


/*********************************************************************/
/** rba_OsShell_ScanCoreLocalStacks_Proc                            **/
/** This function must be called periodically on each core.         **/
/** Period recommendation: 10ms to 20ms                             **/
/** Reason: At each function call, one word of the stack will be    **/
/** checked (see also documentation of rba_MultiStackTrace). To     **/
/** reach a first valid result, a "fast" period should be chosen.   **/
/*********************************************************************/
void rba_OsShell_ScanCoreLocalStacks_Proc(void)
{
    (void)rba_MultiStackTrace_ScanCoreLocalStacks();
}


/*********************************************************************/
/**                 rba_MultiStackTrace_ProcessStackInfo            **/
/** Help function for processing stack information                  **/
/*********************************************************************/
static void rba_MultiStackTrace_ProcessStackInfo(uint32 Id, uint32 MaxSize, uint16* CurrentCycle, uint16* LifeTime, NvM_BlockIdType BlockId, boolean xTrgReset)
{
    rba_MultiStackTrace_StackMeas_t StackResult;

    (void)rba_MultiStackTrace_GetStackInfo((uint8)Id, &StackResult);


    // detection of the static checkword address
    if (StackResult.CheckWordReached != 0)
    {
        if((rba_MultiStackTrace_IsLimitExceeded(&StackResult, 0)) > 0u) // Overflow
        {
            rba_Reset_Request(RBA_MULTISTACKTRACE_RESETGROUP, RBA_MULTISTACKTRACE_UNDEROVERFLOW, RBA_MULTISTACKTRACE_OVERFLOW);
        }

        if(rba_MultiStackTrace_IsLimitExceeded(&StackResult, 1) > 0u) // Underflow
        {
            rba_Reset_Request(RBA_MULTISTACKTRACE_RESETGROUP, RBA_MULTISTACKTRACE_UNDEROVERFLOW, RBA_MULTISTACKTRACE_UNDERFLOW);
        }
    }
#if (defined (DemConf_DemEventParameter_rba_MultiStackTrace_Threshold) && (RBA_OSSHELL_STACKLIMITCONFIGURATION == STD_ON))
    // detection of the variable checkword address
    /* MR12 RULE 13.5 VIOLATION: calparam access should be done in this way */
    if ((SchM_CData_rba_OsShell_rba_MultiStackTrace_ThresholdSwitch() < 6u) && (rba_MultiStackTrace_ThresholdTable[SchM_CData_rba_OsShell_rba_MultiStackTrace_ThresholdSwitch()] != 0xFFFFu))
    {
         if(rba_MultiStackTrace_IsLimitExceeded(&StackResult, SchM_CData_rba_OsShell_rba_MultiStackTrace_ThresholdSwitch()+2) > 0u)
         {
             (void)Dem_ReportErrorStatus(DemConf_DemEventParameter_rba_MultiStackTrace_Threshold, DEM_EVENT_STATUS_FAILED);
         }
     }
#endif


    if(StackResult.FreeSpace == RBA_MULTISTACKTRACE_FREE_SPACE_NA)
    {
        // RBA_MULTISTACKTRACE_FREE_SPACE_NA is the n.a. value -> stack consumption is set to 0.
        *CurrentCycle = 0;
    }
    else
    {
        uint32 u32;

        // conversion to load per RBA_OSSHELL_RESOURCESRESOLUTION*100
        u32 = (RBA_OSSHELL_RESOURCESRESOLUTION*100u*(MaxSize - StackResult.FreeSpace))/(MaxSize);

        *CurrentCycle = (uint16)u32;
    }
    /* MR12 RULE 13.5 VIOLATION: calparam access should be done in this way */
    if((*CurrentCycle > (*LifeTime)) || (SchM_CData_rba_OsShell_rba_MultiStackTrace_ResetMaxValues() == 1) || (xTrgReset != FALSE))
    {
        *LifeTime = *CurrentCycle;

        (void)NvM_SetRamBlockStatus(BlockId, TRUE);
    }
}


/*********************************************************************/
/**                rba_OsShell_GetStackInfo_Proc                    **/
/** Must be called periodically on one core                         **/
/** Period recommendation: 10ms to 20ms                             **/
/** Reason: This process must be scheduled in a fast period because **/
/** it checks the configured checkwords on the stack                **/
/** (quick error reaction).                                         **/
/*********************************************************************/
void rba_OsShell_GetStackInfo_Proc(void)
{
    boolean xTrgResetMaxValues; /* Local reset trigger information */

#ifdef DemConf_DemEventParameter_rba_MultiStackTrace_Threshold
    static uint8 DemInit = 1;
    if(DemInit > 0u)
    {
        DemInit = 0;
        /*Report PASSED event to DEM once during startup*/
        (void)Dem_ReportErrorStatus(DemConf_DemEventParameter_rba_MultiStackTrace_Threshold, DEM_EVENT_STATUS_PASSED);
    }
#endif

    /* Check if external reset request trigger is set (LifeTime) */
    if(rba_MultiStackTrace_TrgResetLifeTimeMaxValues != FALSE)
    {
        /* Remember the request for actual function call   */
        /* Copy is done to ensure that value is consistent */
        /* for the entire function call                    */
        xTrgResetMaxValues = TRUE;

        /* Reset the rest trigger request info */
        rba_MultiStackTrace_TrgResetLifeTimeMaxValues = FALSE;
    }
    else
    {
        /* No LifeTime reset request */
        xTrgResetMaxValues = FALSE;
    }

    /* MISRA RULE 11.3 VIOLATION: scalar value coming from linker file */
    rba_MultiStackTrace_ProcessStackInfo(Stack0_StackId, Stack0_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_User0,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_User0,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User0,
                                        xTrgResetMaxValues);

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
    /* MISRA RULE 11.3 VIOLATION: scalar value coming from linker file */
    rba_MultiStackTrace_ProcessStackInfo(Stack1_StackId, Stack1_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_User1,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_User1,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User1,
                                        xTrgResetMaxValues);

    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
    /* MISRA RULE 11.3 VIOLATION: scalar value coming from linker file */
    rba_MultiStackTrace_ProcessStackInfo(Stack2_StackId, Stack2_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_User2,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_User2,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_User2,
                                        xTrgResetMaxValues);
    #endif
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* MR12 RULE 10.4 VIOLATION: scalar value coming from rba_Memlay file */
    rba_MultiStackTrace_ProcessStackInfo(CsaStack0_StackId, CsaStack0_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_CSA0,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_CSA0,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA0,
                                        xTrgResetMaxValues);

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
    /* MR12 RULE 10.4 VIOLATION: scalar value coming from rba_Memlay file */
    rba_MultiStackTrace_ProcessStackInfo(CsaStack1_StackId, CsaStack1_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_CSA1,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_CSA1,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA1,
                                        xTrgResetMaxValues);

    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
    /* MR12 RULE 10.4 VIOLATION: scalar value coming from rba_Memlay file */
    rba_MultiStackTrace_ProcessStackInfo(CsaStack2_StackId, CsaStack2_Size,
                                        &rba_MultiStackTrace_CurrentCycleMaxUsage_CSA2,
                                        &rba_MultiStackTrace_LifeTimeMaxUsage_CSA2,
                                        NvMConf_NvMBlockDescriptor_rba_MultiStackTrace_LifeTimeMaxUsage_Eep_CSA2,
                                        xTrgResetMaxValues);
    #endif
    #endif
    #endif
}


/*********************************************************************/
/**                 rba_Runtime_ProcessInfo                         **/
/** Help function for processing stack information                  **/
/*********************************************************************/
static void rba_Runtime_ProcessInfo(uint16 load, uint16* CurrentCycleMax, uint16* LifeTimeMax, NvM_BlockIdType BlockId, uint8 xTrgReset)
{
    uint32 t_u32 = load;

    // conversion from load per 64k to load per RBA_OSSHELL_RESOURCESRESOLUTION*100
    uint16 CurrentRuntime = (uint16)((RBA_OSSHELL_RESOURCESRESOLUTION*100u*t_u32)/0x10000u);

    if((CurrentRuntime > *CurrentCycleMax) || ((xTrgReset & 0x02u) == 0x02u))
    {
        *CurrentCycleMax = CurrentRuntime;
    }
    /* MR12 RULE 13.5 VIOLATION: calparam access should be done in this way */
    if((*CurrentCycleMax > *LifeTimeMax) || (SchM_CData_rba_OsShell_rba_Runtime_ResetMaxValues() == 1) || ((xTrgReset & 0x01u) == 0x01u))
    {
        *LifeTimeMax = *CurrentCycleMax;

        (void)NvM_SetRamBlockStatus(BlockId, TRUE);
    }
}


/*********************************************************************/
/** rba_OsShell_GetRuntimeInfo_Proc                                 **/
/** Must be called periodically on one core                         **/
/** Period recommendation: slowest                                  **/
/** Reason:This process monitors the CPU load. As it is calculated  **/
/** based on the slowest period, it makes more sense to schedule it **/
/** in this period.                                                 **/
/*********************************************************************/
void rba_OsShell_GetRuntimeInfo_Proc(void)
{
    static uint8 Delay = 0;       /* Delay first runtime calculation  */
    uint16 LoadCore;              /* Calculated load of specific core */
    uint8 xTrgResetMaxValues = 0; /* Local reset trigger information  */

    /* Check if external reset request trigger is set (LifeTime) */
    if(rba_Runtime_TrgResetLifeTimeMaxValues != FALSE)
    {
        /* Remember the request for actual function call   */
        /* Copy is done to ensure that value is consistent */
        /* for the entire function call                    */
        xTrgResetMaxValues |= 0x01u;

        /* Reset the rest trigger request info */
        rba_Runtime_TrgResetLifeTimeMaxValues = FALSE;
    }
    else
    {
        /* No LifeTime reset request */
    }

    /* Check if external reset request trigger is set (CurrentCycle) */
    if(rba_Runtime_TrgResetCurrentCycleMaxValues != FALSE)
    {
        /* Remember the request for actual function call   */
        /* Copy is done to ensure that value is consistent */
        /* for the entire function call                    */
        xTrgResetMaxValues |= 0x02u;

        /* Reset the rest trigger request info */
        rba_Runtime_TrgResetCurrentCycleMaxValues = FALSE;
    }
    else
    {
        /* No current cycle reset request */
    }

    if(Delay >= 1)
    {
        LoadCore = rba_Runtime_GetSystemLoad(RBA_OSSHELL_CORE_ID_0);
        rba_Runtime_ProcessInfo(LoadCore,
                                &rba_Runtime_CurrentCycleMax_Core0,
                                &rba_Runtime_LifeTimeMax_Core0,
                                NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core0,
                                xTrgResetMaxValues);

        #if (RBA_OSSHELL_NUMBEROFCORES >= 2)
        LoadCore = rba_Runtime_GetSystemLoad(RBA_OSSHELL_CORE_ID_1);
        rba_Runtime_ProcessInfo(LoadCore,
                                &rba_Runtime_CurrentCycleMax_Core1,
                                &rba_Runtime_LifeTimeMax_Core1,
                                NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core1,
                                xTrgResetMaxValues);

        #if (RBA_OSSHELL_NUMBEROFCORES >= 3)
        LoadCore = rba_Runtime_GetSystemLoad(RBA_OSSHELL_CORE_ID_2);
        rba_Runtime_ProcessInfo(LoadCore,
                                &rba_Runtime_CurrentCycleMax_Core2,
                                &rba_Runtime_LifeTimeMax_Core2,
                                NvMConf_NvMBlockDescriptor_rba_Runtime_LifeTimeMax_Eep_Core2,
                                xTrgResetMaxValues);
        #endif
        #endif
    }
    else
    {
        Delay++;
    }
}


/*********************************************************************/
/**                   rba_OsShell_TaskRespTime_Mon                  **/
/**                                                                 **/
/** This function is used to monitor the response time of cyclic    **/
/** tasks. The function call will be generated in the task body     **/
/** before TerminateTask() or ChainTask() is called.                **/
/**                                                                 **/
/** Attention: Do NOT call this function manually                   **/
/*********************************************************************/
void rba_OsShell_TaskRespTime_Mon(rba_OsShell_TaskRespTime_t *info, uint8 index, TaskType TaskID)
{
    rba_OsShell_Time_t current;
    rba_OsShell_Time_t max;
    rba_OsShell_Time_t lifetimeMax;
    Os_StopwatchTickType t2_32;

    max = info->max;
    lifetimeMax = info->lifetimeMax;

    (void)Os_GetTaskActivationTime(TaskID, &t2_32);

    current = Os_Cbk_GetStopwatch() - t2_32;

    if(SchM_CData_rba_OsShell_rba_OsShell_ResetResponseTimeValues() == 0)
    {
        // initially the lifetimeMax is 0. It can be initialzed with the value read from NvM.
        if(0 == lifetimeMax)
        {
            lifetimeMax = rba_OsShell_LifeTimeRespTimeTable[index];
        }

        if(current > max)
        {
            max = current;

            if(current > lifetimeMax)
            {
                lifetimeMax = current;
                rba_OsShell_LifeTimeRespTimeTable[index] = current;
                (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_OsShell_LifeTimeRespTimeNvMTable, TRUE);
            }
        }
    }
    else
    {
        // in the reset case: (max, lifetimeMax) = current
        max = current;
        lifetimeMax = current;
        rba_OsShell_LifeTimeRespTimeTable[index] = current;
        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_OsShell_LifeTimeRespTimeNvMTable, TRUE);
    }

    // fill the output structure under int lock so that the result stays consistent
    rba_BswSrv_SuspendCoreLocalInt();
    {
        info->current = current;
        info->max = max;
        info->lifetimeMax = lifetimeMax;
    }
    rba_BswSrv_ResumeCoreLocalInt();
}

/*!
 ********************************************************************
 * \brief       Function to get the maximum load in current cycle
 *
 * \param       StackId: Core ID of the requested value
 *
 * \return      RetVal: Information of maximal core usage (cycle)
 *
 ********************************************************************
 */
uint16 rba_Runtime_GetCurrentCycleMaxLoad(uint32 CoreId)
{
    uint16 RetVal;

    /* Switch to selected load value */
    switch(CoreId)
    {
        case RBA_OSSHELL_CORE_ID_0:
        {
            RetVal = rba_Runtime_CurrentCycleMax_Core0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case RBA_OSSHELL_CORE_ID_1:
        {
            RetVal = rba_Runtime_CurrentCycleMax_Core1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case RBA_OSSHELL_CORE_ID_2:
        {
            RetVal = rba_Runtime_CurrentCycleMax_Core2;
        }break;
    #endif

        default:
        {
            /* Return maximum value in case of invalid core request */
            RetVal = 0xFFFFu;
        }break;
    } /* End of switch(CoreId) */
    return(RetVal);
}

/*!
 ********************************************************************
 * \brief       Function to get the maximum load (lifetime)
 *
 * \param       StackId: Core ID of the requested value
 *
 * \return      RetVal: Information of maximal core usage (lifetime)
 *
 ********************************************************************
 */
uint16 rba_Runtime_GetLifeTimeMaxLoad(uint32 CoreId)
{
    uint16 RetVal;

    /* Switch to selected load value */
    switch(CoreId)
    {
        case RBA_OSSHELL_CORE_ID_0:
        {
            RetVal = rba_Runtime_LifeTimeMax_Core0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case RBA_OSSHELL_CORE_ID_1:
        {
            RetVal = rba_Runtime_LifeTimeMax_Core1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case RBA_OSSHELL_CORE_ID_2:
        {
            RetVal = rba_Runtime_LifeTimeMax_Core2;
        }break;
    #endif

        default:
        {
            /* Return maximum value in case of invalid core request */
            RetVal = 0xFFFFu;
        }break;
    } /* End of switch(CoreId) */
    return(RetVal);
}

/*!
 ********************************************************************
 * \brief       Function to reset the maximum usage (current cycle)
 *
 * \param       void
 *
 * \return      void
 *
 ********************************************************************
 */
void rba_Runtime_ResetCurrentCycleMaxLoad(void)
{
    rba_Runtime_TrgResetCurrentCycleMaxValues = TRUE;
}

/*!
 ********************************************************************
 * \brief       Function to reset the maximum load (lifetime)
 *
 * \param       void
 *
 * \return      void
 *
 ********************************************************************
 */
void rba_Runtime_ResetLifeTimeMaxLoad(void)
{
    rba_Runtime_TrgResetLifeTimeMaxValues = TRUE;
}

/*!
 ********************************************************************
 * \brief       Function to get the maximum usage in current cycle
 *
 * \param       StackId: Stack ID of the requested value
 *
 * \return      RetVal: Information of maximal stack load (cycle)
 *
 ********************************************************************
 */
uint16 rba_MultiStackTrace_GetCurrentCycleMaxUsage(uint32 StackId)
{
    uint16 RetVal;

    /* Switch to selected usage value */
    switch(StackId)
    {
        case Stack0_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_User0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case Stack1_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_User1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case Stack2_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_User2;
        }break;
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        case CsaStack0_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_CSA0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case CsaStack1_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_CSA1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case CsaStack2_StackId:
        {
            RetVal = rba_MultiStackTrace_CurrentCycleMaxUsage_CSA2;
        }break;
    #endif
    #endif  /* End of #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */

        default:
        {
            /* Return maximum value in case of invalid core request */
            RetVal = 0xFFFFu;
        }break;
    } /* End of switch(StackId) */
    return(RetVal);
}

/*!
 ********************************************************************
 * \brief       Function to get the maximum usage (lifetime)
 *
 * \param       StackId: Stack ID of the requested value
 *
 * \return      RetVal: Information of maximal stack load (lifetime)
 *
 ********************************************************************
 */
uint16 rba_MultiStackTrace_GetLifeTimeMaxUsage(uint32 StackId)
{
    uint16 RetVal;

    /* Switch to selected usage value */
    switch(StackId)
    {
        case Stack0_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_User0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case Stack1_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_User1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case Stack2_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_User2;
        }break;
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        case CsaStack0_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_CSA0;
        }break;

    #if (RBA_OSSHELL_NUMBEROFCORES > 1)
        case CsaStack1_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_CSA1;
        }break;
    #endif
    #if (RBA_OSSHELL_NUMBEROFCORES > 2)
        case CsaStack2_StackId:
        {
            RetVal = rba_MultiStackTrace_LifeTimeMaxUsage_CSA2;
        }break;
    #endif
    #endif  /* End of #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */

        default:
        {
            /* Return maximum value in case of invalid core request */
            RetVal = 0xFFFFu;
        }break;
    } /* End of switch(StackId) */
    return(RetVal);
}



/*!
 ********************************************************************
 * \brief       Function to reset the maximum usage (lifetime)
 *
 * \param       void
 *
 * \return      void
 *
 ********************************************************************
 */
void rba_MultiStackTrace_ResetLifeTimeMaxUsage(void)
{
    rba_MultiStackTrace_TrgResetLifeTimeMaxValues = TRUE;
}

#endif //if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)


/*********************************************************************/
/**                      rba_OsShell_StartupResources               **/
/** Must be called before StartOs()                                 **/
/*********************************************************************/
void rba_OsShell_StartupResources(void)
{
    /****** Runtime monitoring initialization ******/
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_PreOSInit();
#elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    rba_OsShell_SwTraceTimerInit();
    rba_SwTrace_Init();
#endif

#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)
    /****** Stack monitoring initialization ******/
    (void)rba_MultiStackTrace_InitCoreLocalStacks();

#endif
}


/*********************************************************************/
/**                   rba_OsShell_Runtime_MainFunc                  **/
/** DGS specific capsule for rba_Runtime_MainFunction()             **/
/*********************************************************************/
void rba_OsShell_Runtime_MainFunc(void)
{
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_MainFunction();
#endif
}


/*********************************************************************/
/**                   rba_OsShell_Runtime_Init                      **/
/** DGS specific capsule for rba_Runtime_Init()                     **/
/*********************************************************************/
void rba_OsShell_Runtime_Init(void)
{
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_Init();
#endif
}


/*********************************************************************/
/**                   rba_OsShell_SwTrace_MainFunc                  **/
/** DGS specific capsule for rba_SwTrace_MainFunction()             **/
/*********************************************************************/
void rba_OsShell_SwTrace_MainFunc(void)
{
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    rba_SwTrace_MainFunction();
#endif
}


/*********************************************************************/
/**                   rba_OsShell_SwTrace_BgFunc                    **/
/** DGS specific capsule for rba_SwTrace_BgFunction()               **/
/*********************************************************************/
void rba_OsShell_SwTrace_BgFunc(void)
{
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    rba_SwTrace_BgFunction();
#endif
}


/************************************************************
 * Callbacks to be called by PduR when the T1 CAN message
 * from PC host arrived.
 ************************************************************/
FUNC(void, PDUR_CODE) rba_OsShell_TxConfirmation(VAR(PduIdType, AUTOMATIC) id)
{
    (void)id; /* not used: empty */
}


FUNC(void, PDUR_CODE) rba_OsShell_RxIndication( VAR(PduIdType, AUTOMATIC) id, P2CONST( PduInfoType, AUTOMATIC, PDUR_APPL_DATA ) data)
{
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    rba_SwTrace_RxIndication(id, data);
#else
    (void)id;
    (void)data;
#endif
}


/*!
 ********************************************************************
 * \brief       Task activated callback
 *
 * \param       task: task which was activated
 *
 * \return      void
 *
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_TaskActivated(TaskType task)
{
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    (void)task;
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    T1_TraceEvent(T1_ACTIVATION, OS_TASKTYPE_TO_INDEX(task));
    #endif
}


/*!
 ********************************************************************
 * \brief       Task start callback
 *
 * \param       task: task which will be started
 *
 * \return      void
 *
 * Called just before a task starts
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_TaskStart(TaskType task)
{
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_TaskStart(task);
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    T1_TraceEvent(T1_START, OS_TASKTYPE_TO_INDEX(task));
    #endif

    rba_OsShell_Cbk_TaskStart(task);
}


/*!
 ********************************************************************
 * \brief       Task end callback
 *
 * \param       task: task which just ended
 *
 * \return      void
 *
 * Called just after a task ends
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_TaskEnd(TaskType task)
{
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_TaskEnd(task);
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    T1_TraceEvent(T1_STOP, OS_TASKTYPE_TO_INDEX(task));
    #endif

    rba_OsShell_Cbk_TaskEnd(task);
}


/*!
 ********************************************************************
 * \brief       Isr start callback
 *
 * \param       isr: isr which just started
 *
 * \return      void
 *
 * Called just before a isr starts
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_ISRStart(ISRType isr)
{
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_IsrStart(isr);
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    T1_TraceEvent(T1_START, T1_CAT2_TO_TRACE_ID_CORE0(OS_ISRTYPE_TO_INDEX(isr)));
    #endif

    rba_OsShell_Cbk_ISRStart(isr);
}


/*!
 ********************************************************************
    Os_Cbk_ISREnd(isr);
 * \brief       Isr end callback
 *
 * \param       isr: isr which just ended
 *
 * \return      void
 *
 * Called just after a isr ends
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_ISREnd(ISRType isr)
{
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_IsrEnd(isr);
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    T1_TraceEvent(T1_STOP, T1_CAT2_TO_TRACE_ID_CORE0(OS_ISRTYPE_TO_INDEX(isr)));
    #endif

    rba_OsShell_Cbk_ISREnd(isr);
}


/*!
 ********************************************************************
 * \brief       Crosscore ISR start callback
 *
 * \param       crosscore isr: crosscore isr which just started
 *
 * \return      void
 *
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_CrosscoreISRStart(CoreIdType core_id)
{
    (void)core_id;
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_CrossCoreIntStart();
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    /*T1_TraceEventNoSusp(T1_START,  TODO: find the correct value  );*/
    #endif
}


/*!
 ********************************************************************
 * \brief       Crosscore ISR end callback
 *
 * \param       crosscore isr: crosscore isr which just ended
 *
 * \return      void
 *
 ********************************************************************
 */
FUNC(void, OS_CALLOUT_CODE) Os_Cbk_CrosscoreISREnd(CoreIdType core_id)
{
    (void)core_id;
    #if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)
    rba_Runtime_CrossCoreIntEnd();
    #elif (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_SWTRACE)
    /*T1_TraceEventNoSusp(T1_STOP,  TODO: find the correct value  );*/
    #endif
}


/*!
 ********************************************************************
 * \brief       Start of category 1 ISR correction
 *
 * \param       ActiveCat1Corr: flag which indicates if correction
 *              is activated
 *
 * \return      void
 *
 * This function will be called at the beginning of a cat1 ISR.
 *
 * Attention: Do NOT call this function manually
 ********************************************************************
 */
void rba_OsShell_RuntimeCat1CorrStart(boolean ActiveCat1Corr) {
    if (ActiveCat1Corr == TRUE) {
        #if (RBA_OSSHELL_NUMBEROFCORES > 1u)
        const uint8_least coreId = GetCoreID();
        #else
        const uint8_least coreId = 0u;
        #endif
        Os_StopwatchTickType now;

        rba_BswSrv_SuspendCoreLocalInt();
        /* check if the correction is already started */
        if (rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[coreId] >= 1u)
        {
            /* At least one higher priority interrupt occurred. */
        }
        else
        {
            #if (RBA_OSSHELL_NUMBEROFCORES > 1u)
            const Os_CoreConfiguration *os_current_core_const = &Os_const_coreconfiguration[coreId];
            Os_ControlledCoreType *os_current_controlled_core = os_current_core_const->controlled;
            #endif

            now = Os_Cbk_GetStopwatch();
            /* calculate elapsed time from previous running object before entering new ISR */
            Os_CurrentMeteredObject->elapsed += (now - Os_CurrentMeteredObject->previous);
            Os_CurrentMeteredObject->cumulative += (now - Os_CurrentMeteredObject->previous);
        }
        rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[coreId]++;
        rba_BswSrv_ResumeCoreLocalInt();
    }
    else
    {
        /* nothing to do if cat1 correction is deactivated */
    }
}


/*!
 ********************************************************************
 * \brief       End of category 1 ISR correction
 *
 * \param       ActiveCat1Corr: flag which indicates if correction
 *              is activated
 *
 * \return      void
 *
 * Attention: Do NOT call this function manually
 ********************************************************************
 */
void rba_OsShell_RuntimeCat1CorrEnd(boolean ActiveCat1Corr) {
    if (ActiveCat1Corr == TRUE) {
        #if (RBA_OSSHELL_NUMBEROFCORES > 1u)
        const uint8_least coreId = GetCoreID();
        #else
        const uint8_least coreId = 0u;
        #endif
        Os_StopwatchTickType now;

        rba_BswSrv_SuspendCoreLocalInt();
        /* check if the correction has to continue */
        if (rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[coreId] > 1u)
        {
            /* At least one higher priority interrupt occurred. */
        }
        else
        {
            #if (RBA_OSSHELL_NUMBEROFCORES > 1u)
            const Os_CoreConfiguration *os_current_core_const = &Os_const_coreconfiguration[coreId];
            Os_ControlledCoreType *os_current_controlled_core = os_current_core_const->controlled;
            #endif
            now = Os_Cbk_GetStopwatch();
            /* set new runtime measurement start point for last active running object, time of Cat1 ISR is substracted for further measurement*/
            Os_CurrentMeteredObject->previous = now;
        }
        rba_OsShell_RuntimeCat1CorrInterruptionCtr_au16[coreId]--;
        rba_BswSrv_ResumeCoreLocalInt();
    }
    else
    {
        /* nothing to do if cat1 correction is deactivated */
    }
}


/*!
 ********************************************************************
 * \brief       Init function for category 1 ISR correction
 *
 * \param       void
 *
 * \return      void
 *
 * Has to be called as soon as possible after StartOS().
 ********************************************************************
 */
void rba_OsShell_RuntimeCat1Corr_Init(void)
{
    rba_OsShell_RuntimeCat1CorrActivate_b = TRUE;
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


/************************************************************
 * for JDP systems, if runtime is active (and not T1), the
 * b_JDP_DebugException_Trap label is mapped to
 * b_rba_Runtime_DebugException_Trap.
 ************************************************************/
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#if (RBA_OSSHELL_TIMINGSWITCH == RBA_OSSHELL_TIMINGSWITCH_RUNTIME)

#define RBA_OSSHELL_START_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"
/* MR12 RULE 1.2, 4.2 VIOLATION: inline assembler needed to achieve required functionality */
__asm( " .global b_JDP_DebugException_Trap \n" );
/* MR12 RULE 1.2, 4.2 VIOLATION: inline assembler needed to achieve required functionality */
__asm( "b_JDP_DebugException_Trap:" );
#if (RBA_RUNTIME_CTRL == STD_ON)
/* MR12 RULE 1.2, 4.2 VIOLATION: inline assembler needed to achieve required functionality */
__asm( " e_b    b_rba_Runtime_DebugException_Trap" );
#else
/*
If rba_Runtime Control (RBA_RUNTIME_CTRL) is STD_OFF, the debug unit will stay switched off.
Consequently the DebugException_Trap will never be reached.
*/
/* MR12 RULE 1.2, 4.2 VIOLATION: inline assembler needed to achieve required functionality */
__asm( " e_b    b_JDP_DebugException_Trap" );
#endif
#define RBA_OSSHELL_STOP_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"

#endif
#endif /* MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1 */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
