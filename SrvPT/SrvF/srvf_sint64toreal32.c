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
 * Conversion function betwenn sint64 and real32.
 *
 * Convert a sint64 variable to real32 format.
 *
 *
 *
 *
 * \param           Var_s64 Input value
 * \return          Output value on real32 format
 * \seealso         SrvF_Uint64ToReal32
 ***************************************************************************************************
 */


real32 SrvF_Sint64ToReal32(sint64 Var_s64)
{
#if (SRVB_CFG_OPTIMIZATION == SRVF_CFG_TC27XX)
    return(SrvF_TC27Asm_Sint64ToReal32_inline(Var_s64));
#elif (SRVB_CFG_OPTIMIZATION == SRVF_CFG_MPCCOMMON)
    return(SrvF_JDPAsm_Sint64ToReal32_inline(Var_s64));
#else
/* Call GNU Library */

    return (real32)(Var_s64);

#endif

}
