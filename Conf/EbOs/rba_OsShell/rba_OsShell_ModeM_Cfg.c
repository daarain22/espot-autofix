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
* $Namespace_:\Comp\rba_OsShell$
* $Class_____:C$
* $Name______:rba_OsShell_ModeM_Cfg$
* $Variant___:AR40.8.0.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/*!
 * \rba_comp OsShell
 *  @{
 */


/*! \file
 *
 * \brief Drive mode manager for MDG1
 *
 * This file contains the mode manager for MDG1.
 *
 * - initializing and startup os scheduling
 * - switching between Drive, Predrive an Postdrive mode on request
 * - calling ReIni and IniDrv task in some cases during mode switch
 * - calling OS_EngReStrt_Task if requested from EngRestart function
 * - Prepared for config-variants which use a 3ms-Task and/or a 40ms-Task
 *
 * In rare cases a project must rework this code to fulfill project specific requirements.
 */

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "rba_OsShell.h"
#include "rba_OsShell_RasterCnt_Prv.h"
#include "Os.h"
#include "Mcu.h"
#include "rba_BswSrv.h"
#include "rba_OsShell_Cfg_SchM.h"
#include "Os_DisableInterrupts.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

#define RBA_OSSHELL_RELOAD_VAL_R20MS_CTR    2   /* Quantization is 10ms */
#ifdef  OS_40ms_Task
#define RBA_OSSHELL_RELOAD_VAL_R40MS_CTR    4   /* Quantization is 10ms */
#endif
#define RBA_OSSHELL_RELOAD_VAL_R50MS_CTR    5   /* Quantization is 10ms */
#define RBA_OSSHELL_RELOAD_VAL_R100MS_CTR   10  /* Quantization is 10ms */
#define RBA_OSSHELL_RELOAD_VAL_R200MS_CTR   20  /* Quantization is 10ms */
#define RBA_OSSHELL_RELOAD_VAL_R1000MS_CTR  100 /* Quantization is 10ms */

#define RBA_OSSHELL_SYNCSHUTDOWN1           1u  // Bit 0 = 1 -> wait until all cores reached their first shutdown point
#define RBA_OSSHELL_SYNCSHUTDOWN2           2u  // Bit 1 = 1 -> wait until all cores reached their second shutdown point

#ifndef GetCoreID
#define GetCoreID() (0) /* replacement of this macro for single core devices */
#endif

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/

typedef struct
{
    TaskType ptr;
    CoreIdType coreid;
} task_coreid_t;        // TaskType and CoreID (on which this Task is assigned)

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"
static FUNC(void, OS_APPL_CODE) rba_OsShell_AswProcsOffAndWait(void);
static FUNC(void, OS_APPL_CODE) rba_OsShell_switch2Shutdown( void );
static FUNC(void, OS_APPL_CODE) rba_OsShell_WaitUntilTaskSuspended(TaskType TaskID);
static FUNC(void, OS_APPL_CODE) rba_OsShell_switch2ShutdownExit(void);
#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


#define RBA_OSSHELL_START_SEC_VAR_INIT_ENUM
#include "rba_OsShell_MemMap.h"
/* Os mode state handling */
static rba_OsShell_stModeState_ten rba_OsShell_stNewDriveMode_en     = RBA_OSSHELL_ST_PREDRIVE_E;
static rba_OsShell_stModeState_ten rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_PREDRIVE_E;
#define RBA_OSSHELL_STOP_SEC_VAR_INIT_ENUM
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"
/* activation counters for slow tasks */
static sint8 rba_OsShell_cntrActvTask20ms;
#ifdef  OS_40ms_Task
static sint8 rba_OsShell_cntrActvTask40ms;
#endif
static sint8 rba_OsShell_cntrActvTask50ms;
static sint8 rba_OsShell_cntrActvTask100ms;
static sint8 rba_OsShell_cntrActvTask200ms;
static sint8 rba_OsShell_cntrActvTask1000ms;

volatile boolean rba_OsShell_stAswProcsOn;
volatile uint8 rba_OsShell_stAswRun[OS_NUM_OS_CORES];

