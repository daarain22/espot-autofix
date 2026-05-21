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
 * ATS_GetActrVal - Return the actuator value currently stored in ATS after conversion to external
 * scaling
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
sint16 ATS_GetActrVal (uint8 numActrID)
{
    sint16 ConvVal;
    (void)ATS_CnvFromInt(ATS_ActrVal[numActrID],
                   ATS_GetConfigByID(numActrID)->CnvFac_C,
                   ATS_GetConfigByID(numActrID)->CnvOfs_C,
                   ATS_GetConfigByID(numActrID)->CnvNorm_C,
                   &ConvVal
                  );

    return(ConvVal);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#if ATS_U16_SUPPORT > 0

/**
 ***************************************************************************************************
 * ATS_GetActrValu16 - Return the actuator value currently stored in ATS
 * after conversion to external scaling
 *
 * The function reads the value from the ATS actuator value array, converts it into external
 * scaling and returns it
 *
 * \param   uint8     numActrID     - ID of the actuator. Used to access test-specific array values.
 * \retval  uint16                  - actual value kept in the ATS actuator value array but conv.
 *                                    to external scaling
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
uint16 ATS_GetActrValu16 (uint8 numActrID)
{
    return (uint16)ATS_GetActrVal(numActrID);
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif
