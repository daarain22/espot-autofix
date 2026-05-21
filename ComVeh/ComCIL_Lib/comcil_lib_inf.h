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

#ifndef _COMCIL_LIB_INF_H
#define _COMCIL_LIB_INF_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Interface header of atomic component ComCIL_lib
 *
 * \scope
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "comcil_co_pub.h"
#include "comcil_lib_pub.h"

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "comcil_co_dat.h"
#include "comcil_lib_dat.h"
#include "comcil_msg.h"

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Library functions with inline/no-inline implementation (always include the code)
 ***************************************************************************************************
 */

#include "comcil_lib_inl.h"


/*
 ***************************************************************************************************
 * Extern Declerations
 ***************************************************************************************************
 */

/* enabled Rx CAN frames pre CAN node */
extern uint8 *ComCIL_stFrmRxEnaCAN_acu8[];
/* enabled Tx CAN frames pre CAN node */
extern uint8 *ComCIL_stFrmTxEnaCAN_acu8[];

/* private link to hidden interface of CAN because the official function doesn't work properly */
extern uint8  Can_MsgStatus_u8[];

/* Pointer to the IPDU table */
extern const Frm_Ipdu_t *Frm_ipdu_pcs;
/* Pointer to frame scheduler message table */
extern const FrmSch_SchedMsgTab_t *FrmSch_SchedLocal_ps;
extern const FrmSch_SchedMsgTab_t FrmSch_SchedTab_cs[];

#endif /* _COMCIL_LIB_INF_H */