static volatile uint8 rba_OsShell_stSyncShutdown[OS_NUM_OS_CORES]; // Status used for synchronization points at shutdown phase

#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_LOCK_32
#include "rba_OsShell_MemMap.h"
SchM_DeclareSimpleLock_rba_OsShell_ModeM;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_LOCK_32
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"

/* To avoid the linking error in case of device1 */
#if (OS_NUM_CORES==1)
VAR(uint8_least, OS_VAR_POWER_ON_INIT) Os_DisableAllCount;
VAR(uint8_least, OS_VAR_POWER_ON_INIT) Os_SuspendAllCount;
VAR(uint8_least, OS_VAR_POWER_ON_INIT) Os_SuspendOSCount;
#endif

#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"
static boolean rba_OsShell_stBgTaskID_stop;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"


/*
**********************************************************************************************************************
* local const data
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/


#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"


/*!
 ********************************************************************
 * \brief       Initialization -enable Asw tasks
 *
 * \param       void
 *
 * \return      void
 *
 * \note        Initialization function must be called before StartOS().
 *
 * Enable Asw tasks.
 * Scheduling starts in PreDrive mode.
 ********************************************************************
 */

void rba_OsShell_IniTasklist(void)
{
    rba_OsShell_stAswProcsOn = TRUE;    //Ini: enable executing of Asw tasks

	rba_OsShell_stBgTaskID_stop = FALSE;

    /* Initialize:  start scheduling with PreDrive! */
    rba_OsShell_stNewDriveMode_en = RBA_OSSHELL_ST_PREDRIVE_E;
    rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_PREDRIVE_E;
}


/*!
 ********************************************************************
 * \brief       Request one Activation of the Engine Restart Task (EngReStrt).
 *
 * \param       void
 *
 * \return      void
 *
 * This functions is used by the Engine Restart function to request
 * the activation of the EngReStrt task once.
 *
 * This function triggers disabling of ASW-processes during executing
 * of the EngReStrt task.
 * If SyC requests a drive mode switch - no matter which one - which
 * is running on a other core at the same time, than this EngReStrt
 * task request is ignored and not executed.
 * The switching is done in a dedicated task (OS_EngReStrtModeM_Task),
 * running on a low priority level (same as BG level).
  ********************************************************************
 */

void rba_OsShell_Request_EngReStrt(void)
{
    TaskStateType stTaskState;    // temp. store TaskState

    (void) GetTaskState(OS_EngReStrtModeM_Task, &stTaskState);
    if( stTaskState == SUSPENDED )  // avoid double activation of this task
    {
        (void) ActivateTask(OS_EngReStrtModeM_Task);
    }
}


/*!
 ********************************************************************
 * \brief       Switch the Tasklist to a new Tasklist.
 *
 * \param       stNewDriveMode:  Name of a Tasklist whereto the OS should switch
 *
 * \return      void
 *
 * This functions is used by EcuM to switch between drive modes:
 * Drive, Predrive, Postdrive, Shutdown.
 *
 * The function accepts each value. The switch tasklist
 * code ignores invalid values. If a switch is already
 * scheduled, but not yet executed, then a new request will be ignored.
 * The switching is done in a dedicated task (OS_ReIniModeM_Task),
 * running on a low priority level (same as BG level).
 ********************************************************************
 */

void rba_OsShell_SwitchTasklist(rba_OsShell_stModeState_ten stNewDriveMode)
{
    TaskStateType stTaskState;    // temp. store TaskState

    (void) GetTaskState(OS_ReIniModeM_Task, &stTaskState);
    if( stTaskState == SUSPENDED )  // avoid double activation of this task
    {
        rba_OsShell_stNewDriveMode_en = stNewDriveMode;
        (void) ActivateTask(OS_ReIniModeM_Task);
    }
}


/*!
 ********************************************************************
 * \brief       Get status of currently running drive mode.
 *
 * \param       void
 *
 * \return      current drive mode
 *
 * Return the ID of currently running tasklist (the drive mode).
 ********************************************************************
 */

