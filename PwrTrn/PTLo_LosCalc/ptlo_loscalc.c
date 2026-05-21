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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"



/* start of system constant check */
#ifndef TRQCONV_SY
  #error '>>>> TRQCONV_SY not defined!'
#endif
/* end of system constant check */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "srvb.h"

#include "ptlo_msg.h"

#include "ptlo_loscalc_dat.h"

#include "ptlo_loscalc_inl.h"


/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 *
 * File:			ptlo_loscalc.c
 *
 * Source:			(SF/P-PT1) Israel
 *
 * Description:		Calculation of powertrain torque losses
 *
 * Input messages:	Conv_trqLd
 * 					Conv_trqResv
 * 					RngMod_trqComp
 * 					Tra_trqLos
 *
 * Output messages:	PT_trqLos
 *					PT_trqLosComp
 *					PT_trqResv
 *
 *
 * Remarks:
 *
 * Exceptions:
 *
 ***************************************************************************************************
 */

void PTLo_LosCalc_Proc(void);

__PRAGMA_USE__CODE__pt__NormalSpeed__START



void PTLo_LosCalc_Proc(void)
{
    /* instrument at the beginning of process */

  sint16 trqResv;

#if (TRQCONV_SY>0)
    /* Add all losses to calculate total powertrain torque loss */
    PT_trqLos 		= SrvB_Add16( Tra_trqLos, Conv_trqLd);
    PT_trqLosComp 	= SrvB_Add16( RngMod_trqComp, Conv_trqLd);
    trqResv		= Conv_trqResv;
#else
    PT_trqLos 		= Tra_trqLos;
    PT_trqLosComp 	= RngMod_trqComp;
    trqResv		= TRQ_ZERO;
#endif

    /* Inline function */
    PT_trqResv = PTLo_LosCalc_Resv_inl (trqResv);
    /* instrument at the end of process */
}
__PRAGMA_USE__CODE__pt__NormalSpeed__END
