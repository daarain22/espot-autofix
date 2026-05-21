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
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "common.h"
#include "srvf_inf.h"

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Cosinus function.
 *
 * Approximation of cosine function using a linear interpoaltion
 * The cosine function is based on a mapping of the input paramter to the correspondent one of a sine function.
 *
 *
 * \param       X   Input value, Range: [0.0, 2Pi]
 * \return      Returns the approximated value of cos(x)
 ***********************************************************************************************************************
 */
real32 SrvF_Cos_R32(real32 X_r32)
{
    real32 res_r32;


    /* mapping to a corespondent sine input */
    res_r32 = SrvF_InitCos(X_r32);

    /* call of the sin function for calculation*/
    res_r32 = SrvF_Sin_R32(res_r32);

    return (res_r32);
}


/**
 **********************************************************************************************************************
 * SrvF_Cos_R32_Poly(real32 X_r32)
 *
 * Cosine function
 *
 * Approximation of cosine function
 * The input paramter X_r32 is shifted by PI/2. based on mapping to a polynomial interpolation of sine function
 * Polynomial of 3 degreee.
 *
 * \param       real32 X_r32   Input value, Range: [0.0, PI/2]
 * \return      real32         Returns the approximated value of sin(x)
 **********************************************************************************************************************
 */
real32 SrvF_CosRough_R32(real32 X_r32)
{
    real32 res_r32;


    /* mapping of the input paramter to the range of the sine function */
    res_r32 = SrvF_InitCos(X_r32);

    return (SrvF_SinRough_R32(res_r32));
}


/**
 **********************************************************************************************************************
 * SrvF_InitCos(real32 X_r32)
 *
 * Mapps an arbitrary input parameter for the cosine fucntion to the range [-PI/2; PI/2] of the
 * sine function (cos(x) = sin(x+ PI/2)
 *
 * Implementation details:
 * The values PI/2, PI, 3PI/2, 2PI  are approximations.
 * By configuration "rounding to nearest" (default, IEEE754) this is the best approximation:
 *     PI/2   = 1.5707963
 *     PI     = 3.1415927
 *     3/2 PI = 4.7123889
 *     2 PI   = 6.2831853
 *
 * \param       real32 X_r32   Input value, Range: ]-inf, +inf[
 * \return      real32         Returns the approximated value of sin(x)
 **********************************************************************************************************************
 */
real32 SrvF_InitCos(real32 X_r32)
{
    return(SrvF_InitSin(1.5707963F + X_r32));
}
