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


#ifndef  _EPMHCRS_INCTCNTR_PROT_H
#define  _EPMHCRS_INCTCNTR_PROT_H                   /* module identifier */


#include "epmhcrs_auto_prot.h"
#include "epmhcrs_inctcntr_dat.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/* initialization value of EpmHCrS_ctIncStrt                                                      */
#define EPMHCRS_CTINCINIT                    0


/*
 ***************************************************************************************************
 * declaration of variables in non-volatile ram
 ***************************************************************************************************
 */


#if (EPMRRS_SY > 0)
// engine stop position
MEMLAY_USE_ENVRAM(extern sint16, EpmHCrS_ctAPTStopEnvRam);
#endif



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


extern void     EpmHCrS_InctCntrInin (void);
extern void     EpmHCrS_NumIncGap_Inin (void);
extern void     EpmHCrS_SetCntAry (void);
extern void     EpmHCrS_StoreStopPos(void);
extern void     EpmHCrS_RestoreStopPos(void);
extern void     EpmHCrS_OffsCntrAPT(void);
extern void     EpmHCrS_OffsCntrInc(void);
extern void     EpmHCrS_CntrIncGapCorrn(void);
extern void     EpmHCrS_AdjCntrGap (void);
extern sint16   EpmHCrS_SetAPT2Gap(sint16 ctGapPos);
extern void     EpmHCrS_SetGapShft(sint16 ctGapPos, sint16* ctGapShft);
extern void     EpmHCrS_CmpCntrInc(sint16 ctAPTNew, sint16 ctAPTOld);
extern bool     EpmHCrS_GetGapPos(void);


#endif
