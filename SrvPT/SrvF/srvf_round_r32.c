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
 * SrvF_Round_R32
 *
 * Returns the integer value determined by rounding the argument toward the near-est whole number
 * Eg. 36.56 will be rounded to 37.00 
 * If the argument is halfway between two integers, it is rounded away from zero
 * Eg. 36.5 will be rounded to 37.00
 *
 * \param   real32   ValValue_r32     Floating-point operand
 * \return  real32                Rounded value of operand
 **********************************************************************************************************************
 */
real32 SrvF_Round_R32(real32 ValValue_r32)
{
    real32    res1_r32;
    real32    res2_r32;
    uint32    bits1_u32;
    uint32    bits2_u32;
    uint32    clear_u32;
    uint8     tmp_u8;
    
        
    /* gets the bits from the float */
    bits1_u32 = SrvF_FloatBitPatternExtract_U32_inline(ValValue_r32);
        
    /* gets the exponential bits, relevant for treatment of the float*/
    tmp_u8 = ((uint8) ((bits1_u32 & 0x7F800000UL) >> 23U));


    if(tmp_u8 >= 150U)
    {
        /* ValValue_r32 is always an integer */
        res1_r32 = ValValue_r32;
    }
    else if(tmp_u8 < 127U)
    {
        /* signed zero */ 
        bits1_u32 &= 0x80000000UL;
        
        if(tmp_u8 == 126U)
        {
            /*  signed 1 */
            bits1_u32 |= 0x3F800000UL;
        }
        
        /*res1_r32 = *(real32*)((void*)&bits1_u32);*/
        res1_r32 = SrvF_StoreU32PatternInFloat_R32(bits1_u32);
    }
    else
    {
        /* calculate number of mantissa bits to clear */
        tmp_u8 = 150U - tmp_u8;
        
        /* clear mask, first step: 1 at the position to clear */
        clear_u32  = (1UL << tmp_u8) - 1UL;
                
        /* positive case and define if highering the exponent is required */
        /* do nothing when infinity is still reached: pattern of exponent is 11110XXX */
        /* test, pattern is 00001xxx => 0x08 => * inf ^ test = 11111xxx >= 0xF8 */
         
        if(((bits1_u32 & clear_u32) > 0U) && ((tmp_u8  ^ 0x08U) < 0xF8U))
        {
            bits2_u32 = bits1_u32 + (clear_u32 + 1UL);
        
            /* clear mask, second step: 1's at the positions NOT to clear */
            clear_u32 ^= 0xFFFFFFFFUL;
        
            /* clear */
            bits1_u32 &= clear_u32;
            bits2_u32 &= clear_u32;
                
            /* result comparison */
            /*res1_r32 = *(real32*)((void*)&bits1_u32);
            res2_r32 = *(real32*)((void*)&bits2_u32);*/
            res1_r32 = SrvF_StoreU32PatternInFloat_R32(bits1_u32);
            res2_r32 = SrvF_StoreU32PatternInFloat_R32(bits2_u32);

            if(SrvF_Abs_R32(res2_r32 - ValValue_r32) <=  SrvF_Abs_R32(res1_r32 - ValValue_r32))
            {
                res1_r32 = res2_r32;
            }
        }
        else
        {
            clear_u32 ^= 0xFFFFFFFFUL;
        
            /* clear */
            bits1_u32 &= clear_u32;
        
            /* result */
            /*res1_r32 = *(real32*)((void*)&bits1_u32);*/
            res1_r32 = SrvF_StoreU32PatternInFloat_R32(bits1_u32);
        }
    }
    return (res1_r32);
}



