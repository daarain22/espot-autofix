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

/*!
 * \rba_comp rba_BypXcp
 *  @{
 */

#include "rba_Byp.h"
#include "rba_BypXcp.h"

#if (RBA_BYP_XCP_ENABLE != 0)

#define  RBA_BYP_START_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"
uint8 rba_BypXcp_stStimEvents_au8[RBA_BYPXCP_VX1000_STIM_EVENT_COUNT];
uint8 rba_BypXcp_ctTaskDelay_au8[RBA_BYPXCP_VX1000_STIM_EVENT_COUNT];
#define  RBA_BYP_STOP_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"


#define  RBA_BYP_START_SEC_CONST_32
#include "rba_Byp_MemMap.h"
const uint32 rba_BypXcp_idxStartLookupTableEhooks_cu32 = RBA_BYPDRV_NUMHOOKS + 1uL;
const uint32 rba_BypXcp_idxEndLookupTableEhooks_cu32   = RBA_BYPXCP_HOOKTABLE_ENTRIES - 1uL;
#define  RBA_BYP_STOP_SEC_CONST_32
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_XCP_ENABLE != 0) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
