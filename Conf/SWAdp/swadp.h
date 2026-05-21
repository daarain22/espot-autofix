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
 * $Author____: $Function__: 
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





#ifndef _SWADP_H
#define _SWADP_H

#include "cpu.h"

void swadp_Init (void);

uint32 swadp_CalWupFinish(void);

extern uint8 Eep_EnvRamInvld;
extern uint8 Eep_EnvRamHist;

extern uint8 SWADP_T50_Start;
extern uint16 Exhmod_pEnvAppl;
//uint16 KFMIOP_Get(uint16 x,uint8 y);


/* thrvlv_vdmon_prot.h defines moved here */
#define THRVLV_POSGOVDVT_BP              6
#define THRVLV_NEGGOVDVT_BP              8
#define THRVLV_JAMVLV_BP                10
MEMLAY_USE_ENVRAM(extern sint16, EpmHCrS_ctAPTStopEnvRam);



#endif
