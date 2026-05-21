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
* $Name______:rba_OsShell_Cfg_SchM$
* $Variant___:AR40.6.2.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_OSSHELL_CFG_SCHM_H
#define RBA_OSSHELL_CFG_SCHM_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_BswSrv.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

/*
 * This Simple-Lock-Macro used to prevent, that EngRestrt and ReIni/IniDrv Task are scheduled in parallel
 * on different cores at the same time.
 */
/* MISRA RULE 19.4 VIOLATION: a define to make the lock macros configurable */
#define SchM_DeclareSimpleLock_rba_OsShell_ModeM   rba_BswSrv_SimpleLock_to rba_OsShell_ModeM_SimpleLock_st
#define SchM_TrySimpleLock_rba_OsShell_ModeM()     rba_BswSrv_TryToGetSimpleLock(&rba_OsShell_ModeM_SimpleLock_st)
#define SchM_ReleaseSimpleLock_rba_OsShell_ModeM() rba_BswSrv_ReleaseSimpleLock(&rba_OsShell_ModeM_SimpleLock_st)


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
#define RBA_OSSHELL_START_SEC_VAR_CLEARED_LOCK_32
#include "rba_OsShell_MemMap.h"
extern SchM_DeclareSimpleLock_rba_OsShell_ModeM;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_LOCK_32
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
