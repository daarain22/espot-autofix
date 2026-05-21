/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Mfl$
 * $Class_____:C$
 * $Name______:Mfl_Round_f32$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#define __SRVLIBS__

#include "Mfl.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * Mfl_Round_f32
 *
 * Returns the integer value determined by rounding the argument toward the near-est whole number
 * Eg. 36.56 will be rounded to 37.00 
 * If the argument is halfway between two integers, it is rounded away from zero
 * Eg. 36.5 will be rounded to 37.00
 *
 * \param   float32   ValValue     Floating-point operand
 * \return  float32                Rounded value of operand
 **********************************************************************************************************************
 */
#if (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_START_SEC_CODE
#elif (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_START_SEC_CODE_SLOW
#elif (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_START_SEC_CODE_FAST
#else
    #define MFL_START_SEC_CODE
#endif
#include "Mfl_MemMap.h"

float32 Mfl_Round_f32(float32 ValValue)
{
    Mfl_f32u32u    res1_f32u32u;
    Mfl_f32u32u    res2_f32u32u;
    uint32         clear_u32;
    uint8_least    tmp_u8;
            
    res1_f32u32u.f32 = ValValue;
    
    /* Gets the exponential bits, relevant for treatment of the float */
    tmp_u8 = ((uint8) ((res1_f32u32u.u32 & 0x7F800000uL) >> 23u));
    
    if(tmp_u8 < 150u)
    {
        if(tmp_u8 < 127u)
        {
            /* Signed zero */ 
            res1_f32u32u.u32 &= 0x80000000uL;
            
            if(tmp_u8 == 126u)
            {
                /* Signed 1 */
                res1_f32u32u.u32 |= 0x3F800000uL;
            }
        }
        else
        {
            /* Calculate number of mantissa bits to clear */
            tmp_u8 = 150u - tmp_u8;
            
            /* Clear mask, first step: 1 at the position to clear */
            clear_u32  = (1uL << tmp_u8) - 1uL;
                    
            /* Positive case and define if highering the exponent is required. 
               do nothing when infinity is still reached: pattern of exponent is 11110XXX 
               test, pattern is 00001xxx => 0x08 => * inf ^ test = 11111xxx >= 0xF8 */            
            if(((res1_f32u32u.u32 & clear_u32) > 0uL) && ((tmp_u8  ^ 0x08u) < 0xF8u))
            {
                res2_f32u32u.u32 = res1_f32u32u.u32 + (clear_u32 + 1uL);
            
                /* Clear mask, second step: 1's at the positions NOT to clear */
                clear_u32 ^= 0xFFFFFFFFuL;
            
                /* Clear */
                res1_f32u32u.u32 &= clear_u32;
                res2_f32u32u.u32 &= clear_u32;
                    
                /* Result comparison */
                if(Mfl_Abs_f32(res2_f32u32u.f32 - ValValue) <  Mfl_Abs_f32(res1_f32u32u.f32 - ValValue))
                {
                    res1_f32u32u.f32 = res2_f32u32u.f32;
                }
            }
            else
            {
                clear_u32 ^= 0xFFFFFFFFuL;
            
                /* Clear */
                res1_f32u32u.u32 &= clear_u32;
            }
        }
    }
    
    return (res1_f32u32u.f32);
}

#if (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_NORMAL)
    #define MFL_STOP_SEC_CODE
#elif (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_SLOW)
    #define MFL_STOP_SEC_CODE_SLOW
#elif (MFL_CFG_ROUND_F32_LOCATION == MFL_CFG_LOCATION_FAST)
    #define MFL_STOP_SEC_CODE_FAST
#else
    #define MFL_STOP_SEC_CODE
#endif
#include "Mfl_MemMap.h"

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.7.0.0; 0     24.12.2013 MRE1COB
 *   check-in
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     08.01.2013 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * AR40.2.0.0; 0     09.08.2011 VKA2FE
 *   Floating Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

