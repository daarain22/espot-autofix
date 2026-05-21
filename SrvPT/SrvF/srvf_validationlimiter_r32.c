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
#include "srvf_inf.h"

/**
 ***************************************************************************************************
 * Limits the input value to a particular range.
 *
 *
 *
 *
 *
 * \param           X_r32 Input value
 * \param           lower_limit_r32     Lower Saturation value
 * \param           upper_limit_r32     Upper Saturation value
 * \param           replace_value_r32   Substitute value in case of NaN inputs 
 ***************************************************************************************************
 */

 #if (SRVF_VALIDATIONLIMITER_R32_LOCATION != SRVF_LOCATION_INLINE)
real32 SrvF_ValidationLimiter_R32(real32 X_r32, real32 lower_limit_r32, real32 replace_value_r32, real32 upper_limit_r32)
{
    return (SrvF_ValidationLimiter_R32_inline(X_r32, lower_limit_r32, replace_value_r32, upper_limit_r32));
}
/* SRVF_VALIDATIONLIMITER_R32_LOCATION != SRVF_LOCATION_INLINE */
#endif





