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
 * ATS_SubsVal8 - Substitutes the actuator value with the intervention value if the test is active
 * this function is for digital actuators, the Value is an uint8 !!
 *
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   uint8*    ActrVal       - pointer to actuator value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_SubsVal8 (uint8 *ActrVal, uint8 numActrID)
{

/* If the test is active and TRUE condition from ASW, so we do the substitution */
	
    if (ATS_GetStatus(numActrID) == ATS_ST_ACT)
    {
	if (ATS_GetEnaCond(numActrID) != FALSE)	 
	{   
	        *ActrVal = (uint8)ATS_IntvVal[numActrID];
	}

    }
    /* else the test is not active, leave the actuator value unchanged */

    /* write the actual actuator value into the internal array */
    ATS_UpdActrVal8(*ActrVal, numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_SubsVal_ASCETU8 - Substitutes the actuator value with the intervention value if the test is
 * active this function is for digital actuators, the Value is an uint8 !!
 *
 * The function is used for codegeneration with ASCET
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   uint8     ActrVal       - actuator value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_SubsVal_ASCETU8 (uint8 ActrVal, uint8 numActrID)
{

/* If the test is active and TRUE condition from ASW, so we do the substitution */

    if (ATS_GetStatus(numActrID) == ATS_ST_ACT)
    {
    if (ATS_GetEnaCond(numActrID) != FALSE)	 
	{   
     	ActrVal = (uint8)ATS_IntvVal[numActrID];
    }

    }
    /* else the test is not active, leave the actuator value unchanged */

    /* write the actual actuator value into the internal array */
    ATS_UpdActrVal8(ActrVal, numActrID);

    /* return the value, that is written in internal array */
    return (ActrVal);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END


/**
 ***************************************************************************************************
 * ATS_SubsVal_ASCETS8 - Substitutes the actuator value with the intervention value if the test is
 * active this function is for digital actuators, the Value is an uint8 !!
 *
 * The function is used for codegeneration with ASCET
 * The function checks whether the test is active and if so, it replaces the given actuator value
 * with the ATS intervention value which is stored in the ATS actuator value array.
 * In any case it writes the (new) actuator value into the ATS actuator value array.
 *
 * \param   sint8     ActrVal       - actuator value which is to be substituted
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
 
__PRAGMA_USE__CODE__ats__NormalSpeed__START
sint8 ATS_SubsVal_ASCETS8 (sint8 ActrVal, uint8 numActrID)
{
	 return((sint8)ATS_SubsVal_ASCETS16 ((sint16)ActrVal, numActrID));
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END



