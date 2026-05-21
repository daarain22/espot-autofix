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
 * SrvF_SqrtPrec returns the square root of X.
 *
 * Computes a square root value from an positive float value.
 * For negative input values 0 is returned to guarantee the robustness of the service
 *
 * The calculation is requires a float representations accordingly to the IEEE 754 standard.
 * For data representation different to the IEEE 754 standard, there is no valid result.
 *
 * Calculation method:
 * First a start-up value for a Newton iteration is calculated. This start-up value is approximately
 * sqrt(1 + Mantissa) * sqrt(exponent). Than three Newton iterations for an inverse square root are
 * calculated. Than the result of the inverse square root is inverted.
 *
 * This implementation method works with multiplications and avoids a division, which is required by
 * for a Newton iteration of the square root. It is chosen to avoid the zero divisor problem of the
 * Newton iteration of the square root.
 *
 * The number of iterations is limited to 3 cycles as there is no increase in the accuracy by further
 * iterations. This is caused by the numerical method and the precision of the data representation
 * of a 32-bit float data type.
 *
 * Compared with SrvF_Srqt service SrvF_SqrtPrec has a higher precision and accuracy.
 *
 * \param    real32  X
 * \return   square root of X
 ***************************************************************************************************
 */
real32 SrvF_SqrtPrec_R32(real32 X)
{
    uint32 i;
    uint32 tmp;
    real32 Xn_r32;
    real32 Xhalf_r32;


    if (X > 0.0F)
    {
        /*  Algorithm to get the startup for NEWTON iteration of the square root */
        /* --------------------------------------------------------------------- */
        tmp = SrvF_FloatBitPatternExtract_U32_inline(X);
        tmp = 0x5f3759dfUL - (tmp >> 1U);
        /*Xn_r32 = *(real32 *)((void *)&tmp);        */
        Xn_r32 = SrvF_StoreU32PatternInFloat_R32(tmp);



        /* Algorithm for the Newton iteration of the inverse square root         */
        /* --------------------------------------------------------------------- */
        Xhalf_r32 = 0.5F * X;

        for (i = 0UL; i < 3UL; i++)
        {
            Xn_r32 = Xn_r32 * (1.5F - (Xhalf_r32 * Xn_r32 * Xn_r32));
        }

        /* Inversion of the Xn_r32 leads to the square root                      */
        /* --------------------------------------------------------------------- */
        Xn_r32 *= X;
    }
    else
    {
        Xn_r32 = 0.0F;
    }

    return (Xn_r32);
}

