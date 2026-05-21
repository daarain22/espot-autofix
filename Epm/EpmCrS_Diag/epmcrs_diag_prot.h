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

#ifndef _EPMCRS_DIAG_PROT_H
#define _EPMCRS_DIAG_PROT_H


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


/* Bit positions of EpmCrS_stDiag, only for EPM internal state of crankshaft diagnosis */
#define EPMCRS_DIAG_NO_SIG  0
#define EPMCRS_DIAG_ERR_SIG 1
#define EPMCRS_DIAG_DGI     2
/* state of EpmCrS_stDiag for no error */
#define EPMCRS_DIAG_SIG_OK  0
/* Masks of EpmCrS_stSigDiagSrc */
// bitmask for all DGI signal errors (less than forward, greater than backward, and between)
#define DGISIGERRMSK        ((1 << EPMHCRS_MINPF_POS) + (1 << EPMHCRS_MAXPR_POS) +                 \
                            (1 << EPMHCRS_NOPFPR_POS))

// bitmask for standard sensor signal errors
#define STDSIGERRMSK        ((1 << EPMHCRS_LONGPER_POS) + (1 << EPMHCRS_SHORTPER_POS) +            \
                            (1 << EPMHCRS_GAPCRIT2_POS) + (1 << EPMHCRS_TIMEOUT_POS) +             \
                            (1 << EPMHCRS_EDGETYPE_POS) + (1 << EPMHCRS_NOGAP_POS) +               \
                            (1 << EPMHCRS_POSDEV_POS))


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
 MEMLAY_USE_ENVRAM(extern sint32, EpmCrS_ctSumRRNotPlaus);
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

__PRAGMA_USE__CODE__epm__NormalSpeed__START
extern void EpmCrS_Diag_ChkDGIErr (bool stALEDiag, sint16 phidiff);
extern bool EpmCrS_SPCEnableCond(void);
extern void EpmCrS_SPC(void);
__PRAGMA_USE__CODE__epm__NormalSpeed__END

#endif
