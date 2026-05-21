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

#ifndef _EPMHCRS_INTERFACE_PROT_H
#define _EPMHCRS_INTERFACE_PROT_H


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


/*
 ***************************************************************************************************
 * extern-declarations for owned messages
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
//services from epmhcrs_interface
extern void  EpmHCrS_InterfaceInin (void);
extern void  EpmHCrS_SetPlausWin(sint32 tiGlitchFilterAct, sint32 tiGlitchFilterInAct,
                                uint8 facIncPlausLow, uint8 facIncPlausHigh, uint8 facGapPlausHigh);
extern void  EpmHCrS_SetGapCrit(uint8 facGapCrit1, uint8 facGapCrit2);
extern void  EpmHCrS_SetIgnLimit(sint32 tiIgnSig, uint8 numIgnInc, sint16 nMaxInc);
extern uint8 EpmHCrS_GetBufIncPer(sint16 numNew, sint32 *tiPer, uint8 stMode, sint16 rdIdx);


/* _EPMHCRS_INTERFACE_PROT_H */
#endif
