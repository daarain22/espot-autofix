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

#ifndef RBA_BYPXCP_PRV_H
#define RBA_BYPXCP_PRV_H

#if (RBA_BYP_VX1000_ENABLE != 0)

#include "VX1000.h"

/* STIM event return codes    */
#define RBA_BYPXCP_EVT_INACTIVE   VX1000_STIM_RET_INACTIVE
#define RBA_BYPXCP_EVT_SUCCESS    VX1000_STIM_RET_SUCCESS
#define RBA_BYPXCP_EVT_TIMEOUT    VX1000_STIM_RET_TIMEOUT
#define RBA_BYPXCP_EVT_ERROR      VX1000_STIM_RET_ERROR

#else

/* STIM event return codes    */
#define RBA_BYPXCP_EVT_INACTIVE   0
#define RBA_BYPXCP_EVT_SUCCESS    1
#define RBA_BYPXCP_EVT_TIMEOUT    2
#define RBA_BYPXCP_EVT_ERROR      3

#endif


typedef struct
{
    uint8                     EnableOld_u8; /* Last Value of global bypass switch rba_BypXcp_Enable_C */
    rba_BypDrv_stEnable_ten   stEcu_en;     /*state of Xcp (inactive, waiting, active) */
} rba_BypXcp_State_tst;

#define  RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

extern  rba_BypXcp_State_tst      rba_BypXcp_State_st;

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"



/* RBA_BYPXCP_PRV_H */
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
