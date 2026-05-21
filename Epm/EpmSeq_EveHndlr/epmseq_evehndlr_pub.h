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

#ifndef _EPMSEQ_EVEHNDLR_PUB_H
#define _EPMSEQ_EVEHNDLR_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  protected interface of EPM Hardware Encapsulation - interrupt system
 *
 * \scope                       INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * EpmSeq_ForceResync - Trigger a resynchronization of the EPM
 *
 * This function will issue a resync request to the Event Handler.
 *
 * parameter:	none
 *
 * return:		none
 *
 ***************************************************************************************************
 */
extern void EpmSeq_ForceResync (void);

extern void EpmSeq_EveHndlr_Proc_Ini(void);
extern void EpmSeq_EveHndlr_Proc (void);


#endif
