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
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_OSSHELL_MODEM_H
#define RBA_OSSHELL_MODEM_H


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "rba_OsShell_Cfg.h"
#include "Os.h"
#include "rba_BswSrv.h"


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/* Definition of possible states (PreDrive, PostDrive, Drive) and Shutdown-Phase */
typedef enum
{
    RBA_OSSHELL_ST_PREDRIVE_E,
    RBA_OSSHELL_ST_DRIVE_E,
    RBA_OSSHELL_ST_POSTDRIVE_E,
    RBA_OSSHELL_ST_SHUTDOWN_E
}rba_OsShell_stModeState_ten;


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"
void rba_OsShell_IniTasklist( void );
void rba_OsShell_SwitchTasklist(rba_OsShell_stModeState_ten stNewDriveMode );
void rba_OsShell_Request_EngReStrt(void);
rba_OsShell_stModeState_ten rba_OsShell_GetTasklistState(void);

void rba_OsShell_LastIniTaskProc(void);
void rba_OsShell_LastIniEndTaskProc(void);
void rba_OsShell_EngReStrt_Proc(void);
void rba_OsShell_ReIniModeM_Proc(void);
void rba_OsShell_CallEngReStrt_Proc(void);
void rba_OsShell_TriggerBg_Proc(void);
void rba_OsShell_Sync1Shutdown(void);
void rba_OsShell_Sync2Shutdown(void);

void rba_OsShell_ActivateLongPeriodTasks(void);

/* hook for the integrator to execute very short code-sequences
 * after ReIni & IniDrv.
 */
void rba_OsShell_OnChange_PreDrive2Drive_Hook(void);
void rba_OsShell_OnChange_Drive2PostDrive_Hook(void);
void rba_OsShell_OnChange_PostDrive2Drive_Hook(void);
void rba_OsShell_OnChange_PostDrive2PreDrive_Hook(void);
void rba_OsShell_OnChange_PreDrive2Shutdown_Hook(void);
void rba_OsShell_OnEnter_Shutdown_Hook(void);

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"

extern volatile boolean rba_OsShell_stAswProcsOn;
extern volatile uint8 rba_OsShell_stAswRun[OS_NUM_OS_CORES];

#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"



/* <BASDKey>
*********************************************************************************************************
* $History__:$
*********************************************************************************************************
</BASDKey>*/


/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/

#endif /* RBA_OSSHELL_MODEM_H */
