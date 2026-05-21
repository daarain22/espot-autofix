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
* ATS_UpdEnaCond - ATS intervention status from the application software to the ATS module.
                    This status is updated to a status array  ATS_EnaCond_u8 where of the arrayelements
                    represent the status of each actuator or sensor.
                    The ATS status array ATS_EnaCond_u8 is updated the inverse to the state received from
                    the ASW, when it receive TRUE it updates the status byte to 0x00 and when it receives
                    FALSE it updated the status byte to oxFF


                    e.g. status byte 39 represent the actuator status of numActrID 39

 * The function updates the status of ATS intervention.
 * \param    stEnable:   TRUE-->  ATS intervention is possible
                         FALSE--> ATS intervention is not possible
			 numActrID   - ID of the actuator. Used to access test-specific array values
 * \retval      void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_UpdEnaCond (bool stEnable, uint8 numActrID)
{
    if (numActrID <= ATS_Max_Tst_Num)
	{
       	/* To set or reset the actuator status byte in the ATS_EnaCond_u8 array */
    	if (stEnable == FALSE)
    	{
       		ATS_EnaCond_u8[numActrID] = ATS_INTV_NOT_POSSIBLE;     /* The set the status byte to OxFF */
    	}
    	else
    	{
       		ATS_EnaCond_u8[numActrID] = ATS_INTV_POSSIBLE;    /* The reset the status byte to zero */
    	}
	}
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
