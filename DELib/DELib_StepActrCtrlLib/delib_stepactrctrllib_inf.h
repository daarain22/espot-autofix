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
#ifndef _DELIB_STEPACTRCTRLLIB_INF_H
#define _DELIB_STEPACTRCTRLLIB_INF_H
#if((COL_STEPACTR_FEAT == 1)&&(COL_CTRL_FEAT == 1))
/* #include "delib_stepactr.d" */
#include "delib_stepactrCtrllib_dat.h"
#include "srv_ascetservices.h"
//#include "delib_msg.h"
//#include "delib_msg.h"
#include  "ats.h"
#include "coeng.h"
#include "syc.h"
#include <hbr.h>


/*Structure type for stepper controller function messages*/
typedef struct
{
  uint16 ActrStep_frqAct;
  uint16 ActrStep_FreqActIni;
  uint16 ActrStep_FreqTrg;
  uint16 ActrStep_tiPostDrvDly;
  uint8 ActrStep_posnDesVal;
  uint8 ActrStep_posnStepCalc;
  uint8 ActrStep_stDiagActv;
  uint8 ActrStep_stStepA;
  uint8 ActrStep_stStepB;
  uint8 ActrStep_stStepSysErr;
  uint8 ActrStep_stStprActvDiag;
  uint8 B_kl15;
  uint8 B_eepwf;
  uint8 ubsq;
  uint8 SycSub;
  uint8 ActrStep_stAdpnRun;
}DELIB_STEPACTR_CONTRL_MSG_IMPL;



typedef struct
{
  DSM_FIdType FId_ActrStepContrlOff;
}DELIB_STEPACTR_CNTRLDIAMSG_IMPL;



#endif /*(COL_STEPACTR_FEAT == 1)&&(COL_CTRL_FEAT == 1)*/

#endif

