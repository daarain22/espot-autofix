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

#ifndef _EPMSYN_CASPOS_PROT_H
#define _EPMSYN_CASPOS_PROT_H



/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "epmcas_seg_dat.h"  /* necessary because of size of array EpmSyn_ctEdgeMapEqui */
                            
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


#define EPMSYN_SHIFT_PLAUS    0x0F


/* states for EpmSyn_stCaSPos */
#define EPMSYN_CASPOS_NOTVALID  0 /* position not valid */
#define EPMSYN_SIGTAB_NOUPDATE  1 /* position not valid */
#define EPMSYN_SIGTAB_AMBI      2 /* position not valid */
#define EPMSYN_CASPOS_VALID     5 /* position valid */
#define EPMSYN_WRONG_SEG_LEN   10 /* error */
#define EPMSYN_SIGTAB_END      11 /* error */
#define EPMSYN_SIGTAB_SEQ      12 /* error */
#define EPMSYN_EXCEED_TOLC     13 /* error */
#define EPMSYN_CASPOS_SWTOFF   20 /* no evaluation */

/* states stRes */
#define SIGTAB_FOUND           14 /* SigTab is in RefTab */
#define SIGTAB_UPDATE          15 /* SigTab was updeted */


#define EPMSYN_NOSEG_EDGE     255        /* for no segment edges in EpmSyn_ctEdgeMap */

#define EPMSYN_FORWARDS         0
#define EPMSYN_BACKWARDS        1
#define EPMSYN_CTBACKEXTERN    20

 /* Search conditions */
#define WITH_PIN   0x10
#define WITH_GAP   0x20
#define WITH_SEG   0x0F

#define SEG_ID_GAP_POS       5
#define SEG_ID_LEV_POS       4
#define SEG_ID_SEG_LEN       4
#define SEG_ID_SEGEDGE_POS   6

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
#if (CASTYP_SY != 4)
typedef struct
{
    uint8  SigTab[ EPMCAS_NUMSEG_SC ];
    uint8  stSearch[ EPMCAS_NUMSEG_SC ];
    uint8  numSegInSigTab;
    sint8  ctSigTabLstEntr;
    sint8  ctWcycle;
    bool   stPreSeg;
    sint16 ctLstEdge;
    sint16 phiIniCaSPos;

} EpmSyn_CaSData_t;
#endif /* CASTYP_SY != 4 */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__arr8__START
extern uint8  EpmSyn_ctEdgeMapEqui[NUMCASMAX][EPMCAS_NUMSEG_SC];
__PRAGMA_USE__epm__nsync__RAM__arr8__END

/**
 ***************************************************************************************************
 * Initialization back rotation detection.
 * This function must call only during ECU initialization
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmSyn_ResetBackRot(void);
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmSyn_ResetSigTab(enum EpmHCaS_numCaS_t numCaS);
__PRAGMA_USE__CODE__epm__HighSpeed__END

#endif 
