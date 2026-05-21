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

#ifndef RBA_BYPINT_CALPRMS_H
#define RBA_BYPINT_CALPRMS_H


/*************************/
/* Measurements for A2L  */
/*************************/


/****************/
/* NoSerap-DATA */
/****************/


/* 16-bit */
#define  RBA_BYP_START_SEC_CALIB_16
#include "rba_Byp_MemMap.h"

extern const volatile uint16 rba_BypInt_Hook_KWB[RBA_BYPINT_NUMFUNC];

#define  RBA_BYP_STOP_SEC_CALIB_16
#include "rba_Byp_MemMap.h"

/* 32-bit */
#define  RBA_BYP_START_SEC_CALIB_32
#include "rba_Byp_MemMap.h"

extern void (*const rba_BypInt_adFunc_KWB[RBA_BYPINT_NUMFUNC]) (uint8 Value_u8);

#define  RBA_BYP_STOP_SEC_CALIB_32
#include "rba_Byp_MemMap.h"



/***************/
/* DSERAP-DATA */
/****************/






/* RBA_BYPINT_CALPRMS_H */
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
