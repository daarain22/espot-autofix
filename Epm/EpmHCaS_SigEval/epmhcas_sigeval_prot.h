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

#ifndef _EPMHCAS_SIGEVAL_PROT_H
#define _EPMHCAS_SIGEVAL_PROT_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "epmhcas_auto_prot.h"
#include "rba_gtm.h" // sehe EPMHCAS_TIMESTAMPMAX
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

 /* Mask for semaphore */
#define EPMHCAS_SEMAMSK            0x7FFFFFFF
 /* Mask for GPR0 */
#define EPMHCAS_GPR0MSK            0x00FFFFFF
/* position of glitch-bit */
#define EPMHCAS_GLITCHBIT_POS      2
/* position of semaphor bit */
#define EPMHCAS_SEMABIT_POS        31

#define EPMHCAS_TIMESTAMPMAX    rba_Gtm_Tbu0Ticks2Us(0xFFFFFFUL) // should be removed after correction in EpmHwe_Srv ??????????????????????

/* Content of control register    */
#if (MCU_RB_MACHINE_SUBTYPE == MCU_RB_IFX_UC1_DEV3_PRE) 	
	#define EPMHCAS_TIMCTRL 0x1F30405 
#else
	#define EPMHCAS_TIMCTRL 0x1F30485
#endif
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

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
extern void EpmHCaS_Init(void);
extern void EpmHCaS_SetNumEdgeMax(enum EpmHCaS_numCaS_t ctCaS, uint8 numEdgeMax);
extern void EpmHCaS_SetActEdge(enum EpmHCaS_numCaS_t ctCaS, uint8 stActEdge);
extern void EpmHCaS_SetTiGlitchFilter(sint32 tiGlitchFilter);
extern void EpmHCaS_SetAgCor(enum EpmHCaS_numCaS_t numCaS, sint16 phiCorREdg, sint16 phiCorFEdg);
extern void EpmHCaS_RstAbsEdgeCntr(enum EpmHCaS_numCaS_t numCaS);

/* _EPMHCAS_SIGEVAL_PROT_H */
#endif
