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


#ifndef DMDTSB_H
#define	DMDTSB_H


/* Include Headerfiles */

/* EPM Headerfile for EpmSyn_PhiInt variable and EpmHCrS_GetBufSegRaw Process definition */
#include "epm.h"
/* definition von EpmSeq_PhiInt_CA */
#include "epmseq_statemn_dat.h"
/*************************************************************************/

 #ifndef SY_DMDSTQ
     #error >>>> 'SY_DMDSTQ' not defined!
 #elif (SY_DMDSTQ != 50)
    #error >>>> DMD Functions in MX17 domain need 'SY_DMDSTQ' == 50!
 #endif

 #ifndef SY_TEETH
     #error >>>> 'SY_TEETH' not defined!
 #endif

 #ifndef MISFDET_NUMCYLENG_SC
     #error >>>> 'MISFDET_NUMCYLENG_SC' not defined!
 #endif

/* Define-Constants */

 #define TS_QUANTI_REFINEMENT_FACT (1000ul/SY_DMDSTQ)


 #define TOOTH2ANGLE (360/SY_TEETH)

 #define MAXDMDSEGL (720/(MISFDET_NUMCYLENG_SC*TOOTH2ANGLE))
 #define MINDMDSEGL (360/(SY_TEETH*TOOTH2ANGLE))

#endif
