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


#ifndef RBA_OSSHELL_GETSTARTUPTIME_H_
#define RBA_OSSHELL_GETSTARTUPTIME_H_

#include "Platform_Types.h"
#include "Mcu_Rb_SystemTimer.h"

/***********************************************************************************************************************
* Defines/Macros
***********************************************************************************************************************/
#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
extern uint16 rba_OsShell_tiResetFrst10ms;
extern uint16 rba_OsShell_tiPowerOnFrst10ms;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"
void rba_OsShell_GetStartupTime_Proc(void);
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
