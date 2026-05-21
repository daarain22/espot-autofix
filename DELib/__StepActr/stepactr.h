#ifndef _STEPACTR_H
#define _STEPACTR_H

/***************************************************************************************************************/
/****************************************** ActrElec_swtConf_C *************************************************/
/*****************************Bit position masks for application constant swtConf_C*****************************/
/***************************************************************************************************************/
#define ACTRSTEP_SNSRMDL_BP                0
#define ACTRSTEP_SNSR_BP                   2
#define ACTRSTEP_LRNZEROPOS_BP             6
#define ACTRSTEP_DIRECTIONCHANGE_BP        7
#define ACTRSTEP_CLSD_AT_ZERO_PRC_BP       13
#define ACTRSTEP_ENABLE_BP 	               31


#include "delib_stepactr_auto.h"

#if(COL_STEPACTR_FEAT == 1)
#include "delib_stepactr_dat.h"
#if(COL_DESVAL_FEAT == 1)
#include "delib_stepactrDesvallib_dat.h"
#include "delib_stepactrDesVallib_inf.h"
#include "DELib_StepActrDesValLib.h"
#endif   /*COL_DESVAL_FEAT == 1*/
#if(COL_CTRL_FEAT == 1)
#include "delib_stepactrCtrllib_dat.h"
#include "delib_stepactrCtrllib_inf.h"
#include "DELib_StepActrCtrlLib.h"
#endif   /*COL_CTRL_FEAT == 1*/
#if(COL_DIAG_FEAT == 1)
#include "delib_stepactrDiaglib_dat.h"
#include "delib_stepactrDiaglib_inf.h"
#include "DELib_StepActrDiagLib.h"
#endif /*COL_DIAG_FEAT == 1*/
#endif /*COL_STEPACTR_FEAT == 1*/

#endif
