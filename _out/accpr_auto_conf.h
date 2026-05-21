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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef ACCPR_AUTO_CONF_H_
#define ACCPR_AUTO_CONF_H_


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee_Prv.h"
#include "Fls_Prv.h"



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


#define NUM_STAT_SECTIONS     15
#define NUM_DYN_SECTIONS      25




/*
 ***************************************************************************************************
 * Referenced linker labels
 ***************************************************************************************************
 */

RBA_MEMLAY_USE_LABEL (extern uint32, __PROTRAM_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __PROTRAM_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __BSS_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __BSS_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __BSS_REINI_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __BSS_REINI_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SBSS_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SBSS_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SBSS_REINI_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SBSS_REINI_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ZBSS_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ZBSS_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ZBSS_REINI_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ZBSS_REINI_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ENVRAM_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ENVRAM_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __PORSTRAM_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __PORSTRAM_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __DATA_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __DATA_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SDATA_SIA_ACCPR_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __SDATA_SIA_ACCPR_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK0_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK0_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK1_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK1_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK2_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_STACK2_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA0_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA0_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA1_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA1_END[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA2_START[]);
RBA_MEMLAY_USE_LABEL (extern uint32, __ASW_CSA2_END[]);




#endif /* ACCPR_AUTO_CONF_H_ */
