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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "common.h"
#include "srvf_inf.h"

/**
 **********************************************************************************************************************
 * SrvF_Trunc_R32
 *
 * \brief  Returns the integer value determined by rounding a float value towards zero
 * If the argument is halfway between two integers, it is rounded away from zero.
 * Calculation:   Is based on the data representation according to the IEEE-754 standard
 *
 * Restrictions:
 *
 * \param   real32 ValValue_r32  float value, which has to be rounded
 * \return  real32
 **********************************************************************************************************************
 */
real32 SrvF_Trunc_R32(real32 ValValue_r32)
{
    uint32      bits_u32;
    uint32      clear_u32;
    uint8	    tmp_qu8;


    /* gets the bits from the float */

    bits_u32 = SrvF_FloatBitPatternExtract_U32_inline(ValValue_r32);
    
    /* gets the exponential bits, relevant for treatment of the float*/
    tmp_qu8 = ((uint8) ((bits_u32 & 0x7F800000UL) >> 23U));


    if(tmp_qu8 >= 150U)
    {
        /* ValValue_r32 is always an integer */
        return(ValValue_r32);
    }
    else if(tmp_qu8 < 127U)
    {
        /* signed zero */

        bits_u32 &= 0x80000000UL;

        /*return(*(real32*)((void*)&bits_u32));*/
        return(SrvF_StoreU32PatternInFloat_R32(bits_u32));
    }
    else
    {
        /* calculate number of mantissa bits to clear */
        tmp_qu8 = 150U - tmp_qu8;

        /* clear mask */
        clear_u32  = (1UL << tmp_qu8) - 1UL;
        clear_u32 ^= 0xFFFFFFFFUL;

        /* clear */
        bits_u32 &= clear_u32;

        /* return result */
        /*return(*(real32*)((void*)&bits_u32));*/
        return(SrvF_StoreU32PatternInFloat_R32(bits_u32));
    }

}



