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
  * Conversion function between real32 and uint32.
 *
 * brief Converts a real32 variable to uint32 format.
 *
 *
 *
 *
 * \param           Var_r32 Input value
 * \return          Output value on uint32 format
 ***************************************************************************************************
 */
 #if (SRVF_REALTOINTEGER_R32_U32_LOCATION != SRVF_LOCATION_INLINE)
uint32 SrvF_RealToInteger_R32_U32(real32 Var_r32)
{
    return (SrvF_RealToInteger_R32_U32_inline(Var_r32));
}
/* SRVF_REALTOINTEGER_R32_U32_LOCATION != SRVF_LOCATION_INLINE */
#endif