rba_OsShell_stModeState_ten  rba_OsShell_GetTasklistState(void)
{
    return rba_OsShell_stCurrentDriveMode_en;
}


/*!
 ********************************************************************
 * \brief       activating last initialization task
 *
 * \param       void
 *
 * \return      void
 *
 * Activate SyncIni_Task and IniEnd_Task. Initialize rastercounter
 * for slow task (20ms - 1s).
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_LastIniTaskProc(void)
{
    uint16 rastercntr1;
#ifdef  OS_Mo_SyncIni_Task
    uint16 rastercntr2;
#endif

    /* Set the start values for first activation of each tasks. The values are selected
     * under the assumption that the runtime of these tasks are averaged
     * (minimally peak load) and the first activation of each task comes as quick as possible.
     * The cycle of the activation of the slow tasks repeats each second (100 times of 10ms-Raster)
     * For a standard configuration (20, 50, 100, 200, 1000ms) iteration is:
     * 24 times the 10ms-Raster doesn't start any Task
     * 66 times the 10ms-Raster starts one Task
     * 10 times the 10ms-Raster starts two Task
     */
    rba_OsShell_cntrActvTask20ms = 1;        /* Ini raster counter for activation of slow tasks */
#ifdef  OS_40ms_Task
    rba_OsShell_cntrActvTask40ms = 2;
#endif
    rba_OsShell_cntrActvTask50ms = 1;
    rba_OsShell_cntrActvTask100ms  = 2;
    rba_OsShell_cntrActvTask200ms  = 4;
    rba_OsShell_cntrActvTask1000ms = 8;

    rastercntr1 = rba_OsShell_CntrSyncIniTask;  //get current raster counter of OS_SyncIni_Task
#ifdef  OS_Mo_SyncIni_Task
    // if an optional OS_Mo_SyncIni_Task is configured then this task must be configured as
    // a Chaintask-type of task, which is chained from Os_SyncIni_Task.
    rastercntr2 = rba_OsShell_CntrMoSyncIniTask;//get current raster counter of OS_Mo_SyncIni_Task
#endif

    (void) ActivateTask(OS_SyncIni_Task);   //must activate OS_Mo_SyncIni_Task by Chaintask if OS_Mo_SyncIni_Task is configured!
    while( rba_OsShell_CntrSyncIniTask == rastercntr1) //wait until OS_SyncIni_Task is finished
    {
        Mcu_Rb_WaitNop(32);
        RBA_BSWSRV_SET_SEQUENCE_POINT();    //Sequence point enforces raster counter-variable re-read
    };    //wait until raster counter increments

#ifdef  OS_Mo_SyncIni_Task
    while( rba_OsShell_CntrMoSyncIniTask == rastercntr2) //wait until OS_Mo_SyncIni_Task is finished
    {
        Mcu_Rb_WaitNop(32);
        RBA_BSWSRV_SET_SEQUENCE_POINT();    //Sequence point enforces raster counter-variable re-read
    };    //wait until raster counter increments
#endif

    (void) ActivateTask(OS_IniEnd_Task);    //activate last Ini-Task
}


/*!
 ********************************************************************
 * \brief       activating last initialization task of InitEnd
 *
 * \param       void
 *
 * \return      void
 *
 * Activate Background task on Core0 and Core1.
 * Start the time synchronous scheduling.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_LastIniEndTaskProc(void)
{
    /*
     * BG-Tasks started via ScheduleTable each ms,
     * therefore no explicit activation of BG-tasks is necessary
     */

    /* activate OS time table with an delay of 50us */
    (void) StartScheduleTableRel (OS_Drv_Timetable, (TickType) (50000uL / OSTICKDURATION_SystemTimer));
}



