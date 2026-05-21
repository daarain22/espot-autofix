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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *************************************************************************
 *
 * $FDEF______:$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the H-file is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef     _EPMHCRS_STMAC_PROT_H
#define     _EPMHCRS_STMAC_PROT_H                /* module identifier */


#ifndef _LIBRARYABILITY_H
#include "epmhcrs_stmac_dat.h"
#endif

//#include "epmhcrs_auto_prot.h"

#include "epmseq_evehndlr_prot.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


#define EPMHCRS_LONGPER_POS           0  /* EpmHCrS_tiIncPer > EpmCrS_tiMaxPer_C                  */     // obs.
#define EPMHCRS_SHORTPER_POS          1  /* EpmHCrS_tiIncPer < EpmCrS_tiMinPer_C                  */
#define EPMHCRS_GLITCHFILT_POS        2  /* Glitch record from FPC                                */
#define EPMHCRS_GLITCHPLAUS_POS       3  /* Edge outside of plausibility window                   */     // obs.
#define EPMHCRS_TIMEOUT_POS           4  /* No edge detected inside timeout window                */
#define EPMHCRS_EDGETYPE_POS          5 /* Wrong edge type detcted */
//#define EPMHCRS_GAPCRIT1_POS          5  /* Gap criterion 1 fault                                 */     // obs.
#define EPMHCRS_GAPCRIT2_POS          6  /* Gap criterion 2 fault                                 */
#define EPMHCRS_NOGAP_POS             7  /* No gap found after numIncMax                          */
#define EPMHCRS_REVINC_POS            8  /* Reverse increment detected                            */
#define EPMHCRS_MINPF_POS             9  /* Pulse less than forward pulse                         */
#define EPMHCRS_MAXPR_POS             10 /* Pulse greater than reverse pulse                      */
#define EPMHCRS_NOPFPR_POS            11 /* 45us < puls with < 90us                               */
#define EPMHCRS_FIRSTEDGETIMEOUT_POS  12 /* No edge detected inside timeout window during DEBEDGE */     // obs.
#define EPMHCRS_AMBIGAPS_POS          13 /* No edge detected inside timeout window during DEBEDGE */
#define EPMHCRS_POSDEV_POS            14 /* Wrong position because of DGI error                   */
#define EPMHCRS_DIRCHG_POS            15

// sub states of gap search
#define GAPSEARCH                     0
#define ONEAFTGAP                     1
#define ONEAFTGAP_AGAIN               2
#define GAP_NOTVERIFIED               3
#define TWOAFTGAP                     4


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


#if (EPM_KEEPDGISYNC_SC == 1)
extern void EpmHCrS_KeepDGISync (bool stKeepDGISync);
#endif
extern void EpmHCrS_RstDrvSigErr (uint8 stSigErrPos, bool swtNewSetUp);


#endif
