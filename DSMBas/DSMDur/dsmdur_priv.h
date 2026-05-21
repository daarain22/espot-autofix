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

#ifndef _DSMDUR_PRIV_H
#define _DSMDUR_PRIV_H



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


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
extern const uint8 DSMDur_numGlbCnt;
extern const uint8 DSMDur_numDFESCnt;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8  DSMDur_stWUCLst;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


MEMLAY_USE_ENVRAM (extern uint8, DSMDur_ct40WUC); /* counter for 40 WUC after external MIL-ON requests */

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern bool DSMDur_st40WUCLck;   /* lock the 40 WUC counter for this drive */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


MEMLAY_USE_ENVRAM(extern uint32, DSMDur_ctGlb[]);
MEMLAY_USE_ENVRAM(extern uint8,  DSMDur_stGlb[]);
/* Counter for PID21 and PID31 */
MEMLAY_USE_ENVRAM(extern uint32, DSMDur_ctPID21h);
MEMLAY_USE_ENVRAM(extern uint32, DSMDur_ctPID31h);
/* last enable status of the PID21 counter */
MEMLAY_USE_ENVRAM(extern uint8 , DSMDur_stPID21h);

/* Counter for PID4D */
MEMLAY_USE_ENVRAM(extern uint16, DSMDur_cntrPID4Dh);
/* Counter for PID4E */
MEMLAY_USE_ENVRAM(extern uint16, DSMDur_cntrPID4Eh);
/* prototypes of DFES specific counters are always present, even if counters not available
   and therefore not used */
MEMLAY_USE_ENVRAM(extern uint16, DSMDur_ctDFES0[]);
MEMLAY_USE_ENVRAM(extern uint16, DSMDur_ctDFES1[]);
MEMLAY_USE_ENVRAM(extern uint16, DSMDur_ctDFES2[]);

MEMLAY_USE_ENVRAM(extern sint32, DSMDur_tiCum);
MEMLAY_USE_ENVRAM(extern sint32, DSMDur_tiCumCpy);


extern uint16 * const DSMDur_adDFESCnt[];

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
extern sint32 DSMDur_lRef;
extern sint32 DSMDur_lRef10m;
extern sint32 DSMDur_tiRef;
extern sint32 DSMDur_tiRef60s;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END


/* _DSMDUR_PRIV_H */
#endif
