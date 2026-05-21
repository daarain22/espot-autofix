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

#ifndef RBA_BYPINT_PRIV_H
#define RBA_BYPINT_PRIV_H


/********************/
/* defines          */

/********************/
/* Typedefs         */
typedef struct
{
    rba_BypDrv_stEnable_ten  stEcu_en;
    /* state of internal bypass                                                                   */
    uint8                    EnableOld_u8;
} rba_BypInt_tst;

/********************/
/* Variables        */

#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

extern rba_BypInt_tst     rba_BypInt_st;

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"


/********************/
/* Function         */




/* RBA_BYPINT_PRIV_H */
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
