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
#ifndef _EPMCAS_ADAP_PROT_H
#define _EPMCAS_ADAP_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 * protected header-file for camshaft. The variables and defines declared here could be used in
 * every EPM-file
 *
 * \scope               INTERN
 ***************************************************************************************************
 */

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

/** States of EpmCaS_stRefAdap */
enum EpmCaS_stRefAdap_t
{
    EPMCAS_NOREQREFADAP,            // no reference adaption requested
    EPMCAS_REQREFADAP,              // reference adaption requested
    EPMCAS_REFADAPWRITE,            // result of reference adaption write to EEP
    EPMCAS_REFADAPSTOP,             // reference adaption requested
    EPMCAS_REFADAPERR               // reference adaption result is outside the tolerance
};

/* defines for offset adaption in Half Engine Mode (HEM) */
enum EpmCaS_stOffsAdpnHem_t
{
    EPMCAS_STNOADAPHEM,    /* No HEM offset adaption request */
    EPMCAS_STADAPHEM,      /* HEM offset adaption in progress */
	EPMCAS_STFULLADAPHEM,  /* HEM offset adaption finished */
	EPMCAS_STDISBLADAPHEM  /* HEM offset adaption disabled */
};

/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation) */
/** EpmCaS_phiAdapRefPos[][]: reference position, used only in epmcas_adap */
MEMLAY_USE_ENVRAM(extern sint16, EpmCaS_phiAdapRefPos [NUMCASMAX][EPMCAS_NUMSEG_SC]); // adapted ref. position
/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation)  */
// difference of calibrated phiRefPos to adapted phiAdapRefPos:
extern sint16 EpmCaS_phiDiffCal2Adap [NUMCASMAX][EPMCAS_NUMSEG_SC];
/** EpmCaS_agOffsAdpnHem[][]: Offset in HEM, used only in epmcas_adap */
/* MISRA RULE 1.2 VIOLATION: this is only extern statement, declaration is in c file */
MEMLAY_USE_ENVRAM(extern sint16, EpmCaS_agOffsAdpnHem[NUMCASMAX][EPMCAS_NUMSEG_SC]);
/* HEM Offset sum array */
/* MISRA RULE 1.2 VIOLATION: this is only extern statement, declaration is in c file */
extern sint16 EpmCaS_agOffsSumHem[NUMCASMAX][EPMCAS_NUMSEG_SC];
/* HEM Offset adaption request */
/* MISRA RULE 1.2 VIOLATION: this is only extern statement, declaration is in c file */
extern uint8 EpmCaS_stOffsAdpnHem[NUMCASMAX];  

__PRAGMA_USE__epm__50ms_1s__RAM__arr8__START
/* MISRA RULE 1.2 VIOLATION: this is only extern statement, declaration is in c file */
extern uint8 EpmCaS_stRefAdap [];  // reference adaption request
__PRAGMA_USE__epm__50ms_1s__RAM__arr8__END

/*
 ***************************************************************************************************
 *Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
extern uint8 EpmCaS_CheckRefAdapState(enum EpmHCaS_numCaS_t  numCaS);
__PRAGMA_USE__CODE__epm__HighSpeed__END
#endif
