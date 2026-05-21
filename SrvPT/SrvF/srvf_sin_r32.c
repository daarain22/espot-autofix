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
#define  DX_r32   0.10472F

__PRAGMA_USE__srv__1_5ms__constant__arr32__START

static const real32 SrvF_SinTable_ar32[] =
{
    0.0000F,                         /* x = 0.00000 */
    0.1045F,                         /* x = 0.10472 */
    0.2076F,                         /* x = 0.20944 */
    0.3090F,                         /* x = 0.31416 */
    0.4067F,                         /* x = 0.41888 */
    0.5000F,                         /* x = 0.52360 */
    0.5878F,                         /* x = 0.62832 */
    0.6691F,                         /* x = 0.73304 */
    0.7431F,                         /* x = 0.83776 */
    0.8090F,                         /* x = 0.94248 */
    0.8660F,                         /* x = 1.04720 */
    0.9135F,                         /* x = 1.15192 */
    0.9511F,                         /* x = 1.25664 */
    0.9781F,                         /* x = 1.36136 */
    0.9945F,                         /* x = 1.46608 */
    1.0000F                          /* x = 1.57080 */
};

__PRAGMA_USE__srv__1_5ms__constant__arr32__END

/**
 **********************************************************************************************************************
 * Sinus function.
 *
 * Approximation of sin-function in the interval of 0.0 to Pi/2.
 *
 * \param       X   Input value, Range: [-40PI, +40Pi]
 * \return      Returns the approximated value of sin(x)
 **********************************************************************************************************************
 */
real32 SrvF_Sin_R32(real32 X_r32)
{
    real32 res_r32;
    real32 tmp_r32  = ZERO_R32;
    uint8  Ind_u8   = 0u;
    sint8  sign_s8  = 1;

    /* mapping of the input paramter to the range from [-PI/; PI/2] */
    res_r32 = SrvF_InitSin(X_r32);

    if (res_r32 < 0.F)
    {
        res_r32 *= -1.0F;
        sign_s8  = -1;
    }

        /* calculate index and corresponding x value                         */
    while (res_r32 > tmp_r32)
    {
        tmp_r32 += DX_r32;
        Ind_u8 ++;
    }
    if(Ind_u8 != 0u)
    {    
        /* interpolation */
        res_r32 = SrvF_SinTable_ar32[Ind_u8] +
              ( ((tmp_r32 - res_r32) / DX_r32) *
                (SrvF_SinTable_ar32[Ind_u8 - 1u] - SrvF_SinTable_ar32[Ind_u8]));
    }           
    if (sign_s8 != 1)
    {
         res_r32 *= -1.0f;
    }

    return (res_r32);
}


/**
 **********************************************************************************************************************
 * SrvF_SinRough_R32(real32 X_r32)
 *
 * Sine function
 *
 * Approximation of sine function in the interval of 0.0 to PI/2, based on a polynomial interpolation
 * Polynomial of 3 degreee.
 *
 * \param       real32 X_r32   Input value, Range: [0.0, PI/2]
 * \return      real32         Returns the approximated value of sin(x)
 **********************************************************************************************************************
 */
real32 SrvF_SinRough_R32(real32 X_r32)
{
    real32 res_r32;
    sint8  sign_s8    = 1;


    /* mapping of the input paramter to the range from [-PI/; PI/2] */
    res_r32 = SrvF_InitSin(X_r32);

    /* polynomial approximation  */
    if (res_r32 < 0.F)
    {
        res_r32 *= -1.0F;
        sign_s8  = -1;
    }

   /* Test auf Intervall erforderlich? */
    res_r32 =  (((( - 0.118967348F * res_r32) - 0.056213636F) * res_r32) + 1.01638605F) * res_r32;
    res_r32 = res_r32 * ((real32) sign_s8);

    return (res_r32);
}


/**
 **********************************************************************************************************************
 * SrvF_InitSin(real32 X_r32)
 *
 * Mapps an input parameter of the range [-40PI, +40PI] for the sine fucntion to the range [-PI/2; PI/2]
 *
 * Implemantation details:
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
real32 SrvF_InitSin(real32 X_r32)
{
    real32 res_r32;
    sint32 periods_s32;


    /* mapping to the intervall from [0, 2PI] */
    periods_s32 = (sint32) (X_r32 / 6.2831853F);


    if(X_r32 < 0.0F)
    {
        periods_s32 -= 1;
    }
    res_r32 = X_r32 - (((real32) periods_s32) * 6.2831853F);

    /* I and II quadrant */
    if (res_r32 <= 3.14159265F)
    {
        /* II quadrant: mapping x-> -x + PI */
        if (res_r32 > 1.5707963F)
        {
            res_r32 = 3.14159265F - res_r32;

        }
    }
    /* III and IV quadrant */
    else
    {
        /* change area for mapping to the sine function */
        res_r32 -= 6.2831853F;

        /* III quadrant: mapping x-> -x - PI */
        if (res_r32 < -1.5707963F )
        {
            res_r32 = -res_r32 - 3.1415927F;
        }
    }

    return (res_r32);
}