/*!
 ********************************************************************
 * \brief       Handling calling of ReIni & IniDrv task.
 *
 * \param       void
 *
 * \return      void
 *
 * Call ReIni & IniDrv task if required by SyC function.
 * Must be called from within the Task OS_ReIniModeM_Task.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_ReIniModeM_Proc(void)
{
    rba_OsShell_stModeState_ten stNewDriveModeCopy_en;
    boolean st_try_again;

    do
    {
        if (SchM_TrySimpleLock_rba_OsShell_ModeM() != 0u)
        {
            /* Critical section. Prevents, that rba_OsShell_EngReStrt_Proc is running
             * in parallel on other core at the same time */

            /* get a local copy of NewDriveMode for ScheduleTable switch check because here we are in a low level (Prio 0)
             * task and it is possible to call rba_OsShell_SwitchTasklist() from a task with a higher priority.
             * */
            stNewDriveModeCopy_en = rba_OsShell_stNewDriveMode_en; /* get copy of NewDriveMode */

            if (stNewDriveModeCopy_en == RBA_OSSHELL_ST_SHUTDOWN_E)    { rba_OsShell_switch2Shutdown(); }

            switch (rba_OsShell_stCurrentDriveMode_en)  /* get current status, check if a status change is required */
            {

                case RBA_OSSHELL_ST_DRIVE_E:
                    if (stNewDriveModeCopy_en == RBA_OSSHELL_ST_POSTDRIVE_E)
                    {
                        /* no call of ReIni or IniDrv necessary in this case */
                        rba_BswSrv_SuspendCoreLocalInt();               // lock Interrupts
                        rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_POSTDRIVE_E;
                        rba_OsShell_OnChange_Drive2PostDrive_Hook();    // switching to new Mode is done
                        rba_BswSrv_ResumeCoreLocalInt();                // release Interrupts
                    }
                    break;

                case RBA_OSSHELL_ST_PREDRIVE_E:
                    if (stNewDriveModeCopy_en == RBA_OSSHELL_ST_DRIVE_E)
                    {
                        rba_OsShell_AswProcsOffAndWait();               // Asw processes off and wait until procs suspended

                        (void) ActivateTask(OS_IniDrv_Task);
                        rba_OsShell_WaitUntilTaskSuspended(OS_IniDrv_Task);

                        rba_BswSrv_SuspendCoreLocalInt();               // lock Interrupts
                        rba_OsShell_stAswProcsOn = TRUE;                // enable Asw-Tasks
                        rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_DRIVE_E;
                        rba_OsShell_OnChange_PreDrive2Drive_Hook();     // switching to new Mode is done
                        rba_BswSrv_ResumeCoreLocalInt();                // release Interrupts
                    }
                    break;

                case RBA_OSSHELL_ST_POSTDRIVE_E:
                    if (stNewDriveModeCopy_en == RBA_OSSHELL_ST_PREDRIVE_E)
                    {
                        rba_OsShell_AswProcsOffAndWait();               // Asw processes off and wait until procs suspended

                        (void) ActivateTask(OS_ReIni_Task);
                        rba_OsShell_WaitUntilTaskSuspended(OS_ReIni_Task);

                        rba_BswSrv_SuspendCoreLocalInt();               // lock Interrupts
                        rba_OsShell_stAswProcsOn = TRUE;                // enable Asw-Tasks
                        rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_PREDRIVE_E;
                        rba_OsShell_OnChange_PostDrive2PreDrive_Hook(); // switching to new Mode is done
                        rba_BswSrv_ResumeCoreLocalInt();                // release Interrupts
                    }

                    else if (stNewDriveModeCopy_en == RBA_OSSHELL_ST_DRIVE_E)
                    {
                        rba_OsShell_AswProcsOffAndWait();               // Asw processes off and wait until procs suspended

                        (void) ActivateTask(OS_ReIni_Task);
                        rba_OsShell_WaitUntilTaskSuspended(OS_ReIni_Task);
                        (void) ActivateTask(OS_IniDrv_Task);
                        rba_OsShell_WaitUntilTaskSuspended(OS_IniDrv_Task);

                        rba_BswSrv_SuspendCoreLocalInt();               // lock Interrupts
                        rba_OsShell_stAswProcsOn = TRUE;                // enable Asw-Tasks
                        rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_DRIVE_E;
                        rba_OsShell_OnChange_PostDrive2Drive_Hook();    // switching to new Mode is done
                        rba_BswSrv_ResumeCoreLocalInt();                // release Interrupts
                    }
                    else
                    {
                        /* MISRA */
                    }
                    break;

                case RBA_OSSHELL_ST_SHUTDOWN_E: /* do nothing here, job already done before entering switch/case */
                    break;

                default:
                    break; /* unknown old state, must not happen */

            } /* end of switch(rba_OsShell_stCurrentDriveMode_en) */

            SchM_ReleaseSimpleLock_rba_OsShell_ModeM();
            st_try_again = FALSE;
        } /* end of critical section */
        else
        {
            Mcu_Rb_WaitNop(32); // reduce bus load
            st_try_again = TRUE;
        }

    } while (st_try_again);
}



