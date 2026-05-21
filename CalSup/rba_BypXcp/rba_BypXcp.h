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

#ifndef RBA_BYPXCP_H
#define RBA_BYPXCP_H

#include "rba_BypXcp_Cfg.h"

#define RBA_BYPXCP_HOOKTABLE                &rba_BypXcp_HookTable_cau32[0]
#define RBA_BYPXCP_HOOKTABLE_ENTRIES        (RBA_BYPDRV_NUMHOOKS + RBA_BYPDRV_NUMEHOOKS + 1uL)
#define RBA_BYPXCP_MAXLOST_RASTER           RBA_BYPDRV_MAX_LOST_RASTER

#define  RBA_BYP_START_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"
extern uint8 rba_BypXcp_stStimEvents_au8[];
extern uint8 rba_BypXcp_ctTaskDelay_au8[];
#define  RBA_BYP_STOP_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"


#define  RBA_BYP_START_SEC_CONST_32
#include "rba_Byp_MemMap.h"
extern const uint32 rba_BypXcp_HookTable_cau32[];
extern const uint32 rba_BypXcp_idxStartLookupTableEhooks_cu32;
extern const uint32 rba_BypXcp_idxEndLookupTableEhooks_cu32;
#define  RBA_BYP_STOP_SEC_CONST_32
#include "rba_Byp_MemMap.h"

/* RBA_BYPXCP_H */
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
