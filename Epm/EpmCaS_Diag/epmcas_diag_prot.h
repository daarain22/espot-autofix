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
#ifndef _EPMCAS_DIAG_PROT_H
#define _EPMCAS_DIAG_PROT_H


/*
 ***************************************************************************************************
 * Includes to declare system constants
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/** States in EpmCaS_stDiag */
enum EpmCaS_stDiag_t
{
    EPMCAS_DIAG_OFF,    //diagnosis is deactivated
    EPMCAS_DIAG_PATMAT, //diagnosis checks the the result of the pattern matching
    EPMCAS_DIAG_CTEDGE, //diagnosis checks the number of camshaft edges per working cycle
    EPMCAS_DIAG_NO_SIG, //diagnosis waits for edges, pattern matching not active
	EPMCAS_DIAG_STOP	//diagnosis has detected an error and was stopped (error should not be healed until next EPM_MODE_VERIFY)
};

/** States in EpmCaS_stDiagErr */
enum EpmCaS_stDiagErr_t
{
    EPMCAS_DIAG_AMBI,       // not yet a valid camshaft diagnosis result available
    EPMCAS_DIAG_OK,         // camshaft diagnosis successful
    EPMCAS_DIAG_NOSIG,      // camshaft diagnosis detects no signal
    EPMCAS_DIAG_ERRSIG      // camshaft diagnosis detects errorneous signal
};

/**  states for EpmCaS_stDiagSPC */
enum
{
    EPMCAS_DIAG_PENDING,
    EPMCAS_DIAG_DEBHEAL,
    EPMCAS_DIAG_HEAL,
    EPMCAS_DIAG_DEBSET,
    EPMCAS_DIAG_SET
};

/*
 ***************************************************************************************************
 * Messages
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern declarations for owned messages
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 *Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__epm__HighSpeed__START
extern bool EpmCaS_SPCEnableCond(enum EpmHCaS_numCaS_t ctCaS);
extern void EpmCaS_SPC(enum EpmHCaS_numCaS_t ctCaS);
extern void EpmCaS_ActivatePatmat(enum EpmHCaS_numCaS_t numCaS);
extern void EpmCaS_ReadPortLvl(enum EpmHCaS_numCaS_t numCaS);
__PRAGMA_USE__CODE__epm__HighSpeed__END

#endif
