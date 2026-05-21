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
#include "ats_inf.h"
#include "ats_priv.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * ATS_GetEnaCond - The function updates the status of ATS intervention status to the tester.
                    It reads the status byte of the ATS status array ATS_EnaCond_u8, where

                      ATS_INTV_POSSIBLE ==> ATS intervention is possible
                      ATS_INTV_NOT_POSSIBLE ==> ATS intervention is not possible

                      e.g. status byte 39 represent the actuator status of numActrID 39
 
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  bool      retVal        - TRUE:  ATS intervention is possible
                                    - FALSE: ATS intervention is not possible
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
bool ATS_GetEnaCond (uint8 numActrID)
{
    bool    retVal;               /* Return value */
    retVal = FALSE;
    if (numActrID <= ATS_Max_Tst_Num)
	{
    	if (ATS_EnaCond_u8[numActrID] == ATS_INTV_NOT_POSSIBLE)
    	{
        	retVal = FALSE; /*Intervention is not possible*/
    	}
        else
    	{
        	retVal = TRUE; /*Intervention is possible*/
    	}
	}
	return (retVal);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
