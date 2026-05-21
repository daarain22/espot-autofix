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
 * $Namespace_:\Comp\Efx$
 * $Class_____:C$
 * $Name______:Efx_Arcsin_s32_s32$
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

#include "Efx.h"


/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * Returns the arc sine of the input number(scaled by ((2^31)-1)) in radians.
 *
 * \param   sint32   x_value               The input argument value in range [-1,1] scaled by ((2^31)-1)) whose 
 *                                         arc sine is to be returned.
 * \return  sint32                         The arc sine of the argument, in radians in the range of [-PI/2,PI/2] 
 *                                         scaled by (((2^32)-1)/PI).
 **********************************************************************************************************************
 */
#if (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_START_SEC_CODE
#elif (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_START_SEC_CODE_SLOW
#elif (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_START_SEC_CODE_FAST
#else
    #define EFX_START_SEC_CODE
#endif
#include "Efx_MemMap.h"

sint32 Efx_Arcsin_s32_s32(sint32 x_value)
{
    sint32 theta_s32;
    sint32 x_s32;
    sint32 y_s32;
    sint32 z_s32;
    sint32 neg_s32;
    sint32 d_s32;
    sint32 tx_s32;
    uint32 k_u32;
    uint32 loop_u32;
    uint32 res_u32;
    uint32 mask_u32;
    uint32 tmp_u32;
    uint8 i_u8;
    Efx_uint64 tmp_u64;
    boolean flag_b = FALSE;

    z_s32 = 0L;
    
    if(x_value != 0L)
    {
        x_s32 = 791897752L;
        y_s32 = 0L;
        theta_s32 = x_value;
        neg_s32 = 1L;
        
        if(theta_s32 < 0L)
        {
            theta_s32 = -theta_s32;
            neg_s32 = -1L;
        }

        /* sin(45 degree) =  0x5A827999 */
        if(theta_s32 > 0x5A827999L)
        {
            /* sin^2(x) + cos^2(x) = 1 
               cos(x) = sqrt(1 - sin^2(x))
               asin(cos(x)) = asin(sin(90 - x)) = 90 - x   */
            tmp_u64 = ((0x3FFFFFFF00000001ULL) - ((Efx_uint64)theta_s32 * (Efx_uint64)theta_s32));
            
            /*  Square root function */
            res_u32   = 0x00000000UL;
            mask_u32  = 0x80000000UL;
    
            for (i_u8 = 0; i_u8 < 32; i_u8++)
            {
                tmp_u32 = (res_u32 | mask_u32);

                if((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) <= tmp_u64)
                {
                    res_u32 = tmp_u32;
                }
                mask_u32 >>= 1u;
            }
    
            /* Rounded off mechanism */
            if (res_u32 < EFX_MAXUINT32)
            {
                tmp_u32 = res_u32 + 1uL;

                if(((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) - tmp_u64) <
                (tmp_u64 - (((Efx_uint64) res_u32) * ((Efx_uint64) res_u32))))
                {
                    res_u32 = tmp_u32;
                }
            }    
            
            theta_s32 = ((sint32)res_u32);
            flag_b = TRUE;
        }

        if(theta_s32 != 0)
        {
            /* shift-add algorithm */
            for (k_u32 = 0; k_u32 < 30uL; k_u32++)
            {        
                loop_u32 = 2UL;
            
                while(loop_u32 > 0uL)
                {
                    loop_u32--;
                
                    d_s32 = (y_s32 < theta_s32) ?  1L : (-1L);
                    tmp_u32 = ((uint32)y_s32 >> k_u32 );
                    tx_s32 = x_s32 - (d_s32 * (sint32)tmp_u32);
                    tmp_u32 = ((uint32)x_s32 >> k_u32 );
                    y_s32 = y_s32 + (d_s32 * (sint32)tmp_u32);
                    
                    /* Monitoring the angle rotated */
                    tmp_u32 = ((uint32)Efx_ATanTable_s32[k_u32] << 1u);
                    z_s32 = z_s32 + (d_s32 * (sint32)tmp_u32);
    
                    x_s32 = tx_s32;
                }    
            }
        }

        if(flag_b)
        {
            /* z_s32 = (90 - x) */
            z_s32 = (0x7FFFFFFFL - z_s32);
        }
        
        z_s32 *= neg_s32;
    }
    
    return z_s32;
}

#if (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_NORMAL)
    #define EFX_STOP_SEC_CODE
#elif (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_SLOW)
    #define EFX_STOP_SEC_CODE_SLOW
#elif (EFX_CFG_ARCSIN_S32_S32_LOCATION == EFX_CFG_LOCATION_FAST)
    #define EFX_STOP_SEC_CODE_FAST
#else
    #define EFX_STOP_SEC_CODE
#endif
#include "Efx_MemMap.h"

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
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   AR412 Efx Delta Changes
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

