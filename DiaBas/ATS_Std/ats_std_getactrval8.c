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
 * ATS_GetActrVal8 - Return the actuator value currently stored in ATS after conversion to external
 * scaling
 * this function is for digital actuators, the Returnvalue is an uint8 !!
 *
 * The function reads the value from the ATS actuator value array, converts it into external
 * scaling and returns it
 *
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  sint16                  - actual value kept in the ATS actuator value array but conv.
 *                                    to external scaling
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint8 ATS_GetActrVal8 (uint8 numActrID)
{
    sint16 ConvVal;
	(void)ATS_CnvFromInt(ATS_ActrVal[numActrID],
                   ATS_GetConfigByID(numActrID)->CnvFac_C,
                   ATS_GetConfigByID(numActrID)->CnvOfs_C,
                   ATS_GetConfigByID(numActrID)->CnvNorm_C,
                   &ConvVal
                  );

    return ((uint8)ConvVal);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
