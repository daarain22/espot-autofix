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

#ifndef RBA_OSSHELL_CBK_H_
#define RBA_OSSHELL_CBK_H_


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ComStack_Types.h"


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/************************************************************
 * Callback to be called by PduR when the T1 CAN message
 * from PC host arrived.
 ************************************************************/
FUNC(void, PDUR_CODE) rba_OsShell_TxConfirmation(VAR(PduIdType, AUTOMATIC) id);
FUNC(void, PDUR_CODE) rba_OsShell_RxIndication( VAR(PduIdType, AUTOMATIC) id, P2CONST( PduInfoType, AUTOMATIC, PDUR_APPL_DATA ) data);

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

#endif /* RBA_OSSHELL_CBK_H_ */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
