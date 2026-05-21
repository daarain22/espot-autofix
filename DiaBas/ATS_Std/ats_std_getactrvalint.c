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
 * ATS_GetActrValInt - Return the actuator value currently stored in ATS (internal scaling)
 *
 * The function reads the value from the ATS actuator value array and returns it
 *
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  sint16                  - actual value kept in the ATS actuator value array
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
sint16 ATS_GetActrValInt (uint8 numActrID)
{
    return (ATS_ActrVal[numActrID]);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#if ATS_U16_SUPPORT > 0

/**
 ***************************************************************************************************
 * ATS_GetActrValIntu16 - Return the actuator value currently stored in ATS (internal scaling)
 *
 * The function reads the value from the ATS actuator value array and returns it
 *
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  uint16                  - actual value kept in the ATS actuator value array
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint16 ATS_GetActrValIntu16 (uint8 numActrID)
{
    return (uint16)ATS_GetActrValInt(numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif
