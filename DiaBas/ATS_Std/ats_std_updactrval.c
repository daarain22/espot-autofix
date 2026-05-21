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
 * ATS_UpdActrVal - Update ATS actuator value array with actual actuator value
 *
 * The function writes the given actual value into the ATS actuator value array
 *
 * \param   sint16    ActrVal       - actual actuator value
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_UpdActrVal (sint16 ActrVal, uint8 numActrID)
{
    ATS_ActrVal[numActrID] = ActrVal;
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#if ATS_U16_SUPPORT > 0

/**
 ***************************************************************************************************
 * ATS_UpdActrValu16 - Update ATS actuator value array with actual actuator value
 *
 * The function writes the given actual value into the ATS actuator value array
 *
 * \param   uint16    ActrVal       - actual actuator value
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_UpdActrValu16 (uint16 ActrVal, uint8 numActrID)
{
    ATS_UpdActrVal ((sint16) ActrVal, numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif
