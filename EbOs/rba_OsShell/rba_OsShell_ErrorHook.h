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

#ifndef _RBA_OSSHELL_ERRORHOOK_H
#define _RBA_OSSHELL_ERRORHOOK_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      os_error_pri
 *
 * \scope               API
 ***************************************************************************************************
 */

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

// Different sources of error
#define RBA_OSSHELL_ERROR_OS  1             // call Standard OS-Error-Hook
#define RBA_OSSHELL_ERROR_TASKCHAIN  2      // call Task-Chain Error-Hook


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

FUNC(void, OS_APPL_CODE) rba_OsShell_ErrorHookIni ( void );
FUNC(void, OS_APPL_CODE) rba_OsShell_ErrorHook ( uint8 ErrorSource, StatusType Error );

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
