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

#ifndef RBA_OSSHELL_DRIVER_H
#define RBA_OSSHELL_DRIVER_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#include "rba_OsShell_Cfg.h"

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

void rba_OsShell_SystemTimerInit(void);
void rba_OsShell_AlarmTimerInit(void);

void rba_OsShell_SystemTimer_Isr(void);
void rba_OsShell_AlarmTimer_Isr(void);

void rba_OsShell_InitBiv0(void);
void rba_OsShell_InitBiv1(void);
void rba_OsShell_InitBiv2(void);

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