/*!
 ********************************************************************
 * \brief       Handling calling of EngReStrt task.
 *
 * \param       void
 *
 * \return      void
 *
 * Call EngReStrt-Task if required by EngReStrt function.
 * Must be called from within the Task OS_EngReStrtModeM_Task.
 * The request will be ignored, if at the same time a drive mode
 * switch is executed (on a other core). In this case the drive mode
 * switch is sufficient for initialization.
  ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_EngReStrt_Proc(void)
{
    if(SchM_TrySimpleLock_rba_OsShell_ModeM() != 0u)
    {
        /* Critical section. Prevents, that rba_OsShell_ReIniModeM_Proc is running
         * in parallel on other core at the same time */

        rba_OsShell_AswProcsOffAndWait();               // Asw processes off and wait until procs suspended

        (void) ActivateTask(OS_EngReStrt_Task);
        rba_OsShell_WaitUntilTaskSuspended(OS_EngReStrt_Task);

        /* Engine restart task finished, now switch back to ASW drive tasks chaining */
        rba_OsShell_stAswProcsOn = TRUE;                // enable Asw-Tasks

        SchM_ReleaseSimpleLock_rba_OsShell_ModeM();
    }       /* end of critical section */
}



/*!
 ********************************************************************
 * \brief       Asw processes off and wait until procs suspended.
 *
 * \param       void
 *
 * \return      void
 *
 * Returns if all Asw processes on all Cores are suspended.
 ********************************************************************
 */
static FUNC(void, OS_APPL_CODE) rba_OsShell_AswProcsOffAndWait(void)
{
    uint32 cntr;            // loop counter
    uint32 stAsw;           // status of Asw processes

    rba_OsShell_stAswProcsOn = FALSE;   // switch Asw-Tasks off during mode switch

    do  // wait until all critical Asw sections on all cores are suspended
    {
        stAsw=0;
        for(cntr = 0; cntr < OS_NUM_OS_CORES; cntr++)
        {
            stAsw |= rba_OsShell_stAswRun[cntr];
        }
        Mcu_Rb_WaitNop(32); // reduce bus load

    } while (stAsw != 0u);
}



/*!
 ********************************************************************
 * \brief       Switch to shutdown, step one
 *
 * \param       void
 *
 * \return      void
 *
 * Called from rba_OsShell_ReIniModeM_Proc() if a shutdown
 * is requested. Runs in the context of the task OS_ReIniModeM_Task.
 *
 * Activates the shutdown task on the currently active core.
 * The shutdown task has the highest prio of all tasks on this core
 * and therefore this task immediately gets active and supersedes
 * all other lower-prio task on this core.
 ********************************************************************
 */

static FUNC(void, OS_APPL_CODE) rba_OsShell_switch2Shutdown(void)
{
    uint32 cntr;            // loop counter

    for(cntr = 0; cntr < OS_NUM_OS_CORES; cntr++)   // initialize flags for synchronization points in shutdown
    {
        rba_OsShell_stSyncShutdown[cntr] = RBA_OSSHELL_SYNCSHUTDOWN1 + RBA_OSSHELL_SYNCSHUTDOWN2;
    }

    // Activate shutdown tasks if task exists and is assigned on this core
    // Hint: activating this task immediately stops execution code here.
    // -------------------------------------------------------------------
#ifdef OS_Shutdown_Asw1_Task
    if( OS_CORE_FOR_TASK(OS_Shutdown_Asw1_Task) == GetCoreID() )
    {
        (void) ActivateTask(OS_Shutdown_Asw1_Task);
    }
#endif

#ifdef OS_Shutdown_Asw2_Task
    if( OS_CORE_FOR_TASK(OS_Shutdown_Asw2_Task) == GetCoreID() )
    {
        (void) ActivateTask(OS_Shutdown_Asw2_Task);
    }
#endif

    (void) ActivateTask(OS_Shutdown_Bsw_Task);

    // this function will never finish because a shutdown task with highest priority
    // was activated...
}



