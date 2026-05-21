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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"

#include "coveh_trqleadcoord_inf.h"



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
 * Description :  Initialization function for CoVeh_TrqLeadCoord_Proc
 *
 * Input messages:   -
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__coveh__LowSpeed__START
void CoVeh_TrqLeadCoord_Proc_ini(void)
{
 CoVeh_TrqLeadCoord_Init_inl();
}
__PRAGMA_USE__CODE__coveh__LowSpeed__END

/**
 ***************************************************************************************************
 *
 * File:            coveh_trqleadcoord.c
 *
 * Source:          (SF/P-PT1) Israel
 *
 * Description:     Torque limitation of lead torque path in case of systemerror
 *
 * Input messages   CoVeh_trqPrpLimErr
 *                  VehMot_trqLead
 *
 * Output messages  CoVeh_trqLead
 *
 * Remarks:
 *
 * Exceptions:
 *

 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
void CoVeh_TrqLeadCoord_Proc(void)
{
  /* instrument at the beginning of process */

    CoVeh_trqLead = SrvB_Min(CoVeh_trqPrpLimErr, VehMot_trqLead);

    /* Inline function */
    CoVeh_TrqLeadCoord_AddLeadPaths_inl ();

    /* instrument at the end of process */
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END
