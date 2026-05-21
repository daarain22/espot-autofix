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
 * Variables
 ***************************************************************************************************
 */

/**
    x values for approximation of e-function are equidistant with a distance of 1/8
*/

/*  MISRA RULE 22 VIOLATION:File scope static, only accessed in one function usefull in this case */

__PRAGMA_USE__srv__1_5ms__constant__x32__START              
                                                               
static const real32 DX_R32 = 0.12500F;

__PRAGMA_USE__srv__1_5ms__constant__x32__END

/*
    y values for approximation of e-function are precalculated by y(x) = exp(-x), stored in an
    array every x = n * 1/8 and interpolated afterwards
*/

/*  MISRA RULE 22 VIOLATION:File scope static, only accessed in one function usefull in this case */

__PRAGMA_USE__srv__1_5ms__constant__arr32__START              
                                                               
static const real32 Y_a[17] =
{
    1.00000F,                         /* x = 0.000 */
    0.88250F,                         /* x = 0.125 */
    0.77880F,                         /* x = 0.250 */
    0.68729F,                         /* x = 0.375 */
    0.60653F,                         /* x = 0.500 */
    0.53526F,                         /* x = 0.625 */
    0.47237F,                         /* x = 0.750 */
    0.41686F,                         /* x = 0.875 */
    0.36788F,                         /* x = 1.000 */
    0.32465F,                         /* x = 1.125 */
    0.28650F,                         /* x = 1.250 */
    0.25284F,                         /* x = 1.375 */
    0.22313F,                         /* x = 1.500 */
    0.19691F,                         /* x = 1.625 */
    0.17377F,                         /* x = 1.750 */
    0.15335F,                         /* x = 1.875 */
    0.13534F                          /* x = 2.000 */
};

__PRAGMA_USE__srv__1_5ms__constant__arr32__END

/**
 ***************************************************************************************************
 * Exponential function.
 *
 * Approximation of e-function in the interval.
 *
 * \param       X   Input value, Range: [0.0, 2.0]
 * \return      Returns the approximated value of exp(-x)
 ***************************************************************************************************
 */
real32 SrvF_Exp(real32 X)
{
    uint8  Ind  = 0u;
    real32 Xi   = ZERO_R32;
    real32 Y;

    /* handle x values outside interval [0, 2]                                                    */
    if(X <= ZERO_R32)
    {
        Y = Y_a[0];
    }
    else if (X >= TWO_R32)
    {
        Y = Y_a[16];
    }
    else
    {
        /* calculate index and corresponding x value                                              */
        /* it is done in a loop to avoid conversions between int and float                        */
        while (X > Xi)
        {
            Xi += DX_R32;
            Ind++;
        }

        /* interpolation                                                                          */
        Y = Y_a[Ind] + ( ((Xi - X) / DX_R32) * (Y_a[Ind - 1u] - Y_a[Ind]) );
    }
    return Y;
}

