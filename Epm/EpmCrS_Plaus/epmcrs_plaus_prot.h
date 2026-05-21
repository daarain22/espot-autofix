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

#ifndef _EPMCRS_PLAUS_PROT_H
#define _EPMCRS_PLAUS_PROT_H


/*
 ***************************************************************************************************
 * Atomic generated includes not allowed but no other way is possible
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


// define for resolution of factors for plausibility window. Shift result with this value right
// after multiplication with factors from EpmCrS_plaus_dat.h
#define EPMCRS_FACPLAUSRES 4

/*
 ***************************************************************************************************
 * extern-declarations for owned messages
 ***************************************************************************************************
 */
MEMLAY_USE_ENVRAM(extern uint8, EpmCrS_ctReSyncAgClkDelta);
MEMLAY_USE_ENVRAM(extern uint8, EpmCrS_ctReSyncAgClkDeltaTot);

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmCrS_Plaus_Ini(void);   //this is an EPM-internal service
__PRAGMA_USE__CODE__epm__HighSpeed__END



#endif
