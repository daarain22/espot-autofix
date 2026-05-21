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

#ifndef RBA_SVBB_CFG_H
#define RBA_SVBB_CFG_H


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define RBA_SVBB_DEV_ERROR_DETECT         STD_OFF
#define RBA_SVBB_ENABLE                   0u    /* Enable Service Based Bypass */

#define RBA_SVBB_ETK_ENABLE               0u    /* Enable Svbb via Etk */
#define RBA_SVBB_XCP_ENABLE               0u    /* Enable Svbb via Xcp */
#define RBA_SVBB_DISABLE_STIM             0u    /* Enable each Sp by individual calibration label  */







#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* ServicePoints */


#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* RBA_SVBB_CFG_H */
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
