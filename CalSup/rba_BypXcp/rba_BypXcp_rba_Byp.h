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

#ifndef RBA_BYPXCP_RBA_BYP_H
#define RBA_BYPXCP_RBA_BYP_H

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"
extern uint32 rba_BypXcp_Init(void);
extern void rba_BypXcp_Monitor(uint8* stEvent_pu8, uint8* TaskDelay_pu8, uint8 stXcpEventCurrent_u8);
extern uint32 rba_BypXcp_StateMachine(void);
#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* RBA_BYPXCP_RBA_BYP_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
