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

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* define_param */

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
 * Returns the square root of X.
 *
 * Computes from a positive float to a float its root square value.
 * Returns for negative arguments 0 as IEEE value.
 *
 * \param    X
 * \return   square root of X
 ***************************************************************************************************
 */
real32 SrvF_Sqrt(real32 X)
{
    uint32 tmp;     /* convert real to integer */
    real32 result;

    /* Check if input is greater than 0, negative value will return 0 */
    if (X > 0.0F)
    {
        /* Linear approximation is done on int number for runtime reasons    */
        /* Cast from real to int is not a problem for aligment because both length are 32bits */
        tmp = SrvF_FloatBitPatternExtract_U32_inline(X);
        tmp = 0x5f3759dfUL - (tmp >> 1U);
        /*result = *(real32*)((void*)&tmp);*/
        result = SrvF_StoreU32PatternInFloat_R32(tmp);
        result = X * result * (1.5F - (0.5F * X * result * result));
    }
    else
    {
        /* Cast from int to real is not a  problem for aligment because both length are 32bits */
        result = 0.0F;
    }

    return (result);
}
