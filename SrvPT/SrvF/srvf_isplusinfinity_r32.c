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
 * real32 value is given as input
 * Returns TRUE if the given input has an positive infinity pattern.
 * 
 *
 *\param   X_r32  floating poing input value 
 *\Returns a bool value as a result of comparision
 ***************************************************************************************************
 */
 #if (SRVF_ISPLUSINFINITY_B_LOCATION != SRVF_LOCATION_INLINE)
bool SrvF_IsPlusInfinity_B(real32 X_r32)
{
    return (SrvF_IsPlusInfinity_B_inline(X_r32));
}
/* SRVF_ISPLUSINFINITY_B_LOCATION != SRVF_LOCATION_INLINE */
#endif