/*!
 ********************************************************************
 * \brief       Switch to shutdown (second and last part)
 *
 * \param       void
 *
 * \return      void (but function does not return!)
 *
 * Switch to shutdown, second and last part of shutdown handling.
 * This function must be called just after the second
 * synchronization point and does not return!
 * Activates a 10ms-shutdown-task and a seq-shutdown-task which will
 * run until power switches off.
 ********************************************************************
 */

static FUNC(void, OS_APPL_CODE) rba_OsShell_switch2ShutdownExit(void)
{
    uint32 tiStart;

    if( rba_OsShell_stCurrentDriveMode_en == RBA_OSSHELL_ST_PREDRIVE_E)
    {
        rba_OsShell_OnChange_PreDrive2Shutdown_Hook();  // call "entering shutdown from predrive" hook
    }

    rba_OsShell_OnEnter_Shutdown_Hook();    // call "entering shutdown" hook

    rba_OsShell_stCurrentDriveMode_en = RBA_OSSHELL_ST_SHUTDOWN_E;  // set OsShell internal Status -> Shutdown reached

    // Workaround for EbOs-Errata 4476, wait 1ms (1.1ms used to be safe) before starting new ScheduleTable
    tiStart = Mcu_Rb_GetSysTimePart( TIM0 );
    while ( (Mcu_Rb_GetSysTimePart( TIM0 ) - tiStart) <  MCU_RB_US_TO_TIM0TICKS(1100) )
    {
        Mcu_Rb_WaitNop(32);
    }

    /* activate timetable for Shutdown phase with an delay of 50us*/
    (void) StartScheduleTableRel (OS_Shutdown_Timetable, (TickType) (50000uL / OSTICKDURATION_SystemTimer));

    (void) ActivateTask(OS_Shutdown_Seq_Task); // this shutdown-task has high prio, starts immediately and will never return.
}



/*!
 ********************************************************************
 * \brief       Shutdown synchronization point 1.
 *
 * \param       void
 *
 * \return      void
 *
 * Called on each core.
 * Activate shutdown tasks on all other cores, then wait
 * until all cores have reached this synchronization point in
 * shutdown phase. At this point all interrupts and task on all cores
 * are finished or stalled (because the have lower task priority's).
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_Sync1Shutdown(void)
{
    uint32 cntr;            // loop counter
    uint32 stSync;          // synchronization status of all cores

    // If this process runs on the same core where OS_ReIniModeM_Task is assigned then this is
    // the first shutdown task which was activated on the same core where shutdown begins.
    // In this case stop the schedule table and disable all configured interrupts.
    if( OS_CORE_FOR_TASK(OS_ReIniModeM_Task) == GetCoreID() )
    {
        /* MR12 RULE 11.5 VIOLATION: missing cast in RTA-OS macros in code from ETAS. */
        Os_DisableAllConfiguredInterrupts();        // Disable all Interrupt sources (but not OS own cross core ISRs!)
        (void) StopScheduleTable(OS_Drv_Timetable); // stop timetable immediately
        /* MR12 RULE 11.5 VIOLATION: missing cast in RTA-OS macros in code from ETAS. */
        Os_Enable_rba_OsShell_SystemTimer();        // Enable OS System-Timer interrupt to keep the OS alive. The Alarm-Timer is
                                                    // not enabled here because Alarm-Task (e.g. Monitoring) must not occur in shutdown

        // Now activate shutdown tasks (if task exists) on all other cores.
        // The shutdown task has the highest priority and therefore does immediately
        // stop scheduling of all other task on the specific core. The shutdown
        // tasks will not finish, they will run into a never ending loop.
        // OS_Shutdown_Bsw_Task exist on multicore and single core systems and
        // therefore the shutdown works on both processors types.
        // ----------------------------------------------------------------------
