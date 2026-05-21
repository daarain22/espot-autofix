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

#ifndef RBA_SVBBXCP_RBA_BYP_H
#define RBA_SVBBXCP_RBA_BYP_H

/************************************************************************/
/* This Header-File is used inside the complete STCOMP rba_Svbb         */
/************************************************************************/

#if (RBA_SVBB_XCP_ENABLE != 0)

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#if (RBA_SVBB_XCP_MAX_LOST_RASTER_CAL_ENABLE == 1)
#  define RBA_SVBB_XCP_MAX_LOST_RASTER     SchM_CData_rba_SvbbXcp_rba_SvbbXcp_MaxLostRaster_C()
#else
#  define RBA_SVBB_XCP_MAX_LOST_RASTER     RBA_SVBB_XCP_MAX_LOST_RASTER_VALUE
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

extern uint8 rba_SvbbXcp_ctMissingStimData_au8[RBA_SVBB_XCP_NUM_STIMEVENTS];

#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"


/*
 **********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************
*/
#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

extern uint32 rba_SvbbXcp_Monitor(void);
extern void rba_SvbbXcp_StateMachine(void);
extern void rba_SvbbXcp_Ini(void);

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_XCP_ENABLE != 0) */
#endif

/* RBA_SVBBXCP_RBA_BYP_H */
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
