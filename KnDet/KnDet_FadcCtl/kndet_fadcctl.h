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

#ifndef KNDET_FADCCTL_H                                 /* protect multiple includes              */
#define KNDET_FADCCTL_H

 /*
 ***************************************************************************************************
 * Prototypes (declaration of public functions)
 ***************************************************************************************************
 */
#include "rba_AdcDs.h"  /*include BSW-header for DS-converter*/
#include "KnDet_conf.d" /*kndet system constants*/

extern void KnDet_EnaAdc(void);
extern sint8 KnDet_AdcSet(uint8 sensor, uint8 enInput, uint8 gain);
extern void KnDet_StrtNewCyc(void);
extern  uint32 KnDet_GetGateTiExtn(void);
extern uint16  KnDet_GetNrValDly(void);
extern uint32 KnDet_GetGainCorrnFac(void);
extern sint32 KnDet_GetOffsCorrnFac(void);

#if NRADCKNKSIG_SC > 1
#define KNDET_DSCHN_SELECTION_CONF KnDet_NrDsChnConf
#define KNDET_DSCHN_SELECTION_EVAL KnDet_NrDsChnEval
#define KNDET_DMACHN_SELECTION_EVAL KnDet_NrDMAChnEval
extern rba_Dma_Id_ten KnDet_NrDMAChnEval;
extern rba_AdcDs_Cfg_UnitNumber_ten KnDet_NrDsChnEval;
extern rba_AdcDs_Cfg_UnitNumber_ten KnDet_NrDsChnConf;
extern void KnDet_ActivateDMAChn(rba_Dma_Id_ten KnDet_newDMAChn);
extern void KnDet_SetDsChnEval(void);
extern void KnDet_SetDmaChnEval(void);
#else
#define KNDET_DSCHN_SELECTION_CONF rba_AdcDs_KnDet_AdcDs_Chn1
#define KNDET_DSCHN_SELECTION_EVAL rba_AdcDs_KnDet_AdcDs_Chn1
#define KNDET_DMACHN_SELECTION_EVAL rba_Dma_KnDet_Dma_Chn1
#endif



/* protect multiple includes */
#endif

