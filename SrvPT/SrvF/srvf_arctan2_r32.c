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
 ***************************************************************************************************
 * Arcustangent function.
 *
 * Approximation of arctan-function.
 *
 * \param1      X1 Input value 1.
 * \param2      X2 Input value 2.
 * \return      Returns the approximated value of arctan2(X2/X1)
 ***************************************************************************************************
 */
real32 SrvF_Arctan2_R32(real32 X1_r32, real32 X2_r32)
{
    real32 Z_r32;               /* internal variable for (X2/X1) value      */
    real32 res_r32;             /* return variable                          */


    /* Check if input X1 is near zero, because of 0 division                */
    /* Calculate result for X1_r32 = 0, depending on X2_r32                 */
    if ((X1_r32 < 1.E-15F) && (X1_r32 > - 1.E-15F))
    {
        if (X2_r32 > ZERO_R32)
        {
            res_r32 = SRVF_PI_HALF;
        }
        else
        {
            res_r32 = SRVF_PI_HALF_NEG;
        }
    }

    else
    {
        /* Calculate internal value Z_r32 for later arctan2 calculation     */
        Z_r32 = (X2_r32 / X1_r32);

        /* Check if (X2/X1) is negative, if so negotiate Z_r32              */
        if (Z_r32 < ZERO_R32)
        {
            Z_r32 = - Z_r32;
        }

        /* Calculate res_r32 if Z_r32 smaler than 1.0                       */
        /* Calculation by an approximation of a series expansion            */
        /* For Z_r32 bigger than 1.0 use of the else-path                   */
        if (Z_r32 < 1.0F)
        {
            res_r32 = (Z_r32 / (1.0F + (0.28F * Z_r32 * Z_r32)));
        }

        else
        {
            res_r32 = (SRVF_PI_HALF - (Z_r32 / ((Z_r32 * Z_r32) + 0.28F)));
        }


        /* shift of angle, with respect to the signs the of X1 and X2       */
        if (X1_r32 > ZERO_R32)
        {
            if (X2_r32 < ZERO_R32)
            {
                res_r32 = - res_r32;
            }
        }
        else
        {
            res_r32 =  SRVF_PI - res_r32;
            if (X2_r32 < ZERO_R32)
            {
                res_r32 = - res_r32;
            }
        }
    }

    return (res_r32);

}
