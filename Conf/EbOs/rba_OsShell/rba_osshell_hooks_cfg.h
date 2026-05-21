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
* $Class_____:H$
* $Name______:rba_OsShell_Hooks_Cfg$
* $Variant___:AR40.6.2.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_OSSHELL_HOOKS_CFG_H
#define RBA_OSSHELL_HOOKS_CFG_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#include "Os.h"


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"
void rba_OsShell_Shutdown_Bsw_Proc(void);
#if OS_NUM_CORES>1
void rba_OsShell_Shutdown_Asw1_Proc(void);
void rba_OsShell_Shutdown_Asw2_Proc(void);
#endif


void rba_OsShell_Cbk_TaskStart(TaskType task);
void rba_OsShell_Cbk_TaskEnd(TaskType task);
void rba_OsShell_Cbk_ISRStart(ISRType isr);
void rba_OsShell_Cbk_ISREnd(ISRType isr);

#define RBA_OSSHELL_STOP_SEC_CODE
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

#endif
