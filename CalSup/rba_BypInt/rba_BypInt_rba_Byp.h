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

#ifndef RBA_BYPINT_RBA_BYP_H
#define RBA_BYPINT_RBA_BYP_H


/************************************************************************/
/* This Header-File is used to inside the complete STCOMP rba_Byp       */
/************************************************************************/
#if (RBA_BYP_INT_ENABLE != 0)

#include "rba_BypInt_Cfg_rba_Byp.h"
#include "rba_BypInt_CalPrms.h"


/* defines */

/* Typedefs */


/* Variables */




/* Function */
#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

extern uint32 rba_BypInt_Init(void);
extern uint32 rba_BypInt_StateMachine(uint32 isIni_u32);

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_INT_ENABLE != 0) */
#endif

/* RBA_BYPINT_RBA_BYP_H */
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
