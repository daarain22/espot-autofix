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

#ifndef RBA_RUNTIME_CFG_H_
#define RBA_RUNTIME_CFG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "Std_Types.h"

/*
 ***********************************************************************************************************************
 * Preprocessor defines
 ***********************************************************************************************************************
 */

 /* Helper macro, do not change */
#define RBA_RUNTIME_MON_LIST_ENTRY(x) { x, &Os_Entry_##x }

/*! Common ************************************************************************************************************/

/* Enable version info api */
#define RBA_RUNTIME_VERSIONINFOAPI STD_ON


/* How often is the main function called in one second?
 * This depends on the task in which the runnable is integrated
 * E.g. 100ms task -> 10
         40ms task -> 25 */
#define RBA_RUNTIME_MAINFCT_CALLS_PER_SECOND 10u

/* How fast is the free running counter clocked */
#define RBA_RUNTIME_TICKS_PER_SECOND    100000000u


/* Enable/disable callback to acquire idle time for systems with background tasks
 * If this is off the idle time of the idle callback of the OS is used
 * If this is on the callback <rba_Runtime_Cbk_GetIdleTime> must be supplied
 * Prototype in rba_Runtime.h:
FUNC (uint32, RBA_RUNTIME_CALLOUT_CODE) rba_Runtime_Cbk_GetIdleTime (uint8_least coreId);
 * It must return the consumed time in idle mode in accumulated ticks (in a free running counter way that overflows
 * from max of uint32 to 0) */
#define RBA_RUNTIME_IDLETIMECALLBACK STD_OFF


/*! Controlled measurement ********************************************************************************************/

/* Enable run-time controlled measurement (e.g. over WinRtm) */
#define RBA_RUNTIME_CTRL STD_ON

/* Number of concurrent measurements per core.
   Increasing this value will speed up the batch measurement but does occupy RAM and breakpoint units or runtime
   in case of missing hardware support.
   The value must be between 1 and 4

   For hardware supported measurements:
   Breakpoint unit 0 and 1 is occupied in setting <1>
   On IFX: 0 to 2 in setting <2>, 0 to 3 in setting <3> and 0 to 4 in setting <4>
   On JDP: 0 to 3 in setting <2>, 0 to 5 in setting <3> and 0 to 7 in setting <4>
   If a debugger is used during measurements these breakpoint units must be disable in the breakpoint configuration of
   the debugger. */
/* if RBA_RUNTIME_CTRL is off this value has no impact */
#define RBA_RUNTIME_CTRL_CONC_MSRS 1u

/* Definition of interface type for controlled measurement. If set to CalibMeas the definition of the input structure
   is "calibration" and in some cases leads to a constant structure in flash. So it may not be accessable from a
   debugger, only from a measure/calibration tool like INCA. */
#define RBA_RUNTIME_INTERFACE_DEBUGGER   1u
#define RBA_RUNTIME_INTERFACE_CALIBMEAS  2u
#define RBA_RUNTIME_DUALMODE             3u
#define RBA_RUNTIME_INTERFACE RBA_RUNTIME_INTERFACE_DEBUGGER

/* Bit mask to exclude cores from controlled measurement (if no task runs on it).
   Examples:
   0 -> no core is excluded,
   1 -> logical core 0 is excluded,
   2 -> logical core 1 is excluded,
   3 -> logical core 0 and core 1 are excluded, etc. */
#define RBA_RUNTIME_CTRL_EXCLUDED_CORES 1u


/*! Task/ISR and systemload monitoring ********************************************************************************/

/* How often should the monitoring build statistical values per minute (systemload and stats that are turned on below).
 * In a time frame the free running counter must not overflow (e.g. with 333MHz a timeframe is max. 12,8seconds -> 5) */
#define RBA_RUNTIME_MON_SAMPLES_PER_MINUTE 60u

/* Should the monitoring build statistical values for ISRs */
#define RBA_RUNTIME_MON_ISR_STAT STD_ON
/* Should the monitoring build statistical values for tasks */
#define RBA_RUNTIME_MON_TASK_STAT STD_ON

/* Which ISRs should be monitored, the order will define the index in the monitoring array output
 * ISR monitoring can be deactivated with an undefined list */
#define RBA_RUNTIME_MON_ISR_LIST  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_ESC_SyncPreSwActv_Task_ISR),  \
   RBA_RUNTIME_MON_LIST_ENTRY(rba_OsShell_AlarmTimer),  \
   RBA_RUNTIME_MON_LIST_ENTRY(rba_OsShell_SystemTimer),  { (ISRType)0u, NULL_PTR }

/* Which tasks should be monitored, the order will define the index in the monitoring array */
#define RBA_RUNTIME_MON_TASK_LIST  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Asw1App_Dsm_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Asw1Bg_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_BswApp_Dsm_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Asw2Bg_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_Bg_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_IniEnd_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_Ini_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_EngReStrtModeM_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_IniEnd_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Ini_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_ReIniModeM_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Shutdown_Seq_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_1000ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_DSM_Clear_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_IniDrv_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_ReIni_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Shutdown_Asw1_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Shutdown_Asw2_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Shutdown_Bsw_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_200ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_100ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_100ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_50ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_20ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_20ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWupAsw1_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_InfraAsw1App_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_InfraAsw2App_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Shutdown_10ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_5ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_2ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_CalWup_2ms_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_SyncPre_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_EngReStrt_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_EpmNoSync_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_SyncFirst_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_SyncIni_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_SyncS0_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_SyncS1_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_Mo_Task),  \
   RBA_RUNTIME_MON_LIST_ENTRY(OS_1ms_Task),  { (TaskType)0u, NULL_PTR }


/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name___:$
 ***********************************************************************************************************************
</BASDKey>*/

#endif /* RBA_RUNTIME_CFG_H_ */

