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
 

#ifndef _STSYS_STRT_PUB_H                                  /* protect multiple includes           */
#define _STSYS_STRT_PUB_H

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

/* note: this header is obsolete! please import STSYS_STRTDONE and STSYS_STRT as */
/* "STABLE" system constants into your PAVAST      */


/* states: starting cut out, message StSys_stStrt */

#ifndef STSYS_STRTDONE
	#define STSYS_STRTDONE        0x00    /* state starting system - start done */
#else
	#if STSYS_STRTDONE != 0x00
		#error >>>> 'STSYS_STRTDONE is defined multiply with different values! '
	#endif
#endif

#ifndef STSYS_STRT
	#define STSYS_STRT            0x01    /* state starting system - start active */
#else
	#if STSYS_STRT != 0x01
		#error >>>> 'STSYS_STRT is defined multiply with different values! '
	#endif
#endif



#endif                                                  /* _STSYS_STRT_PUB_H                      */