#ifdef OS_Shutdown_Asw1_Task
        if( OS_CORE_FOR_TASK(OS_Shutdown_Asw1_Task) != GetCoreID() )
        {
            (void) ActivateTask(OS_Shutdown_Asw1_Task);
        }
#endif

#ifdef OS_Shutdown_Asw2_Task
        if( OS_CORE_FOR_TASK(OS_Shutdown_Asw2_Task) != GetCoreID() )
        {
            (void) ActivateTask(OS_Shutdown_Asw2_Task);
        }
#endif

        if( OS_CORE_FOR_TASK(OS_Shutdown_Bsw_Task) != GetCoreID() )
        {
            (void) ActivateTask(OS_Shutdown_Bsw_Task);
        }
    }

    // set status: this core reached its synchronization point 1
    rba_OsShell_stSyncShutdown[GetCoreID()] &= (uint8) (~RBA_OSSHELL_SYNCSHUTDOWN1);

    do  // wait until all cores reached their synchronization point
    {
        stSync=0;
        for(cntr = 0; cntr < OS_NUM_OS_CORES; cntr++)
        {
            stSync |= ( rba_OsShell_stSyncShutdown[cntr] & RBA_OSSHELL_SYNCSHUTDOWN1 );
        }
        Mcu_Rb_WaitNop(32); // reduce bus load

    } while (stSync != 0u);     // repeat until all cores are synchronized
}



/*!
 ********************************************************************
 * \brief       Shutdown synchronization point 2
 *
 * \param       void
 *
 * \return      void (but function does not return!)
 *
 * Called on each core.
 * Waits, until all cores have reached this synchronization point
 * in shutdown phase and then stop the execution (while(1)) on
 * all cores with the exception of the BSW core. On BSW core
 * this function calls the second and last part of shutdown.
 * Synchronization is required to be sure, that the core specific
 * shutdown tasks have configured their Wdog (and maybe other configurations).
 * When this is done the Shutdown_Seq_Task and the cyclic
 * Shutdown_10ms_task could be activated safely on BSW core.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_Sync2Shutdown(void)
{
    uint32 cntr;            // loop counter
    uint32 stSync;          // synchronization status of all cores

    // set status: this core reached own synchronization point 2
    rba_OsShell_stSyncShutdown[GetCoreID()] &= (uint8) (~RBA_OSSHELL_SYNCSHUTDOWN2);

    // if this function is called from BSW core finish the shutdown!
    if( OS_CORE_FOR_TASK(OS_Shutdown_Bsw_Task) == GetCoreID() ) // is true if this is the BSW core
    {
        do  // wait until all cores reached their synchronization point
        {
            stSync=0;
            for(cntr = 0; cntr < OS_NUM_OS_CORES; cntr++)
            {
                stSync |= ( rba_OsShell_stSyncShutdown[cntr] & RBA_OSSHELL_SYNCSHUTDOWN2 );
            }
            Mcu_Rb_WaitNop(32); // reduce bus load
        } while (stSync != 0u );

        rba_OsShell_switch2ShutdownExit();  // call last part of shutdown, does not return
    }

    else    // else avoids compiler warning: function might be candidate for attribute 'noreturn'
    {
        while(1){ Mcu_Rb_WaitNop(32); }     // no return, this loop stops the current core until power of
    }
}



/*!
 ********************************************************************
 * \brief       Trigger next background tasks.
 *
 * \param       void
 *
 * \return      void
 *
 * This process must be called from within a fast Task (e.g.: OS_1ms_Task).
 *
 * The BG tasks are started from a time slot to avoid load on CPU buses
 * from a fast repeating BG task.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_TriggerBg_Proc(void)
{
    TaskStateType stTaskState;

	if( rba_OsShell_stBgTaskID_stop == FALSE)
	{
#ifdef  OS_BswBg_Task
	    (void) GetTaskState(OS_BswBg_Task, &stTaskState);
        if( stTaskState == SUSPENDED ) { (void) ActivateTask(OS_BswBg_Task);}
#endif

#ifdef OS_Asw1Bg_Task
        (void) GetTaskState(OS_Asw1Bg_Task, &stTaskState);
        if( stTaskState == SUSPENDED ) { (void) ActivateTask(OS_Asw1Bg_Task);}
#endif

#ifdef  OS_Asw2Bg_Task
        (void) GetTaskState(OS_Asw2Bg_Task, &stTaskState);
        if( stTaskState == SUSPENDED ) { (void) ActivateTask(OS_Asw2Bg_Task);}
#endif
	}

}



/*!
 ********************************************************************
 * \brief       Wait until task is suspended
 *
 * \param       TaskID
 *
 * \return      void
 *
 * This process must only be called from within a task whose priority
 * is lower than the priority of the task which is checked here.
 *
 ********************************************************************
 */

