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
#ifndef _DELIB_STEPACTRDESVALLIB_INF_H
#define _DELIB_STEPACTRDESVALLIB_INF_H
#if((COL_STEPACTR_FEAT == 1)&& (COL_DESVAL_FEAT == 1))
/* #include "delib_stepactr.d" */
#include "delib_stepactrdesvallib_dat.h"
#include "srv_ascetservices.h"
//#include "delib_msg.h"
#include "ats.h"
#include "coeng.h"
#include "syc.h"



typedef struct
{
  uint32 ActrStep_stMon;
  sint16 ActrStep_ratDes;
  uint16 ActrStep_rat;
  uint16 ActrStep_ratAct;
  uint16 ActrStep_ratActDia;
  uint16 ActrStep_ratActMod;
  uint16 ActrStep_ratActStep;
  uint16 ActrStep_ratActVal;
  uint16 ActrStep_ratActValMax;
  uint16 ActrStep_ratActValMin;
  uint16 ActrStep_ratDesVal;
  uint8  ActrStep_posnDesVal;
  uint8  ActrStep_posnStepCalc;
  uint8  ActrStep_stAdpnStart;
  uint8  ActrStep_stAdpnRun; 
  uint8  ActrStep_stBattHiErr;
  uint8  ActrStep_stBattLowErr;
  uint8  ActrStep_stDiagActv;
  uint8  ActrStep_stDiagCmplt;
  uint8  ActrStep_stDiagMov;
  uint8  ActrStep_stStepSysErr;
  uint8  ubsq;
  uint8  ActrStep_O_P_ATS;
  uint8  SyC_stSub_Loc;
  uint8  CoEng_st_loc;
}DELIB_STEPACTR_DESVAL_MSG_IMPL;

typedef struct
{
  DSM_FIdType ActrStep_FIDShOff; 
  DSM_FIdType ActrStep_FIDStepInitCtrl;
  DSM_FIdType ActrStep_FIDStepPos;
  DSM_FIdType ActrStep_FIDStepSysErr;
}DELIB_STEPACTR_DESDIAGMSG_IMPL;


#endif /*(COL_STEPACTR_FEAT == 1)&& (COL_DESVAL_FEAT == 1)*/

#endif
