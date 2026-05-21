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
#ifndef _DELIB_STEPACTRDIAGLIB_INF_H
#define _DELIB_STEPACTRDIAGLIB_INF_H

#if((COL_STEPACTR_FEAT == 1)&& (COL_DIAG_FEAT == 1))
/* #include "delib_stepactr.d" */
#include "delib_stepactrdiaglib_dat.h"
#include "srv_ascetservices.h"
//#include "delib_msg.h"
#include "ats.h"
#include "coeng.h"
#include "syc.h"




typedef struct
{
  uint32 CoEng_tiNormal;
  uint32 ActrStep_stMon;
  uint32 *Hbr_GetDiagInf_a;
  sint16 EnvT_t;
  sint16 ActrStep_ratGovrDeStepFild;
  uint16 ActrStep_ratDesVal;
  uint16 ActrStep_frqAct; 
  uint16 ActrStep_ratActDia;
  uint8 *ActrStep_nErrorObser_a;
  uint8 ActrStep_stBattHiErr;
  uint8 ActrStep_stBattLowErr;
  uint8 ActrStep_stDiagActv;
  uint8 ActrStep_stDiagCmplt;
  uint8 ActrStep_stDiagMov;
  uint8 ActrStep_stErrInfo;
  uint8 ActrStep_stStprActvDiag;
  uint8 ActrStep_stGovDevRlsCond;
  uint32 DiagInfoA;
  uint32 DiagInfoB;
}DELIB_STEPACTR_DIAG_MSG_IMPL;

typedef struct
{
 DSM_FIdType FId_ActrStepDeMon;
 DSM_FIdType FId_ActrStepDeCold;
 DSM_DFCType DFC_ActrStepGovDeCold;
 DSM_DFCType DFC_ActrStepGovDeMin;
 DSM_DFCType DFC_ActrStepGovDeMax;
 DSM_DFCType DFC_ActrStepJamVlvOpn;
 DSM_DFCType DFC_ActrStepJamVlvClsd;
 DSM_DFCType DFC_ActrStepAMax;
 DSM_DFCType DFC_ActrStepAMin;
 DSM_DFCType DFC_ActrStepASig;
 DSM_DFCType DFC_ActrStepNAMax;
 DSM_DFCType DFC_ActrStepNAMin;
 DSM_DFCType DFC_ActrStepNASig;
 DSM_DFCType DFC_ActrStepBMax;
 DSM_DFCType DFC_ActrStepBMin;
 DSM_DFCType DFC_ActrStepBSig;
 DSM_DFCType DFC_ActrStepNBMax;
 DSM_DFCType DFC_ActrStepNBMin;
 DSM_DFCType DFC_ActrStepNBSig;
 DSM_DFCType DFC_ActrStepOverTmp;
}DELIB_STEPACTR_DIADIAGMSG_IMPL;

#endif /*(COL_STEPACTR_FEAT == 1)&& (COL_DIAG_FEAT == 1)*/

#endif