static FUNC(void, OS_APPL_CODE) rba_OsShell_WaitUntilTaskSuspended(TaskType TaskID)
{
    TaskStateType stTaskState;  // save TaskState

    /* Wait until the task is suspended.
     * Returns immediately if the task is on the same core, because in this case
     * the task must have a higher priority and therefore is already suspended.
     * Waits only, if the task is on a different core. In this case it returns,
     * when the task on the other core terminates.
     */
    do
    {
        Mcu_Rb_WaitNop(32); // reduce bus load
        (void) GetTaskState(TaskID, &stTaskState);
    } while( stTaskState != SUSPENDED );
}



/*!
 ********************************************************************
 * \brief       Activate long period tasks.
 *
 * \param       void
 *
 * \return      void
 *
 * Active long period tasks (20ms - 1s) at the end of the 10ms task.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_ActivateLongPeriodTasks(void)
{
    rba_OsShell_cntrActvTask20ms--;
    if(rba_OsShell_cntrActvTask20ms <= 0)
    {
        rba_OsShell_cntrActvTask20ms = RBA_OSSHELL_RELOAD_VAL_R20MS_CTR;
        (void) ActivateTask(OS_20ms_Task);
    }

#ifdef  OS_40ms_Task
    rba_OsShell_cntrActvTask40ms--;
    if(rba_OsShell_cntrActvTask40ms <= 0)
    {
        rba_OsShell_cntrActvTask40ms = RBA_OSSHELL_RELOAD_VAL_R40MS_CTR;
        (void) ActivateTask(OS_40ms_Task);
    }
#endif

    rba_OsShell_cntrActvTask50ms--;
    if(rba_OsShell_cntrActvTask50ms <= 0)
    {
        rba_OsShell_cntrActvTask50ms = RBA_OSSHELL_RELOAD_VAL_R50MS_CTR;
        (void) ActivateTask(OS_50ms_Task);
    }

    rba_OsShell_cntrActvTask100ms--;
    if(rba_OsShell_cntrActvTask100ms <= 0)
    {
        rba_OsShell_cntrActvTask100ms = RBA_OSSHELL_RELOAD_VAL_R100MS_CTR;
        (void) ActivateTask(OS_100ms_Task);
    }

    rba_OsShell_cntrActvTask200ms--;
    if(rba_OsShell_cntrActvTask200ms <= 0)
    {
        rba_OsShell_cntrActvTask200ms = RBA_OSSHELL_RELOAD_VAL_R200MS_CTR;
        (void) ActivateTask(OS_200ms_Task);
    }

    rba_OsShell_cntrActvTask1000ms--;
    if(rba_OsShell_cntrActvTask1000ms <= 0)
    {
        rba_OsShell_cntrActvTask1000ms = RBA_OSSHELL_RELOAD_VAL_R1000MS_CTR;
        (void) ActivateTask(OS_1000ms_Task);
    }
}


#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


/*! @} */

/* <BASDKey>
*********************************************************************************************************
* $History__:$
*********************************************************************************************************
</BASDKey>*/
