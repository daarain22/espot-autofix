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

#ifndef _EPMSEQ_PROT_H
#define _EPMSEQ_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  Private interface of EPM Sequence
 *
 * \scope API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "epmseq_evehndlr_prot.h"
#include "epmseq_statemn_prot.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Bit positions of EpmSeq_swtInt_C */
#define EPMSEQ_AUTOCALC_POS            0
#define EPMSEQ_NOS1IR_POS              1
#define EPMSEQ_DELAYIR_POS             2
#define EPMSEQ_STRTUNTILGAP_POS        3
#define EPMSEQ_EXT_INTRPT_REQ_ACTV_POS 4

#define EPMSEQ_INIT             0       // parameter for normal init-function
#define EPMSEQ_INITBCR          1       // parameter for backup-init

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__epm__nsync__RAM__arr16__START
// EpmSeq_phiInt[]: distance between TDC and S_0- and S_1-interrupt
extern sint16 EpmSeq_phiInt[2];
__PRAGMA_USE__epm__nsync__RAM__arr16__END



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__epm__HighSpeed__START
extern uint8 EpmSeq_FndFirstInt(sint16 phiCurrPos);
extern void EpmSeq_SetNxtInt(void);
extern void EpmSeq_SetNxtIntRel(sint16 phiCurrPos, sint16 phiDiffInt);
extern void EpmSeq_SetIniSync(void);
extern void EpmSeq_NoSyncInt(void);
extern void EpmSeq_ChgCurrInt(void);
extern void EpmSeq_SetTimeoutInt(sint16 phiCurrPos, sint16 phiDiffInt);
extern void EpmSeq_RestoreSyncInt(void);
extern void EpmSeq_Init(uint32 stMode);
extern void EpmSeq_SwtIntTyp(void);
extern void EpmSeq_RestoreNumInt(void);
extern void EpmSeq_ResyncUpperLvl(void);
extern void EpmSeq_ClrResyncUpperLvl(void);
__PRAGMA_USE__CODE__epm__HighSpeed__END

#endif
