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

#ifndef _EPMHCRS_DIREVLN_PROT_H
#define _EPMHCRS_DIREVLN_PROT_H

#ifndef _LIBRARYABILITY_H
#include "epmhcrs_direvln_dat.h"
#endif

/**
 *  Interface via Macro for Epm internal access
 */


#define EpmHCrS_tiMinPF             EpmHCrS_TiDGIPlsLim.tiMinPF
#define EpmHCrS_tiMaxPF             EpmHCrS_TiDGIPlsLim.tiMaxPF
#define EpmHCrS_tiMinPR             EpmHCrS_TiDGIPlsLim.tiMinPR
#define EpmHCrS_tiMaxPR             EpmHCrS_TiDGIPlsLim.tiMaxPR


#define EPMHCRS_DIRDYN_MSK         (EPMHCRS_PLAUS_ORD0      |   \
                                    EPMHCRS_PLAUS_ORD1)
#define EPMHCRS_DIRCHG_MSK          EPMHCRS_PLAUS_DIRCHG
#define EPMHCRS_PLSRNG_MSK         (EPMHCRS_PLAUS_MINPF     |   \
                                    EPMHCRS_PLAUS_MAXPR     |   \
                                    EPMHCRS_PLAUS_NOPFPR)
#define EPMHCRS_DIRFRC_MSK          EPMHCRS_PLAUS_DIRFRC



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

// limits of DGI forward and reverse pulse
typedef struct
{
    uint32 tiMinPF;
    uint32 tiMaxPF;
    uint32 tiMinPR;
    uint32 tiMaxPR;
} EpmHCrS_TiDGIPlsLim_t;


// counter of plausibilisation errors
typedef struct
{
    uint16 ctErr[EPMHCRS_NUMDIREVLNERR];
    uint16 ctErrSum;
} EpmHCrS_DirEvlnErrCnt_t;


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

extern EpmHCrS_TiDGIPlsLim_t   EpmHCrS_TiDGIPlsLim;

#if (EPMHCRS_DGIDIREVLN)
// CrS positions for counting plausibilisation errors
extern  uint8                    EpmHCrS_stErrCntMsk [EPMHCRS_NUMDIREVLNERR];
// Plausibilisation error counters
extern EpmHCrS_DirEvlnErrCnt_t EpmHCrS_DirEvlnErrCnt;
#endif


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
//services from epmhcrs_direvln

extern void EpmHCrS_RstDirEvln(void);
extern void EpmHCrS_DirEvlnInin(void);
extern void EpmHCrS_SetEngStop (void);

#if (EPMHCRS_DGIDIRCORRN)
extern void EpmHCrS_SetDirSubFct(uint8 idxErr);
extern void EpmHCrS_RstDirSubFct(uint8 idxErr);
#endif
/* _EPMHCRS_DIREVLN_PROT_H */
#endif
