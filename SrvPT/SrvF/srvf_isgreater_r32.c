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
 * real32real32 comparision returns a bool value
 * compares two real32 inputs and return a bool value TRUE if first vaue is greater then the second
 * 
 *
 *\param   X_r32   First input value 
 *\param   Y_r32   Second input value
 *\Returns a bool value as a result of comparision
 ***************************************************************************************************
 */
 
 #if (SRVF_ISGREATER_R32R32_B_LOCATION != SRVF_LOCATION_INLINE)
bool SrvF_IsGreater_R32R32_B(real32 X_r32,real32 Y_r32)
{
    return (SrvF_IsGreater_R32R32_B_inline(X_r32,Y_r32));
}
/* SRVF_ISGREATER_R32R32_B_LOCATION != SRVF_LOCATION_INLINE */
#endif
 


